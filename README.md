# 学生成绩管理系统（psychic-umbrella）

C++ 控制台版学生成绩管理系统，按角色（学生 / 教师 / 管理员）分菜单操作，数据以 `|` 分隔的文本文件保存在 `data/` 目录。

## 编译运行

Windows（MinGW / g++）：

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o main.exe main.cpp auth.cpp menu.cpp role.cpp storage.cpp logger.cpp user_service.cpp teacher_service.cpp admin_service.cpp notification.cpp batch_service.cpp
```

Linux / macOS：

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o main main.cpp auth.cpp menu.cpp role.cpp storage.cpp logger.cpp user_service.cpp teacher_service.cpp admin_service.cpp notification.cpp batch_service.cpp
```

## 演示账号

| 角色 | 账号 | 密码 |
|---|---|---|
| 管理员 | admin | admin123 |
| 教师 | teacher | teacher123 |
| 学生 | student | Student@123 |
| 访客（演示越权拦截） | guest | guest123 |

## 模块划分

| 文件 | 职责 | 主要负责人 |
|---|---|---|
| `main.cpp` | 程序入口、主菜单循环 | A |
| `auth.h/.cpp` | 登录认证、连续 5 次错误锁定、禁用账号拦截 | A（锁定策略 B） |
| `menu.h/.cpp` | 三种角色的菜单显示与分发、越权拦截 | A |
| `logger.h/.cpp` | 登录记录、操作日志 | A |
| `user_service.h/.cpp` | 个人信息、改密、密码强弱校验、学生查询/统计/导出 | A + C（强校验 B） |
| `admin_service.h/.cpp` | 管理员账号管理、数据管理、清理、备份、初始化密码 | A + B |
| `teacher_service.h/.cpp` | 教师端：学生管理、成绩录入修改、排名、统计、导出 | B（导出 C） |
| `notification.h/.cpp` | **新增**：消息通知（弹窗、历史、已读、超 30 条清理） | C |
| `batch_service.h/.cpp` | **新增**：TXT 批量导入成绩、批量报表导出、报表写入 | C |
| `storage.h/.cpp` | 数据文件读写（users / scores / classes / subjects） | 公共基础 |
| `role.h/.cpp`、`user.h`、`common.h` | 角色枚举、数据结构、公共小工具 | 公共基础 |

## 已补齐的功能

- **A**：管理员「禁用/启用账号」（`adminDisableAccount`，`User.disabled` 字段；被禁用账号登录时直接拒绝）。
- **B**：班级排名支持升序/降序选择；改密、新增账号、重置密码接入密码强弱校验（8~20 位，大写/小写/数字/特殊字符至少三类）；管理员「生成初始密码清单」（随机强密码，清单导出到 `initial_passwords.txt`）。
- **C**：导出班级排名表 `class_rank_<工号>.txt`、统计表 `class_stats_<工号>.txt`；批量 TXT 导入成绩（`batchImportScores`，逐行校验并汇总错误，成绩变动自动发通知）；批量报表导出（`batchExportReports`，输出到 `reports/`）；消息通知模块（`addNotification` / `notifyScoreUpdated` / `showUnreadPopup` / `noticeCenter`）。

## 批量导入成绩格式

每行一条：`学号|科目|分数`（也支持空格分隔），`#` 开头为注释，例如：

```
# 学号|科目|分数
S001|语文|88
S001|数学|92
```

找不到文件时会自动生成 `import_scores_template.txt` 模板。教师只能导入本班学生成绩，管理员可导入全部；分数超出 0~100、学号/科目不存在、不在本班等行会被跳过并在结尾列出原因。

## 数据文件

- `data/users.txt`：账号|密码|角色|姓名|编号|性别|年级|班级|联系方式|错误次数|锁定|禁用
- `data/scores.txt`：学号|科目|分数
- `data/classes.txt`、`data/subjects.txt`：班级、科目
- `data/login_record.txt`、`data/operation_log.txt`：登录记录、操作日志
- `data/notifications.txt`：账号|时间|内容|是否已读