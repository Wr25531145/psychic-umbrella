// menu.cpp —— 菜单显示与分发：showMenu 负责显示，menuLoop 接收选择并 switch 分发
// 菜单本身不含业务逻辑，真正的功能在三个 service 里；三种角色的改密码复用一个函数

#include "menu.h"
#include "role.h"
#include "user_service.h"
#include "teacher_service.h"
#include "admin_service.h"
#include "logger.h"
#include "common.h"
#include <iostream>

// 显示当前角色对应的菜单
void showMenu(const User& u) {
    if (u.role == Role::student) {
        std::cout << "\n==== 学生菜单 ====\n"
            << "1. 查看个人信息\n"
            << "2. 修改密码\n"
            << "3. 查看登录记录\n"
            << "4. 查询个人成绩\n"
            << "5. 学业统计（绩点/排名）\n"
            << "6. 导出个人成绩单\n"
            << "0. 退出登录\n";
    }
    else if (u.role == Role::teacher) {
        std::cout << "\n==== 教师菜单 ====\n"
            << "1. 查看本班学生\n"
            << "2. 查询学生\n"
            << "3. 编辑学生信息\n"
            << "4. 成绩录入\n"
            << "5. 修改成绩\n"
            << "6. 班级排名\n"
            << "7. 分数段可视化\n"
            << "8. 班级统计\n"
            << "9. 导出班级成绩单\n"
            << "10. 修改密码\n"
            << "0. 退出登录\n";
    }
    else {
        std::cout << "\n==== 管理员菜单 ====\n"
            << "1. 查看全部账号\n"
            << "2. 新增账号\n"
            << "3. 删除账号\n"
            << "4. 重置账号密码\n"
            << "5. 解锁账号\n"
            << "6. 查看全部学生\n"
            << "7. 新增学生\n"
            << "8. 删除学生\n"
            << "9. 新增班级\n"
            << "10. 新增科目\n"
            << "11. 清理无效数据\n"
            << "12. 数据备份\n"
            << "13. 查看操作日志\n"
            << "14. 修改密码\n"
            << "0. 退出登录\n";
    }
}

// 三种角色通用的"修改密码"流程
static void doChangePassword(User& user) {
    std::string oldPwd, newPwd;
    std::cout << "旧密码："; std::cin >> oldPwd;
    std::cout << "新密码："; std::cin >> newPwd;
    if (changeSelfPassword(user, oldPwd, newPwd))
        std::cout << "密码修改成功\n";
    else
        std::cout << "修改失败（旧密码错误或新密码不足 6 位）\n";
}

// 菜单主循环：直到用户选 0 退出登录
void menuLoop(User& loginUser) {
    while (true) {
        showMenu(loginUser);
        std::cout << "\n请输入你的选择：";
        int select = readInt(0, 20);

        if (select == 0) {
            std::cout << "正在退出登录...\n";
            writeOperationLog(loginUser, "退出登录");
            break;
        }

        if (loginUser.role == Role::student) {
            switch (select) {
            case 1: showSelfInfo(loginUser); break;
            case 2: doChangePassword(loginUser); break;
            case 3: showLoginRecord(loginUser.account); break;
            case 4: studentQueryScores(loginUser); break;
            case 5: studentQueryStats(loginUser); break;
            case 6: studentExportReport(loginUser); break;
            default: std::cout << "无效选项\n";
            }
        }
        else if (loginUser.role == Role::teacher) {
            switch (select) {
            case 1: teacherListStudents(loginUser); break;
            case 2: teacherQueryStudent(loginUser); break;
            case 3: teacherEditStudent(loginUser); break;
            case 4: teacherInputScores(loginUser); break;
            case 5: teacherModifyScore(loginUser); break;
            case 6: teacherShowRank(loginUser); break;
            case 7: teacherShowDistribution(loginUser); break;
            case 8: teacherClassStats(loginUser); break;
            case 9: teacherExportClass(loginUser); break;
            case 10: doChangePassword(loginUser); break;
            default: std::cout << "无效选项\n";
            }
        }
        else {   // 管理员
            if (!isAdmin(loginUser)) { std::cout << "权限不足\n"; continue; }
            switch (select) {
            case 1: adminListAccounts(); break;
            case 2: adminAddAccount(); break;
            case 3: adminDeleteAccount(); break;
            case 4: adminResetPassword(); break;
            case 5: adminUnlockAccount(); break;
            case 6: adminListAllStudents(); break;
            case 7: adminAddStudent(); break;
            case 8: adminDeleteStudent(); break;
            case 9: adminAddClass(); break;
            case 10: adminAddSubject(); break;
            case 11: adminCleanInvalidData(); break;
            case 12: adminBackup(); break;
            case 13: showAllOperationLogs(); break;
            case 14: doChangePassword(loginUser); break;
            default: std::cout << "无效选项\n";
            }
        }
    }
}
