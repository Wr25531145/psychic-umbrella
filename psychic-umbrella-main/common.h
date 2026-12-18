#ifndef COMMON_H
#define COMMON_H

// common.h —— 公共小工具：打印标题、安全读整数、找人、查成绩、算总分
// 写成 inline 放在头文件里，多个 .cpp 包含不会重复定义，也不用新增 .cpp

#include <iostream>
#include <string>
#include <vector>
#include "user.h"

inline void printTitle(const std::string& title) {
    std::cout << "\n===== " << title << " =====\n";
}

// 读取 [low, high] 的整数；输错会提示重输，不会死循环
inline int readInt(int low, int high) {
    int x = 0;
    while (true) {
        std::cin >> x;
        if (std::cin.fail()) {
            std::cin.clear();
            std::string junk; std::cin >> junk;
            std::cout << "请输入数字：";
            continue;
        }
        if (x >= low && x <= high) return x;
        std::cout << "请输入 " << low << " ~ " << high << " 之间的数：";
    }
}

// 按账号找用户下标，找不到返回 -1
inline int findUserByAccount(const std::vector<User>& users,
                             const std::string& account) {
    for (size_t i = 0; i < users.size(); ++i)
        if (users[i].account == account) return (int)i;
    return -1;
}

// 按学号找学生下标（只找学生角色），找不到返回 -1
inline int findStudentById(const std::vector<User>& users,
                           const std::string& studentId) {
    for (size_t i = 0; i < users.size(); ++i)
        if (users[i].role == Role::student && users[i].idNum == studentId)
            return (int)i;
    return -1;
}

// 查某学生某科成绩，没录入返回 -1
inline int findScore(const std::vector<Score>& scores,
                     const std::string& studentId, const std::string& subject) {
    for (const auto& s : scores)
        if (s.studentId == studentId && s.subject == subject)
            return s.value;
    return -1;
}

// 算总分、平均分（引用带出结果）、科目数
inline void calcTotalAvg(const std::vector<Score>& scores,
                         const std::string& studentId,
                         int& total, double& avg, int& count) {
    total = 0;
    count = 0;
    for (const auto& s : scores) {
        if (s.studentId == studentId) {
            total += s.value;
            ++count;
        }
    }
    avg = (count > 0) ? (double)total / count : 0.0;
}

#endif
