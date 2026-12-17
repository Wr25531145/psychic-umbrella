#include<fstream>
#include<ctime>
#include"auth.h"
#include"storage.h"

bool login(const std::string& account, const std::string& password, User& result)
{
	std::vector<User>users = loadUsers();//调用loadUsers，把账号读出来放进users列表
	for (const User& u : users)
	{
		if (u.account == account && u.password == password)
		{//账号密码有匹配上的，登录成功
			result = u;
			return true;
		}
	}
	return false;
}
//登录校验函数
void writeLoginRecord(const std::string& account)
{
	std::ofstream f("data/login_record.txt", std::ios::app);//打开登录记录文件，追加模式新内容写在文件末尾
	if (!f.is_open())
		return;//文件打不开直接结束
	time_t now = time(nullptr);//获取当前时间
	f << account << "|" << ctime(&now);//账号和时间写入文件
	f.close();
}
//写入登录记录（账号+时间）