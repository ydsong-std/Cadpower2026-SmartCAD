// made by lado

#include "StdAfx.h"
#include "ResentFileFunc.h"

//#include "ProfileFunc.h"
//#include "CpVersion.h"


#define	RESENTFILE	_T("WorkPanel.ini")   

static CStringList g_lstResentFiles;

// trailing back slash...
bool GetMyPath(TCHAR * strPath)   
{
	TCHAR strFileName[_MAX_PATH];   
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return false;
	// DLL에서 INSTANCE Handle과 MODULE Handle은 동일하다.

	TCHAR Drive[_MAX_DRIVE];   
	TCHAR Path[_MAX_PATH];  
	TCHAR Filename[_MAX_FNAME];  
	TCHAR Ext[_MAX_EXT];  
	_tsplitpath(strFileName, Drive, Path, Filename, Ext);  

	_tcscpy(strPath, Drive);  
	_tcscat(strPath, Path);  
	return true;
}

bool RegResentFile(const TCHAR* pszFileName)  
{
	if (_tcsstr(pszFileName, _T("\\")) == NULL) return false;                   

	POSITION pos = g_lstResentFiles.GetHeadPosition();
	while (pos) {
		POSITION oldPos = pos;
		if (_tcsicmp(pszFileName, g_lstResentFiles.GetNext(pos)) == 0)  
			g_lstResentFiles.RemoveAt(oldPos);
	}

	g_lstResentFiles.AddHead(pszFileName);

	return true;
}

bool GetResentFile(CStringList& lstFiles)
{
	lstFiles.RemoveAll();

	lstFiles.AddTail(&g_lstResentFiles);

	return true;
}

bool LoadResentFile()
{
	g_lstResentFiles.RemoveAll();

	TCHAR szPath[_MAX_PATH];  
	//GetMyPath(szPath);
	_tcscpy(szPath, acpxDataLocation(8) + _T("\\"));  
	_tcscat(szPath, RESENTFILE);  

	int nCount;
	_LoadPro(_T("RecentFiles"), _T("count"), nCount, 0, szPath); 

	TCHAR key[8], buf[_MAX_PATH];  
	for (int i=0; i<nCount && i<30; i++) {
		_stprintf(key, _T("data%d"), i+1);   
		_LoadPro(_T("RecentFiles"), key, buf, _T(""), szPath);   
		if (_tcslen(buf)>0) g_lstResentFiles.AddTail(buf);    
	}  

	return true;
}

bool SaveResentFile()
{
	int nCount = g_lstResentFiles.GetCount();
	if (nCount < 1) return false;

	TCHAR szPath[_MAX_PATH]; 
	//GetMyPath(szPath);
	_tcscpy(szPath, acpxDataLocation(8) + _T("\\")); 
	_tcscat(szPath, RESENTFILE); 

	_SavePro(_T("RecentFiles"), _T("count"), nCount>30 ? 30 : nCount, szPath); 

	int i=0;
	TCHAR key[8]; 
	POSITION pos = g_lstResentFiles.GetHeadPosition();
	while (pos && i<30) {
		_stprintf(key, _T("data%d"), i+1); 
		CString temp = g_lstResentFiles.GetNext(pos); 
		_SavePro(_T("RecentFiles"), key, temp, szPath);
		i++;
	}

	return true;
}
