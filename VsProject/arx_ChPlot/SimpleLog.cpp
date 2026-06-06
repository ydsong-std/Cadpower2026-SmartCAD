#include "stdafx.h"
#include <winbase.h>
#include "SimpleLog.h"


#define MAX_LINE_NUM	4096
#define LOG_FILE_NAME	_T("powrplot.log")

static TCHAR LogFilePath[MAX_PATH] = {0};

///////////////////////////////////////////////////////////////////////////////////////


void SET_SIMPLE_LOG(LPCTSTR logFilePath)
{
	if(!logFilePath || _tcslen(logFilePath)==0)
	{
		::GetModuleFileName(0, LogFilePath, sizeof LogFilePath / sizeof *LogFilePath);
		TCHAR* pDest = _tcsrchr(LogFilePath, _T('\\'));  // Unicode 2006.05	
		LogFilePath[pDest - LogFilePath + 1] = _T('\0');  // Unicode 2006.05	
		_tcscat(LogFilePath, LOG_FILE_NAME);
	}
	else
		_tcscpy(LogFilePath, logFilePath);	
}

void INIT_SIMPLE_LOG()
{
	FILE* pFile = _tfopen(LogFilePath, _T("w"));
	if ( pFile )	fclose(pFile);
}

void SHOW_SIMPLE_LOG()
{
	TCHAR szParam[MAX_PATH] = {0};
	_stprintf(szParam, _T("\"%s\""), LogFilePath);  // Unicode 2006.05	
	::ShellExecute(NULL, NULL, _T("notepad.exe"), szParam, NULL, SW_SHOWNORMAL);  // Unicode 2006.05	
}

void SIMPLE_LOG(LPCTSTR pszFormat, ...) 
{
	if (pszFormat==NULL)	return;

	TCHAR sz[512] = _T("\0");
	va_list argList;
	va_start(argList, pszFormat);
	_vstprintf(sz, pszFormat, argList);
	va_end(argList);

	TCHAR szLine[1024] = _T("\0");
	SYSTEMTIME	time;
	::GetLocalTime(&time);

	//_stprintf(szLine, _T("%04d/%02d/%02d %02d:%02d:%02d:%03d  %s\n"), 
	//	time.wYear, time.wMonth, time.wDay,
	//	time.wHour, time.wMinute, time.wSecond, time.wMilliseconds,
	//	sz);
	_stprintf(szLine, _T("%04d/%02d/%02d %02d:%02d:%02d  %s\n"), 
		time.wYear, time.wMonth, time.wDay,
		time.wHour, time.wMinute, time.wSecond,
		sz);

	if(!LogFilePath || _tcslen(LogFilePath)==0)		SET_SIMPLE_LOG(NULL);

	bool bRename = false;
	FILE* pFile = _tfopen(LogFilePath, _T("a+t"));
	if ( pFile )
	{
		_ftprintf(pFile, szLine);
		if (ftell(pFile) > MAX_LINE_NUM)
			bRename = true;
		fclose(pFile);
	}
	if (bRename) 
	{
		TCHAR tmp[MAX_PATH] = _T("\0");
		_tcscpy(tmp, LogFilePath);
		_tcscat(tmp, _T(".bak"));
		_trename(LogFilePath, tmp);
	}
	return;
}
