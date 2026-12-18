// batch_service.cpp —— 批量数据处理：TXT 批量导入成绩、班级成绩单/排名表/统计表导出
// 需求对应：(二)6 数据导出备份（排名表 / 统计表 TXT 导出）、(四)1 批量数据导入导出
// 说明：批量导入同样会触发消息通知（成绩有变化时给学生发未读消息）

#include "batch_service.h"
#include "storage.h"
#include "notification.h"
#include "logger.h"
#include "common.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <cctype>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#define _mkdir(p) mkdir(p, 0777)
#endif

// ===== 内部小工具 =====

static std::string trim(const std::string& s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace((unsigned char)s[b])) b++;
    while (e > b && std::isspace((unsigned char)s[e - 1])) e--;
    return s.substr(b, e - b);
}

static void stripBom(std::string& s) {
    if (s.size() >= 3 &&
        (unsigned char)s[0] == 0xEF &&
        (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF) {
        s.erase(0, 3);
    }
}

// 按 | 拆分并去掉每段首尾空白；没有 | 则按空白拆分
static std::vector<std::string> splitFields(const std::string& line) {
    std::vector<std::string> parts;
    if (line.find('|') != std::string::npos) {
        std::string cur;
        for (char c : line) {
            if (c == '|') { parts.push_back(trim(cur)); cur.clear(); }
            else cur += c;
        }
        parts.push_back(trim(cur));
    }
    else {
        std::istringstream iss(line);
        std::string tok;
        while (iss >> tok) parts.push_back(tok);
    }
    return parts;
}

// 带班级标题的写文件前准备：写成功返回 true
static bool openForWrite(std::ofstream& f, const std::string& fileName, const std::string& title) {
    f.open(fileName);
    if (!f.is_open()) return false;
    f << title << "\n";
    return true;
}

// ===== 报表写入（TXT） =====

// 班级成绩单：学号 姓名 各科成绩 总分 平均分
bool writeClassScoreReport(const std::string& className, const std::string& fileName) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    std::ofstream f;
    if (!openForWrite(f, fileName, "班级成绩单 —— " + className)) return false;

    f << "学号 姓名 ";
    for (const auto& s : subjects) f << s << " ";
    f << "总分 平均分\n";

    int stuCount = 0;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != className) continue;
        stuCount++;
        f << u.idNum << " " << u.name << " ";
        for (const auto& sub : subjects) {
            int v = findScore(scores, u.idNum, sub);
            f << (v == -1 ? 0 : v) << " ";
        }
        int total = 0, cnt = 0;
        double avg = 0;
        calcTotalAvg(scores, u.idNum, total, avg, cnt);
        f << total << " " << std::fixed << std::setprecision(2) << avg << "\n";
    }
    if (stuCount == 0) f << "（本班暂无学生）\n";
    return true;
}

// 班级排名表：排名 学号 姓名 总分 平均分
bool writeClassRankReport(const std::string& className, const std::string& fileName, bool ascending) {
    auto users = loadUsers();
    auto scores = loadScores();

    struct Item { std::string id, name; int total; double avg; };
    std::vector<Item> items;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != className) continue;
        int total = 0, cnt = 0;
        double avg = 0;
        calcTotalAvg(scores, u.idNum, total, avg, cnt);
        items.push_back({ u.idNum, u.name, total, avg });
    }
    std::sort(items.begin(), items.end(),
        [ascending](const Item& a, const Item& b) {
            return ascending ? a.total < b.total : a.total > b.total;
        });

    std::ofstream f;
    if (!openForWrite(f, fileName, "班级排名表 —— " + className +
        "（总分" + (ascending ? "升序" : "降序") + "）")) return false;

    f << "排名 学号 姓名 总分 平均分\n";
    for (int i = 0; i < (int)items.size(); i++) {
        f << i + 1 << " " << items[i].id << " " << items[i].name << " "
            << items[i].total << " " << std::fixed << std::setprecision(2) << items[i].avg << "\n";
    }
    if (items.empty()) f << "（本班暂无学生）\n";
    return true;
}

