//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__3802D37A_26AE_4A5C_A268_19ECB9867D32__INCLUDED_)
#define AFX_STDARX_H__3802D37A_26AE_4A5C_A268_19ECB9867D32__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbsymtb.h"          // symboltables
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
void DataMgr();
//}}AFX_ARX_FUNC
}

// TODO: Here you can add your own includes / declarations
#include "migrtion.h"

#endif 
