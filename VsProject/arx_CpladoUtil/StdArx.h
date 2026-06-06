//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__A564475C_59C8_45BF_9A71_F09FF3B5A7B6__INCLUDED_)
#define AFX_STDARX_H__A564475C_59C8_45BF_9A71_F09FF3B5A7B6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbents.h"           // arc
#include "dbelipse.h"         // ellipse
#include "dbpl.h"             // polyline
#include "geassign.h"         // AcGe convert macros
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS
//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data

#include "Migrtion.h"

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;
//{{AFX_ARX_FUNC
void CenterDraw();
void Offset2Side();
void Text2Script();
void Coord2Text();
void ColumnElevDraw();
void TileDraw();
void GroundSymbolDraw();
void RubbleSymbolDraw();
//}}AFX_ARX_FUNC



// TODO: Here you can add your own includes / declarations
#define PI  3.14159265358979323846


#endif 
