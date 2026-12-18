#ifndef ADMIN_SERVICE_H
#define ADMIN_SERVICE_H

// 管理员端业务接口（实现见 admin_service.cpp）
// 按"账号管理 / 数据管理 / 维护 / 备份"四组归类。

#include "user.h"

// —— 账号管理 ——
void adminListAccounts();       // 查看全部账号
void adminAddAccount();         // 新增账号
void adminDeleteAccount();      // 删除账号
void adminResetPassword();      // 重置密码
void adminUnlockAccount();      // 解锁账号
void adminDisableAccount();     // 禁用/启用账号（禁用后无法登录）
void adminGenerateInitialPasswords(); // 批量生成随机初始密码并导出清单

// —— 学生 / 班级 / 科目数据管理 ——
void adminListAllStudents();    // 查看全部学生
void adminAddStudent();         // 新增学生
void adminDeleteStudent();      // 删除学生
void adminAddClass();           // 新增班级
void adminAddSubject();         // 新增科目

// —— 数据维护 ——
void adminCleanInvalidData();   // 清理无效成绩

// —— 备份恢复 ——
void adminBackup();             // 备份数据文件
void adminRestore();            // 恢复说明

#endif
