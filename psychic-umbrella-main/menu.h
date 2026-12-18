#ifndef MENU_H
#define MENU_H

// 菜单显示与分发接口（实现见 menu.cpp）

#include "user.h"

void showMenu(const User& u);         // 根据角色显示对应菜单
void menuLoop(User& loginUser);       // 菜单主循环：接收选择并分发功能

#endif
