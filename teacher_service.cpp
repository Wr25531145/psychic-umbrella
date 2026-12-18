// teacher_service.cpp —— 教师端业务：管理本班学生、成绩、排名、统计、导出
// 关键限制：老师只能操作"和自己同班"的学生（由 inTeacherClass 把关）

#include "teacher_service.h"
#include "storage.h"
#include "logger.h"
#include "common.h"
#include "batch_service.h"
#include "notification.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
#include <utility>

// 读取 0~100 的成绩，输错会提示重输
static int readScoreRange() {
    int x;
    while (true) {
        std::cin >> x;
        if (std::cin.fail()) {
            std::cin.clear();
            std::string junk; std::cin >> junk;
            std::cout << "请输入数字！\n";
            continue;
        }
        if (x >= 0 && x <= 100) return x;
        std::cout << "成绩必须在 0~100 之间，请重新输入：";
    }
}

// 判断某学号的学生是否本班的
static bool inTeacherClass(const std::vector<User>& users,
                           const std::string& sid, const std::string& className) {
    int idx = findStudentById(users, sid);
    return idx != -1 && users[idx].className == className;
}

// 1. 查看本班学生
void teacherListStudents(const User& teacher) {
    auto users = loadUsers();
    printTitle("本班学生列表（" + teacher.className + "）");
    std::cout << "学号          姓名        性别  年级  联系方式\n";
    int cnt = 0;
    for (const auto& u : users) {
        if (u.role == Role::student && u.className == teacher.className) {
            std::cout << u.idNum << "  " << u.name << "  " << u.gender << "  "
                << u.grade << "  " << u.phone << "\n";
            cnt++;
        }
    }
    if (cnt == 0) std::cout << "（无学生）\n";
}

// 2. 按学号或姓名关键字查询本班学生（含成绩）
void teacherQueryStudent(const User& teacher) {
    std::string key;
    std::cout << "输入学号或姓名关键字："; std::cin >> key;
    auto users = loadUsers();
    auto scores = loadScores();

    std::cout << "\n===== 查询结果 =====\n";
    bool found = false;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != teacher.className) continue;
        if (u.idNum.find(key) == std::string::npos &&
            u.name.find(key) == std::string::npos) continue;

        found = true;
        std::cout << "学号：" << u.idNum << " 姓名：" << u.name
            << " 性别：" << u.gender << " 年级：" << u.grade
            << " 联系方式：" << u.phone << "\n";
        int total = 0, cnt = 0;
        double avg = 0;
        for (const auto& s : scores)
            if (s.studentId == u.idNum)
                std::cout << "  " << s.subject << "：" << s.value << "\n";
        calcTotalAvg(scores, u.idNum, total, avg, cnt);
        std::cout << "  总分：" << total << "  平均分："
            << std::fixed << std::setprecision(2) << avg << "\n";
    }
    if (!found) std::cout << "无匹配学生\n";
}

// 3. 编辑本班学生信息（改姓名、性别、联系方式，回车表示不改）
void teacherEditStudent(const User& teacher) {
    std::string id;
    std::cout << "输入要修改的学生学号："; std::cin >> id;
    auto users = loadUsers();

    int idx = findStudentById(users, id);
    if (idx == -1 || users[idx].className != teacher.className) {
        std::cout << "未找到该学生或不在本班\n";
        return;
    }

    User& u = users[idx];
    std::cout << "当前信息：姓名=" << u.name << " 性别=" << u.gender
        << " 联系方式=" << u.phone << "\n";
    std::cout << "新姓名（直接回车不变）：";
    std::string input;
    std::cin.ignore();                  // 吃掉上次输入留下的换行
    std::getline(std::cin, input);      // getline 才能读带空格的姓名
    if (!input.empty()) u.name = input;
    std::cout << "新性别（直接回车不变）：";
    std::getline(std::cin, input);
    if (!input.empty()) u.gender = input;
    std::cout << "新联系方式（直接回车不变）：";
    std::getline(std::cin, input);
    if (!input.empty()) u.phone = input;

    saveUsers(users);
    writeOperationLog(teacher, "修改学生信息：" + id);
    std::cout << "修改成功\n";
}

