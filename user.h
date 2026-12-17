#ifndef USER_H
#define USER_H

#include<string>
enum class Role
{
	student,
    teacher,
	admin
 };
struct User
{
	std::string account;
	std::string password;
	Role role;
	std::string name;
	std::string idNum;
};
#endif