// role.cpp —— 角色字符串与枚举的相互转换（文件里存文字，程序里用枚举）

#include "role.h"

// 字符串 → 枚举；识别不了的一律当学生（不给多余权限）
Role stringToRole(const std::string& s) {
    if (s == "student") return Role::student;
    if (s == "teacher") return Role::teacher;
    if (s == "admin")   return Role::admin;
    return Role::student;
}

// 枚举 → 字符串（写文件时用）
std::string roleToString(Role role) {
    if (role == Role::student) return "student";
    if (role == Role::teacher) return "teacher";
    if (role == Role::admin)   return "admin";
    return "student";
}
