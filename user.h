#ifndef USER_H
#define USER_H

#include <string>

enum class Role {
    student = 0,
    teacher = 1,
    admin = 2
};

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
    int failCount;           // 连续错误次数
    int locked;              // 0=正常 1=锁定
};

struct Score {
    std::string studentId;   // 学生学号
    std::string subject;     // 科目
    int value;               // 成绩 0~100
};

#endif
