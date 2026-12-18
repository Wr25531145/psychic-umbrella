#ifndef ROLE_H
#define ROLE_H

// 角色转换函数的声明（实现见 role.cpp）
// 作用：在文字 "admin" 和枚举 Role::admin 之间互相转换。

#include <string>
#include "user.h"

Role stringToRole(const std::string& s);   // 字符串 → 枚举
std::string roleToString(Role role);       // 枚举 → 字符串

#endif
