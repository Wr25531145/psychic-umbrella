#include <iostream>
#include "auth.h"
#include "menu.h"
#include "user.h"

int main()
{
    std::string account, pwd;
    User loginUser;
    bool exitFlag = false;

    while (!exitFlag)
    {
        std::cout << "==== 用户登录 ====\n";
        std::cout << "账号：";
        std::cin >> account;
        std::cout << "密码：";
        std::cin >> pwd;

        if (login(account, pwd, loginUser))
        {
            std::cout << "登录成功！\n";
            writeLoginRecord(account);
            menuLoop(loginUser);
            // 退出菜单之后，直接退出循环，程序结束
            exitFlag = true;
        }
        else
        {
            std::cout << "账号或密码错误，请重新输入！\n";
        }
    }
    std::cout << "程序结束。\n";
    return 0;
}
