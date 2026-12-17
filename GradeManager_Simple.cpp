// ================================================================
//  学生成绩管理系统（入门版 / 全程详细注释）
// ----------------------------------------------------------------
//  这个版本专门给刚学 C++ 的同学看，特点：
//   1. 只用最基础的语法：变量、数组、结构体、if、for、函数。
//   2. 不用 vector、指针引用、lambda、sort 等"高级"东西。
//   3. 每个函数负责一件具体的事（对应菜单上的一个功能）。
//   4. 数据放在全局数组里，谁都能用，不用传来传去。
//
//  阅读顺序建议：
//   ① 先看第 1 部分（全局数据），理解"数据存在哪里"；
//   ② 再看第 2 部分（工具函数），理解"怎么查找、怎么输入"；
//   ③ 然后看第 4、5 部分（教师/管理员功能），每个函数对应一个功能；
//   ④ 最后看 main()，理解程序整体怎么转起来。
// ================================================================

// ---------- 头文件：每个头文件提供什么 ----------
// windows.h 只在 Windows 上有用。用它来设置控制台编码，解决中文乱码问题。
// #ifdef _WIN32 的意思是"只有在 Windows 系统上才编译下面这段"，
// 这样代码拿到 Mac/Linux 上也不会因为找不到 windows.h 而报错。
#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>   // cin / cout：从键盘读、往屏幕写
#include <string>     // string：字符串类型，以及 find() 等字符串操作
#include <fstream>    // ifstream / ofstream：读写文件
#include <cstdlib>    // rand() / srand()：生成随机数
#include <ctime>      // time()：取当前时间，用来当随机种子
using namespace std;  // 这样写 string、cout 就不用每次都加 std::

// ================================================================
//  第 1 部分：常量、结构体、全局变量
// ================================================================

// 每种数据最多能存多少条。
// 这是"数组"的硬性限制：数组一旦定义大小就固定了。
// 想存更多，把这个数调大即可（但别太大，否则占内存）。
const int MAXN = 100;

// 数据保存到的文件名。程序退出时把内存里的数据写进它，
// 下次启动再读回来，这样关掉程序数据也不会丢。
const string DATA_FILE = "simple_data.txt";

// ----------------------------------------------------------------
// 结构体：把"属于同一个东西"的几条信息打包在一起。
// 比如一个学生有学号、姓名、班级，用结构体存成一个整体。
// ----------------------------------------------------------------

// 学生
struct Student {
    string id;        // 学号，例如 "20260101"，也是学生的唯一标识
    string name;      // 姓名
    string className; // 所在班级名
};

// 成绩：一条成绩 = "某个学生的某一科考了多少分"
struct Score {
    string id;        // 学生学号（通过它知道是谁的成绩）
    string subject;   // 科目名（通过它知道是哪一科）
    int value;        // 分数，0~100
};

// 账号：登录系统用的
struct Account {
    string username;  // 登录用户名（学生用学号，教师如 teacher01，管理员 admin）
    string password;  // 密码
    string name;      // 真实姓名（登录成功后显示"欢迎 XX"）
    string className; // 教师管的班级 / 学生所在班级；管理员用 "-" 占位
    int role;         // 身份：0=学生，1=教师，2=管理员
    int failCount;    // 连续输错密码的次数，达到 5 次就锁定
    int locked;       // 是否被锁定：0=正常，1=锁定
};

// 班级、科目都只有一个名字，所以共用一个最简单的结构体
struct Named {
    string name;      // 班级名或科目名
};

// ----------------------------------------------------------------
// 全局变量：整个程序都能访问的数据。
// 每个数组配一个计数器，记录"现在实际存了几条"。
// 比如 studentCount = 3 表示 students[0]、[1]、[2] 有效。
// ----------------------------------------------------------------
Student students[MAXN];  int studentCount = 0;  // 所有学生 + 学生数量
Score  scores[MAXN];     int scoreCount   = 0;  // 所有成绩 + 成绩数量
Account accounts[MAXN];  int accountCount = 0;  // 所有账号 + 账号数量
Named  classes[MAXN];    int classCount   = 0;  // 所有班级 + 班级数量
Named  subjects[MAXN];   int subjectCount = 0;  // 所有科目 + 科目数量

string currentUser = "";   // 当前登录的用户名（没登录时是空字符串）
int rankAsc = 0;           // 排名顺序：0=降序(高分在前)，1=升序(低分在前)

// 函数前置声明：
// saveData() 的具体代码写在后面，但前面的 login() 等函数要先用它。
// C++ 要求函数"先声明后使用"，所以这里提前说一声"有这么个函数"。
void saveData();

// ================================================================
//  第 2 部分：基础小工具函数
//  这些函数不对应具体业务，而是被其他函数反复调用。
// ================================================================

// ----------------------------------------------------------------
// 函数：readInt
// 作用：从键盘读一个整数，并要求它在 [low, high] 范围内。
// 为什么要自己写：菜单只能选 1~9，输错要重新输，不能让程序崩掉。
// 参数：tip = 提示文字；low/high = 允许的最小/最大值。
// 返回：用户输入的一个合法整数。
// 思路：用 while(true) 一直循环，输对了才 return 跳出。
// ----------------------------------------------------------------
int readInt(const string& tip, int low, int high) {
    int x;
    while (true) {
        cout << tip;                 // 先打印提示，比如"请选择："
        cin >> x;                    // 读一个整数
        if (cin.fail()) {            // cin.fail() 为 true 说明用户输的不是数字
            cin.clear();             // 清除错误标记，否则以后再也读不进东西
            string junk;
            cin >> junk;             // 把错误输入丢掉，避免死循环
            cout << "请输入数字！\n";
            continue;                // 回到循环开头，重新输
        }
        if (x >= low && x <= high) return x;  // 合法，返回
        cout << "请输入 " << low << " ~ " << high << " 之间的数。\n";
        // 不合法，循环继续，再输一次
    }
}

