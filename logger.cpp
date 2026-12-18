// logger.cpp —— 日志：把"谁、何时、做了什么"追加写到日志文件
// login_record.txt 登录记录；operation_log.txt 操作记录（app=追加，不覆盖旧内容）

#include "logger.h"
#include "role.h"
#include <fstream>
#include <iostream>
#include <ctime>

std::string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[64];
#ifdef _WIN32
    tm t;
    localtime_s(&t, &now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);
#else
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
#endif
    return std::string(buf);
}


// 追加登录记录：账号|时间
void writeLoginLog(const std::string& account) {
    std::ofstream f("data/login_record.txt", std::ios::app);
    if (!f.is_open()) return;
    f << account << "|" << getCurrentTime() << "\n";
}

// 追加操作记录：时间|账号|角色|操作
void writeOperationLog(const User& user, const std::string& operation) {
    std::ofstream f("data/operation_log.txt", std::ios::app);
    if (!f.is_open()) return;
    f << getCurrentTime() << "|" << user.account << "|"
        << roleToString(user.role) << "|" << operation << "\n";
}

// 显示某个账号的登录记录
void showLoginLog(const std::string& account) {
    std::ifstream f("data/login_record.txt");
    if (!f.is_open()) { std::cout << "暂无登录记录文件\n"; return; }

    std::string line;
    bool found = false;
    std::cout << "\n===== 个人登录记录 =====\n";
    while (std::getline(f, line)) {
        if (line.find(account + "|") == 0) {
            std::cout << "  " << line << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "  暂无登录记录\n";
}

// 显示全部操作日志
void showAllOperationLogs() {
    std::ifstream f("data/operation_log.txt");
    if (!f.is_open()) { std::cout << "暂无操作日志\n"; return; }

    std::string line;
    std::cout << "\n===== 全部操作日志 =====\n";
    int cnt = 0;
    while (std::getline(f, line)) {
        std::cout << "  " << line << "\n";
        cnt++;
    }
    if (cnt == 0) std::cout << "  （无记录）\n";
}

// 清空操作日志
void clearOperationLogs() {
    std::ofstream f("data/operation_log.txt", std::ios::trunc);
    std::cout << "操作日志已清空。\n";
}
