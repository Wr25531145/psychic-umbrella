// main.cpp —— 程序入口：初始化、显示欢迎信息、登录主循环
// 业务逻辑不在这里，仅负责调度（对比 auth、menu 等模块）。

#include <iostream>
#include "auth.h"
#include "menu.h"
#include "storage.h"
#include "logger.h"
#include "common.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // Windows 控制台支持中文
    SetConsoleCP(CP_UTF8);
#endif

    initializeData();

    // 欢迎界面 + 演示账号
    std::cout << "====================================\n"
        << "   学生成绩管理系统（控制台版）\n"
        << "====================================\n"
        << "\n==== 演示账号（登录时直接抄写）====\n"
        << "  管理员：admin   / admin123\n"
        << "  老  师：teacher / teacher123\n"
        << "  学  生：student / Student@123\n";

    while (true) {
        std::cout << "\n==== 主菜单 ====\n"
            << "1. 登录\n"
            << "0. 退出系统\n"
            << "请选择：";

        int choice = readInt(0, 1);
        if (choice == 0) break;

        std::string account, pwd;
        std::cout << "账号："; std::cin >> account;
        std::cout << "密码："; std::cin >> pwd;

        User loginUser;
        if (login(account, pwd, loginUser)) {
            std::cout << "登录成功！欢迎 " << loginUser.name << "\n";
            writeLoginRecord(account);
            writeOperationLog(loginUser, "登录系统");
            menuLoop(loginUser);   // 进入对应角色的菜单
        }
        // 失败原因已由 login 打印，循环自动回到主菜单
    }

    std::cout << "程序结束。\n";
    return 0;
}
