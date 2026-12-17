#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

const int SUB_NUM = 3;
const string SUB_NAME[SUB_NUM] = { "数学", "英语", "C++" };

// ========== 1. 学生类（封装学生数据） ==========
class Student {
private:
    string id;
    string name;
    string className;
    int score[SUB_NUM];
    int total;
    double avg;
    double gpa;
    int rankTotal;
    int rankSub[SUB_NUM];

public:
    // 构造函数：创建学生时自动算总分、平均分、绩点
    Student(string id, string name, string cls, int s1, int s2, int s3) {
        this->id = id;
        this->name = name;
        this->className = cls;
        score[0] = s1; score[1] = s2; score[2] = s3;
        total = 0; avg = 0; gpa = 0; rankTotal = 0;
        for (int i = 0; i < SUB_NUM; i++) rankSub[i] = 0;
        calcData();
    }

    // 计算总分、平均分、绩点（封装在类内）
    void calcData() {
        total = 0;
        for (int i = 0; i < SUB_NUM; i++) total += score[i];
        avg = total / (double)SUB_NUM;
        if (avg < 60) gpa = 0;
        else gpa = (avg - 50) / 10.0;
    }

    // 对外只读接口（供队友显示信息用）
    string getId() const { return id; }
    string getName() const { return name; }
    string getClassName() const { return className; }
    int getScore(int k) const { return score[k]; }
    int getTotal() const { return total; }
    double getAvg() const { return avg; }
    double getGpa() const { return gpa; }
    int getRankTotal() const { return rankTotal; }
    int getRankSub(int k) const { return rankSub[k]; }

    // 声明CModule是友元，让CModule能改排名（避免写一堆set函数）
    friend class CModule;
};

// ========== 2. 消息结构 + 消息中心类 ==========
struct Message {
    string content;
    bool isRead;
};

class MessageCenter {
private:
    vector<Message> msgList; // 私有消息列表，最多30条

public:
    // 新增消息：弹窗提示 + 超30条清理最早一条（队列FIFO思想）
    void addMessage(string content) {
        cout << "\n【弹窗提示】" << content << endl;

        Message m;
        m.content = content;
        m.isRead = false;
        msgList.push_back(m);

        if ((int)msgList.size() > 30) {
            msgList.erase(msgList.begin()); // 删掉最早一条
        }
    }

    void showMessages() const {
        cout << "\n===== 消息历史列表（" << msgList.size() << "/30）=====" << endl;
        if (msgList.empty()) {
            cout << "暂无消息" << endl;
            return;
        }
        for (int i = 0; i < (int)msgList.size(); i++) {
            cout << i + 1 << ". [" << (msgList[i].isRead ? "已读" : "未读") << "] "
                << msgList[i].content << endl;
        }
    }

    void markRead(int index) { // 从1开始
        if (index >= 1 && index <= (int)msgList.size()) {
            msgList[index - 1].isRead = true;
            cout << "第" << index << "条已标记为已读" << endl;
        }
        else {
            cout << "序号无效" << endl;
        }
    }

    void markAllRead() {
        for (int i = 0; i < (int)msgList.size(); i++) msgList[i].isRead = true;
        cout << "全部消息已标记为已读" << endl;
    }
};

// ========== 3. 你的C模块业务类 ==========
class CModule {
private:
    vector<Student> stuList; // 顺序表存学生
    MessageCenter msgCenter; // 组合消息中心

    // 内部辅助：按学号找下标
    int findById(string id) const {
        for (int i = 0; i < (int)stuList.size(); i++) {
            if (stuList[i].getId() == id) return i;
        }
        return -1;
    }

    // 内部辅助：重新计算同班总分、单科排名（支持并列）
    void updateRanks() {
        for (int i = 0; i < (int)stuList.size(); i++) {
            stuList[i].calcData();
        }
        for (int i = 0; i < (int)stuList.size(); i++) {
            Student& cur = stuList[i];
            cur.rankTotal = 1;
            for (int k = 0; k < SUB_NUM; k++) cur.rankSub[k] = 1;

            for (int j = 0; j < (int)stuList.size(); j++) {
                if (i == j) continue;
                if (stuList[j].className != cur.className) continue;

                if (stuList[j].total > cur.total) cur.rankTotal++;
                for (int k = 0; k < SUB_NUM; k++) {
                    if (stuList[j].score[k] > cur.score[k]) cur.rankSub[k]++;
                }
            }
        }
    }

public:
    // 给B改完成绩触发弹窗和消息历史用
    void addMessage(string content) { msgCenter.addMessage(content); }

