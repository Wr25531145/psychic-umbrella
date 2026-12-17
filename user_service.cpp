#include"user_service.h"
#include"storage.h"
#include"role.h"
#include<fstream>
#include<iostream>
#include<string>
//输出当前登录用户个人信息
void showSelfInfo(const User& user)
{
	std::cout << "====个人信息====" << std::endl;
	std::cout << "账号：" << user.account << std::endl;
	std::cout << "姓名：" << user.name << std::endl;
	std::cout << "编号：" << user.idNum << std:: endl;
	std::cout << "角色：" <<roleToString(user.role)<< std::endl;
}
//修改账号密码
bool changeSelfPassword(User& user, const std::string& oldPwd, const std::string& newPwd)
{
	if (user.password != oldPwd)
	{
		return false;
	}
	user.password = newPwd;//更新密码
	std::vector<User>allUser = loadUsers();
	//取出全部用户列表，找到这个账号同步更新，再保存回文件
	for (auto& u : allUser)
	{
		if (u.account == user.account)
		{
			u.password = newPwd;
			break;
		}
	}
	saveUser(allUser);
	return true;
}
//查看本人登录记录（学生）
void showLoginRecord(const std::string& account)
{
	std::ifstream fin("data/login_record.txt");
	if (!fin.is_open())
	{
		std::cout << "登录记录文件打开失败\n";
		return;
	}
	std::string line;
	std::cout << "你的登录记录\n";
	bool hasRecord = false;
	while (std::getline(fin, line))
	{
		if (line.find(account) == 0)
		{
			std::cout << line << "\n";
			hasRecord = true;
		}
	}
	if (!hasRecord)
	{
		std::cout << "暂无登录记录\n";
	}
	fin.close();
}
bool isAdmin(const User& user)
{//权限拦截，判断是否是管理员
	return user.role == Role::admin;
}
//管理员新增账号
bool addAccount(const std::string& account, const std::string& pwd, Role role, const std::string& name, const std::string& idNum)
{
	std::vector<User>allUser = loadUsers();
	//查重，账号不能重复
	for (const auto& u : allUser)
	{
		if (u.account == account)
		{
			return false;
		}
	}
	User newUser;
	newUser.account = account;
	newUser.password = pwd;
	newUser.role = role;
	newUser.name = name;
	newUser.idNum = idNum;
	allUser.push_back(newUser);
	//把新成员写入文件并保存
	saveUser(allUser);
	return true;
}
//管理员删除账号
bool deleteAccount(const std::string& account)
{
	std::vector<User>allUser = loadUsers();
	for (auto it = allUser.begin(); it != allUser.end(); ++it)
	{
		if (it->account == account)
		{
			allUser.erase(it);
			saveUser(allUser);
			//找到该账号后删除并保存
			return true;
		}
	}
	return false;
}
//管理员重置密码
bool resetAccountPwd(const std::string& account, const std::string& newPwd)
{
	std::vector<User>allUser = loadUsers();
	for (auto& u : allUser)
	{
		if (u.account == account)
		{
			u.password = newPwd;
			saveUser(allUser);
			return true;
		}
	}
	return false;
}
void listAllAccount()
{
	std::vector<User>allUser = loadUsers();
	std::cout << "\n全部账号列表\n";
	for (const auto& u : allUser)
	{
		std::cout << "账号:" << u.account
			<< "| 姓名：" << u.name
			<< "| 角色：" << roleToString(u.role)
			<< "| 学号" << u.idNum << "\n";         
	}
	std::cout << "========\n";

}