// 4. 批量录入成绩：选一科，逐个学生问分数（-1 跳过）
void teacherInputScores(const User& teacher) {
    auto subjects = loadSubjects();
    if (subjects.empty()) { std::cout << "无科目数据\n"; return; }

    std::cout << "\n科目列表：\n";
    for (int i = 0; i < (int)subjects.size(); i++)
        std::cout << "  " << i + 1 << ". " << subjects[i] << "\n";
    int si = readInt(1, (int)subjects.size());
    std::string subject = subjects[si - 1];

    auto users = loadUsers();
    auto scores = loadScores();

    std::vector<std::pair<std::string, int>> changed;   // 成绩有变化的学生，稍后发消息通知
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != teacher.className) continue;
        int oldVal = findScore(scores, u.idNum, subject);
        std::cout << u.idNum << " " << u.name << " 当前："
            << (oldVal == -1 ? "未录入" : std::to_string(oldVal))
            << " 新成绩（-1 跳过）：";
        int v;
        std::cin >> v;
        if (v == -1) continue;
        if (v < 0 || v > 100) { std::cout << "非法成绩，跳过\n"; continue; }

        bool found = false;
        for (auto& s : scores) {
            if (s.studentId == u.idNum && s.subject == subject) {
                s.value = v; found = true; break;
            }
        }
        if (!found) scores.push_back({ u.idNum, subject, v });
        if (oldVal != v) changed.push_back({ u.idNum, v });   // 只通知真正有变化的
    }
    saveScores(scores);
    for (const auto& c : changed) notifyScoreUpdated(c.first, subject, c.second);
    writeOperationLog(teacher, "录入成绩：" + subject);
    std::cout << "录入完成\n";
}

// 5. 修改某学生某科成绩
void teacherModifyScore(const User& teacher) {
    std::string id;
    std::cout << "输入学生学号："; std::cin >> id;
    auto users = loadUsers();
    if (!inTeacherClass(users, id, teacher.className)) {
        std::cout << "未找到该学生或不在本班\n"; return;
    }

    auto scores = loadScores();
    std::cout << "该生当前成绩：\n";
    for (const auto& s : scores)
        if (s.studentId == id) std::cout << "  " << s.subject << "：" << s.value << "\n";

    std::string sub;
    std::cout << "要修改的科目："; std::cin >> sub;
    for (auto& s : scores) {
        if (s.studentId == id && s.subject == sub) {
            std::cout << "新成绩（0~100）：";
            int newVal = readScoreRange();
            s.value = newVal;
            saveScores(scores);
            writeOperationLog(teacher, "修改成绩：" + id + "-" + sub);
            notifyScoreUpdated(id, sub, newVal);   // 给学生发"成绩已更新"通知
            std::cout << "修改成功\n";
            return;
        }
    }
    std::cout << "该科无成绩记录\n";
}

// 6. 班级总分排名（降序 / 升序可选）
void teacherShowRank(const User& teacher) {
    auto users = loadUsers();
    auto scores = loadScores();

    std::cout << "排序方式（1=降序 2=升序）：";
    int order = readInt(1, 2);
    bool ascending = (order == 2);

    struct Item { std::string id, name; int total; double avg; };
    std::vector<Item> items;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != teacher.className) continue;
        int total = 0, cnt = 0;
        double avg = 0;
        calcTotalAvg(scores, u.idNum, total, avg, cnt);
        items.push_back({ u.idNum, u.name, total, avg });
    }
    std::sort(items.begin(), items.end(),
        [ascending](const Item& a, const Item& b) {
            return ascending ? a.total < b.total : a.total > b.total;
        });

    std::cout << "\n===== 班级总分排名（" << (ascending ? "升序" : "降序") << "）=====\n";
    for (int i = 0; i < (int)items.size(); i++)
        std::cout << "  " << i + 1 << ". " << items[i].id << "  " << items[i].name
        << "  总分：" << items[i].total << "  平均："
        << std::fixed << std::setprecision(2) << items[i].avg << "\n";
}