// ----------------------------------------------------------------
// 函数：readScore
// 作用：读一个 0~100 的成绩。
// 和 readInt 几乎一样，只是范围固定成 0~100。
// 这就是题目要求的"自动校验成绩合法区间，拦截非法数据"。
// ----------------------------------------------------------------
int readScore(const string& tip) {
    int x;
    while (true) {
        cout << tip << "（0~100）：";
        cin >> x;
        if (cin.fail()) {            // 输的不是数字
            cin.clear();
            string junk;
            cin >> junk;
            cout << "请输入数字！\n";
            continue;
        }
        if (x >= 0 && x <= 100) return x;  // 合法成绩
        cout << "成绩必须在 0~100，非法数据已拦截。\n";
    }
}

// ----------------------------------------------------------------
// 下面这一组 find 函数，思路完全一样：
// 从头到尾遍历数组，找到就返回下标（位置），找不到返回 -1。
// 数组下标从 0 开始，所以用 -1 表示"没有"最方便。
// ----------------------------------------------------------------

// 按学号找学生，返回 students 数组里的下标
int findStudent(const string& id) {
    for (int i = 0; i < studentCount; i++)       // 只遍历有效的前 studentCount 个
        if (students[i].id == id) return i;      // 学号相等，找到了
    return -1;                                   // 循环结束没找到
}

// 按名字找科目
int findSubject(const string& name) {
    for (int i = 0; i < subjectCount; i++)
        if (subjects[i].name == name) return i;
    return -1;
}

// 按名字找班级
int findClass(const string& name) {
    for (int i = 0; i < classCount; i++)
        if (classes[i].name == name) return i;
    return -1;
}

// 按用户名找账号
int findAccount(const string& username) {
    for (int i = 0; i < accountCount; i++)
        if (accounts[i].username == username) return i;
    return -1;
}

// 找"某个学生 + 某个科目"的成绩记录，返回 scores 数组下标
int findScore(const string& id, const string& subject) {
    for (int i = 0; i < scoreCount; i++)
        // 两个条件都要满足：学号相同 并且 科目相同
        if (scores[i].id == id && scores[i].subject == subject) return i;
    return -1;
}

// ----------------------------------------------------------------
// 函数：getScore
// 作用：直接拿到某个学生某科的分数（只要数值，不要下标）。
// 找不到成绩记录时返回 -1，表示"还没录入"。
// 说明：findScore 返回下标，还得再去 scores[下标].value 取值；
//       getScore 把这一步封装起来，用的人更省事。
// ----------------------------------------------------------------
int getScore(const string& id, const string& subject) {
    int k = findScore(id, subject);       // 先找下标
    return k == -1 ? -1 : scores[k].value; // 找到就返回分数，否则返回 -1
}

// ----------------------------------------------------------------
// 函数：myClass
// 作用：得到当前登录教师所管理的班级。
// 思路：currentUser 是用户名，先找到它在 accounts 里的位置，
//       再取该账号的 className 字段。
// ----------------------------------------------------------------
string myClass() {
    int k = findAccount(currentUser);
    return k == -1 ? "" : accounts[k].className;
}

// ----------------------------------------------------------------
// 下面三个 choose 函数：列出所有选项，让用户输入序号来选择。
// 为什么返回名字/学号而不是序号：调用者拿到名字就能直接用，不用再转换。
// ----------------------------------------------------------------

// 选班级，返回班级名
string chooseClass() {
    if (classCount == 0) { cout << "没有班级数据。\n"; return ""; }
    cout << "\n班级列表：\n";
    for (int i = 0; i < classCount; i++)
        cout << "  " << i + 1 << ". " << classes[i].name << "\n"; // 给用户看时序号从 1 开始
    int n = readInt("请选择序号：", 1, classCount);  // 用户输的是 1~classCount
    return classes[n - 1].name;                      // 数组下标要减 1（第 1 个在下标 0）
}

// 选科目，返回科目名
string chooseSubject() {
    if (subjectCount == 0) { cout << "没有科目数据。\n"; return ""; }
    cout << "\n科目列表：\n";
    for (int i = 0; i < subjectCount; i++)
        cout << "  " << i + 1 << ". " << subjects[i].name << "\n";
    int n = readInt("请选择序号：", 1, subjectCount);
    return subjects[n - 1].name;
}

// 选学生，返回学号
string chooseStudent() {
    if (studentCount == 0) { cout << "没有学生数据。\n"; return ""; }
    cout << "\n学生列表：\n";
    for (int i = 0; i < studentCount; i++)
        cout << "  " << i + 1 << ". " << students[i].id << "  "
             << students[i].name << "  " << students[i].className << "\n";
    int n = readInt("请选择序号：", 1, studentCount);
    return students[n - 1].id;
}

// ================================================================
//  第 3 部分：密码安全策略（题目要求的扩展功能）
//  包含：强弱校验、连续 5 次错误锁定、生成初始密码清单
// ================================================================

// ----------------------------------------------------------------
// 函数：isStrong
// 作用：判断密码是否"强"。
// 规则（题目要求）：长度至少 8 位，且同时包含大写字母、小写字母、数字、特殊符号。
// 返回：true = 强密码，false = 弱密码。
// 思路：用 4 个 bool 变量当"开关"，扫描密码每个字符，
//       遇到大写就把 up 设为 true……最后 4 个都是 true 才合格。
// 小知识：这里用字符 ASCII 码范围判断大小写（'A'~'Z'、'a'~'z'、'0'~'9'），
//         不是还有其他判断办法，但这样最直观。
// ----------------------------------------------------------------
bool isStrong(const string& pwd) {
    if (pwd.length() < 8) return false;  // 长度不够，直接不合格
    bool up = false, low = false, digit = false, special = false;
    for (int i = 0; i < (int)pwd.length(); i++) {
        char c = pwd[i];                 // 取出第 i 个字符
        if (c >= 'A' && c <= 'Z') up = true;
        else if (c >= 'a' && c <= 'z') low = true;
        else if (c >= '0' && c <= '9') digit = true;
        else special = true;             // 不是上面三类，就算特殊符号
    }
    return up && low && digit && special; // 四类都有才是强密码
}

