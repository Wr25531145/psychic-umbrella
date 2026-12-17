#ifndef STORAGE_H
#define STORAGE_H

#include<vector>
#include<string>
#include"user.h"
std::vector<std::string>spiltLine(const std::string& line);//把一整行按类型分开
std::vector<User>loadUsers();
bool saveUser(const std::vector<User>& users);
#endif
