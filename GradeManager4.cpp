#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;
const int MAXN = 100;
const string DATA_FILE = "simple_data.txt";
struct Student {
    string id;
    string name;
    string className;
};
struct Score {
    string id;
    string subject;
    int value;
};
struct Account {
    string username;
    string password;
    string name;
    string className;
    int role;
    int failCount;
    int locked;
};
struct Named {
    string name;
};
Student students[MAXN];  int studentCount = 0;
Score  scores[MAXN];     int scoreCount   = 0;
Account accounts[MAXN];  int accountCount = 0;
Named  classes[MAXN];    int classCount   = 0;
Named  subjects[MAXN];   int subjectCount = 0;
string currentUser = "";
int rankAsc = 0;
void saveData();
int readInt(const string& tip, int low, int high) {
    int x;
    while (true) {
        cout << tip;
        cin >> x;
        if (cin.fail()) {
            cin.clear();
            string junk;
            cin >> junk;
            cout << "请输入数字！\n";
            continue;
        }
        if (x >= low && x <= high) return x;
        cout << "请输入 " << low << " ~ " << high << " 之间的数。\n";
    }
}
int readScore(const string& tip) {
    int x;
    while (true) {
        cout << tip << "（0~100）：";
        cin >> x;
        if (cin.fail()) {
            cin.clear();
            string junk;
            cin >> junk;
            cout << "请输入数字！\n";
            continue;
        }
        if (x >= 0 && x <= 100) return x;
        cout << "成绩必须在 0~100，非法数据已拦截。\n";
    }
}
int findStudent(const string& id) {
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == id) return i;
    return -1;
}
int findSubject(const string& name) {
    for (int i = 0; i < subjectCount; i++)
        if (subjects[i].name == name) return i;
    return -1;
}
int findClass(const string& name) {
    for (int i = 0; i < classCount; i++)
        if (classes[i].name == name) return i;
    return -1;
}
int findAccount(const string& username) {
    for (int i = 0; i < accountCount; i++)
        if (accounts[i].username == username) return i;
    return -1;
}
int findScore(const string& id, const string& subject) {
    for (int i = 0; i < scoreCount; i++)
        if (scores[i].id == id && scores[i].subject == subject) return i;
    return -1;
}
int getScore(const string& id, const string& subject) {
    int k = findScore(id, subject);
    return k == -1 ? -1 : scores[k].value;
}
string myClass() {
    int k = findAccount(currentUser);
    return k == -1 ? "" : accounts[k].className;
}
string chooseClass() {
    if (classCount == 0) { cout << "没有班级数据。\n"; return ""; }
    cout << "\n班级列表：\n";
    for (int i = 0; i < classCount; i++)
        cout << "  " << i + 1 << ". " << classes[i].name << "\n";
    int n = readInt("请选择序号：", 1, classCount);
    return classes[n - 1].name;
}
string chooseSubject() {
    if (subjectCount == 0) { cout << "没有科目数据。\n"; return ""; }
    cout << "\n科目列表：\n";
    for (int i = 0; i < subjectCount; i++)
        cout << "  " << i + 1 << ". " << subjects[i].name << "\n";
    int n = readInt("请选择序号：", 1, subjectCount);
    return subjects[n - 1].name;
}
string chooseStudent() {
    if (studentCount == 0) { cout << "没有学生数据。\n"; return ""; }
    cout << "\n学生列表：\n";
    for (int i = 0; i < studentCount; i++)
        cout << "  " << i + 1 << ". " << students[i].id << "  "
             << students[i].name << "  " << students[i].className << "\n";
    int n = readInt("请选择序号：", 1, studentCount);
    return students[n - 1].id;
}
bool isStrong(const string& pwd) {
    if (pwd.length() < 8) return false;
    bool up = false, low = false, digit = false, special = false;
    for (int i = 0; i < (int)pwd.length(); i++) {
        char c = pwd[i];
        if (c >= 'A' && c <= 'Z') up = true;
        else if (c >= 'a' && c <= 'z') low = true;
        else if (c >= '0' && c <= '9') digit = true;
        else special = true;
    }
    return up && low && digit && special;
}
string makePassword() {
    const string upper = "ABCDEFGHJKLMNPQRSTUVWXYZ";
    const string lower = "abcdefghijkmnpqrstuvwxyz";
    const string digit = "23456789";
    const string spec  = "!@#$%^&*";
    const string all   = upper + lower + digit + spec;
    srand((unsigned)time(NULL) + rand());
    string pwd;
    pwd += upper[rand() % upper.length()];
    pwd += lower[rand() % lower.length()];
    pwd += digit[rand() % digit.length()];
    pwd += spec[rand()  % spec.length()];
    while ((int)pwd.length() < 10)
        pwd += all[rand() % all.length()];
    for (int i = 0; i < 20; i++) {
        int a = rand() % pwd.length();
        int b = rand() % pwd.length();
        char t = pwd[a]; pwd[a] = pwd[b]; pwd[b] = t;
    }
    return pwd;
}
void showPolicy() {
    cout << "\n密码安全策略：\n"
         << "  长度至少 8 位，含大写字母、小写字母、数字、特殊符号；\n"
         << "  连续输错 5 次密码，账号将被锁定，需管理员解锁。\n";
}
void changeMyPassword() {
    int k = findAccount(currentUser);
    if (k == -1) return;
    string oldPwd;
    cout << "请输入当前密码："; cin >> oldPwd;
    if (oldPwd != accounts[k].password) {
        cout << "当前密码错误。\n";
        return;
    }
    showPolicy();
    string newPwd;
    cout << "请输入新密码："; cin >> newPwd;
    if (!isStrong(newPwd)) {
        cout << "密码强度不足，修改失败。\n";
        return;
    }
    string confirm;
    cout << "再输一次新密码："; cin >> confirm;
    if (newPwd != confirm) {
        cout << "两次输入不一致。\n";
        return;
    }
    accounts[k].password = newPwd;
    accounts[k].failCount = 0;
    saveData();
    cout << "密码修改成功。\n";
}
bool login(int role) {
    string username, pwd;
    cout << "用户名："; cin >> username;
    int k = findAccount(username);
    if (k == -1) { cout << "账号不存在。\n"; return false; }
    if (accounts[k].role != role) { cout << "该账号不能从这个入口登录。\n"; return false; }
    if (accounts[k].locked == 1) { cout << "账号已锁定，请联系管理员。\n"; return false; }
    cout << "密码："; cin >> pwd;
    if (pwd == accounts[k].password) {
        accounts[k].failCount = 0;
        currentUser = username;
        saveData();
        cout << "登录成功，欢迎 " << accounts[k].name << "！\n";
        return true;
    }
    accounts[k].failCount++;
    if (accounts[k].failCount >= 5) {
        accounts[k].locked = 1;
        cout << "连续 5 次密码错误，账号已被锁定。\n";
    } else {
        cout << "密码错误，还可尝试 " << 5 - accounts[k].failCount << " 次。\n";
    }
    saveData();
    return false;
}
void saveData() {
    ofstream f(DATA_FILE.c_str());
    f << accountCount << " " << classCount << " " << subjectCount << " "
      << studentCount << " " << scoreCount << "\n";
    for (int i = 0; i < accountCount; i++) {
        f << accounts[i].username << " " << accounts[i].password << " "
          << accounts[i].name << " " << accounts[i].className << " "
          << accounts[i].role << " " << accounts[i].failCount << " "
          << accounts[i].locked << "\n";
    }
    for (int i = 0; i < classCount; i++)   f << classes[i].name << "\n";
    for (int i = 0; i < subjectCount; i++) f << subjects[i].name << "\n";
    for (int i = 0; i < studentCount; i++)
        f << students[i].id << " " << students[i].name << " " << students[i].className << "\n";
    for (int i = 0; i < scoreCount; i++)
        f << scores[i].id << " " << scores[i].subject << " " << scores[i].value << "\n";
}
void loadData() {
    ifstream f(DATA_FILE.c_str());
    if (!f) return;
    f >> accountCount >> classCount >> subjectCount >> studentCount >> scoreCount;
    for (int i = 0; i < accountCount; i++) {
        f >> accounts[i].username >> accounts[i].password >> accounts[i].name
          >> accounts[i].className >> accounts[i].role
          >> accounts[i].failCount >> accounts[i].locked;
    }
    for (int i = 0; i < classCount; i++)   f >> classes[i].name;
    for (int i = 0; i < subjectCount; i++) f >> subjects[i].name;
    for (int i = 0; i < studentCount; i++)
        f >> students[i].id >> students[i].name >> students[i].className;
    for (int i = 0; i < scoreCount; i++)
        f >> scores[i].id >> scores[i].subject >> scores[i].value;
}
void initData() {
    accountCount = classCount = subjectCount = studentCount = scoreCount = 0;
    accounts[accountCount++] = {"admin", "Admin@123", "管理员", "-", 2, 0, 0};
    accounts[accountCount++] = {"teacher01", "Teacher@123", "王老师", "高三一班", 1, 0, 0};
    classes[classCount++] = {"高三一班"};
    classes[classCount++] = {"高三二班"};
    subjects[subjectCount++] = {"语文"};
    subjects[subjectCount++] = {"数学"};
    subjects[subjectCount++] = {"英语"};
    students[studentCount++] = {"20260101", "张三", "高三一班"};
    students[studentCount++] = {"20260102", "李四", "高三一班"};
    students[studentCount++] = {"20260103", "王五", "高三一班"};
    students[studentCount++] = {"20260201", "赵六", "高三二班"};
    for (int i = 0; i < studentCount; i++) {
        accounts[accountCount++] = {students[i].id, "Stu@12345a", students[i].name,
                                    students[i].className, 0, 0, 0};
    }
    int demo[4][3] = {{90, 85, 88}, {78, 92, 80}, {60, 55, 70}, {95, 89, 93}};
    for (int i = 0; i < studentCount; i++) {
        for (int j = 0; j < subjectCount; j++) {
            scores[scoreCount++] = {students[i].id, subjects[j].name, demo[i][j]};
        }
    }
}
void teacherQuery() {
    string id;
    cout << "请输入学号："; cin >> id;
    int k = findStudent(id);
    if (k == -1 || students[k].className != myClass()) {
        cout << "所管班级里没有这个学生。\n";
        return;
    }
    cout << "学号：" << students[k].id << "  姓名：" << students[k].name
         << "  班级：" << students[k].className << "\n";
    for (int j = 0; j < subjectCount; j++) {
        int v = getScore(id, subjects[j].name);
        cout << "  " << subjects[j].name << "：" << (v == -1 ? "未录入" : to_string(v)) << "\n";
    }
}
void teacherSearch() {
    string key;
    cout << "请输入关键字："; cin >> key;
    cout << "搜索结果：\n";
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        if (students[i].id.find(key) != string::npos ||
            students[i].name.find(key) != string::npos)
            cout << "  " << students[i].id << "  " << students[i].name << "\n";
    }
}
void teacherEditStudent() {
    string id;
    cout << "请输入要修改的学生学号："; cin >> id;
    int k = findStudent(id);
    if (k == -1 || students[k].className != myClass()) {
        cout << "所管班级里没有这个学生。\n";
        return;
    }
    cout << "当前姓名：" << students[k].name << "\n";
    cout << "新姓名："; cin >> students[k].name;
    saveData();
    cout << "修改成功。\n";
}
void teacherList() {
    cout << "\n班级：" << myClass() << "\n";
    cout << "学号          姓名      总分   平均分\n";
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int total = 0;
        for (int j = 0; j < subjectCount; j++) {
            int v = getScore(students[i].id, subjects[j].name);
            if (v != -1) total += v;
        }
        double avg = subjectCount == 0 ? 0 : total * 1.0 / subjectCount;
        cout << students[i].id << "  " << students[i].name << "  "
             << total << "  " << avg << "\n";
    }
}
void teacherInputScores() {
    string subject = chooseSubject();
    if (subject == "") return;
    cout << "\n录入科目：" << subject << "\n";
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int v = getScore(students[i].id, subject);
        cout << students[i].id << " " << students[i].name
             << " 当前：" << (v == -1 ? "未录入" : to_string(v)) << "\n";
        cout << "请输入新成绩（输入 -1 跳过）：";
        int x;
        cin >> x;
        if (x == -1) continue;
        while (x < 0 || x > 100) {
            cout << "成绩必须 0~100，请重输：";
            cin >> x;
        }
        int k = findScore(students[i].id, subject);
        if (k == -1) {
            scores[scoreCount++] = {students[i].id, subject, x};
        } else {
            scores[k].value = x;
        }
    }
    saveData();
    cout << "录入完成。\n";
}
void teacherFixScore() {
    string id;
    cout << "请输入学生学号："; cin >> id;
    int s = findStudent(id);
    if (s == -1 || students[s].className != myClass()) {
        cout << "所管班级里没有这个学生。\n";
        return;
    }
    string subject = chooseSubject();
    if (subject == "") return;
    int k = findScore(id, subject);
    if (k == -1) { cout << "该科还没有成绩。\n"; return; }
    cout << "原成绩：" << scores[k].value << "\n";
    scores[k].value = readScore("请输入正确成绩");
    saveData();
    cout << "修改成功。\n";
}
struct RankItem {
    string id, name;
    double value;
};
void bubbleSort(RankItem a[], int n, int asc) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            bool needSwap = asc ? (a[j].value > a[j+1].value)
                                : (a[j].value < a[j+1].value);
            if (needSwap) {
                RankItem t = a[j];
                a[j] = a[j+1];
                a[j+1] = t;
            }
        }
    }
}
void teacherRankTotal() {
    RankItem arr[100];
    int n = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int total = 0;
        for (int j = 0; j < subjectCount; j++) {
            int v = getScore(students[i].id, subjects[j].name);
            if (v != -1) total += v;
        }
        arr[n++] = {students[i].id, students[i].name, total * 1.0};
    }
    bubbleSort(arr, n, rankAsc);
    cout << "\n总分排名（" << (rankAsc ? "升序" : "降序") << "）：\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i + 1 << ". " << arr[i].id << "  " << arr[i].name
             << "  总分：" << (int)arr[i].value << "\n";
}
void teacherRankSubject() {
    string subject = chooseSubject();
    if (subject == "") return;
    RankItem arr[100];
    int n = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int v = getScore(students[i].id, subject);
        arr[n++] = {students[i].id, students[i].name, (v == -1 ? 0 : v) * 1.0};
    }
    bubbleSort(arr, n, rankAsc);
    cout << "\n" << subject << " 排名（" << (rankAsc ? "升序" : "降序") << "）：\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i + 1 << ". " << arr[i].id << "  " << arr[i].name
             << "  " << (int)arr[i].value << "\n";
}
void teacherToggleOrder() {
    rankAsc = 1 - rankAsc;
    cout << "已切换为" << (rankAsc ? "升序" : "降序") << "。\n";
}
void teacherDistribution() {
    string subject = chooseSubject();
    if (subject == "") return;
    int a = 0, b = 0, c = 0, d = 0, e = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int v = getScore(students[i].id, subject);
        if (v == -1) continue;
        if      (v < 60) a++;
        else if (v < 70) b++;
        else if (v < 80) c++;
        else if (v < 90) d++;
        else e++;
    }
    cout << "\n" << subject << " 梯队分布：\n"
         << "  不及格(<60)：" << a << " 人\n"
         << "  60~69：" << b << " 人\n"
         << "  70~79：" << c << " 人\n"
         << "  80~89：" << d << " 人\n"
         << "  90~100：" << e << " 人\n";
}
void teacherStatistics() {
    cout << "\n班级：" << myClass() << " 的统计\n";
    for (int j = 0; j < subjectCount; j++) {
        int max = -1, min = 101, pass = 0, fail = 0, cnt = 0, sum = 0;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].className != myClass()) continue;
            int v = getScore(students[i].id, subjects[j].name);
            if (v == -1) continue;
            cnt++;
            sum += v;
            if (v > max) max = v;
            if (v < min) min = v;
            if (v >= 60) pass++; else fail++;
        }
        cout << subjects[j].name << "：";
        if (cnt == 0) { cout << "无成绩\n"; continue; }
        cout << "平均分=" << sum * 1.0 / cnt
             << "  最高=" << max << "  最低=" << min
             << "  及格=" << pass << "  不及格=" << fail
             << "  及格率=" << pass * 100.0 / cnt << "%\n";
    }
}
void teacherMenu() {
    while (true) {
        cout << "\n===== 教师菜单（管理 " << myClass() << "）=====\n"
             << "1. 查询学生\n2. 模糊搜索学生\n3. 修改学生姓名\n4. 查看学生列表\n"
             << "5. 录入成绩\n6. 修改错误成绩\n7. 排名管理\n8. 班级统计\n"
             << "9. 修改密码\n0. 退出登录\n";
        int c = readInt("请选择：", 0, 9);
        if (c == 0) { currentUser = ""; return; }
        if      (c == 1) teacherQuery();
        else if (c == 2) teacherSearch();
        else if (c == 3) teacherEditStudent();
        else if (c == 4) teacherList();
        else if (c == 5) teacherInputScores();
        else if (c == 6) teacherFixScore();
        else if (c == 7) {
            cout << "\n-- 排名管理 --\n1.总分排名 2.单科排名 3.切换升降序 4.梯队分布\n";
            int r = readInt("请选择：", 1, 4);
            if      (r == 1) teacherRankTotal();
            else if (r == 2) teacherRankSubject();
            else if (r == 3) teacherToggleOrder();
            else if (r == 4) teacherDistribution();
        }
        else if (c == 8) teacherStatistics();
        else if (c == 9) changeMyPassword();
    }
}
void adminAddStudent() {
    string id, name;
    cout << "学号："; cin >> id;
    cout << "姓名："; cin >> name;
    if (findStudent(id) != -1) { cout << "学号已存在。\n"; return; }
    string cls = chooseClass();
    if (cls == "") return;
    students[studentCount++] = {id, name, cls};
    string pwd = makePassword();
    accounts[accountCount++] = {id, pwd, name, cls, 0, 0, 0};
    saveData();
    cout << "新增成功，初始密码：" << pwd << "\n";
}
void adminDeleteStudent() {
    string id = chooseStudent();
    if (id == "") return;
    cout << "确认删除 " << id << "？1=确认 0=取消：";
    if (readInt("请选择：", 0, 1) == 0) return;
    int k = findStudent(id);
    for (int i = k; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--;
    for (int i = 0; i < scoreCount; ) {
        if (scores[i].id == id) {
            for (int j = i; j < scoreCount - 1; j++) scores[j] = scores[j + 1];
            scoreCount--;
        } else i++;
    }
    int a = findAccount(id);
    if (a != -1) {
        for (int i = a; i < accountCount - 1; i++) accounts[i] = accounts[i + 1];
        accountCount--;
    }
    saveData();
    cout << "已删除。\n";
}
void adminEditStudent() {
    string id = chooseStudent();
    if (id == "") return;
    int k = findStudent(id);
    cout << "当前：学号 " << students[k].id << " 姓名 " << students[k].name
         << " 班级 " << students[k].className << "\n";
    cout << "新姓名（直接回车不变）："; cin >> students[k].name;
    cout << "修改班级？1=是 0=否：";
    if (readInt("请选择：", 0, 1) == 1)
        students[k].className = chooseClass();
    int a = findAccount(id);
    if (a != -1) {
        accounts[a].name = students[k].name;
        accounts[a].className = students[k].className;
    }
    saveData();
    cout << "修改成功。\n";
}
void adminListStudents() {
    cout << "\n所有学生：\n";
    for (int i = 0; i < studentCount; i++)
        cout << "  " << students[i].id << "  " << students[i].name
             << "  " << students[i].className << "\n";
}
void adminSetScore() {
    string id = chooseStudent();
    if (id == "") return;
    string subject = chooseSubject();
    if (subject == "") return;
    int v = readScore("请输入成绩");
    int k = findScore(id, subject);
    if (k == -1) scores[scoreCount++] = {id, subject, v};
    else scores[k].value = v;
    saveData();
    cout << "成绩已保存。\n";
}
void adminDeleteScore() {
    string id = chooseStudent();
    if (id == "") return;
    string subject = chooseSubject();
    if (subject == "") return;
    int k = findScore(id, subject);
    if (k == -1) { cout << "该成绩不存在。\n"; return; }
    for (int i = k; i < scoreCount - 1; i++) scores[i] = scores[i + 1];
    scoreCount--;
    saveData();
    cout << "已删除。\n";
}
void adminListScores() {
    cout << "\n所有成绩：\n";
    for (int i = 0; i < scoreCount; i++)
        cout << "  " << scores[i].id << "  " << scores[i].subject
             << "  " << scores[i].value << "\n";
}
void adminAddClass() {
    string name;
    cout << "新班级名称："; cin >> name;
    if (findClass(name) != -1) { cout << "班级已存在。\n"; return; }
    classes[classCount++] = {name};
    saveData();
    cout << "新增成功。\n";
}
void adminDeleteClass() {
    string name = chooseClass();
    if (name == "") return;
    int cnt = 0;
    for (int i = 0; i < studentCount; i++)
        if (students[i].className == name) cnt++;
    if (cnt > 0) { cout << "该班还有 " << cnt << " 名学生，不能删除。\n"; return; }
    int k = findClass(name);
    for (int i = k; i < classCount - 1; i++) classes[i] = classes[i + 1];
    classCount--;
    saveData();
    cout << "已删除。\n";
}
void adminRenameClass() {
    string oldName = chooseClass();
    if (oldName == "") return;
    string newName;
    cout << "新名称："; cin >> newName;
    if (findClass(newName) != -1) { cout << "班级已存在。\n"; return; }
    classes[findClass(oldName)].name = newName;
    for (int i = 0; i < studentCount; i++)
        if (students[i].className == oldName) students[i].className = newName;
    for (int i = 0; i < accountCount; i++)
        if (accounts[i].className == oldName) accounts[i].className = newName;
    saveData();
    cout << "改名成功。\n";
}
void adminAddSubject() {
    string name;
    cout << "新科目名称："; cin >> name;
    if (findSubject(name) != -1) { cout << "科目已存在。\n"; return; }
    subjects[subjectCount++] = {name};
    saveData();
    cout << "新增成功。\n";
}
void adminDeleteSubject() {
    string name = chooseSubject();
    if (name == "") return;
    int k = findSubject(name);
    for (int i = k; i < subjectCount - 1; i++) subjects[i] = subjects[i + 1];
    subjectCount--;
    for (int i = 0; i < scoreCount; ) {
        if (scores[i].subject == name) {
            for (int j = i; j < scoreCount - 1; j++) scores[j] = scores[j + 1];
            scoreCount--;
        } else i++;
    }
    saveData();
    cout << "已删除。\n";
}
void adminRenameSubject() {
    string oldName = chooseSubject();
    if (oldName == "") return;
    string newName;
    cout << "新名称："; cin >> newName;
    if (findSubject(newName) != -1) { cout << "科目已存在。\n"; return; }
    subjects[findSubject(oldName)].name = newName;
    for (int i = 0; i < scoreCount; i++)
        if (scores[i].subject == oldName) scores[i].subject = newName;
    saveData();
    cout << "改名成功。\n";
}
void adminCleanData() {
    int removed = 0;
    for (int i = 0; i < scoreCount; ) {
        int s = findStudent(scores[i].id);
        int j = findSubject(scores[i].subject);
        if (scores[i].value < 0 || scores[i].value > 100 || s == -1 || j == -1) {
            for (int k = i; k < scoreCount - 1; k++) scores[k] = scores[k + 1];
            scoreCount--;
            removed++;
        } else i++;
    }
    saveData();
    cout << "清理完成，删除了 " << removed << " 条无效成绩。\n";
}
void adminFixScore() {
    adminSetScore();
}
void adminUnlock() {
    cout << "\n账号列表：\n";
    for (int i = 0; i < accountCount; i++)
        cout << "  " << accounts[i].username << "  错误次数="
             << accounts[i].failCount << "  锁定=" << accounts[i].locked << "\n";
    string username;
    cout << "请输入要解锁的用户名："; cin >> username;
    int k = findAccount(username);
    if (k == -1) { cout << "账号不存在。\n"; return; }
    accounts[k].locked = 0;
    accounts[k].failCount = 0;
    saveData();
    cout << "已解锁。\n";
}
void adminResetPassword() {
    string username;
    cout << "请输入用户名："; cin >> username;
    int k = findAccount(username);
    if (k == -1) { cout << "账号不存在。\n"; return; }
    cout << "1=系统生成强密码  2=手动输入：";
    int choice = readInt("请选择：", 1, 2);
    string pwd;
    if (choice == 1) {
        pwd = makePassword();
    } else {
        showPolicy();
        cout << "新密码："; cin >> pwd;
        if (!isStrong(pwd)) { cout << "密码强度不足。\n"; return; }
    }
    accounts[k].password = pwd;
    accounts[k].locked = 0;
    accounts[k].failCount = 0;
    saveData();
    cout << "密码已重置为：" << pwd << "\n";
}
void adminMakePasswordList() {
    ofstream f("initial_passwords.txt");
    f << "用户名 姓名 角色 初始密码\n";
    cout << "\n生成的初始密码清单：\n";
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].role == 2) continue;
        string pwd = makePassword();
        f << accounts[i].username << " " << accounts[i].name << " "
          << accounts[i].role << " " << pwd << "\n";
        cout << "  " << accounts[i].username << " -> " << pwd << "\n";
        accounts[i].password = pwd;
        accounts[i].locked = 0;
        accounts[i].failCount = 0;
    }
    saveData();
    cout << "清单已保存到 initial_passwords.txt\n";
}
void adminMenu() {
    while (true) {
        cout << "\n===== 管理员菜单 =====\n"
             << "1. 学生管理  2. 成绩管理  3. 班级管理  4. 科目管理\n"
             << "5. 清理无效数据  6. 修正错误成绩\n"
             << "7. 密码安全（解锁/重置/生成初始密码）  8. 修改我的密码\n"
             << "0. 退出登录\n";
        int c = readInt("请选择：", 0, 8);
        if (c == 0) { currentUser = ""; return; }
        if (c == 1) {
            cout << "\n-- 学生管理 --\n1.新增 2.删除 3.修改 4.查看\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) adminAddStudent();
            else if (x == 2) adminDeleteStudent();
            else if (x == 3) adminEditStudent();
            else adminListStudents();
        }
        else if (c == 2) {
            cout << "\n-- 成绩管理 --\n1.设置 2.删除 3.查看\n";
            int x = readInt("请选择：", 1, 3);
            if      (x == 1) adminSetScore();
            else if (x == 2) adminDeleteScore();
            else adminListScores();
        }
        else if (c == 3) {
            cout << "\n-- 班级管理 --\n1.新增 2.删除 3.改名 4.查看\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) adminAddClass();
            else if (x == 2) adminDeleteClass();
            else if (x == 3) adminRenameClass();
            else { for (int i = 0; i < classCount; i++) cout << "  " << classes[i].name << "\n"; }
        }
        else if (c == 4) {
            cout << "\n-- 科目管理 --\n1.新增 2.删除 3.改名 4.查看\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) adminAddSubject();
            else if (x == 2) adminDeleteSubject();
            else if (x == 3) adminRenameSubject();
            else { for (int i = 0; i < subjectCount; i++) cout << "  " << subjects[i].name << "\n"; }
        }
        else if (c == 5) adminCleanData();
        else if (c == 6) adminFixScore();
        else if (c == 7) {
            cout << "\n-- 密码安全 --\n1.查看策略 2.解锁账号 3.重置密码 4.生成初始密码清单\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) showPolicy();
            else if (x == 2) adminUnlock();
            else if (x == 3) adminResetPassword();
            else adminMakePasswordList();
        }
        else if (c == 8) changeMyPassword();
    }
}
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    loadData();
    if (accountCount == 0) {
        initData();
        saveData();
    }
    cout << "=== 学生成绩管理系统（入门版）===\n"
         << "管理员：admin / Admin@123\n"
         << "教师：teacher01 / Teacher@123\n";
    while (true) {
        cout << "\n1. 教师登录\n2. 管理员登录\n0. 退出系统\n";
        int c = readInt("请选择：", 0, 2);
        if (c == 0) break;
        if (c == 1) {
            if (login(1)) teacherMenu();
        } else {
            if (login(2)) adminMenu();
        }
    }
    saveData();
    cout << "已退出，数据已保存。\n";
    return 0;
}