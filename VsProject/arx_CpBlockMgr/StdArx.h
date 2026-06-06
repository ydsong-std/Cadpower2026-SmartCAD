//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__C541D7B9_8A90_49B4_AECD_7E57BAD63C10__INCLUDED_)
#define AFX_STDARX_H__C541D7B9_8A90_49B4_AECD_7E57BAD63C10__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbsymtb.h"          // symboltables
#include "dbents.h"           // block reference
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

extern "C" {
//{{AFX_ARX_FUNC
void BlockMgr();
void CpBlockInsert();
void ModifyAttribute();
void ModifyBlockText();
void EraseAttribute();
void BlockModify();
void BlockExplodeModify();
//}}AFX_ARX_FUNC
}

void CpButtonPickFrom();
void CpButtonPickTo();
void CpButtonSelBR();
void CpButtonPick3();
void CpButtonDrawTable();

// TODO: Here you can add your own includes / declarations
#include "Migrtion.h"

#endif 
