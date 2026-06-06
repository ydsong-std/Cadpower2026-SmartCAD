//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__D0E14B83_E645_49BD_8D46_E7AEDD76A0DA__INCLUDED_)
#define AFX_STDARX_H__D0E14B83_E645_49BD_8D46_E7AEDD76A0DA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbsymtb.h"          // symboltables
#include "dbents.h"           // attribute definition
#include "dbxrecrd.h"         // XRecord class
#include "geassign.h"         // AcGe convert macros
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
#include "rDocManagerReactor.h"
//}}AFX_ARX_INC_OTHERS
//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;
//{{AFX_ARX_FUNC
extern "C" void RegBlock();
void CpPickSize();
void CpPickBasePt();
void CpInsertAtt();
//}}AFX_ARX_FUNC

// TODO: Here you can add your own includes / declarations
#include "migrtion.h"

#endif 
