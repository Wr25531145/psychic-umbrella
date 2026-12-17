#include "admin_service.h"
#include "storage.h"
#include "role.h"
#include "logger.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>

static void printHeader(const std::string& title) {
    std::cout << "\n===== " << title << " =====\n";
}

void adminListAccounts() {
    auto users = loadUsers();
    printHeader("全部账号");
    std::cout << "账号           姓名      角色     编号      班级      状态\n";
    for (const auto& u : users) {
        std::cout << u.account << "  " << u.name << "  "
            << roleToString(u.role) << "  " << u.idNum << "  "
            << u.className << "  "
            << (u.locked ? "已锁定" : "正常") << "\n";
    }
}

void adminAddAccount() {
    printHeader("新增账号");
    std::string acc, pwd, name, idNum, cls, gender, grade, phone;
    int r;
    std::cout << "账号："; std::cin >> acc;
    std::cout << "初始密码："; std::cin >> pwd;
    std::cout << "角色（1=学生 2=教师）："; std::cin >> r;
    Role role = (r == 1) ? Role::student : Role::teacher;
    std::cout << "姓名："; std::cin >> name;
    std::cout << "编号（学号/工号）："; std::cin >> idNum;
    std::cout << "性别："; std::cin >> gender;
    std::cout << "年级："; std::cin >> grade;
    std::cout << "班级："; std::cin >> cls;
    std::cout << "联系方式："; std::cin >> phone;

    auto users = loadUsers();
    for (const auto& u : users)
        if (u.account == acc) { std::cout << "账号已存在\n"; return; }

    users.push_back({ acc, pwd, role, name, idNum, gender, grade, cls, phone, 0, 0 });
    saveUsers(users);
    std::cout << "新增成功\n";
}

void adminDeleteAccount() {
    std::string acc;
    std::cout << "输入要删除的账号："; std::cin >> acc;
    auto users = loadUsers();
    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->account == acc) {
            users.erase(it);
            saveUsers(users);
            std::cout << "删除成功\n";
            return;
        }
    }
    std::cout << "账号不存在\n";
}

void adminResetPassword() {
    std::string acc, newPwd;
    std::cout << "账号："; std::cin >> acc;
    std::cout << "新密码："; std::cin >> newPwd;
    auto users = loadUsers();
    for (auto& u : users) {
        if (u.account == acc) {
            u.password = newPwd;
            u.failCount = 0;
            u.locked = 0;
            saveUsers(users);
            std::cout << "重置成功\n";
            return;
        }
    }
    std::cout << "账号不存在\n";
}

void adminUnlockAccount() {
    auto users = loadUsers();
    printHeader("当前锁定账号");
    int cnt = 0;
    for (const auto& u : users)
        if (u.locked) { std::cout << "  " << u.account << "\n"; cnt++; }
    if (cnt == 0) { std::cout << "  （无锁定账号）\n"; return; }

    std::string acc;
    std::cout << "输入要解锁的账号："; std::cin >> acc;
    for (auto& u : users) {
        if (u.account == acc) {
            u.locked = 0;
            u.failCount = 0;
            saveUsers(users);
            std::cout << "解锁成功\n";
            return;
        }
    }
    std::cout << "账号不存在\n";
}

void adminListAllStudents() {
    auto users = loadUsers();
    printHeader("全部学生");
    std::cout << "学号          姓名    性别  年级  班级        联系方式\n";
    for (const auto& u : users)
        if (u.role == Role::student)
            std::cout << u.idNum << "  " << u.name << "  " << u.gender
            << "  " << u.grade << "  " << u.className << "  " << u.phone << "\n";
}

void adminAddStudent() {
    printHeader("新增学生");
    auto users = loadUsers();
    auto classes = loadClasses();

    std::string id, name, gender, grade, phone;
    std::cout << "学号："; std::cin >> id;
    for (const auto& u : users)
        if (u.role == Role::student && u.idNum == id) {
            std::cout << "学号已存在\n"; return;
        }

    std::cout << "姓名："; std::cin >> name;
    std::cout << "性别："; std::cin >> gender;
    std::cout << "年级："; std::cin >> grade;
    std::cout << "联系方式："; std::cin >> phone;

    // 选班级
    if (classes.empty()) { std::cout << "无班级数据\n"; return; }
    std::cout << "班级列表：\n";
    for (int i = 0; i < (int)classes.size(); i++)
        std::cout << "  " << i + 1 << ". " << classes[i] << "\n";
    int ci; std::cout << "选择班级序号："; std::cin >> ci;
    if (ci < 1 || ci >(int)classes.size()) { std::cout << "无效选择\n"; return; }
    std::string cls = classes[ci - 1];

    std::string pwd = "Student@123";   // 默认初始密码
    users.push_back({ id, pwd, Role::student, name, id, gender, grade, cls, phone, 0, 0 });
    saveUsers(users);
    std::cout << "新增成功，默认初始密码：" << pwd << "\n";
}