// ----------------------------------------------------------------
// 函数：makePassword
// 作用：随机生成一个强密码（10 位）。
// 思路：
//   1. 先从四类字符里各取一个，保证一定有大写/小写/数字/特殊符号；
//   2. 剩下的位数从全部字符里随机取；
//   3. 再随机交换 20 次，把顺序打乱，避免总是"大写在前"。
// 随机数说明：rand() % n 会得到一个 0 ~ n-1 的数，正好当下标。
//             srand(time(NULL)) 用当前时间当种子，让每次运行结果不同。
// ----------------------------------------------------------------
string makePassword() {
    const string upper = "ABCDEFGHJKLMNPQRSTUVWXYZ"; // 可用大写（去掉了易混淆的 I/O）
    const string lower = "abcdefghijkmnpqrstuvwxyz"; // 可用小写（去掉了 l/o）
    const string digit = "23456789";                 // 可用数字（去掉了 0/1）
    const string spec  = "!@#$%^&*";                 // 可用特殊符号
    const string all   = upper + lower + digit + spec; // 全部字符合在一起

    srand((unsigned)time(NULL) + rand());  // 设置随机种子

    string pwd;
    pwd += upper[rand() % upper.length()];  // 保证有大写
    pwd += lower[rand() % lower.length()];  // 保证有小写
    pwd += digit[rand() % digit.length()];  // 保证有数字
    pwd += spec[rand()  % spec.length()];   // 保证有特殊符号
    while ((int)pwd.length() < 10)          // 补到 10 位
        pwd += all[rand() % all.length()];

    // 打乱顺序：随机找两个位置，交换字符，重复 20 次
    for (int i = 0; i < 20; i++) {
        int a = rand() % pwd.length();
        int b = rand() % pwd.length();
        char t = pwd[a]; pwd[a] = pwd[b]; pwd[b] = t; // 经典"三步交换"
    }
    return pwd;
}

// 显示密码策略给用户看（纯输出，没有逻辑）
void showPolicy() {
    cout << "\n密码安全策略：\n"
         << "  长度至少 8 位，含大写字母、小写字母、数字、特殊符号；\n"
         << "  连续输错 5 次密码，账号将被锁定，需管理员解锁。\n";
}

// ----------------------------------------------------------------
// 函数：changeMyPassword
// 作用：当前登录者修改自己的密码（教师、管理员都能用）。
// 步骤：验证旧密码 → 检查新密码强度 → 两次输入确认 → 保存。
// ----------------------------------------------------------------
void changeMyPassword() {
    int k = findAccount(currentUser);   // 找到自己在账号数组里的位置
    if (k == -1) return;                // 理论上不会发生，保险起见

    string oldPwd;
    cout << "请输入当前密码："; cin >> oldPwd;
    if (oldPwd != accounts[k].password) {
        cout << "当前密码错误。\n";
        return;                         // 旧密码不对，直接结束
    }

    showPolicy();
    string newPwd;
    cout << "请输入新密码："; cin >> newPwd;
    if (!isStrong(newPwd)) {            // 调用前面的强弱校验
        cout << "密码强度不足，修改失败。\n";
        return;
    }
    string confirm;
    cout << "再输一次新密码："; cin >> confirm;
    if (newPwd != confirm) {            // 防止手滑打错
        cout << "两次输入不一致。\n";
        return;
    }

    accounts[k].password = newPwd;      // 更新密码
    accounts[k].failCount = 0;          // 改密码后错误次数清零
    saveData();                         // 写回文件，否则退出后丢失
    cout << "密码修改成功。\n";
}

// ----------------------------------------------------------------
// 函数：login
// 作用：登录。role 表示从哪个入口进来的：1=教师入口，2=管理员入口。
// 返回：true = 登录成功，false = 失败。
// 重点：这里实现了"连续 5 次错误锁定"。
// ----------------------------------------------------------------
bool login(int role) {
    string username, pwd;
    cout << "用户名："; cin >> username;
    int k = findAccount(username);      // 先找有没有这个账号
    if (k == -1) { cout << "账号不存在。\n"; return false; }

    // 身份校验：教师账号不能从管理员入口进，反之亦然
    if (accounts[k].role != role) { cout << "该账号不能从这个入口登录。\n"; return false; }
    if (accounts[k].locked == 1) { cout << "账号已锁定，请联系管理员。\n"; return false; }

    cout << "密码："; cin >> pwd;
    if (pwd == accounts[k].password) {
        accounts[k].failCount = 0;      // 登录成功，错误次数清零
        currentUser = username;         // 记住当前是谁登录了
        saveData();
        cout << "登录成功，欢迎 " << accounts[k].name << "！\n";
        return true;
    }

    // 走到这里说明密码错了：错误次数 +1
    accounts[k].failCount++;
    if (accounts[k].failCount >= 5) {   // 达到 5 次
        accounts[k].locked = 1;         // 锁定账号
        cout << "连续 5 次密码错误，账号已被锁定。\n";
    } else {
        cout << "密码错误，还可尝试 " << 5 - accounts[k].failCount << " 次。\n";
    }
    saveData();                         // 把错误次数/锁定状态存起来
    return false;
}

// ================================================================
//  第 4 部分：数据存储
//  用最简单的文本文件格式：一行代表一条记录，字段之间用空格隔开。
// ================================================================

