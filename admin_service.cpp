// admin_service.cpp —— 管理员端业务：账号管理、数据管理、清理、备份
// 套路都是 storage 层的"读出来 → 改一改 → 写回去"

#include "admin_service.h"
#include "storage.h"
#include "role.h"
#include "logger.h"
#include "common.h"
#include "user_service.h"   // isStrongPassword
#include <fstream>
#include <iostream>
#include <algorithm>
#include <random>
#include <ctime>

// ===== 一、账号管理 =====

void adminListAccounts() {
    auto users = loadUsers();
    printTitle("全部账号");
    std::cout << "账号           姓名      角色     编号      班级      状态\n";
    for (const auto& u : users) {
        std::cout << u.account << "  " << u.name << "  "
            << roleToString(u.role) << "  " << u.idNum << "  "
            << u.className << "  "
            << (u.locked ? "已锁定" : "正常") << "\n";
    }
}

void adminAddAccount() {
    printTitle("新增账号");
    std::string acc, pwd, name, idNum, cls, gender, grade, phone;
    int r;
    std::cout << "账号："; std::cin >> acc;
    std::cout << "初始密码（8~20 位，含大写/小写/数字/特殊字符中至少三类）："; std::cin >> pwd;
    std::string reason;
    if (!isStrongPassword(pwd, reason)) {
        std::cout << "初始密码不符合安全要求：" << reason << "\n";
        return;
    }
    std::cout << "角色（1=学生 2=教师）："; std::cin >> r;
    Role role = (r == 1) ? Role::student : Role::teacher;
    std::cout << "姓名："; std::cin >> name;
    std::cout << "编号（学号/工号）："; std::cin >> idNum;
    std::cout << "性别："; std::cin >> gender;
    std::cout << "年级："; std::cin >> grade;
    std::cout << "班级："; std::cin >> cls;
    std::cout << "联系方式："; std::cin >> phone;

    auto users = loadUsers();
    if (findUserByAccount(users, acc) != -1) {
        std::cout << "账号已存在\n"; return;
    }
    users.push_back({ acc, pwd, role, name, idNum, gender, grade, cls, phone, 0, 0, 0 });
    saveUsers(users);
    std::cout << "新增成功\n";
}

void adminDeleteAccount() {
    std::string acc;
    std::cout << "输入要删除的账号："; std::cin >> acc;
    auto users = loadUsers();
    int idx = findUserByAccount(users, acc);
    if (idx == -1) { std::cout << "账号不存在\n"; return; }
    users.erase(users.begin() + idx);
    saveUsers(users);
    std::cout << "删除成功\n";
}

void adminResetPassword() {
    std::string acc, newPwd;
    std::cout << "账号："; std::cin >> acc;
    std::cout << "新密码（8~20 位，含大写/小写/数字/特殊字符中至少三类）："; std::cin >> newPwd;
    std::string reason;
    if (!isStrongPassword(newPwd, reason)) {
        std::cout << "新密码不符合安全要求：" << reason << "\n";
        return;
    }
    auto users = loadUsers();
    int idx = findUserByAccount(users, acc);
    if (idx == -1) { std::cout << "账号不存在\n"; return; }
    users[idx].password = newPwd;
    users[idx].failCount = 0;
    users[idx].locked = 0;
    saveUsers(users);
    std::cout << "重置成功\n";
}

void adminUnlockAccount() {
    auto users = loadUsers();
    printTitle("当前锁定账号");
    int cnt = 0;
    for (const auto& u : users)
        if (u.locked) { std::cout << "  " << u.account << "\n"; cnt++; }
    if (cnt == 0) { std::cout << "  （无锁定账号）\n"; return; }

    std::string acc;
    std::cout << "输入要解锁的账号："; std::cin >> acc;
    int idx = findUserByAccount(users, acc);
    if (idx == -1) { std::cout << "账号不存在\n"; return; }
    users[idx].locked = 0;
    users[idx].failCount = 0;
    saveUsers(users);
    std::cout << "解锁成功\n";
}

// ===== 二、学生 / 班级 / 科目数据管理 =====

void adminListAllStudents() {
    auto users = loadUsers();
    printTitle("全部学生");
    std::cout << "学号          姓名    性别  年级  班级        联系方式\n";
    for (const auto& u : users)
        if (u.role == Role::student)
            std::cout << u.idNum << "  " << u.name << "  " << u.gender
            << "  " << u.grade << "  " << u.className << "  " << u.phone << "\n";
}

// 新增学生：学号同时作为登录账号，密码用统一默认值
void adminAddStudent() {
    printTitle("新增学生");
    auto users = loadUsers();
    auto classes = loadClasses();

    std::string id, name, gender, grade, phone;
    std::cout << "学号："; std::cin >> id;
    if (findStudentById(users, id) != -1) {
        std::cout << "学号已存在\n"; return;
    }
    std::cout << "姓名："; std::cin >> name;
    std::cout << "性别："; std::cin >> gender;
    std::cout << "年级："; std::cin >> grade;
    std::cout << "联系方式："; std::cin >> phone;

    if (classes.empty()) { std::cout << "无班级数据\n"; return; }
    std::cout << "班级列表：\n";
    for (int i = 0; i < (int)classes.size(); i++)
        std::cout << "  " << i + 1 << ". " << classes[i] << "\n";
    int ci = readInt(1, (int)classes.size());
    std::string cls = classes[ci - 1];

    std::string pwd = "Student@123";
    users.push_back({ id, pwd, Role::student, name, id, gender, grade, cls, phone, 0, 0, 0 });
    saveUsers(users);
    std::cout << "新增成功，默认初始密码：" << pwd << "\n";
}

