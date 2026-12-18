#ifndef AUTH_H
#define AUTH_H

// 登录认证接口（实现见 auth.cpp）

#include <string>
#include "user.h"

// 校验账号密码；成功返回 true，用户信息通过 result 带出
bool login(const std::string& account, const std::string& password, User& result);

// 记录登录日志
void writeLoginRecord(const std::string& account);

#endif
