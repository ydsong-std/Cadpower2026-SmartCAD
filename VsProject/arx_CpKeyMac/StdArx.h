//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__95175E7E_2672_4057_87B3_3ECA84BEE4D3__INCLUDED_)
#define AFX_STDARX_H__95175E7E_2672_4057_87B3_3ECA84BEE4D3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS
//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data

// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;
//{{AFX_ARX_FUNC

void STRETCH_CROSSING();

void ARRAY_RECT();
void ARRAY_POLAR();

void OSNAP_NONE();
void OSNAP_END();
void OSNAP_MID();
void OSNAP_INT();
void OSNAP_PER_INT();
void OSNAP_END_INT();

void VIEW_SAVE();
void VIEW_RESTORE();

void ZOOM_ALL();
void ZOOM_DYNAMIC();
void ZOOM_EXTENTS();
void ZOOM_WINDOW();
void ZOOM_PREVIOUS();

//-- by iknow... 2004.07.28 --//
// TextTools 로 확장 이전..
//void DansunText();
//void BoksunText();
//void BatangText();
//void DodumText();
//void GulimText();

//}}AFX_ARX_FUNC

// TODO: Here you can add your own includes / declarations
#endif 