    // 给B手动刷新排名用
    void refreshRanks() { updateRanks(); }
    // 方便队友添加/更新学生（对接接口）
    void addStudent(string id, string name, string cls, int s1, int s2, int s3) {
        int old = findById(id);
        if (old == -1) {
            stuList.push_back(Student(id, name, cls, s1, s2, s3));
        }
        else {
            stuList[old] = Student(id, name, cls, s1, s2, s3);
        }
        updateRanks();
    }

    // (一)3 成绩信息查询：单科/总分/平均分
    void queryScore(string id) {
        int idx = findById(id);
        if (idx == -1) { cout << "未找到该学生" << endl; return; }

        Student& s = stuList[idx];
        cout << "\n===== 成绩查询 =====" << endl;
        cout << "学号：" << s.getId() << " 姓名：" << s.getName()
            << " 班级：" << s.getClassName() << endl;
        for (int i = 0; i < SUB_NUM; i++) {
            cout << SUB_NAME[i] << "：" << s.getScore(i) << "  ";
        }
        cout << "\n总分：" << s.getTotal()
            << "  平均分：" << fixed << setprecision(2) << s.getAvg() << endl;
    }

    // (一)4 学业数据统计：个人绩点与排名查询
    void queryStats(string id) {
        int idx = findById(id);
        if (idx == -1) { cout << "未找到该学生" << endl; return; }

        Student& s = stuList[idx];
        cout << "\n===== 学业统计 =====" << endl;
        cout << "学号：" << s.getId() << " 姓名：" << s.getName() << endl;
        cout << "绩点：" << fixed << setprecision(2) << s.getGpa() << endl;
        cout << "班级总分排名：第 " << s.getRankTotal() << " 名" << endl;
        for (int i = 0; i < SUB_NUM; i++) {
            cout << SUB_NAME[i] << "班级排名：第 " << s.getRankSub(i) << " 名" << endl;
        }
    }

    // (一)5 数据导出：个人成绩单TXT导出（choice=0全科，1/2/3单科）
    void exportPersonalTXT(string id, int choice) {
        int idx = findById(id);
        if (idx == -1) { cout << "未找到该学生" << endl; return; }

        Student& s = stuList[idx];
        string fileName = "个人成绩单_" + s.getId() + ".txt";
        ofstream out(fileName.c_str());
        if (!out.is_open()) { cout << "文件导出失败" << endl; return; }

        out << "学号：" << s.getId() << " 姓名：" << s.getName()
            << " 班级：" << s.getClassName() << endl;
        if (choice == 0) {
            for (int i = 0; i < SUB_NUM; i++)
                out << SUB_NAME[i] << "：" << s.getScore(i) << endl;
            out << "总分：" << s.getTotal() << " 平均分：" << s.getAvg()
                << " 绩点：" << s.getGpa() << endl;
        }
        else {
            int k = choice - 1;
            out << SUB_NAME[k] << "：" << s.getScore(k)
                << " 班级排名：" << s.getRankSub(k) << endl;
        }
        out.close();
        cout << "个人成绩单已导出：" << fileName << endl;
    }

