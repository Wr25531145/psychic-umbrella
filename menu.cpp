#include"menu.h"
#include"role.h"
#include"user_service.h"
#include<iostream>
//根据角色显示不同菜单
void showMenu(const User& u)
{
	if (u.role == Role::student)
	{
		std::cout << "\n====学生菜单====\n";
		std::cout << "1.查看个人信息\n";
		std::cout << "2.修改个人密码\n";
		std::cout << "3.查看个人登录记录\n";
		std::cout << "4.查询个人成绩\n";
		std::cout << "5.查看学业排名与绩点\n";
		std::cout << "6.导出个人成绩报表\n";
		std::cout << "0.退出登录\n";
	}
	else if (u.role == Role::teacher)
	{
		std::cout << "\n====教师菜单====\n";
		std::cout << "1.成绩录入与修改\n";
		std::cout << "2.查询/编辑本班学生成绩\n";
		std::cout << "3.修改个人密码\n";
		std::cout << "4.查看班级学业排名\n";
		std::cout << "5.班级学情数据统计\n";
		std::cout << "6.导出班级报表数据\n";
		std::cout << "0.退出登录\n";
	}
	else
	{
		std::cout << "\n====超级管理员菜单====\n";
		std::cout << "1.账号管理\n";
		std::cout << "2.系统权限管控\n";
		std::cout << "3.全量数据维护\n";
		std::cout << "4.查看系统全部操作日志\n";
		std::cout << "5.数据备份恢复\n";
		std::cout << "6.修改密码\n";
		std::cout << "0.退出系统\n";
	}
}
//登录成功进入菜单循环
void menuLoop(const User& loginUser)
{
	int select;
	while (true)
	{
		showMenu(loginUser);
		std::cout << "\n请输入你的选择：";
		std::cin >> select;
		if (select == 0)
		{
			std::cout << "正在退出登录\n";
			break;
		}
		if (loginUser.role == Role::student)
		{
			switch (select)
			{
			case 1:
				showSelfInfo(loginUser);
				break;
			case 2:
			{
				std::string oldPwd, newPwd;
				std::cout << "输入旧密码：";
				std::cin >> oldPwd;
				std::cout << "输入新密码：";
				std::cin >> newPwd;
				if (changeSelfPassword(const_cast<User&>(loginUser), oldPwd, newPwd))
				{
					std::cout << "密码修改成功\n";
				}
				else
				{
					std::cout << "旧密码输入错误\n";
				}
				break;
			}
			case 3:
				showLoginRecord(loginUser.account);
				break;
			case 4:
			case 5:
			case 6:
				std::cout << "该功能未开发\n";
				break;
			default:
				std::cout << "无效选项\n";
				break;
			}
		}
		else if (loginUser.role == Role::teacher)
		{
			switch (select)
			{
			case 1:
			case 2:
			case 4:
			case 5:
			case 6:
				std::cout << "该功能未开发\n";
				break;
			case 3:
			{
				std::string oldPwd, newPwd;
				std::cout << "输入旧密码：";
				std::cin >> oldPwd;
				std::cout << "输入新密码：";
				std::cin >> newPwd;
				if (changeSelfPassword(const_cast<User&>(loginUser), oldPwd, newPwd))
				{
					std::cout << "密码修改成功\n";
				}
				else
				{
					std::cout << "旧密码输入错误\n";
				}
				break;
			}
			default:
				std::cout << "无效选项\n";
				break;
			}
		}
		else if (loginUser.role == Role::admin)
		{
			switch (select)
			{
			case 1:
			{
				if (!isAdmin(loginUser))
				{
					std::cout << "权限不足\n";
					break;
				}
				int op;
				std::cout << "\n账号管理\n";
				std::cout << "1.查看全部账号\n";
				std::cout << "2.新增账号\n";
				std::cout << "3.删除账号\n";
				std::cout << "4.重置账号密码\n";
				std::cout << "请选择：";
				std::cin >> op;
				if (op == 1)
				{
					listAllAccount();
				}
				else if (op == 2)
				{
					std::string acc, pwd, name, id;
					int r;
					Role role;
					std::cout << "账号：";
					std::cin >> acc;
					std::cout << "初始密码：";
					std::cin >> pwd;
					std::cout << "角色：1.学生|2.老师";
					std::cin >> r;
					role = (r == 1) ? Role::student : Role::teacher;
					std::cout << "姓名：";
					std::cin >> name;
					std::cout << "学号：";
					std::cin >> id;
					if (addAccount(acc, pwd, role, name, id))
						std::cout << "添加账号成功\n";
					else
						std::cout << "账号已存在\n";
				}
				else if (op == 3)
				{
					std::string acc;
					std::cout << "输入要删除的账号:";
					std::cin >> acc;
					if (deleteAccount(acc))
						std::cout << "删除成功\n";
					else
						std::cout << "未找到该账号\n";
				}
				else if (op == 4)
				{
					std::string acc, newPwd;
					std::cout << "账号：";
					std::cin >> acc;
					std::cout << "新密码：";
					std::cin >> newPwd;
					if (resetAccountPwd(acc, newPwd))
						std::cout << "重置密码成功\n";
					else
						std::cout << "账号不存在\n";
				}
				break;
			}
			case 2:
			     std::cout << "当前是管理员身份\n";
			     break;
			case 3:
			case 4:
			case 5:
				std::cout << "该功能未开发";
			case 6:
			{
				std::string oldPwd, newPwd;
				std::cout << "输入旧密码：";
				std::cin >> oldPwd;
				std::cout << "输入新密码：";
				std::cin >> newPwd;
				if (changeSelfPassword(const_cast<User&>(loginUser), oldPwd, newPwd))
				{
					std::cout << "密码修改成功\n";
				}
				else
				{
					std::cout << "旧密码错误\n";
				}
				break;
			}
			default:
				std::cout << "无效选择\n";
				break;
		  }
		}
	}
}