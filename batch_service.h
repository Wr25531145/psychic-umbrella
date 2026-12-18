#ifndef BATCH_SERVICE_H
#define BATCH_SERVICE_H

// 批量数据处理模块接口（实现见 batch_service.cpp）
// 需求对应：(二)6 排名表 / 统计表 TXT 导出、(四)1 批量解析 TXT 导入成绩 + 批量报表导出

#include <string>
#include "user.h"

// —— 报表写入（TXT）：教师单班导出与管理员批量导出共用 ——
bool writeClassScoreReport(const std::string& className, const std::string& fileName);
bool writeClassRankReport(const std::string& className, const std::string& fileName, bool ascending);
bool writeClassStatsReport(const std::string& className, const std::string& fileName);

// —— 批量数据导入导出（op 为当前操作人）——
// 批量解析 TXT 导入成绩：教师只能导入本班，管理员可导入全部
void batchImportScores(const User& op);
// 批量报表导出：教师导出本班，管理员导出全部班级，输出到 reports/ 目录
void batchExportReports(const User& op);

#endif