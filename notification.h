#ifndef NOTIFICATION_H
#define NOTIFICATION_H

// 消息通知模块接口（实现见 notification.cpp）
// 数据保存在 data/notifications.txt，每行一条：账号|时间|内容|是否已读(0/1)
// 需求对应：(五)1 消息通知模块（更新成绩弹窗提示、历史列表、已读标记、超 30 条清理）

#include <string>
#include "user.h"

// 新增一条通知（写入文件；同一账号超过 30 条自动删除最早的）
void addNotification(const std::string& account, const std::string& content);

// 成绩更新通知：按学号找到学生的登录账号后发通知
void notifyScoreUpdated(const std::string& studentId, const std::string& subject, int newValue);

// 某账号的未读消息条数
int unreadNoticeCount(const std::string& account);

// 登录弹窗提示：有未读消息时在屏幕上方打印提示框，没有则什么都不做
void showUnreadPopup(const User& user);

// 消息中心：历史列表（带已读/未读标记），可查看某条、全部标为已读、清空已读
void noticeCenter(const User& user);

#endif