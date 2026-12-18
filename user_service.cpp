// user_service.cpp —— 通用功能（个人信息/改密码）+ 学生业务（查成绩/统计/导出）

#include "user_service.h"
#include "storage.h"
#include "role.h"
#include "logger.h"
#include "common.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cctype>

// ===== 通用功能 =====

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

// 密码强弱校验：长度 8~20 位，且大写字母 / 小写字母 / 数字 / 特殊字符 四类中至少包含三类
// 通过返回 true；不通过返回 false，并在 reason 中写明原因
bool isStrongPassword(const std::string& pwd, std::string& reason) {
    if (pwd.size() < 8) { reason = "长度至少 8 位"; return false; }
    if (pwd.size() > 20) { reason = "长度不能超过 20 位"; return false; }

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
    for (char c : pwd) {
        unsigned char uc = (unsigned char)c;
        if (std::isspace(uc)) { reason = "不能包含空格"; return false; }
        if (c >= 'A' && c <= 'Z') hasUpper = true;
        else if (c >= 'a' && c <= 'z') hasLower = true;
        else if (c >= '0' && c <= '9') hasDigit = true;
        else hasSpecial = true;   // 其余可打印字符视为特殊字符
    }
    int kinds = (hasUpper ? 1 : 0) + (hasLower ? 1 : 0) + (hasDigit ? 1 : 0) + (hasSpecial ? 1 : 0);
    if (kinds < 3) {
        reason = "需包含大写字母、小写字母、数字、特殊字符中的至少三类";
        return false;
    }
    return true;
}

// 改密码：同时改内存里的 user 和文件里的记录
bool changeSelfPassword(User& user, const std::string& oldPwd, const std::string& newPwd) {
    if (user.password != oldPwd) return false;
    std::string reason;
    if (!isStrongPassword(newPwd, reason)) {
        std::cout << "新密码不符合安全要求：" << reason << "\n";
        return false;
    }
    user.password = newPwd;
    auto allUsers = loadUsers();
    int idx = findUserByAccount(allUsers, user.account);
    if (idx != -1) allUsers[idx].password = newPwd;
    saveUsers(allUsers);
    writeOperationLog(user, "修改密码");
    return true;
}

void showLoginRecord(const std::string& account) {
    showLoginLog(account);
}

bool isAdmin(const User& user) {
    // 演示账号：角色虽是 admin（能看到管理员菜单），但这里故意拦下，
    // 用来现场展示 menu.cpp 里那行"权限不足"的拦截效果。
    if (user.account == "guest") return false;
    return user.role == Role::admin;
}

// ===== 学生业务 =====

// 绩点：平均分低于 60 算 0，否则 (平均分-50)/10
static double calcGPA(double avg) {
    return avg < 60 ? 0 : (avg - 50) / 10.0;
}

void studentQueryScores(const User& user) {
    auto scores = loadScores();
    auto subjects = loadSubjects();
    std::cout << "\n===== 个人成绩查询 =====\n"
        << "学号：" << user.idNum << "  姓名：" << user.name << "\n";

    int total = 0, cnt = 0;
    for (const auto& sub : subjects) {
        int v = findScore(scores, user.idNum, sub);
        std::cout << "  " << sub << "：" << (v == -1 ? "未录入" : std::to_string(v)) << "\n";
        if (v != -1) { total += v; cnt++; }
    }
    std::cout << "总分：" << total << "  平均分："
        << std::fixed << std::setprecision(2)
        << (cnt > 0 ? (double)total / cnt : 0) << "\n";
}

// 学业统计：总分、平均分、绩点、班级排名
void studentQueryStats(const User& user) {
    auto users = loadUsers();
    auto scores = loadScores();
    auto subjects = loadSubjects();

    int total = 0, cnt = 0;
    double avg = 0;
    calcTotalAvg(scores, user.idNum, total, avg, cnt);

    // 班级总分排名：数比自己总分高的人数
    int rankTotal = 1;
    for (const auto& u : users) {
        if (u.role != Role::student || u.className != user.className) continue;
        if (u.idNum == user.idNum) continue;
        int otherTotal = 0, otherCnt = 0;
        double otherAvg = 0;
        calcTotalAvg(scores, u.idNum, otherTotal, otherAvg, otherCnt);
        if (otherTotal > total) rankTotal++;
    }

    std::cout << "\n===== 学业统计 =====\n"
        << "学号：" << user.idNum << "  姓名：" << user.name << "\n"
        << "总分：" << total << "  平均分：" << std::fixed << std::setprecision(2) << avg << "\n"
        << "绩点：" << calcGPA(avg) << "\n"
        << "班级总分排名：第 " << rankTotal << " 名\n";

    for (const auto& sub : subjects) {
        int myScore = findScore(scores, user.idNum, sub);
        if (myScore == -1) continue;
        int rank = 1;
        for (const auto& u : users) {
            if (u.role != Role::student || u.className != user.className) continue;
            if (u.idNum == user.idNum) continue;
            if (findScore(scores, u.idNum, sub) > myScore) rank++;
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
        int v = findScore(scores, user.idNum, sub);
        f << sub << "：" << (v == -1 ? 0 : v) << "\n";
        if (v != -1) { total += v; cnt++; }
    }
    f << "总分：" << total << "  平均分："
        << std::fixed << std::setprecision(2)
        << (cnt > 0 ? (double)total / cnt : 0) << "\n";
    f.close();
    std::cout << "个人成绩单已导出：" << fileName << "\n";
}
