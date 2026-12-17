#ifndef USER_SERVICE_H
#define USER_SERVICE_H

#include "user.h"

// 基础用户操作
void showSelfInfo(const User& user);
bool changeSelfPassword(User& user, const std::string& oldPwd, const std::string& newPwd);
void showLoginRecord(const std::string& account);
bool isAdmin(const User& user);

// 学生业务
void studentQueryScores(const User& user);
void studentQueryStats(const User& user);
void studentExportReport(const User& user);

#endif
