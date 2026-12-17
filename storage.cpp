#include<fstream>
#include<string>
#include"role.h"
#include"storage.h"
//将一行文本分割
std::vector<std::string>spiltLine(const std::string& line)//把一整行按类型分开
{
	std::vector<std::string>parts;//盛放切出来的内容
	std::string current;
	for (char ch:line)
	{
		if (ch == '|')
		{
			parts.push_back(current);//把当前拼好的内容放在parts最后面

			current.clear();//清空current
		}
		else
		{
			current += ch;
		}
	}
	parts.push_back(current);//最后一部分单独加
	return parts;//返回切好的内容
}
//读取users.txt，加载所有账号到内存
std::vector<User>loadUsers()//数据存储
{
	std::vector<User>users;//建立一个空的user来保存读出来的账号
	std::ifstream file("data/users.txt");
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string>p = spiltLine(line);//分成五部分
		if (p.size() != 5)
		{
			continue;
		}
		User u;//创建一个空user
		u.account = p[0];
		u.password = p[1];
		u.role = stringToRole(p[2]);
		u.name = p[3];
		u.idNum = p[4];
		users.push_back(u);//放入列表
	}
	file.close();
	return users;
}
//把内存里的用户列表写回users.txt，保存修改
bool saveUser(const std::vector<User>& users)
{
	std::ofstream fout("data/users.txt");
	if (!fout.is_open())
	{
		return false;
	}
	for (const User& u : users)
	{
		fout << u.account << "|"
			<< u.password << "|"
			<< roleToString(u.role) << "|"
			<< u.name << "|"
			<< u.idNum << "\n";
	}
	fout.close();
	return true;
}