//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__9A9EE847_CB09_4919_BBA9_EF392B186404__INCLUDED_)
#define AFX_STDARX_H__9A9EE847_CB09_4919_BBA9_EF392B186404__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//#include "rDocManagerReactor.h"
//#include "rDatabaseReactor.h"
//#include "rTransactionReactor.h"
//#include "rLongTransactionReactor.h"
#include "rEditorReactor.h"
//#include "rInputContextReactor.h"
//}}AFX_ARX_INC_OTHERS
#include "AdskDMgr.h"         // Utility class for document data
#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;
extern AsdkDataManager<CDocData>* g_pDocVars; // modified by lado

extern "C" {
//{{AFX_ARX_FUNC
void MDITab();
void CloseAllDocs();
//}}AFX_ARX_FUNC
}

// TODO: Here you can add your own includes / declarations
#endif 
