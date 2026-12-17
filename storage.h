#ifndef STORAGE_H
#define STORAGE_H

#include <vector>
#include <string>
#include "user.h"

// 用户账号读写
std::vector<User> loadUsers();
bool saveUsers(const std::vector<User>& users);

// 成绩读写
std::vector<Score> loadScores();
bool saveScores(const std::vector<Score>& scores);

// 班级、科目读写
std::vector<std::string> loadClasses();
bool saveClasses(const std::vector<std::string>& classes);
std::vector<std::string> loadSubjects();
bool saveSubjects(const std::vector<std::string>& subjects);

// 首次运行初始化数据
void initializeData();

#endif
