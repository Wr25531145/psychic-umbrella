#include "user_service.h"
#include "storage.h"
#include "role.h"
#include "logger.h"
#include <fstream>
#include <iostream>
#include <iomanip>

void showSelfInfo(const User& user) {
    std::cout << "\n===== 个人信息 =====\n"
        << "账号：" << user.account << "\n"
        << "姓名：" << user.name << "\n"
        << "编号：" << user.idNum << "\n"
        << "角色：" << roleToString(user.role) << "\n"
        << "性别：" << user.gender << "\n"
        << "年级：" << user.grade << "\n"
        << "班级：" << user.className << "\n"
        << "联系方式：" << user.phone << "\n";
}

bool changeSelfPassword(User& user, const std::string& oldPwd, const std::string& newPwd) {
    if (user.password != oldPwd) return false;
    if (newPwd.size() < 6) {
        std::cout << "新密码长度不足 6 位。\n";
        return false;
    }
    user.password = newPwd;
    auto allUsers = loadUsers();
    for (auto& u : allUsers) {
        if (u.account == user.account) { u.password = newPwd; break; }
    }
    saveUsers(allUsers);
    writeOperationLog(user, "修改密码");
    return true;
}

void showLoginRecord(const std::string& account) {
    showLoginLog(account);
}

bool isAdmin(const User& user) {
    return user.role == Role::admin;
}

// ============ 学生业务 ============

// 内部：计算某学生的总分、平均分、绩点
static void calcStudentStats(const std::vector<Score>& scores, const std::string& sid,
    int& total, double& avg, double& gpa, int& cnt) {
    total = 0; cnt = 0;
    for (const auto& s : scores)
        if (s.studentId == sid) { total += s.value; cnt++; }
    avg = cnt > 0 ? total * 1.0 / cnt : 0;
    gpa = avg < 60 ? 0 : (avg - 50) / 10.0;
}

void studentQueryScores(const User& user) {
    auto scores = loadScores();
    auto subjects = loadSubjects();
    std::cout << "\n===== 个人成绩查询 =====\n";
    std::cout << "学号：" << user.idNum << "  姓名：" << user.name << "\n";
    int total = 0, cnt = 0;
    for (const auto& sub : subjects) {
        int v = -1;
        for (const auto& s : scores)
            if (s.studentId == user.idNum && s.subject == sub) { v = s.value; break; }
        std::cout << "  " << sub << "：" << (v == -1 ? "未录入" : std::to_string(v)) << "\n";
        if (v != -1) { total += v; cnt++; }
    }
    std::cout << "总分：" << total << "  平均分："
        << std::fixed << std::setprecision(2)
        << (cnt > 0 ? total * 1.0 / cnt : 0) << "\n";
}

void studentQueryStats(const User& user) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    int total, cnt; double avg, gpa;
    calcStudentStats(scores, user.idNum, total, avg, gpa, cnt);

    // 计算班级总分排名
    int rankTotal = 1;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != user.className) continue;
        if (u.idNum == user.idNum) continue;
        int t = 0;
        for (const auto& s : scores) if (s.studentId == u.idNum) t += s.value;
        if (t > total) rankTotal++;
    }

    std::cout << "\n===== 学业统计 =====\n";
    std::cout << "学号：" << user.idNum << "  姓名：" << user.name << "\n";
    std::cout << "总分：" << total << "  平均分："
        << std::fixed << std::setprecision(2) << avg << "\n";
    std::cout << "绩点：" << gpa << "\n";
    std::cout << "班级总分排名：第 " << rankTotal << " 名\n";

    // 单科排名
    for (const auto& sub : subjects) {
        int myScore = -1;
        for (const auto& s : scores)
            if (s.studentId == user.idNum && s.subject == sub) { myScore = s.value; break; }
        if (myScore == -1) continue;
        int rank = 1;
        for (const auto& u : users) {
            if (u.role != Role::student || u.className != user.className) continue;
            if (u.idNum == user.idNum) continue;
            for (const auto& s : scores)
                if (s.studentId == u.idNum && s.subject == sub && s.value > myScore) rank++;
        }
        std::cout << "  " << sub << " 班级排名：第 " << rank << " 名\n";
    }
}

void studentExportReport(const User& user) {
    auto scores = loadScores();
    auto subjects = loadSubjects();
    std::string fileName = "个人成绩单_" + user.idNum + ".txt";
    std::ofstream f(fileName);
    if (!f.is_open()) { std::cout << "导出失败\n"; return; }

    f << "学号：" << user.idNum << "  姓名：" << user.name
        << "  班级：" << user.className << "\n";
    int total = 0, cnt = 0;
    for (const auto& sub : subjects) {
        int v = -1;
        for (const auto& s : scores)
            if (s.studentId == user.idNum && s.subject == sub) { v = s.value; break; }
        f << sub << "：" << (v == -1 ? 0 : v) << "\n";
        if (v != -1) { total += v; cnt++; }
    }
    f << "总分：" << total << "  平均分："
        << std::fixed << std::setprecision(2)
        << (cnt > 0 ? total * 1.0 / cnt : 0) << "\n";
    f.close();
    std::cout << "个人成绩单已导出：" << fileName << "\n";
}