#include <iostream>
#include "auth.h"
#include "menu.h"
#include "storage.h"
#include "logger.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    initializeData();
    initializeData();

    std::cout << "====================================\n"
        << "   学生成绩管理系统（控制台版）\n"
        << "====================================\n";

    while (true) {
        std::cout << "\n==== 主菜单 ====\n"
            << "1. 登录\n"
            << "0. 退出系统\n";
        std::cout << "请选择：";
        int ch;
        std::cin >> ch;

        if (ch == 0) break;
        if (ch != 1) { std::cout << "无效选择\n"; continue; }

        std::string account, pwd;
        std::cout << "账号："; std::cin >> account;
        std::cout << "密码："; std::cin >> pwd;

        User loginUser;
        if (login(account, pwd, loginUser)) {
            std::cout << "登录成功！欢迎 " << loginUser.name << "\n";
            writeLoginRecord(account);
            writeOperationLog(loginUser, "登录系统");
            menuLoop(loginUser);
        }
        // 失败原因已由 login 内部打印
    }

    std::cout << "程序结束。\n";
    return 0;
}