    // (二)6 数据导出备份：班级成绩单/排名表/统计表
    void exportClassBackup(string className) {
        vector<Student> cls;
        for (int i = 0; i < (int)stuList.size(); i++) {
            if (stuList[i].getClassName() == className) cls.push_back(stuList[i]);
        }
        if (cls.empty()) { cout << "没有该班级数据" << endl; return; }

        // 冒泡排序：按总分降序（严蔚敏排序思想）
        int n = cls.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (cls[j].getTotal() < cls[j + 1].getTotal()) {
                    Student t = cls[j];
                    cls[j] = cls[j + 1];
                    cls[j + 1] = t;
                }
            }
        }

        // 1. 班级成绩单
        string f1 = className + "_班级成绩单.txt";
        ofstream out1(f1.c_str());
        out1 << "学号 姓名 数学 英语 C++ 总分 平均分" << endl;
        for (int i = 0; i < n; i++) {
            out1 << cls[i].getId() << " " << cls[i].getName() << " ";
            for (int k = 0; k < SUB_NUM; k++) out1 << cls[i].getScore(k) << " ";
            out1 << cls[i].getTotal() << " " << cls[i].getAvg() << endl;
        }
        out1.close();

        // 2. 班级排名表
        string f2 = className + "_班级排名表.txt";
        ofstream out2(f2.c_str());
        out2 << "排名 学号 姓名 总分 平均分" << endl;
        for (int i = 0; i < n; i++) {
            out2 << cls[i].getRankTotal() << " " << cls[i].getId() << " "
                << cls[i].getName() << " " << cls[i].getTotal()
                << " " << cls[i].getAvg() << endl;
        }
        out2.close();

        // 3. 班级统计表
        string f3 = className + "_班级统计表.txt";
        ofstream out3(f3.c_str());
        out3 << "班级：" << className << " 总人数：" << n << endl;
        for (int k = 0; k < SUB_NUM; k++) {
            int maxS = -1, minS = 101, pass = 0;
            double sum = 0;
            for (int i = 0; i < n; i++) {
                int sc = cls[i].getScore(k);
                sum += sc;
                if (sc > maxS) maxS = sc;
                if (sc < minS) minS = sc;
                if (sc >= 60) pass++;
            }
            out3 << SUB_NAME[k] << " 平均分：" << sum / n
                << " 最高分：" << maxS << " 最低分：" << minS
                << " 及格人数：" << pass << " 不及格人数：" << n - pass << endl;
        }
        out3.close();

        cout << "班级备份导出成功：" << f1 << "、" << f2 << "、" << f3 << endl;
    }

    // (四)1 批量数据导入（解析TXT + 0~100校验）
    void batchImportTXT(string fileName) {
        ifstream in(fileName.c_str());
        if (!in.is_open()) { cout << "打开文件失败：" << fileName << endl; return; }

        string id, name, cls;
        int s1, s2, s3;
        int count = 0;

        while (in >> id >> name >> cls >> s1 >> s2 >> s3) {
            if (s1 < 0 || s1 > 100 || s2 < 0 || s2 > 100 || s3 < 0 || s3 > 100) {
                cout << "学号" << id << "成绩非法，已跳过" << endl;
                continue;
            }
            addStudent(id, name, cls, s1, s2, s3);
            count++;
        }
        in.close();

        updateRanks();
        msgCenter.addMessage("批量导入成绩完成，共导入" + to_string(count) + "条记录");
    }

    // (四)1 批量报表导出
    void batchExportReport() {
        string fileName = "批量报表.txt";
        ofstream out(fileName.c_str());
        out << "学号 姓名 班级 数学 英语 C++ 总分 平均分 绩点 排名" << endl;
        for (int i = 0; i < (int)stuList.size(); i++) {
            Student& s = stuList[i];
            out << s.getId() << " " << s.getName() << " " << s.getClassName() << " ";
            for (int k = 0; k < SUB_NUM; k++) out << s.getScore(k) << " ";
            out << s.getTotal() << " " << s.getAvg() << " "
                << s.getGpa() << " " << s.getRankTotal() << endl;
        }
        out.close();
        msgCenter.addMessage("批量报表已导出：" + fileName);
        cout << "批量报表导出成功：" << fileName << endl;
    }

    // (五)1 消息通知接口（对外暴露）
    void showMessages() const { msgCenter.showMessages(); }
    void markMessageRead(int idx) { msgCenter.markRead(idx); }
    void markAllMessagesRead() { msgCenter.markAllRead(); }

    // 方便队友获取数据（例如做图表/其它模块）
    int getStudentCount() const { return (int)stuList.size(); }
    vector<Student>& getAllStudents() { return stuList; }
};

// ========== 测试用main（对接时替换成队友主菜单） ==========
void createTestFile() {
    ofstream out("score.txt");
    out << "2023001 张三 计科1班 85 90 88\n";
    out << "2023002 李四 计科1班 75 80 78\n";
    out << "2023003 王五 计科1班 92 95 90\n";
    out << "2023004 赵六 计科1班 55 60 65\n";
    out.close();
}

int main() {
    createTestFile();

    CModule mod;
    mod.batchImportTXT("score.txt");

    int choice;
    while (true) {
        cout << "\n===== C模块测试菜单 =====" << endl;
        cout << "1.查成绩 2.查绩点排名 3.导个人成绩单 4.导班级备份" << endl;
        cout << "5.批量导入 6.批量报表导出 7.消息列表 8.标记已读 0.退出" << endl;
        cin >> choice;
        if (choice == 0) break;

        if (choice == 1) {
            string id; cin >> id; mod.queryScore(id);
        }
        else if (choice == 2) {
            string id; cin >> id; mod.queryStats(id);
        }
        else if (choice == 3) {
            string id; int c; cout << "学号 范围(0全科/1数学/2英语/3C++)：";
            cin >> id >> c; mod.exportPersonalTXT(id, c);
        }
        else if (choice == 4) {
            string cls; cout << "班级："; cin >> cls;
            mod.exportClassBackup(cls);
        }
        else if (choice == 5) {
            string f; cout << "TXT文件名："; cin >> f;
            mod.batchImportTXT(f);
        }
        else if (choice == 6) {
            mod.batchExportReport();
        }
        else if (choice == 7) {
            mod.showMessages();
        }
        else if (choice == 8) {
            int idx; cout << "序号(0全部已读)："; cin >> idx;
            if (idx == 0) mod.markAllMessagesRead(); else mod.markMessageRead(idx);
        }
    }
    return 0;
}