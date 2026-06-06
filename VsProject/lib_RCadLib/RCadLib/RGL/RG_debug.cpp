#include "stdafx.h"

void rg_wait(LPCTSTR smessage)
{
	CString smsg;
	smsg.Format(_T("\n%s"), smessage);

	AcGePoint3d pt;
	rg_getPoint(pt, smsg);
}

void rg_wait(LPTSTR sz,...)
{
	TCHAR ach[512] = {0};
    va_list args; 
    va_start(args, sz); 
    _vstprintf(ach, sz, args); /* Format the string */

	CString smsg;
	smsg.Format(_T("\n%s"), ach);

	AcGePoint3d pt;
	rg_getPoint(pt, smsg);
}