// ----------------------------------------------------------------
// 函数：saveData
// 作用：把内存里所有数组的内容写到文件 simple_data.txt。
// 文件格式（第一行是数量，后面依次是各类记录）：
//   账号数 班级数 科目数 学生数 成绩数
//   账号1：用户名 密码 姓名 班级 角色 错误次数 是否锁定
//   ...（然后是班级、科目、学生、成绩）
// 注意：因为用空格分隔，所以姓名/班级里【不能有空格】，
//       管理员没有班级，用 "-" 占位，否则字段会错位。
// ----------------------------------------------------------------
void saveData() {
    ofstream f(DATA_FILE.c_str());      // 打开文件用于写（c_str() 把 string 转成 C 风格文件名）
    // 第一行：把 5 个计数器写进去，读文件时才知道各读几条
    f << accountCount << " " << classCount << " " << subjectCount << " "
      << studentCount << " " << scoreCount << "\n";

    // 写账号
    for (int i = 0; i < accountCount; i++) {
        f << accounts[i].username << " " << accounts[i].password << " "
          << accounts[i].name << " " << accounts[i].className << " "
          << accounts[i].role << " " << accounts[i].failCount << " "
          << accounts[i].locked << "\n";
    }
    for (int i = 0; i < classCount; i++)   f << classes[i].name << "\n";   // 写班级
    for (int i = 0; i < subjectCount; i++) f << subjects[i].name << "\n";  // 写科目
    for (int i = 0; i < studentCount; i++) // 写学生
        f << students[i].id << " " << students[i].name << " " << students[i].className << "\n";
    for (int i = 0; i < scoreCount; i++)   // 写成绩
        f << scores[i].id << " " << scores[i].subject << " " << scores[i].value << "\n";
    // f 是局部变量，函数结束时自动关闭文件
}

// ----------------------------------------------------------------
// 函数：loadData
// 作用：程序启动时从文件读数据到数组里。
// 读的顺序必须和 saveData 写的顺序【完全一致】，否则就乱套了。
// 如果文件不存在（第一次运行），直接返回，让 main 去初始化数据。
// ----------------------------------------------------------------
void loadData() {
    ifstream f(DATA_FILE.c_str());      // 打开文件用于读
    if (!f) return;                     // 打不开（不存在），说明是第一次运行

    // 先读 5 个数量，才知道后面各读几条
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

// ----------------------------------------------------------------
// 函数：initData
// 作用：第一次运行时，造一批示例数据，方便直接体验功能。
// 写法说明：数组元素可以像"{值1, 值2, ...}"这样整体赋值，
//           顺序要和结构体里的字段一一对应。
// ----------------------------------------------------------------
void initData() {
    accountCount = classCount = subjectCount = studentCount = scoreCount = 0; // 计数清零

    // 两个账号：管理员 + 教师
    accounts[accountCount++] = {"admin", "Admin@123", "管理员", "-", 2, 0, 0};
    // 上面 7 个值依次是：用户名、密码、姓名、班级、角色(2=管理员)、错误次数、锁定
    accounts[accountCount++] = {"teacher01", "Teacher@123", "王老师", "高三一班", 1, 0, 0};

    classes[classCount++] = {"高三一班"};   // 两个班级
    classes[classCount++] = {"高三二班"};

    subjects[subjectCount++] = {"语文"};    // 三个科目
    subjects[subjectCount++] = {"数学"};
    subjects[subjectCount++] = {"英语"};

    students[studentCount++] = {"20260101", "张三", "高三一班"}; // 4 个学生
    students[studentCount++] = {"20260102", "李四", "高三一班"};
    students[studentCount++] = {"20260103", "王五", "高三一班"};
    students[studentCount++] = {"20260201", "赵六", "高三二班"};

    // 给每个学生建一个账号，用户名就是学号
    for (int i = 0; i < studentCount; i++) {
        accounts[accountCount++] = {students[i].id, "Stu@12345a", students[i].name,
                                    students[i].className, 0, 0, 0};
    }

    // 造示例成绩：demo[学生序号][科目序号]
    int demo[4][3] = {{90, 85, 88}, {78, 92, 80}, {60, 55, 70}, {95, 89, 93}};
    for (int i = 0; i < studentCount; i++) {
        for (int j = 0; j < subjectCount; j++) {
            scores[scoreCount++] = {students[i].id, subjects[j].name, demo[i][j]};
        }
    }
}

// ================================================================
//  第 5 部分：教师功能
//  每个函数对应教师菜单上的一个功能。
//  教师只能看/改自己所管班级（myClass()）的学生，不能增删账号。
// ================================================================

// ----------------------------------------------------------------
// 功能：查询学生（输入学号，显示该生信息及各科成绩）
// ----------------------------------------------------------------
void teacherQuery() {
    string id;
    cout << "请输入学号："; cin >> id;
    int k = findStudent(id);
    // 两个条件：学生存在，并且属于我所管的班级
    if (k == -1 || students[k].className != myClass()) {
        cout << "所管班级里没有这个学生。\n";
        return;
    }
    cout << "学号：" << students[k].id << "  姓名：" << students[k].name
         << "  班级：" << students[k].className << "\n";
    // 逐个科目显示成绩
    for (int j = 0; j < subjectCount; j++) {
        int v = getScore(id, subjects[j].name);
        // 三目运算符：v == -1 时显示"未录入"，否则显示数字（转成 string）
        cout << "  " << subjects[j].name << "：" << (v == -1 ? "未录入" : to_string(v)) << "\n";
    }
}

// ----------------------------------------------------------------
// 功能：模糊搜索（学号或姓名里包含关键字就算匹配）
// 知识点：string 的 find() 返回子串位置；找不到时等于 string::npos。
// ----------------------------------------------------------------
void teacherSearch() {
    string key;
    cout << "请输入关键字："; cin >> key;
    cout << "搜索结果：\n";
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue; // 跳过别的班
        if (students[i].id.find(key) != string::npos ||   // 学号包含关键字
            students[i].name.find(key) != string::npos)   // 或姓名包含关键字
            cout << "  " << students[i].id << "  " << students[i].name << "\n";
    }
}