void adminDeleteStudent() {
    std::string id;
    std::cout << "输入要删除的学生学号："; std::cin >> id;
    auto users = loadUsers();

    bool found = false;
    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->role == Role::student && it->idNum == id) {
            users.erase(it);
            found = true;
            break;
        }
    }
    if (!found) { std::cout << "学生不存在\n"; return; }
    saveUsers(users);

    // 删成绩
    auto scores = loadScores();
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        [&](const Score& s) { return s.studentId == id; }),
        scores.end());
    saveScores(scores);

    std::cout << "删除成功（含成绩记录）\n";
}

void adminAddClass() {
    std::string name;
    std::cout << "新班级名称："; std::cin >> name;
    auto classes = loadClasses();
    for (const auto& c : classes)
        if (c == name) { std::cout << "班级已存在\n"; return; }
    classes.push_back(name);
    saveClasses(classes);
    std::cout << "新增成功\n";
}

void adminAddSubject() {
    std::string name;
    std::cout << "新科目名称："; std::cin >> name;
    auto subjects = loadSubjects();
    for (const auto& s : subjects)
        if (s == name) { std::cout << "科目已存在\n"; return; }
    subjects.push_back(name);
    saveSubjects(subjects);
    std::cout << "新增成功\n";
}

// 清理无效数据（分数非法 / 指向不存在学生或科目）
void adminCleanInvalidData() {
    auto users = loadUsers();
    auto subjects = loadSubjects();
    auto scores = loadScores();

    auto studentExists = [&](const std::string& sid) {
        for (const auto& u : users)
            if (u.role == Role::student && u.idNum == sid) return true;
        return false;
        };
    auto subjectExists = [&](const std::string& sub) {
        for (const auto& s : subjects)
            if (s == sub) return true;
        return false;
        };

    int removed = 0;
    std::vector<Score> valid;
    for (const auto& s : scores) {
        if (s.value < 0 || s.value > 100 ||
            !studentExists(s.studentId) || !subjectExists(s.subject)) {
            removed++;
        }
        else {
            valid.push_back(s);
        }
    }
    saveScores(valid);
    std::cout << "清理完成，删除 " << removed << " 条无效成绩\n";
}

// 备份：把 data 目录的所有文本文件复制为时间戳副本
void adminBackup() {
    std::string suffix = getCurrentTime();
    for (auto& c : suffix) if (c == ':' || c == ' ') c = '-';

    auto copyFile = [&](const std::string& src, const std::string& dst) {
        std::ifstream in(src, std::ios::binary);
        std::ofstream out(dst, std::ios::binary);
        if (!in || !out) return false;
        out << in.rdbuf();
        return true;
        };

    bool ok1 = copyFile("data/users.txt", "data/users_" + suffix + ".txt");
    bool ok2 = copyFile("data/scores.txt", "data/scores_" + suffix + ".txt");
    bool ok3 = copyFile("data/classes.txt", "data/classes_" + suffix + ".txt");
    bool ok4 = copyFile("data/subjects.txt", "data/subjects_" + suffix + ".txt");

    if (ok1 && ok2 && ok3 && ok4)
        std::cout << "备份完成，后缀：" << suffix << "\n";
    else
        std::cout << "备份部分失败\n";
}
// 恢复：从 data 目录读取最早（或用户指定）的一份备份
void adminRestore() {
    // 这里给出简化实现：提示用户把某个备份文件复制为正式文件
    std::cout << "备份文件位于 data/ 目录（形如 users_2024-01-01-12-00-00.txt）。\n";
    std::cout << "将备份文件改名回 users.txt 等原始文件即可完成恢复。\n";
    std::cout << "（本函数建议由管理员手动操作或在此处扩展）\n";
}