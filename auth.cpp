#include "auth.h"
#include "storage.h"
#include "logger.h"
#include <iostream>

bool login(const std::string& account, const std::string& password, User& result) {
    auto users = loadUsers();
    for (auto& u : users) {
        if (u.account != account) continue;

        if (u.locked == 1) {
            std::cout << "账号已锁定，请联系管理员解锁。\n";
            return false;
        }
        if (u.password == password) {
            u.failCount = 0;
            saveUsers(users);
            result = u;
            return true;
        }
        // 密码错误
        u.failCount++;
        if (u.failCount >= 5) {
            u.locked = 1;
            std::cout << "连续 5 次密码错误，账号已被锁定。\n";
        }
        else {
            std::cout << "密码错误，还可尝试 " << (5 - u.failCount) << " 次。\n";
        }
        saveUsers(users);
        return false;
    }
    std::cout << "账号不存在。\n";
    return false;
}

void writeLoginRecord(const std::string& account) {
    writeLoginLog(account);
}