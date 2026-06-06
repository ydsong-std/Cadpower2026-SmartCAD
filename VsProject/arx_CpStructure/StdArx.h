//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__D6661263_8731_45CA_85B3_A82B30BF84CF__INCLUDED_)
#define AFX_STDARX_H__D6661263_8731_45CA_85B3_A82B30BF84CF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbsymtb.h"          // symboltables
#include "dbents.h"           // line
#include "geassign.h"         // AcGe convert macros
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
void FootListDraw();
void PileFootListDraw();
void ColumnListDraw();
void BeamGirderListDraw();
void SlabListDraw();
void WallListDraw();
void StairSymbolDraw();
void LevelDraw();
void FlatSlabDraw();
void HallDraw();
void RCStruct();
void RCStruct2();
void SlabLevelDraw();
void SymbolSelect();
//}}AFX_ARX_FUNC
}

// TODO: Here you can add your own includes / declarations
#include "Migrtion.h"

#endif 
