//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__9C791803_D5CD_44A5_A545_E908A30CC0EB__INCLUDED_)
#define AFX_STDARX_H__9C791803_D5CD_44A5_A545_E908A30CC0EB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS
#include "AdskDMgr.h"         // Utility class for document data
#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;
extern AsdkDataManager<CDocData>* g_pDocVars; // modified by lado

//{{AFX_ARX_FUNC
void CpUtShowWorkPanel();
void CpUtWP2();
void CpUtWP();
//}}AFX_ARX_FUNC

extern "C" void WorkPanel(); // added by lado

//#include "CpAoMdiTab.h"
//extern CpAoMdiTab* gpDlgBar;
BOOL startDlg();
BOOL endDlg();
#include "CpAoWorkPanel.h"
extern CpAoWorkPanel* gpDlgBar;

typedef  AcArray<dtFile> FileArray;	//-- by iknow... 2004.08.19 --//
extern FileArray g_FileArray;

// TODO: Here you can add your own includes / declarations
#endif 
