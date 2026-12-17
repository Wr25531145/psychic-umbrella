#ifndef AUTH_H
#define AUTH_H

#include<string>
#include"user.h"

bool login(const std::string& account, const std::string& password, User& result);
//登录校验函数
void writeLoginRecord(const std::string& account);
//写入登录记录（账号+时间）

#endif