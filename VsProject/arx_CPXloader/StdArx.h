//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__EC7330C7_3CD3_44BE_BE81_82D27B68B080__INCLUDED_)
#define AFX_STDARX_H__EC7330C7_3CD3_44BE_BE81_82D27B68B080__INCLUDED_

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
extern AsdkDataManager<CDocData> DocVars;
//{{AFX_ARX_FUNC
//}}AFX_ARX_FUNC

void CmdList();

void LoadArx();
void LoadArxNoDlg();

void LoadArx2();
void LoadArx2NoDlg();

bool CpxLoadList();

// TODO: Here you can add your own includes / declarations
#endif 