// 班级统计表：每科人数、平均分、最高、最低、及格人数、不及格人数、及格率
bool writeClassStatsReport(const std::string& className, const std::string& fileName) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    std::ofstream f;
    if (!openForWrite(f, fileName, "班级统计表 —— " + className)) return false;

    f << "科目 人数 平均分 最高分 最低分 及格人数 不及格人数 及格率\n";
    for (const auto& sub : subjects) {
        int maxS = -1, minS = 101, pass = 0, fail = 0, cnt = 0;
        double sum = 0;
        for (const auto& s : scores) {
            if (s.subject != sub) continue;
            int idx = findStudentById(users, s.studentId);
            if (idx == -1 || users[idx].className != className) continue;
            cnt++;
            sum += s.value;
            if (s.value > maxS) maxS = s.value;
            if (s.value < minS) minS = s.value;
            if (s.value >= 60) pass++; else fail++;
        }
        if (cnt == 0) {
            f << sub << " 0 - - - 0 0 0.00%\n";
        }
        else {
            f << sub << " " << cnt << " " << std::fixed << std::setprecision(2) << sum / cnt
                << " " << maxS << " " << minS << " " << pass << " " << fail << " "
                << pass * 100.0 / cnt << "%\n";
        }
    }
    return true;
}

// ===== 批量导入成绩 =====

// 生成导入模板：把范围内学生 × 科目的行全部注释掉，用户去掉 # 填分数即可
static void writeImportTemplate(const User& op, const std::string& fileName) {
    auto users = loadUsers();
    auto subjects = loadSubjects();
    std::ofstream f(fileName);
    if (!f.is_open()) return;
    f << "# 批量导入成绩模板：每行 学号|科目|分数，去掉行首 # 并填写 0~100 的分数\n";
    f << "# 井号开头的行会被忽略；可整行删除不需要的条目\n";
    for (const auto& u : users) {
        if (u.role != Role::student) continue;
        if (op.role == Role::teacher && u.className != op.className) continue;
        for (const auto& sub : subjects)
            f << "# " << u.idNum << "|" << sub << "|0\n";
    }
}

