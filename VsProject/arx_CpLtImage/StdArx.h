//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__A62092E6_F885_44E3_9F95_2267EBEB0D56__INCLUDED_)
#define AFX_STDARX_H__A62092E6_F885_44E3_9F95_2267EBEB0D56__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "imgdef.h"          // raster image definition
#include "imgent.h"          // raster entities
#include "imgvars.h"         // raster variables
#include "geassign.h"         // AcGe convert macros
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS
//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;

extern void AttachImage();
extern void DetachImage();

extern bool CheckFunction();

extern void ApCmdGradientImage();
extern void ApCmdShadeImage();
extern void ApCmdModifyGradientImage();
extern void ApCmdModifyShadeImage();
extern void ApCmdHideObject();
extern void ApCmdShowObject();
// TODO: Here you can add your own includes / declarations
#endif 
