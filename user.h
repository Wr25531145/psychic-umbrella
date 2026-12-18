#ifndef USER_H
#define USER_H

// user.h —— 核心数据结构：角色枚举、用户结构、成绩结构（全项目基础）

#include <string>

enum class Role { student = 0, teacher = 1, admin = 2 };

struct User {
    std::string account;     // 登录账号
    std::string password;    // 登录密码
    Role role;               // 角色
    std::string name;        // 姓名
    std::string idNum;       // 学号/工号
    std::string gender;      // 性别
    std::string grade;       // 年级
    std::string className;   // 班级
    std::string phone;       // 联系方式
    int failCount;           // 连续输错密码次数（满 5 次锁定）
    int locked;              // 0=正常 1=锁定（连续 5 次密码错误造成）
    int disabled;            // 0=正常 1=已禁用（管理员禁用，禁止登录）
};

struct Score {
    std::string studentId;   // 学号
    std::string subject;     // 科目
    int value;               // 分数 0~100
};

#endif
