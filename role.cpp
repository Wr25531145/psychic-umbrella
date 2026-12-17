#include "role.h"

Role stringToRole(const std::string& s) {
    if (s == "student") return Role::student;
    if (s == "teacher") return Role::teacher;
    if (s == "admin")   return Role::admin;
    return Role::student;
}

std::string roleToString(Role role) {
    if (role == Role::student) return "student";
    if (role == Role::teacher) return "teacher";
    if (role == Role::admin)   return "admin";
    return "student";
}