void batchImportScores(const User& op) {
    bool isTeacher = (op.role == Role::teacher);
    printTitle("批量导入成绩（TXT）");
    std::cout << "  格式：每行一条  学号|科目|分数（也支持空格分隔），# 开头为注释\n"
        << "  示例：S001|语文|88\n"
        << "  范围：" << (isTeacher ? "只能导入本班（" + op.className + "）学生" : "全部学生") << "\n\n";

    std::cout << "  请输入文件名（直接回车使用 import_scores.txt）：";
    std::string fileName;
    std::cin.ignore();
    std::getline(std::cin, fileName);
    fileName = trim(fileName);
    if (fileName.empty()) fileName = "import_scores.txt";

    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cout << "  无法打开文件：" << fileName << "\n";
        std::string tpl = "import_scores_template.txt";
        writeImportTemplate(op, tpl);
        std::cout << "  已生成导入模板 " << tpl << "，去掉行首 # 并填写分数后重新导入。\n";
        return;
    }

    auto users = loadUsers();
    auto subjects = loadSubjects();
    auto scores = loadScores();

    struct Change { std::string sid; std::string subject; int value; };
    std::vector<Change> changed;
    std::vector<std::string> errors;

    int okCount = 0, added = 0, updated = 0, failed = 0, lineNo = 0;
    std::string line;
    bool firstLine = true;
    while (std::getline(in, line)) {
        lineNo++;
        if (firstLine) { stripBom(line); firstLine = false; }   // 兼容 Windows 记事本 BOM
        if (!line.empty() && line.back() == '\r') line.pop_back();

        std::string t = trim(line);
        if (t.empty() || t[0] == '#') continue;                  // 空行 / 注释

        auto p = splitFields(t);
        std::string prefix = "第 " + std::to_string(lineNo) + " 行：";
        if (p.size() < 3) {
            errors.push_back(prefix + "字段不足 3 个（需 学号|科目|分数）");
            failed++; continue;
        }
        std::string sid = p[0], sub = p[1], scoreStr = p[2];

        int stuIdx = findStudentById(users, sid);
        if (stuIdx == -1) {
            errors.push_back(prefix + "学号 " + sid + " 不存在");
            failed++; continue;
        }
        if (isTeacher && users[stuIdx].className != op.className) {
            errors.push_back(prefix + "学号 " + sid + " 不在本班");
            failed++; continue;
        }
        bool subOk = false;
        for (const auto& s : subjects) if (s == sub) { subOk = true; break; }
        if (!subOk) {
            errors.push_back(prefix + "科目 " + sub + " 不存在（可先请管理员新增科目）");
            failed++; continue;
        }

        char* endp = nullptr;
        long v = std::strtol(scoreStr.c_str(), &endp, 10);
        if (endp == scoreStr.c_str() || *endp != '\0') {
            errors.push_back(prefix + "分数 " + scoreStr + " 不是整数");
            failed++; continue;
        }
        if (v < 0 || v > 100) {
            errors.push_back(prefix + "分数 " + scoreStr + " 超出 0~100");
            failed++; continue;
        }

        bool found = false;
        int oldVal = -1;
        for (auto& s : scores) {
            if (s.studentId == sid && s.subject == sub) {
                oldVal = s.value;
                s.value = (int)v;
                found = true;
                break;
            }
        }
        if (!found) {
            scores.push_back({ sid, sub, (int)v });
            added++;
        }
        else {
            updated++;
        }
        if (!found || oldVal != (int)v) changed.push_back({ sid, sub, (int)v });
        okCount++;
    }

    saveScores(scores);
    // 成绩有变化的，逐个给学生发"成绩已更新"通知
    for (const auto& c : changed) notifyScoreUpdated(c.sid, c.subject, c.value);
    writeOperationLog(op, "批量导入成绩：" + fileName);

    std::cout << "\n  导入完成：成功 " << okCount << " 条（新增 " << added
        << "，更新 " << updated << "），失败 " << failed << " 条\n";
    for (size_t i = 0; i < errors.size() && i < 20; i++)
        std::cout << "    - " << errors[i] << "\n";
    if (errors.size() > 20)
        std::cout << "    ... 其余 " << (errors.size() - 20) << " 条错误省略\n";
}

// ===== 批量报表导出 =====

void batchExportReports(const User& op) {
    printTitle("批量导出报表");
    std::vector<std::string> classes;
    if (op.role == Role::teacher) {
        classes.push_back(op.className);
    }
    else {
        classes = loadClasses();
    }
    if (classes.empty()) { std::cout << "  无班级数据\n"; return; }

    _mkdir("reports");
    int okFiles = 0, failFiles = 0;
    for (int i = 0; i < (int)classes.size(); i++) {
        std::string prefix = "reports/class_" + std::to_string(i + 1);
        std::string f1 = prefix + "_scores.txt";
        std::string f2 = prefix + "_rank.txt";
        std::string f3 = prefix + "_stats.txt";

        bool a = writeClassScoreReport(classes[i], f1);
        bool b = writeClassRankReport(classes[i], f2, false);
        bool c = writeClassStatsReport(classes[i], f3);

        std::cout << "  " << classes[i] << "：\n";
        if (a) { std::cout << "    成绩单 -> " << f1 << "\n"; okFiles++; } else failFiles++;
        if (b) { std::cout << "    排名表 -> " << f2 << "\n"; okFiles++; } else failFiles++;
        if (c) { std::cout << "    统计表 -> " << f3 << "\n"; okFiles++; } else failFiles++;
    }
    writeOperationLog(op, "批量导出报表");
    std::cout << "  导出完成：成功 " << okFiles << " 个文件，失败 " << failFiles
        << " 个（目录 reports/）\n";
}