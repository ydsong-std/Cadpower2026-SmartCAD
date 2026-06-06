#include "stdafx.h"
#include "TimeLock.h"

//윤년 체크 함수
int isLeapYear(int year)
{
	if(year % 400 == 0)
		return(1);
	else if(year % 100 == 0)
		return(0);
	else if(year % 4 == 0)
		return(1);
	else
		return(0);
}

//해당 년월일의 마지막 일자 체크 함수
int getLastDay(int year, int month)
{
	if(month == 2)
	{
		if(isLeapYear(year))
			return(29);
		else
			return(28);
	}
	else if(month == 4 || month == 6 ||
			month == 9 || month == 11)
		return(30);
	else
		return(31);
}

//경과 일수 계산 함수
long getPassDay(int year, int month, int day, int startYear)
{
	long passed_day;
	int i;

	passed_day = day;
	for(i=startYear; i < year; i++)
		if(isLeapYear(i))
			passed_day += 366;
		else
			passed_day += 365;
	for(i=1;i<month;i++)
		passed_day += getLastDay(year, i);

	return(passed_day);
}

//리부팅 함수
void warmBoot(void)
{
	unsigned far *pBootFlag = (unsigned far *)0x00400072;
	void (far *pReboot) (void);

	*pBootFlag = 0x1234;

	pReboot = (void(far *)(void))0xffff0000;
	(*pReboot)();
}

//경과 일수 체크 함수
BOOL TimeCheck(void)
{
	/*struct tm *newtime;
    long ltime, sys_passday, chk_passday;
	int sys_year, sys_month, sys_day;

	//시스템 일자 경과 일수 체크
    time( &ltime );
	newtime = gmtime(&ltime);

	sys_month = newtime->tm_mon;
	sys_day =  newtime->tm_mday;
	sys_year = newtime->tm_year;

	sys_passday = getPassDay(sys_year, sys_month, sys_day, 1998);

	//사용 경과 일수 체크
	chk_passday = 290 - sys_passday; 
	if(chk_passday <= 0) 
	{
		warmBoot();
		return(FALSE);
	}*/
	return(TRUE); 
}