#ifndef ADMIN_SERVICE_H
#define ADMIN_SERVICE_H

#include "user.h"

// 账号管理
void adminListAccounts();
void adminAddAccount();
void adminDeleteAccount();
void adminResetPassword();
void adminUnlockAccount();

// 学生/班级/科目数据管理
void adminListAllStudents();
void adminAddStudent();
void adminDeleteStudent();
void adminAddClass();
void adminAddSubject();

// 数据维护
void adminCleanInvalidData();

// 备份恢复
void adminBackup();
void adminRestore();

#endif
