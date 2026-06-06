//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__4907EDE0_3BE1_4347_AE97_73F72A5D8EB3__INCLUDED_)
#define AFX_STDARX_H__4907EDE0_3BE1_4347_AE97_73F72A5D8EB3__INCLUDED_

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
void PowerPlot();
void SetPlotView();
void PpConfig();
void PpDeleteFilter();
void PpDeleteGhost();
void PpDeleteGroup();
void PpPurge();
void PpInitUcs();
void PpHelp();
void AboutPP();



//}}AFX_ARX_FUNC

// TODO: Here you can add your own includes / declarations

extern Acad::ErrorStatus dbZoomExtents(AcDbDatabase* pDb);
extern Acad::ErrorStatus purgeDatabase(AcDbDatabase* pDb);
extern Acad::ErrorStatus makeDrawingPreview(AcDbDatabase* pDb);
extern Acad::ErrorStatus InitEntityUcs(AcDbDatabase* pDb);
extern Acad::ErrorStatus deleteGhostEntity(AcDbDatabase* pDb);
extern Acad::ErrorStatus deleteEmptyGroup(AcDbDatabase* pDb);

extern Acad::ErrorStatus deleteLayerFilter(AcDbDatabase* pDb, long* lpCount = NULL);	// 레이어 필터 삭제

extern Acad::ErrorStatus convertFormat(AcDbDatabase* pDb, LPCTSTR lpszSrc, LPTSTR szOut, AcApDocument::SaveFormat kFormat);
//extern Acad::ErrorStatus convertFormat(AcDbDatabase* pDb, LPCTSTR lpszSrc, CString& rStrOut, AcApDocument::SaveFormat kFormat);


#endif 