// ----------------------------------------------------------------
// 功能：编辑学生姓名（教师没有增删学生账号的权限，只能改信息）
// ----------------------------------------------------------------
void teacherEditStudent() {
    string id;
    cout << "请输入要修改的学生学号："; cin >> id;
    int k = findStudent(id);
    if (k == -1 || students[k].className != myClass()) {
        cout << "所管班级里没有这个学生。\n";
        return;
    }
    cout << "当前姓名：" << students[k].name << "\n";
    cout << "新姓名："; cin >> students[k].name;  // 直接读到结构体字段里
    saveData();
    cout << "修改成功。\n";
}

// ----------------------------------------------------------------
// 功能：批量查看学生列表，顺便算出每人的总分和平均分
// ----------------------------------------------------------------
void teacherList() {
    cout << "\n班级：" << myClass() << "\n";
    cout << "学号          姓名      总分   平均分\n";
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue; // 只看本班
        int total = 0;                                    // 总分从 0 开始累加
        for (int j = 0; j < subjectCount; j++) {
            int v = getScore(students[i].id, subjects[j].name);
            if (v != -1) total += v;                      // 没录入的科目按 0 算
        }
        double avg = subjectCount == 0 ? 0 : total * 1.0 / subjectCount;
        // 除以科目数得平均分；乘 1.0 是为了做浮点除法（否则整数相除会截断小数）
        cout << students[i].id << "  " << students[i].name << "  "
             << total << "  " << avg << "\n";
    }
}

// ----------------------------------------------------------------
// 功能：录入成绩（先选科目，再逐个学生输入）
// 这里同时实现"新增成绩"和"覆盖旧成绩"两种情况的合并处理。
// ----------------------------------------------------------------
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
        if (x == -1) continue;                 // 约定 -1 表示这个学生不录
        while (x < 0 || x > 100) {             // 非法数据拦截
            cout << "成绩必须 0~100，请重输：";
            cin >> x;
        }
        int k = findScore(students[i].id, subject); // 看这个学生这科是否已有成绩
        if (k == -1) {                         // 原来没有 → 新增一条
            scores[scoreCount++] = {students[i].id, subject, x};
        } else {                               // 原来有 → 直接覆盖旧分
            scores[k].value = x;
        }
    }
    saveData();                                // 全部录完统一保存
    cout << "录入完成。\n";
}

// ----------------------------------------------------------------
// 功能：修改错误成绩
// ----------------------------------------------------------------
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
    scores[k].value = readScore("请输入正确成绩"); // 用校验函数保证 0~100
    saveData();
    cout << "修改成功。\n";
}

// ================================================================
//  第 6 部分：排名相关
// ================================================================

// 排名表的一行：谁、多少分
struct RankItem {
    string id, name;
    double value;    // 用 double 是为了兼容总分(整数)和平均分(小数)
};

// ----------------------------------------------------------------
// 函数：bubbleSort（冒泡排序）
// 作用：把数组 a 的前 n 项按 value 排序。
// 思路：相邻两个比较，顺序不对就交换，一轮下来"最大/最小"冒到末尾；
//       重复 n-1 轮就排好了。这是最经典的入门排序算法。
// 参数 asc：1=升序(从小到大)，0=降序(从大到小)。
// ----------------------------------------------------------------
void bubbleSort(RankItem a[], int n, int asc) {
    for (int i = 0; i < n - 1; i++) {          // 外层控制轮数
        for (int j = 0; j < n - 1 - i; j++) {  // 内层做相邻比较
            // needSwap 表示"当前顺序不对，需要交换"
            bool needSwap = asc ? (a[j].value > a[j+1].value)   // 升序：前>后要换
                                : (a[j].value < a[j+1].value);  // 降序：前<后要换
            if (needSwap) {
                RankItem t = a[j];             // 三变量交换法
                a[j] = a[j+1];
                a[j+1] = t;
            }
        }
    }
}

// 功能：总分排名
void teacherRankTotal() {
    RankItem arr[100];                         // 临时数组，只放本班学生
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
    bubbleSort(arr, n, rankAsc);               // 调用冒泡排序
    cout << "\n总分排名（" << (rankAsc ? "升序" : "降序") << "）：\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i + 1 << ". " << arr[i].id << "  " << arr[i].name
             << "  总分：" << (int)arr[i].value << "\n";
}

// 功能：单科排名
void teacherRankSubject() {
    string subject = chooseSubject();
    if (subject == "") return;
    RankItem arr[100];
    int n = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int v = getScore(students[i].id, subject);
        // 没成绩按 0 分处理；乘 1.0 变成 double，避免编译警告
        arr[n++] = {students[i].id, students[i].name, (v == -1 ? 0 : v) * 1.0};
    }
    bubbleSort(arr, n, rankAsc);
    cout << "\n" << subject << " 排名（" << (rankAsc ? "升序" : "降序") << "）：\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i + 1 << ". " << arr[i].id << "  " << arr[i].name
             << "  " << (int)arr[i].value << "\n";
}

// 功能：切换升序/降序
void teacherToggleOrder() {
    rankAsc = 1 - rankAsc;   // 小技巧：0 变 1，1 变 0
    cout << "已切换为" << (rankAsc ? "升序" : "降序") << "。\n";
}

