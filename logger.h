#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include "user.h"

std::string getCurrentTime();
void writeLoginLog(const std::string& account);
void writeOperationLog(const User& user, const std::string& operation);
void showLoginLog(const std::string& account);
void showAllOperationLogs();
void clearOperationLogs();

#endif
