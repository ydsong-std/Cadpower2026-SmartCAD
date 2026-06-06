#ifndef __LOCK_H__
#define __LOCK_H__

#include "time.h"

int isLeapYear(int year);
int getLastDay(int year, int month);
long getPassDay(int year, int month, int day, int startYear);
void warmBoot(void);
BOOL TimeCheck(void);

#endif