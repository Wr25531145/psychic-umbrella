#include "teacher_service.h"
#include "storage.h"
#include "logger.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <vector>

// 读取 0~100 成绩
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

// 判断学生是否属于本班
static bool inTeacherClass(const std::vector<User>& users, const std::string& sid,
    const std::string& className) {
    for (const auto& u : users)
        if (u.role == Role::student && u.idNum == sid && u.className == className)
            return true;
    return false;
}

void teacherListStudents(const User& teacher) {
    auto users = loadUsers();
    std::cout << "\n===== 本班学生列表（" << teacher.className << "）=====\n";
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
        for (const auto& s : scores) {
            if (s.studentId == u.idNum) {
                std::cout << "  " << s.subject << "：" << s.value << "\n";
                total += s.value; cnt++;
            }
        }
        std::cout << "  总分：" << total << "  平均分："
            << std::fixed << std::setprecision(2)
            << (cnt > 0 ? total * 1.0 / cnt : 0) << "\n";
    }
    if (!found) std::cout << "无匹配学生\n";
}

void teacherEditStudent(const User& teacher) {
    std::string id;
    std::cout << "输入要修改的学生学号："; std::cin >> id;
    auto users = loadUsers();

    for (auto& u : users) {
        if (u.role == Role::student && u.idNum == id && u.className == teacher.className) {
            std::cout << "当前信息：姓名=" << u.name
                << " 性别=" << u.gender
                << " 联系方式=" << u.phone << "\n";
            std::cout << "新姓名（直接回车不变）：";
            std::string input;
            std::cin.ignore();
            std::getline(std::cin, input);
            if (!input.empty()) u.name = input;
            std::cout << "新联系方式（直接回车不变）：";
            std::getline(std::cin, input);
            if (!input.empty()) u.phone = input;

            saveUsers(users);
            writeOperationLog(teacher, "修改学生信息：" + id);
            std::cout << "修改成功\n";
            return;
        }
    }
    std::cout << "未找到该学生或不在本班\n";
}

void teacherInputScores(const User& teacher) {
    auto subjects = loadSubjects();
    if (subjects.empty()) { std::cout << "无科目数据\n"; return; }

    std::cout << "\n科目列表：\n";
    for (int i = 0; i < (int)subjects.size(); i++)
        std::cout << "  " << i + 1 << ". " << subjects[i] << "\n";
    int si; std::cout << "选择科目序号："; std::cin >> si;
    if (si < 1 || si >(int)subjects.size()) { std::cout << "无效选择\n"; return; }
    std::string subject = subjects[si - 1];

    auto users = loadUsers();
    auto scores = loadScores();

    for (const auto& u : users) {
        if (u.role != Role::student || u.className != teacher.className) continue;
        int oldVal = -1;
        for (const auto& s : scores)
            if (s.studentId == u.idNum && s.subject == subject) oldVal = s.value;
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
    }
    saveScores(scores);
    writeOperationLog(teacher, "录入成绩：" + subject);
    std::cout << "录入完成\n";
}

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

    std::string sub; std::cout << "要修改的科目："; std::cin >> sub;
    for (auto& s : scores) {
        if (s.studentId == id && s.subject == sub) {
            std::cout << "新成绩（0~100）：";
            int v = readScoreRange();
            s.value = v;
            saveScores(scores);
            writeOperationLog(teacher, "修改成绩：" + id + "-" + sub);
            std::cout << "修改成功\n";
            return;
        }
    }
    std::cout << "该科无成绩记录\n";
}

void teacherShowRank(const User& teacher) {
    auto users = loadUsers();
    auto scores = loadScores();

    struct Item { std::string id, name; int total; double avg; };
    std::vector<Item> items;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != teacher.className) continue;
        int total = 0, cnt = 0;
        for (const auto& s : scores) if (s.studentId == u.idNum) { total += s.value; cnt++; }
        items.push_back({ u.idNum, u.name, total, cnt > 0 ? total * 1.0 / cnt : 0 });
    }
    std::sort(items.begin(), items.end(),
        [](const Item& a, const Item& b) { return a.total > b.total; });

    std::cout << "\n===== 班级总分排名（降序）=====\n";
    for (int i = 0; i < (int)items.size(); i++)
        std::cout << "  " << i + 1 << ". " << items[i].id << "  " << items[i].name
        << "  总分：" << items[i].total << "  平均："
        << std::fixed << std::setprecision(2) << items[i].avg << "\n";
}

// ASCII 柱状图可视化
void teacherShowDistribution(const User& teacher) {
    auto subjects = loadSubjects();
    if (subjects.empty()) { std::cout << "无科目数据\n"; return; }

    std::cout << "\n科目列表：\n";
    for (int i = 0; i < (int)subjects.size(); i++)
        std::cout << "  " << i + 1 << ". " << subjects[i] << "\n";
    int si; std::cout << "选择科目："; std::cin >> si;
    if (si < 1 || si >(int)subjects.size()) { std::cout << "无效选择\n"; return; }
    std::string subject = subjects[si - 1];

    auto users = loadUsers();
    auto scores = loadScores();

    int buckets[5] = { 0 };  // <60, 60-69, 70-79, 80-89, 90-100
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

void teacherClassStats(const User& teacher) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    std::cout << "\n===== 班级统计（" << teacher.className << "）=====\n";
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

void teacherExportClass(const User& teacher) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    std::string fileName = teacher.className + "_班级成绩单.txt";
    std::ofstream f(fileName);
    if (!f.is_open()) { std::cout << "导出失败\n"; return; }

    f << "学号 姓名 ";
    for (const auto& s : subjects) f << s << " ";
    f << "总分 平均分\n";

    for (const auto& u : users) {
        if (u.role != Role::student || u.className != teacher.className) continue;
        f << u.idNum << " " << u.name << " ";
        int total = 0, cnt = 0;
        for (const auto& sub : subjects) {
            int v = 0;
            for (const auto& s : scores) {
                if (s.studentId == u.idNum && s.subject == sub) {
                    v = s.value; total += v; cnt++; break;
                }
            }
            f << v << " ";
        }
        f << total << " " << std::fixed << std::setprecision(2)
            << (cnt > 0 ? total * 1.0 / cnt : 0) << "\n";
    }
    f.close();
    writeOperationLog(teacher, "导出班级成绩单");
    std::cout << "已导出到 " << fileName << "\n";
}