// ----------------------------------------------------------------
// 功能：查看成绩梯队分布（各分数段各有多少人）
// 思路：准备 5 个计数器 a~e，遍历学生时看他的分数落在哪个段，对应计数器 +1。
// ----------------------------------------------------------------
void teacherDistribution() {
    string subject = chooseSubject();
    if (subject == "") return;
    int a = 0, b = 0, c = 0, d = 0, e = 0;   // 依次：<60、60-69、70-79、80-89、90-100
    for (int i = 0; i < studentCount; i++) {
        if (students[i].className != myClass()) continue;
        int v = getScore(students[i].id, subject);
        if (v == -1) continue;                // 没录入的跳过
        if      (v < 60) a++;
        else if (v < 70) b++;                 // 能到这里说明 v>=60
        else if (v < 80) c++;
        else if (v < 90) d++;
        else e++;                             // v>=90
    }
    cout << "\n" << subject << " 梯队分布：\n"
         << "  不及格(<60)：" << a << " 人\n"
         << "  60~69：" << b << " 人\n"
         << "  70~79：" << c << " 人\n"
         << "  80~89：" << d << " 人\n"
         << "  90~100：" << e << " 人\n";
}

// ----------------------------------------------------------------
// 功能：班级数据统计
// 对每个科目，遍历本班学生收集成绩，算平均分/最高/最低/及格率。
// ----------------------------------------------------------------
void teacherStatistics() {
    cout << "\n班级：" << myClass() << " 的统计\n";
    for (int j = 0; j < subjectCount; j++) {   // 一科一科地统计
        int max = -1, min = 101, pass = 0, fail = 0, cnt = 0, sum = 0;
        // max 初始设为最小可能值，min 初始设为最大可能值，方便后面比较
        for (int i = 0; i < studentCount; i++) {
            if (students[i].className != myClass()) continue;
            int v = getScore(students[i].id, subjects[j].name);
            if (v == -1) continue;             // 没成绩不参与统计
            cnt++;                             // 有效人数
            sum += v;                          // 总分累加
            if (v > max) max = v;              // 更新最高分
            if (v < min) min = v;              // 更新最低分
            if (v >= 60) pass++; else fail++;  // 及格线与不及格人数
        }
        cout << subjects[j].name << "：";
        if (cnt == 0) { cout << "无成绩\n"; continue; } // 防止除以 0
        cout << "平均分=" << sum * 1.0 / cnt
             << "  最高=" << max << "  最低=" << min
             << "  及格=" << pass << "  不及格=" << fail
             << "  及格率=" << pass * 100.0 / cnt << "%\n";
    }
}

