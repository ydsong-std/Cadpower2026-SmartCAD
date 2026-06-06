//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "CpProject.h"
#include "CpCompareMain.h"

#include "DlgCompSelect.h"



CpProject mainProject;

// This is command 'DIALOG'
void Dialog()
{
	// TODO: Implement the command
	int result = mainProject.Dialog();
}
/*
// This is command 'COMPARE'
void Compare()
{
	// TODO: Implement the command
	int result = mainProject.Compare();
}
*/
// This is command 'EATC'
void RunEATC()
{
	// TODO: Implement the command
	//acutPrintf("\nEATC Compare is now starting!!");
	int result = mainProject.Run();
	//acutPrintf("\nEATC Compare ends successfully!!");
}

// This is command 'CPCOMPARE'
void Compare()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> CP 도면 비교..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

//-- by iknow... 2008.4.14 --// 외부 명령으로 개선..

	//CpCompareMain lado;
	//int result = lado.Run();
	//ads_command(RTSTR, _T("textscr"), RTNONE);
}

