#ifndef TEACHER_SERVICE_H
#define TEACHER_SERVICE_H

// 教师端业务接口（实现见 teacher_service.cpp）
// 所有函数都接收当前登录的老师 User，从而限定"只能操作本班"。

#include "user.h"

void teacherListStudents(const User& teacher);       // 查看本班学生
void teacherQueryStudent(const User& teacher);       // 查询学生
void teacherEditStudent(const User& teacher);        // 编辑学生信息
void teacherInputScores(const User& teacher);        // 成绩录入
void teacherModifyScore(const User& teacher);        // 修改成绩
void teacherShowRank(const User& teacher);           // 班级排名
void teacherShowDistribution(const User& teacher);   // 分数段可视化
void teacherClassStats(const User& teacher);         // 班级统计
void teacherExportClass(const User& teacher);        // 导出班级成绩单
void teacherExportRank(const User& teacher);         // 导出班级排名表（可选升序/降序）
void teacherExportStats(const User& teacher);        // 导出班级统计表

#endif
