// notification.cpp —— 消息通知模块：成绩更新提示、历史列表、已读标记、超 30 条清理
// 文件格式：data/notifications.txt，每行 账号|时间|内容|是否已读(0/1)
// 用 "读出来 → 改内存 → 写回去" 的方式，和 storage 层保持同一套路

#include "notification.h"
#include "storage.h"
#include "logger.h"
#include "common.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cctype>

static const int MAX_NOTICES = 30;   // 每个账号最多保留 30 条，超出删最早的

struct Notice {
    std::string account;   // 接收人账号
    std::string time;      // 产生时间
    std::string content;   // 消息内容
    int read;              // 0=未读 1=已读
};

// 去掉 UTF-8 BOM
static void stripBom(std::string& s) {
    if (s.size() >= 3 &&
        (unsigned char)s[0] == 0xEF &&
        (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF) {
        s.erase(0, 3);
    }
}

// 解析一行：账号|时间|内容|已读。时间固定含 2 个 '|' 分隔不易出错，
// 这里用"第一个 | 前是账号、最后一个 | 后是已读、中间剩余部分再按第一个 | 拆时间和内容"。
static bool parseLine(const std::string& line, Notice& n) {
    size_t p1 = line.find('|');
    if (p1 == std::string::npos) return false;
    size_t pLast = line.rfind('|');
    if (pLast == p1) return false;

    n.account = line.substr(0, p1);
    std::string mid = line.substr(p1 + 1, pLast - p1 - 1);
    size_t p2 = mid.find('|');
    if (p2 == std::string::npos) return false;
    n.time = mid.substr(0, p2);
    n.content = mid.substr(p2 + 1);
    try { n.read = std::stoi(line.substr(pLast + 1)); } catch (...) { n.read = 0; }
    return true;
}

static std::vector<Notice> loadNotices() {
    std::vector<Notice> list;
    std::ifstream f("data/notifications.txt");
    if (!f.is_open()) return list;

    std::string line;
    bool first = true;
    while (std::getline(f, line)) {
        if (first) { stripBom(line); first = false; }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        Notice n;
        if (parseLine(line, n)) list.push_back(n);
    }
    return list;
}

static void saveNotices(const std::vector<Notice>& list) {
    std::ofstream f("data/notifications.txt");
    if (!f.is_open()) return;
    for (const auto& n : list) {
        f << n.account << "|" << n.time << "|" << n.content << "|" << n.read << "\n";
    }
}

// 新增一条通知；同一账号超出 30 条时删除该账号最早的记录
void addNotification(const std::string& account, const std::string& content) {
    auto list = loadNotices();
    list.push_back({ account, getCurrentTime(), content, 0 });

    int cnt = 0;
    for (const auto& n : list) if (n.account == account) cnt++;
    while (cnt > MAX_NOTICES) {
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->account == account) {
                list.erase(it);
                cnt--;
                break;
            }
        }
    }
    saveNotices(list);
}

// 成绩更新通知：学号 → 学生的登录账号
void notifyScoreUpdated(const std::string& studentId, const std::string& subject, int newValue) {
    auto users = loadUsers();
    int idx = findStudentById(users, studentId);
    if (idx == -1) return;   // 学生不存在就不发
    std::string content = "您的「" + subject + "」成绩已更新为 " + std::to_string(newValue) + " 分";
    addNotification(users[idx].account, content);
}

int unreadNoticeCount(const std::string& account) {
    auto list = loadNotices();
    int cnt = 0;
    for (const auto& n : list)
        if (n.account == account && n.read == 0) cnt++;
    return cnt;
}

// 登录弹窗：用字符框打印未读消息摘要
void showUnreadPopup(const User& user) {
    auto list = loadNotices();
    std::vector<Notice> unreads;
    for (const auto& n : list)
        if (n.account == user.account && n.read == 0) unreads.push_back(n);

    if (unreads.empty()) return;

    std::cout << "\n  +--------------------------------------------------\n"
        << "  |  【消息通知】您有 " << unreads.size() << " 条未读消息\n"
        << "  |--------------------------------------------------\n";
    int shown = 0;
    for (const auto& n : unreads) {
        if (shown >= 3) break;
        std::cout << "  |  * " << n.time << "  " << n.content << "\n";
        shown++;
    }
    if ((int)unreads.size() > shown)
        std::cout << "  |  ... 还有 " << (unreads.size() - shown) << " 条未读\n";
    std::cout << "  +--------------------------------------------------\n"
        << "  （进入【消息通知】菜单可查看全部并标记已读）\n";
}

// 判断字符串是否为纯数字序号
static bool isNumber(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!std::isdigit((unsigned char)c)) return false;
    return true;
}

// 消息中心：历史列表 + 交互操作
void noticeCenter(const User& user) {
    while (true) {
        auto list = loadNotices();
        std::vector<int> mine;   // 当前用户在 list 中的下标
        for (int i = 0; i < (int)list.size(); i++)
            if (list[i].account == user.account) mine.push_back(i);

        printTitle("消息通知（共 " + std::to_string(mine.size()) + " 条）");
        if (mine.empty()) {
            std::cout << "  （暂无消息）\n";
        }
        else {
            std::cout << "  序号  状态    时间                内容\n";
            for (int k = 0; k < (int)mine.size(); k++) {
                const Notice& n = list[mine[k]];
                std::cout << "  " << std::setw(4) << k + 1 << "  "
                    << (n.read ? "[已读]  " : "[未读]*") << "  "
                    << n.time << "  " << n.content << "\n";
            }
        }
        std::cout << "\n  操作：输入序号=查看并把该条标为已读 | a=全部标为已读 | c=清空已读消息 | 0=返回\n"
            << "  请选择：";

        std::string cmd;
        std::cin >> cmd;
        if (cmd == "0") break;

        if (cmd == "a") {
            for (int idx : mine) list[idx].read = 1;
            saveNotices(list);
            std::cout << "  已全部标记为已读。\n";
            continue;
        }
        if (cmd == "c") {
            int removed = 0;
            std::vector<Notice> kept;
            for (const auto& n : list) {
                if (n.account == user.account && n.read == 1) { removed++; continue; }
                kept.push_back(n);
            }
            saveNotices(kept);
            std::cout << "  已清空 " << removed << " 条已读消息。\n";
            continue;
        }
        if (isNumber(cmd)) {
            int k = std::stoi(cmd);
            if (k < 1 || k > (int)mine.size()) {
                std::cout << "  序号无效。\n";
                continue;
            }
            int idx = mine[k - 1];
            std::cout << "\n  ---- 消息详情 ----\n"
                << "  时间：" << list[idx].time << "\n"
                << "  内容：" << list[idx].content << "\n"
                << "  ------------------\n";
            list[idx].read = 1;
            saveNotices(list);
            std::cout << "  已标记为已读。\n";
            continue;
        }
        std::cout << "  无效操作。\n";
    }
}