// 禁用/启用账号：禁用后 auth.cpp 的 login() 会直接拒绝登录
void adminDisableAccount() {
    auto users = loadUsers();
    printTitle("禁用 / 启用账号");
    std::cout << "账号             姓名        角色    状态\n";
    for (const auto& u : users) {
        std::cout << u.account << "  " << u.name << "  " << roleToString(u.role) << "  "
            << (u.disabled ? "已禁用" : "正常") << "\n";
    }

    std::string acc;
    std::cout << "\n输入要禁用/启用的账号（0 取消）："; std::cin >> acc;
    if (acc == "0") return;

    int idx = findUserByAccount(users, acc);
    if (idx == -1) { std::cout << "账号不存在\n"; return; }
    if (acc == "admin") { std::cout << "内置管理员 admin 不允许禁用\n"; return; }

    if (users[idx].disabled) {
        users[idx].disabled = 0;
        saveUsers(users);
        std::cout << "已启用账号 " << acc << "\n";
    }
    else {
        users[idx].disabled = 1;
        users[idx].locked = 0;
        users[idx].failCount = 0;
        saveUsers(users);
        std::cout << "已禁用账号 " << acc << "（该账号现在无法登录）\n";
    }
}

// 生成随机强密码：12 位，包含大写、小写、数字、特殊字符各至少一个
static std::string generateStrongPassword(std::mt19937& rng) {
    const std::string upper = "ABCDEFGHJKLMNPQRSTUVWXYZ";
    const std::string lower = "abcdefghijkmnpqrstuvwxyz";
    const std::string digits = "23456789";
    const std::string special = "@#$%&*!";
    const std::string all = upper + lower + digits + special;

    std::string pwd;
    pwd += upper[rng() % upper.size()];
    pwd += lower[rng() % lower.size()];
    pwd += digits[rng() % digits.size()];
    pwd += special[rng() % special.size()];
    for (int i = 0; i < 8; i++) pwd += all[rng() % all.size()];
    std::shuffle(pwd.begin(), pwd.end(), rng);
    return pwd;
}

// 批量生成随机初始密码，并把 账号|姓名|角色|初始密码 写入 initial_passwords.txt
void adminGenerateInitialPasswords() {
    printTitle("生成初始密码清单");
    std::cout << "为哪类账号重置为随机初始密码？\n"
        << "  1. 全部学生\n"
        << "  2. 全部教师\n"
        << "  3. 全部非管理员账号\n"
        << "请选择（0 取消）：";
    int scope = readInt(0, 3);
    if (scope == 0) return;

    auto users = loadUsers();
    std::ofstream f("initial_passwords.txt");
    if (!f.is_open()) { std::cout << "无法写入 initial_passwords.txt\n"; return; }

    std::mt19937 rng((unsigned)std::time(nullptr));
    f << "账号|姓名|角色|初始密码\n";
    int count = 0;
    for (auto& u : users) {
        bool match = false;
        if (scope == 1) match = (u.role == Role::student);
        else if (scope == 2) match = (u.role == Role::teacher);
        else match = (u.role != Role::admin);
        if (!match) continue;

        std::string pwd = generateStrongPassword(rng);
        u.password = pwd;
        u.failCount = 0;
        u.locked = 0;
        f << u.account << "|" << u.name << "|" << roleToString(u.role) << "|" << pwd << "\n";
        count++;
    }
    f.close();
    saveUsers(users);

    if (count == 0) {
        std::cout << "没有符合条件的账号\n";
        return;
    }
    std::cout << "已为 " << count << " 个账号生成随机初始密码（同时解除锁定/清零错误次数）\n"
        << "密码清单已写入 initial_passwords.txt\n";
}

// 删除学生：连带删除其成绩
void adminDeleteStudent() {
    std::string id;
    std::cout << "输入要删除的学生学号："; std::cin >> id;
    auto users = loadUsers();

    int idx = findStudentById(users, id);
    if (idx == -1) { std::cout << "学生不存在\n"; return; }
    users.erase(users.begin() + idx);
    saveUsers(users);

    auto scores = loadScores();
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        [&](const Score& s) { return s.studentId == id; }), scores.end());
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

// ===== 三、数据维护 =====

// 清理无效成绩：分数越界，或指向不存在的学生/科目
void adminCleanInvalidData() {
    auto users = loadUsers();
    auto subjects = loadSubjects();
    auto scores = loadScores();

    auto studentExists = [&](const std::string& sid) {
        return findStudentById(users, sid) != -1;
    };
    auto subjectExists = [&](const std::string& sub) {
        for (const auto& s : subjects) if (s == sub) return true;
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

// ===== 四、备份恢复 =====

// 备份：把四个数据文件复制一份，文件名带时间戳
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

    // 四个都尝试复制，不能用 && 串联（否则第一个失败后面就不执行了）
    bool ok1 = copyFile("data/users.txt", "data/users_" + suffix + ".txt");
    bool ok2 = copyFile("data/scores.txt", "data/scores_" + suffix + ".txt");
    bool ok3 = copyFile("data/classes.txt", "data/classes_" + suffix + ".txt");
    bool ok4 = copyFile("data/subjects.txt", "data/subjects_" + suffix + ".txt");

    if (ok1 && ok2 && ok3 && ok4)
        std::cout << "备份完成，后缀：" << suffix << "\n";
    else
        std::cout << "备份部分失败\n";
}

void adminRestore() {
    std::cout << "备份文件位于 data/ 目录（形如 users_2024-01-01-12-00-00.txt）。\n";
    std::cout << "将备份文件改名回 users.txt 等原始文件即可完成恢复。\n";
}
