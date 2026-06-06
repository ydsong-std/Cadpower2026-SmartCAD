/////////////////////////////////////////////////////////////////////////////
//
//	FileRenameFunc.cpp - Implementation of CadPower File Rename function.
//		- made by iknow - 2002/12/16
//
/////////////////////////////////////////////////////////////////////////////


#include "stdafx.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "RegIO.h"
//#include "CVar.h"
//#include "CpVersion.h"
                                 
#include "FileRenameFunc.h"
                                 

#define	STR_MODULE_NAME		_T("Cp90Hatch") 
#define	TAG_APP_NUM			_T("AppCount") 
#define NUM_TARGET_FILE		3  
const TCHAR origin[NUM_TARGET_FILE][20] = {_T("CADPOWER.PAT"), _T("CADPISO.PAT"), _T("CADPOWER.SLB")}; 
const TCHAR target[NUM_TARGET_FILE][20] = {_T("ACAD.PAT"), _T("ACADISO.PAT"), _T("ACAD.SLB")}; 

static RegKey* gpRkey=NULL;
static TCHAR* gpCpPath=NULL; 
static CStringArray gArray;

bool InitProcess()
{
	//	키설정.
	HKEY hKey = HKEY_CURRENT_USER;
	CString RegPath = acpxProductKey()+ _T("\\") + STR_MODULE_NAME; 

	//-- by iknow... 2007.3.13 --// Open...FALSE for SetValue, else TRUE
	gpRkey = new RegKey((LPCTSTR)RegPath, hKey, FALSE); 
	if (!HKEY(*gpRkey))
	{
		AfxMessageBox(_T("\n <*ERROR*>레지스트리를 열지 못하였습니다! ")); 
		return false;
	}
	//	실행상태 체크
	HANDLE hMutex = NULL;
	hMutex = CreateMutex(NULL, TRUE, STR_MODULE_NAME);
	if (GetLastError()!=ERROR_ALREADY_EXISTS)	// 최초실행.
	{
		gpRkey->SetValue(TAG_APP_NUM, 1);
	}
	else
	{
		int appNum = (int)gpRkey->GetDword(TAG_APP_NUM);
		gpRkey->SetValue(TAG_APP_NUM, (DWORD)++appNum);
	}

	// 경로 저장.
	gpCpPath=_tcsdup(acpxLocation(4)); 

	TCHAR *prefix=NULL, *token=NULL, seps[]=_T(";"); 
	struct resbuf rb;
	ads_getvar(_T("ACADPREFIX"), &rb); 
	prefix=_tcsdup(rb.resval.rstring); 

	token = _tcstok(prefix, seps); 
	gArray.Add(token);
	while (token!=NULL)
	{		
      token = _tcstok(NULL, seps); 
	  if (token)
		  gArray.Add(token);
	}
	ads_free(prefix);
	ads_free(rb.resval.rstring);
	return true;
}

bool RenameFunc(LPCTSTR lpszPath, LPCTSTR lpszOld, LPCTSTR lpszNew)
{
	bool ok;
	TCHAR strOld[_MAX_PATH]=_T("\0"), strNew[_MAX_PATH]=_T("\0"); 
	_stprintf(strOld, _T("%s\\%s"), lpszPath, lpszOld); 
	_stprintf(strNew, _T("%s\\%s"), lpszPath, lpszNew); 
	TRY
	{
		CFile::Rename(strOld, strNew);
	}
	CATCH(CFileException, e)
	{
#ifdef _DEBUG
		ads_printf(_T("\n Error Code : %d\n From  :%s\n to  :%s\n"), e->m_cause, strOld, strNew); 
#endif
		ok = false;
	}
	END_CATCH
	return ok;	
}

void FileRename()
{
	if(!InitProcess())	return;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0;i<NUM_TARGET_FILE;i++)		// CP 파일 바꾸기.
		RenameFunc(gpCpPath, origin[i], target[i]);

	int len = gArray.GetSize();				// 찾기경로 파일 바꾸기.
	TCHAR buf[32]=_T("\0"), path[_MAX_PATH]=_T("\0");  
	for(i=0;i<len;i++)
	{
		_tcscpy(path, gArray.GetAt(i));  
		if (!_tcsicmp(gpCpPath, path))		// CP 경로는 건너뜀.       
			continue;  

		for (int i=0;i<NUM_TARGET_FILE;i++)
		{			
			_stprintf(buf, _T("%s.CPB"), target[i]);    
			RenameFunc(path, target[i], buf);
		}
	}
}

void FileRecover()
{
	int appNum = (int)gpRkey->GetDword(TAG_APP_NUM);
	gpRkey->SetValue(TAG_APP_NUM, (DWORD)--appNum);
	if (appNum>0)	return;	// 다른곳에서 사용중일때.

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0;i<NUM_TARGET_FILE;i++)		// CP 파일 바꾸기.
		RenameFunc(gpCpPath, target[i], origin[i]);

	int len = gArray.GetSize();				// 찾기경로 파일 바꾸기.
	TCHAR buf[32]=_T("\0"), path[_MAX_PATH]=_T("\0"); 
	for(i=0;i<len;i++)
	{
		_tcscpy(path, gArray.GetAt(i)); 
		if (!_tcsicmp(gpCpPath, path))		// CP 경로는 건너뜀.    
			continue;	
		
		for (int i=0;i<NUM_TARGET_FILE;i++)
		{			
			_stprintf(buf, _T("%s.CPB"), target[i]);  
			RenameFunc(path, buf, target[i]);
		}
	}

	if(gpCpPath)	free(gpCpPath);
	if(gpRkey)		delete gpRkey;
}
