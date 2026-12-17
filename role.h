#ifndef ROLE_H
#define ROLE_H

#include <string>
#include "user.h"

Role stringToRole(const std::string& s);
std::string roleToString(Role role);

#endif
