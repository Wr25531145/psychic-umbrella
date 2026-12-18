#ifndef STORAGE_H
#define STORAGE_H

// 数据存储层的接口声明（实现见 storage.cpp）
// 职责：把内存数据保存到文件、从文件读回内存。

#include <vector>
#include <string>
#include "user.h"

// 用户账号读写
std::vector<User> loadUsers();                    // 读出全部用户
bool saveUsers(const std::vector<User>& users);   // 覆盖写入全部用户

// 成绩读写
std::vector<Score> loadScores();                    // 读出全部成绩
bool saveScores(const std::vector<Score>& scores);  // 覆盖写入全部成绩

// 班级、科目读写
std::vector<std::string> loadClasses();
bool saveClasses(const std::vector<std::string>& classes);
std::vector<std::string> loadSubjects();
bool saveSubjects(const std::vector<std::string>& subjects);

// 首次运行初始化（确保 data 目录存在）
void initializeData();

#endif
