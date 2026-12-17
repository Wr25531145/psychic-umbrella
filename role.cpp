#include"role.h"
Role stringToRole(const std::string& s)//把文字转化为role类型
{
	if (s == "student")
		return Role::student;
	if (s == "teacher")
		return Role::teacher;
	if (s == "admin")
		return Role::admin;
	return Role::student;//无法识别暂时返回学生
}
std::string roleToString(Role role)//把role类型转化为文字
{
	if (role == Role::student)
		return "student";
	if (role == Role::teacher)
		return "teacher";
	if (role == Role::admin)
		return "admin";
	return "student";
}

