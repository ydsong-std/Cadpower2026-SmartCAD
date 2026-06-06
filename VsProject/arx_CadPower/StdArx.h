//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__55B02323_323D_4965_9A6C_7D1C67C19C3C__INCLUDED_)
#define AFX_STDARX_H__55B02323_323D_4965_9A6C_7D1C67C19C3C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS
//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;
//{{AFX_ARX_FUNC
//}}AFX_ARX_FUNC
void CmdList();
void LoadArx();
void UnloadArx();
void LoadArxNdlg();

void LoadArx2();
void LoadArxNdlg2();


//-- by iknow... 2007.5.8 --// LT cpxloader.irx 로 이동..
//extern "C" __declspec(dllexport) 
//bool loadModule(LPCTSTR lpszFileName, bool printit, bool asCmd = false);
//
//extern "C" __declspec(dllexport) 
//bool loadModule2(LPCTSTR lpszFileName, bool printit, bool asCmd = false);


extern "C" __declspec(dllexport)
bool loadManageModule(LPCTSTR lpszFileName, bool printit = false);


void ChangeTitle();
void LoadList();
bool LoadList(const TCHAR* pszListFile);  
bool LoadLisp();

//-- by iknow... 2007.5.8 --// LT cpxloader.irx 로 이동..
//bool LoadListExtension();

static bool loadManagedDll(LPCTSTR lpszFileName, bool printit = false);
//bool LoadNetList();		//-- by iknow... 2005.8.23 --//
bool LoadNetList(const TCHAR* pszListFile);



// TODO: Here you can add your own includes / declarations
#endif 
