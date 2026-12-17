#ifndef TEACHER_SERVICE_H
#define TEACHER_SERVICE_H

#include "user.h"

void teacherListStudents(const User& teacher);
void teacherQueryStudent(const User& teacher);
void teacherEditStudent(const User& teacher);
void teacherInputScores(const User& teacher);
void teacherModifyScore(const User& teacher);
void teacherShowRank(const User& teacher);
void teacherShowDistribution(const User& teacher);
void teacherClassStats(const User& teacher);
void teacherExportClass(const User& teacher);

#endif
