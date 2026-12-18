#ifndef USER_SERVICE_H
#define USER_SERVICE_H

// 通用用户功能 + 学生端业务接口（实现见 user_service.cpp）

#include "user.h"

// —— 所有角色通用的功能 ——
void showSelfInfo(const User& user);                                    // 显示个人信息
bool changeSelfPassword(User& user, const std::string& oldPwd, const std::string& newPwd); // 改密码
void showLoginRecord(const std::string& account);                       // 登录记录
bool isAdmin(const User& user);                                         // 是否管理员
bool isStrongPassword(const std::string& pwd, std::string& reason);    // 密码强弱校验（reason 返回原因）

// —— 学生专属功能 ——
void studentQueryScores(const User& user);   // 查个人成绩
void studentQueryStats(const User& user);    // 学业统计（绩点/排名）
void studentExportReport(const User& user);  // 导出个人成绩单

#endif
