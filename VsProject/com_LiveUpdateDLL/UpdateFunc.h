// UpdateFunc.h : UpdateFunc DLL의 기본 헤더 파일입니다.
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// 주 기호입니다.




// Connect Server
CStringA GetServerUrl();	// 정식 사용자 체크 진행 및. 간단한 사용자 현황 파악
CString GetLastPatch(const CString& strUrl);
void DownloadFiles(HWND hWnd, LPCTSTR lpszURL, LPCTSTR lpszPath);
bool TransUserData();


// File process
void CalcFileSize(CString dir, ULONGLONG &size);
void CopyFiles(CString dir, CString target, CProgressCtrl* prog);
BOOL DeleteFolder(const CString &strFolder);

//bool XUnzip(LPCTSTR lpctZipDPNE, LPCTSTR lpctExtractDPNE);
//bool ProcessUnzip(LPCTSTR lpctZipDPNE, LPCTSTR lpctExtractDPNE);





// CUpdateFuncApp
// 이 클래스의 구현을 보려면 UpdateFunc.cpp를 참조하십시오.
//

class CUpdateFuncApp : public CWinApp
{
public:
	CUpdateFuncApp();

// 재정의
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
