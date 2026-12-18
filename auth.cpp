// auth.cpp —— 登录认证：校验账号密码，维护"输错锁定"机制

#include "auth.h"
#include "storage.h"
#include "logger.h"
#include "common.h"
#include <iostream>

// 登录成功返回 true，用户信息通过 result 带出
bool login(const std::string& account, const std::string& password, User& result) {
    auto users = loadUsers();
    int idx = findUserByAccount(users, account);

    if (idx == -1) { std::cout << "账号不存在。\n"; return false; }

    User& u = users[idx];
    if (u.disabled == 1) {
        std::cout << "账号已被管理员禁用，请联系管理员。\n";
        return false;
    }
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

    // 密码错误：累计次数，满 5 次锁号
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

// 记录登录日志（转交 logger 处理）
void writeLoginRecord(const std::string& account) {
    writeLoginLog(account);
}
