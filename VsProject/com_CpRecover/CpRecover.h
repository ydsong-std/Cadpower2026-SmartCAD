// CpRecover.h : main header file for the CPRECOVER application
//

#if !defined(AFX_CPRECOVER_H__C74DCCA6_A96A_44CD_9AB4_5A30BEBB07A3__INCLUDED_)
#define AFX_CPRECOVER_H__C74DCCA6_A96A_44CD_9AB4_5A30BEBB07A3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH 
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverApp:
// See CpRecover.cpp for the implementation of this class
//

//struct MenuData
//{
//	CString acad; // AutoCAD가 설치된 Path
//	CString profile; // AutoCAD에 기본으로 잡히는 Support Path
//	CString serialNumber; // AutoCAD의 Serial Number
//	CString productName; // 해당 AutoCAD의 정확한 제품명
//	CString regPath; // 해당 AutoCAD의 Registry Path
//	int selection; // AutoCAD type 구분 (R14 - 1, R15 - 2, R16 - 3,...)
//	BOOL draw; // sort되었는지 안되었는지... - 사용 안함
//	HICON icon; // 연결시킬 icon의 handle
//};

class CCpRecoverApp : public CWinApp
{
public:
	CCpRecoverApp();

	//BOOL ProcCleanupSupportPath(const MenuData& menuData);
	//BOOL CleanupSupportPath(int nType, CString& strPath);
	//BOOL ResetProfile(const MenuData& menuData);
	//BOOL EnableCPLoad(int nType, CString regPath, BOOL bEnabled);
	//BOOL RenamePGP(CString acadpath, BOOL bRename = TRUE);
	//BOOL SetCpPGP(int selection, BOOL bSet = TRUE);
	//BOOL ProcCleanupMenuFile(int nType);
	//BOOL SearchNDelFile(LPCTSTR lpszDefaultPath, LPCTSTR lpszFile);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpRecoverApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCpRecoverApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPRECOVER_H__C74DCCA6_A96A_44CD_9AB4_5A30BEBB07A3__INCLUDED_)