// ----------------------------------------------------------------
// 教师菜单：一个无限循环，打印选项 → 读选择 → 调用对应函数 → 再打印
// 选择 0 时 return，回到主菜单。
// ----------------------------------------------------------------
void teacherMenu() {
    while (true) {
        cout << "\n===== 教师菜单（管理 " << myClass() << "）=====\n"
             << "1. 查询学生\n2. 模糊搜索学生\n3. 修改学生姓名\n4. 查看学生列表\n"
             << "5. 录入成绩\n6. 修改错误成绩\n7. 排名管理\n8. 班级统计\n"
             << "9. 修改密码\n0. 退出登录\n";
        int c = readInt("请选择：", 0, 9);
        if (c == 0) { currentUser = ""; return; }  // 退出时清空当前用户
        if      (c == 1) teacherQuery();
        else if (c == 2) teacherSearch();
        else if (c == 3) teacherEditStudent();
        else if (c == 4) teacherList();
        else if (c == 5) teacherInputScores();
        else if (c == 6) teacherFixScore();
        else if (c == 7) {                          // 排名是个二级菜单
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

// ================================================================
//  第 7 部分：管理员功能（对所有数据有最高权限：增删改查）
// ================================================================

// 功能：新增学生，同时给他建一个账号并生成初始密码
void adminAddStudent() {
    string id, name;
    cout << "学号："; cin >> id;
    cout << "姓名："; cin >> name;
    if (findStudent(id) != -1) { cout << "学号已存在。\n"; return; } // 查重
    string cls = chooseClass();
    if (cls == "") return;

    students[studentCount++] = {id, name, cls};   // 数组末尾追加
    string pwd = makePassword();                  // 生成随机强密码
    accounts[accountCount++] = {id, pwd, name, cls, 0, 0, 0}; // 角色 0=学生
    saveData();
    cout << "新增成功，初始密码：" << pwd << "\n";
}

// ----------------------------------------------------------------
// 功能：删除学生（连同他的成绩和账号一起删）
// 删除数组中间元素的通用写法：从被删位置开始，后一个覆盖前一个，
// 然后数量减 1。注意最后一个元素会被覆盖掉，这正是我们要的效果。
// ----------------------------------------------------------------
void adminDeleteStudent() {
    string id = chooseStudent();
    if (id == "") return;
    cout << "确认删除 " << id << "？1=确认 0=取消：";
    if (readInt("请选择：", 0, 1) == 0) return;    // 取消

    int k = findStudent(id);
    for (int i = k; i < studentCount - 1; i++) students[i] = students[i + 1];
    studentCount--;

    // 删成绩：因为可能有多条，需要一边遍历一边判断
    for (int i = 0; i < scoreCount; ) {           // 注意这里 i 不自动 ++ 
        if (scores[i].id == id) {
            for (int j = i; j < scoreCount - 1; j++) scores[j] = scores[j + 1];
            scoreCount--;
            // 删掉当前位置后，后面的元素补上来了，所以 i 不变，继续检查这个位置
        } else i++;                               // 没删才前进
    }
    // 删账号
    int a = findAccount(id);
    if (a != -1) {
        for (int i = a; i < accountCount - 1; i++) accounts[i] = accounts[i + 1];
        accountCount--;
    }
    saveData();
    cout << "已删除。\n";
}

// 功能：修改学生信息（姓名 + 可选改班级），并同步更新他的账号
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

    int a = findAccount(id);                      // 学生账号用户名 = 学号
    if (a != -1) {                                // 保持账号信息和学生信息一致
        accounts[a].name = students[k].name;
        accounts[a].className = students[k].className;
    }
    saveData();
    cout << "修改成功。\n";
}

// 功能：查看所有学生（管理员不受班级限制）
void adminListStudents() {
    cout << "\n所有学生：\n";
    for (int i = 0; i < studentCount; i++)
        cout << "  " << students[i].id << "  " << students[i].name
             << "  " << students[i].className << "\n";
}

// ----------------------------------------------------------------
// 功能：设置成绩。既有就改，没有就加。
// 这个"有则改之，无则加勉"的写法非常常用，记住它。
// ----------------------------------------------------------------
void adminSetScore() {
    string id = chooseStudent();
    if (id == "") return;
    string subject = chooseSubject();
    if (subject == "") return;
    int v = readScore("请输入成绩");
    int k = findScore(id, subject);
    if (k == -1) scores[scoreCount++] = {id, subject, v}; // 不存在 → 新增
    else scores[k].value = v;                             // 存在 → 覆盖
    saveData();
    cout << "成绩已保存。\n";
}

// 功能：删除一条成绩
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

// 功能：查看所有成绩
void adminListScores() {
    cout << "\n所有成绩：\n";
    for (int i = 0; i < scoreCount; i++)
        cout << "  " << scores[i].id << "  " << scores[i].subject
             << "  " << scores[i].value << "\n";
}

// 功能：新增班级
void adminAddClass() {
    string name;
    cout << "新班级名称："; cin >> name;
    if (findClass(name) != -1) { cout << "班级已存在。\n"; return; }
    classes[classCount++] = {name};
    saveData();
    cout << "新增成功。\n";
}

// 功能：删除班级（为了数据一致，班里还有学生时不让删）
void adminDeleteClass() {
    string name = chooseClass();
    if (name == "") return;
    int cnt = 0;
    for (int i = 0; i < studentCount; i++)
        if (students[i].className == name) cnt++;       // 数一数这个班有几人
    if (cnt > 0) { cout << "该班还有 " << cnt << " 名学生，不能删除。\n"; return; }
    int k = findClass(name);
    for (int i = k; i < classCount - 1; i++) classes[i] = classes[i + 1];
    classCount--;
    saveData();
    cout << "已删除。\n";
}

// 功能：重命名班级，并把学生、账号里的旧班级名一起改掉
void adminRenameClass() {
    string oldName = chooseClass();
    if (oldName == "") return;
    string newName;
    cout << "新名称："; cin >> newName;
    if (findClass(newName) != -1) { cout << "班级已存在。\n"; return; }
    classes[findClass(oldName)].name = newName;         // 改班级本身
    for (int i = 0; i < studentCount; i++)              // 改所有学生的班级字段
        if (students[i].className == oldName) students[i].className = newName;
    for (int i = 0; i < accountCount; i++)              // 改所有账号的班级字段
        if (accounts[i].className == oldName) accounts[i].className = newName;
    saveData();
    cout << "改名成功。\n";
}

// 功能：新增科目
void adminAddSubject() {
    string name;
    cout << "新科目名称："; cin >> name;
    if (findSubject(name) != -1) { cout << "科目已存在。\n"; return; }
    subjects[subjectCount++] = {name};
    saveData();
    cout << "新增成功。\n";
}

// 功能：删除科目，并连带删除该科目的所有成绩
void adminDeleteSubject() {
    string name = chooseSubject();
    if (name == "") return;
    int k = findSubject(name);
    for (int i = k; i < subjectCount - 1; i++) subjects[i] = subjects[i + 1];
    subjectCount--;
    // 和删学生成绩同理：边遍历边删，删了就不前进
    for (int i = 0; i < scoreCount; ) {
        if (scores[i].subject == name) {
            for (int j = i; j < scoreCount - 1; j++) scores[j] = scores[j + 1];
            scoreCount--;
        } else i++;
    }
    saveData();
    cout << "已删除。\n";
}

// 功能：重命名科目，并同步改所有成绩记录里的科目名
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

// ----------------------------------------------------------------
// 功能：清理无效数据
// 什么算无效：分数不在 0~100、成绩指向不存在的学生或科目。
// 这就是题目说的"可清理无效数据"。
// ----------------------------------------------------------------
void adminCleanData() {
    int removed = 0;                             // 记录删了多少条
    for (int i = 0; i < scoreCount; ) {
        int s = findStudent(scores[i].id);       // 学生是否存在
        int j = findSubject(scores[i].subject);  // 科目是否存在
        if (scores[i].value < 0 || scores[i].value > 100 || s == -1 || j == -1) {
            for (int k = i; k < scoreCount - 1; k++) scores[k] = scores[k + 1];
            scoreCount--;
            removed++;
        } else i++;
    }
    saveData();
    cout << "清理完成，删除了 " << removed << " 条无效成绩。\n";
}

// 功能：修正错误成绩
// 说明："设置成绩"本身就是覆盖式修改，所以直接复用那个函数即可。
// 这也是函数化的好处：写一次，多处用。
void adminFixScore() {
    adminSetScore();
}

// ----------------------------------------------------------------
// 管理员密码安全相关：解锁、重置、生成初始密码清单
// ----------------------------------------------------------------

// 功能：解锁被锁定的账号
void adminUnlock() {
    cout << "\n账号列表：\n";
    for (int i = 0; i < accountCount; i++)
        cout << "  " << accounts[i].username << "  错误次数="
             << accounts[i].failCount << "  锁定=" << accounts[i].locked << "\n";
    string username;
    cout << "请输入要解锁的用户名："; cin >> username;
    int k = findAccount(username);
    if (k == -1) { cout << "账号不存在。\n"; return; }
    accounts[k].locked = 0;      // 解锁
    accounts[k].failCount = 0;   // 错误次数清零，否则再错一次又锁
    saveData();
    cout << "已解锁。\n";
}

// 功能：重置某个账号的密码（系统生成 或 手动输入强密码）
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
    accounts[k].locked = 0;      // 重置密码相当于解封
    accounts[k].failCount = 0;
    saveData();
    cout << "密码已重置为：" << pwd << "\n";
}

// ----------------------------------------------------------------
// 功能：生成初始密码清单（题目要求的扩展功能）
// 做法：给每个学生和教师生成随机密码，写入 initial_passwords.txt，
//       同时把这些账号的密码真正改成新密码（一次性分发场景）。
// ----------------------------------------------------------------
void adminMakePasswordList() {
    ofstream f("initial_passwords.txt");         // 打开文件准备写清单
    f << "用户名 姓名 角色 初始密码\n";
    cout << "\n生成的初始密码清单：\n";
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].role == 2) continue;      // role 2 是管理员自己，跳过
        string pwd = makePassword();              // 随机生成一个强密码
        f << accounts[i].username << " " << accounts[i].name << " "
          << accounts[i].role << " " << pwd << "\n";
        cout << "  " << accounts[i].username << " -> " << pwd << "\n";
        accounts[i].password = pwd;               // 同步重置账号密码
        accounts[i].locked = 0;
        accounts[i].failCount = 0;
    }
    saveData();
    cout << "清单已保存到 initial_passwords.txt\n";
}

