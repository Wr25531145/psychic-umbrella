#ifndef USER_SERVICE_H
#define USER_SERVICE_H

#include"user.h"

void showSelfInfo(const User& user);
bool changeSelfPassword(User& user, const std::string& oldPwd, const std::string& newPwd);
void showLoginRecord(const std::string& account);
bool addAccount(const std::string& account, const std::string& pwd, Role role, const std::string& name, const std::string& idNum);
bool deleteAccount(const std::string& account);
bool resetAccountPwd(const std::string& account, const std::string& newPwd);
bool isAdmin(const User& user);
void listAllAccount();
#endif
