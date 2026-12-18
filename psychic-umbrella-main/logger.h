#ifndef LOGGER_H
#define LOGGER_H

// 日志模块接口（实现见 logger.cpp）

#include <string>
#include "user.h"

std::string getCurrentTime();                                   // 当前时间字符串
void writeLoginLog(const std::string& account);                 // 写登录日志
void writeOperationLog(const User& user, const std::string& operation); // 写操作日志
void showLoginLog(const std::string& account);                  // 显示某人登录记录
void showAllOperationLogs();                                    // 显示全部操作日志
void clearOperationLogs();                                      // 清空操作日志

#endif
