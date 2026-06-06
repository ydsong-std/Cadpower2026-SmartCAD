//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__9FD9D17E_1943_4DDD_858F_CFE7C1727415__INCLUDED_)
#define AFX_STDARX_H__9FD9D17E_1943_4DDD_858F_CFE7C1727415__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbsymtb.h"          // symboltables
#include "dbents.h"           // block reference
#include "dbidmap.h"          // ID mapping
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS
//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;

extern "C" {
//{{AFX_ARX_FUNC
void DDSTART();
void StartingUp();
//}}AFX_ARX_FUNC
void CpSendMail();
}

// TODO: Here you can add your own includes / declarations
#include "migrtion.h"

#endif 