// ----------------------------------------------------------------
// 管理员菜单：结构和教师菜单类似，只是功能更多，
// 有些功能又套了一层二级菜单（学生管理、成绩管理等）。
// ----------------------------------------------------------------
void adminMenu() {
    while (true) {
        cout << "\n===== 管理员菜单 =====\n"
             << "1. 学生管理  2. 成绩管理  3. 班级管理  4. 科目管理\n"
             << "5. 清理无效数据  6. 修正错误成绩\n"
             << "7. 密码安全（解锁/重置/生成初始密码）  8. 修改我的密码\n"
             << "0. 退出登录\n";
        int c = readInt("请选择：", 0, 8);
        if (c == 0) { currentUser = ""; return; }

        if (c == 1) {                             // 学生管理二级菜单
            cout << "\n-- 学生管理 --\n1.新增 2.删除 3.修改 4.查看\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) adminAddStudent();
            else if (x == 2) adminDeleteStudent();
            else if (x == 3) adminEditStudent();
            else adminListStudents();
        }
        else if (c == 2) {                        // 成绩管理
            cout << "\n-- 成绩管理 --\n1.设置 2.删除 3.查看\n";
            int x = readInt("请选择：", 1, 3);
            if      (x == 1) adminSetScore();
            else if (x == 2) adminDeleteScore();
            else adminListScores();
        }
        else if (c == 3) {                        // 班级管理
            cout << "\n-- 班级管理 --\n1.新增 2.删除 3.改名 4.查看\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) adminAddClass();
            else if (x == 2) adminDeleteClass();
            else if (x == 3) adminRenameClass();
            else { for (int i = 0; i < classCount; i++) cout << "  " << classes[i].name << "\n"; }
        }
        else if (c == 4) {                        // 科目管理
            cout << "\n-- 科目管理 --\n1.新增 2.删除 3.改名 4.查看\n";
            int x = readInt("请选择：", 1, 4);
            if      (x == 1) adminAddSubject();
            else if (x == 2) adminDeleteSubject();
            else if (x == 3) adminRenameSubject();
            else { for (int i = 0; i < subjectCount; i++) cout << "  " << subjects[i].name << "\n"; }
        }
        else if (c == 5) adminCleanData();
        else if (c == 6) adminFixScore();
        else if (c == 7) {                        // 密码安全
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

// ================================================================
//  第 8 部分：主函数（程序入口）
//  整个程序的运行流程：
//   读数据 → （第一次就初始化）→ 显示主菜单 → 登录 → 进入对应菜单 → 退出时保存
// ================================================================
int main() {
    // ---- 解决中文乱码 ----
    // 我们的源码和字符串是 UTF-8 编码，但 Windows 控制台默认用 GBK(代码页936) 显示。
    // 两边编码不一致，中文就会变成乱码。
    // SetConsoleOutputCP(CP_UTF8) 把"输出"改成 UTF-8，SetConsoleCP 把"输入"也改成 UTF-8。
    // 这样 cout 输出的中文就能正常显示了。
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // 输出用 UTF-8（屏幕显示）
    SetConsoleCP(CP_UTF8);         // 输入用 UTF-8（键盘输入中文用户名时也正常）
#endif

    loadData();                                   // ① 先把文件里的数据读进数组
    if (accountCount == 0) {                      // ② 一个账号都没有 = 第一次运行
        initData();                               //    造示例数据
        saveData();                               //    并保存下来
    }

    cout << "=== 学生成绩管理系统（入门版）===\n"
         << "管理员：admin / Admin@123\n"
         << "教师：teacher01 / Teacher@123\n";

    while (true) {                                // ③ 主循环
        cout << "\n1. 教师登录\n2. 管理员登录\n0. 退出系统\n";
        int c = readInt("请选择：", 0, 2);
        if (c == 0) break;                        // 选 0 跳出循环，程序往下走
        if (c == 1) {
            if (login(1)) teacherMenu();          // 登录成功才进入教师菜单
        } else {
            if (login(2)) adminMenu();            // 登录成功才进入管理员菜单
        }
        // 从菜单 return 回来后，又回到主循环，重新显示登录菜单
    }

    saveData();                                   // ④ 退出前把数据写回文件
    cout << "已退出，数据已保存。\n";
    return 0;                                     // ⑤ 返回 0 表示正常结束
}
