#ifndef AUTH_H
#define AUTH_H

#include <string>
#include "user.h"

bool login(const std::string& account, const std::string& password, User& result);
void writeLoginRecord(const std::string& account);

#endif