// 7. 分数段柱状图（一个 # 表示一人）
void teacherShowDistribution(const User& teacher) {
    auto subjects = loadSubjects();
    if (subjects.empty()) { std::cout << "无科目数据\n"; return; }

    std::cout << "\n科目列表：\n";
    for (int i = 0; i < (int)subjects.size(); i++)
        std::cout << "  " << i + 1 << ". " << subjects[i] << "\n";
    int si = readInt(1, (int)subjects.size());
    std::string subject = subjects[si - 1];

    auto users = loadUsers();
    auto scores = loadScores();

    int buckets[5] = { 0 };   // <60, 60-69, 70-79, 80-89, 90-100
    for (const auto& s : scores) {
        if (s.subject != subject) continue;
        if (!inTeacherClass(users, s.studentId, teacher.className)) continue;
        if (s.value < 60)       buckets[0]++;
        else if (s.value < 70)  buckets[1]++;
        else if (s.value < 80)  buckets[2]++;
        else if (s.value < 90)  buckets[3]++;
        else                    buckets[4]++;
    }

    const char* labels[5] = { "<60", "60-69", "70-79", "80-89", "90-100" };
    std::cout << "\n===== " << subject << " 分数段柱状图 =====\n";
    for (int i = 0; i < 5; i++) {
        std::cout << std::setw(8) << labels[i] << " | ";
        for (int j = 0; j < buckets[i]; j++) std::cout << "#";
        std::cout << " " << buckets[i] << "人\n";
    }
}

// 8. 班级统计：每科平均分、最高最低、及格率
void teacherClassStats(const User& teacher) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    printTitle("班级统计（" + teacher.className + "）");
    for (const auto& sub : subjects) {
        int maxS = -1, minS = 101, pass = 0, fail = 0, cnt = 0;
        double sum = 0;
        for (const auto& s : scores) {
            if (s.subject != sub) continue;
            if (!inTeacherClass(users, s.studentId, teacher.className)) continue;
            cnt++;
            sum += s.value;
            if (s.value > maxS) maxS = s.value;
            if (s.value < minS) minS = s.value;
            if (s.value >= 60) pass++; else fail++;
        }
        if (cnt == 0) { std::cout << sub << "：无数据\n"; continue; }
        std::cout << sub << "：平均=" << std::fixed << std::setprecision(2) << sum / cnt
            << " 最高=" << maxS << " 最低=" << minS
            << " 及格=" << pass << " 不及格=" << fail
            << " 及格率=" << pass * 100.0 / cnt << "%\n";
    }
}

// 9. 导出本班成绩单（文件名用老师编号，避免中文文件名打不开）
//    具体写文件逻辑在 batch_service.cpp 的 writeClassScoreReport，和批量导出共用
void teacherExportClass(const User& teacher) {
    std::string fileName = "class_report_" +
        (teacher.idNum.empty() ? "teacher" : teacher.idNum) + ".txt";
    if (!writeClassScoreReport(teacher.className, fileName)) {
        std::cout << "导出失败\n";
        return;
    }
    writeOperationLog(teacher, "导出班级成绩单");
    std::cout << "已导出到 " << fileName << "\n";
}

// 10. 导出本班排名表（可选降序/升序）
void teacherExportRank(const User& teacher) {
    std::cout << "排序方式（1=降序 2=升序）：";
    int order = readInt(1, 2);
    bool ascending = (order == 2);

    std::string fileName = "class_rank_" +
        (teacher.idNum.empty() ? "teacher" : teacher.idNum) + ".txt";
    if (!writeClassRankReport(teacher.className, fileName, ascending)) {
        std::cout << "导出失败\n";
        return;
    }
    writeOperationLog(teacher, "导出班级排名表");
    std::cout << "已导出到 " << fileName << "\n";
}

// 11. 导出本班统计表（每科平均分/最高/最低/及格率）
void teacherExportStats(const User& teacher) {
    std::string fileName = "class_stats_" +
        (teacher.idNum.empty() ? "teacher" : teacher.idNum) + ".txt";
    if (!writeClassStatsReport(teacher.className, fileName)) {
        std::cout << "导出失败\n";
        return;
    }
    writeOperationLog(teacher, "导出班级统计表");
    std::cout << "已导出到 " << fileName << "\n";
}
