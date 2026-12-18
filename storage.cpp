// storage.cpp —— 数据存储层：data 目录下文本文件的读写
// 每行一条记录，字段用 | 分隔；这一层只管存取，不含业务逻辑。

#include "storage.h"
#include "role.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#ifdef _WIN32
#include <direct.h>   // _mkdir
#else
#include <sys/stat.h> // mkdir（Linux 下兼容编译）
#define _mkdir(p) mkdir(p, 0777)
#endif

// 去掉文件开头可能存在的 UTF-8 BOM（三个隐藏字节，不去掉会导致字段错位）
static void stripBOM(std::string& s) {
    if (s.size() >= 3 &&
        (unsigned char)s[0] == 0xEF &&
        (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF) {
        s.erase(0, 3);
    }
}

// 按 | 拆分一行；没有 | 则按空白拆分
static std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> parts;
    if (line.find('|') != std::string::npos) {
        std::string cur;
        for (char c : line) {
            if (c == '|') { parts.push_back(cur); cur.clear(); }
            else cur += c;
        }
        parts.push_back(cur);
    }
    else {
        std::istringstream iss(line);
        std::string tok;
        while (iss >> tok) parts.push_back(tok);
    }
    return parts;
}

// 读出全部用户；文件不存在时返回空列表
std::vector<User> loadUsers() {
    std::vector<User> users;
    std::ifstream f("data/users.txt");
    if (!f.is_open()) return users;

    std::string line;
    bool first = true;
    while (std::getline(f, line)) {
        if (first) { stripBOM(line); first = false; }
        if (line.empty()) continue;

        auto p = splitLine(line);
        if (p.size() < 5) continue;

        User u;
        u.account = p[0];
        u.password = p[1];
        u.role = stringToRole(p[2]);
        u.name = p[3];
        u.idNum = p[4];

        if (p.size() >= 11) {
            u.gender = p[5];
            u.grade = p[6];
            u.className = p[7];
            u.phone = p[8];
            try { u.failCount = std::stoi(p[9]); } catch (...) { u.failCount = 0; }
            try { u.locked = std::stoi(p[10]); } catch (...) { u.locked = 0; }
            u.disabled = 0;
            if (p.size() >= 12) {
                try { u.disabled = std::stoi(p[11]); } catch (...) { u.disabled = 0; }
            }
        }
        else {
            u.gender = "未知";
            u.grade = "";
            u.className = "";
            u.phone = "";
            u.failCount = 0;
            u.locked = 0;
            u.disabled = 0;
        }
        users.push_back(u);
    }
    return users;
}

// 覆盖写入全部用户
bool saveUsers(const std::vector<User>& users) {
    std::ofstream f("data/users.txt");
    if (!f.is_open()) return false;
    for (const auto& u : users) {
        f << u.account << "|" << u.password << "|" << roleToString(u.role) << "|"
            << u.name << "|" << u.idNum << "|" << u.gender << "|" << u.grade << "|"
            << u.className << "|" << u.phone << "|" << u.failCount << "|" << u.locked << "|" << u.disabled << "\n";
    }
    return true;
}

// 读出全部成绩（学号|科目|分数）
std::vector<Score> loadScores() {
    std::vector<Score> scores;
    std::ifstream f("data/scores.txt");
    if (!f.is_open()) return scores;

    std::string line;
    bool first = true;
    while (std::getline(f, line)) {
        if (first) { stripBOM(line); first = false; }
        if (line.empty()) continue;

        auto p = splitLine(line);
        if (p.size() < 3) continue;

        Score s;
        s.studentId = p[0];
        s.subject = p[1];
        try { s.value = std::stoi(p[2]); } catch (...) { continue; }
        scores.push_back(s);
    }
    return scores;
}

// 覆盖写入全部成绩
bool saveScores(const std::vector<Score>& scores) {
    std::ofstream f("data/scores.txt");
    if (!f.is_open()) return false;
    for (const auto& s : scores)
        f << s.studentId << "|" << s.subject << "|" << s.value << "\n";
    return true;
}

// 读出班级；文件不存在时从用户表里收集
std::vector<std::string> loadClasses() {
    std::vector<std::string> cls;
    std::ifstream f("data/classes.txt");
    std::string line;
    bool first = true;
    while (std::getline(f, line)) {
        if (first) { stripBOM(line); first = false; }
        if (!line.empty()) cls.push_back(line);
    }

    if (cls.empty()) {
        auto users = loadUsers();
        for (const auto& u : users) {
            if (!u.className.empty() && u.className != "-" &&
                std::find(cls.begin(), cls.end(), u.className) == cls.end()) {
                cls.push_back(u.className);
            }
        }
    }
    return cls;
}

bool saveClasses(const std::vector<std::string>& classes) {
    std::ofstream f("data/classes.txt");
    if (!f.is_open()) return false;
    for (const auto& c : classes) f << c << "\n";
    return true;
}

// 读出科目；文件不存在时从成绩表里收集
std::vector<std::string> loadSubjects() {
    std::vector<std::string> subs;
    std::ifstream f("data/subjects.txt");
    std::string line;
    bool first = true;
    while (std::getline(f, line)) {
        if (first) { stripBOM(line); first = false; }
        if (!line.empty()) subs.push_back(line);
    }

    if (subs.empty()) {
        auto scores = loadScores();
        for (const auto& s : scores) {
            if (!s.subject.empty() &&
                std::find(subs.begin(), subs.end(), s.subject) == subs.end()) {
                subs.push_back(s.subject);
            }
        }
    }
    return subs;
}

bool saveSubjects(const std::vector<std::string>& subjects) {
    std::ofstream f("data/subjects.txt");
    if (!f.is_open()) return false;
    for (const auto& s : subjects) f << s << "\n";
    return true;
}

// 初始化：确保 data 目录存在（账号由 data/users.txt 提供，不写死）
void initializeData() {
    _mkdir("data");
}
