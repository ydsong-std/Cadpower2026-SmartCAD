//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"

bool StartUpProcess();
bool DDSTARTMain();

// This is command 'CPSTARTUP'
void StartingUp()
{
	// TODO: Implement the command
	StartUpProcess();
}

// This is command 'CPDDSTART'
void DDSTART()
{
	// TODO: Implement the command
	DDSTARTMain();
}

void CpSendMail()
{
	TCHAR buf[133];  
	if (ads_getstring(0, _T("\nInput Mail Address : "), buf) != RTNORM) return;  

	TCHAR* pszCmd = new TCHAR[_tcslen(buf)+8];  
	_stprintf(pszCmd, _T("mailto:%s"), buf);  
	::ShellExecute(NULL, NULL, pszCmd, NULL, NULL, SW_SHOWNORMAL);
	delete [] pszCmd;
}


