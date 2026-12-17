#include "logger.h"
#include "role.h"
#include <fstream>
#include <iostream>
#include <ctime>

std::string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buf);
}

void writeLoginLog(const std::string& account) {
    std::ofstream f("data/login_record.txt", std::ios::app);
    if (!f.is_open()) return;
    f << account << "|" << getCurrentTime() << "\n";
}

void writeOperationLog(const User& user, const std::string& operation) {
    std::ofstream f("data/operation_log.txt", std::ios::app);
    if (!f.is_open()) return;
    f << getCurrentTime() << "|" << user.account << "|"
        << roleToString(user.role) << "|" << operation << "\n";
}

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

void clearOperationLogs() {
    std::ofstream f("data/operation_log.txt", std::ios::trunc);
    std::cout << "操作日志已清空。\n";
}