//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h
// 14, 15 별도파일..


#if !defined(AFX_STDARX_H__103AADFF_A7C7_445A_9A82_9893C23BF539__INCLUDED_)
#define AFX_STDARX_H__103AADFF_A7C7_445A_9A82_9893C23BF539__INCLUDED_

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

//extern AsdkDataManager<CDocData> DocVars;		//-- by iknow... 2003.06.03 --//

//{{AFX_ARX_FUNC
//}}AFX_ARX_FUNC

// TODO: Here you can add your own includes / declarations



//-- by iknow... 2004.12.13 --//	refactoring...
//#include "dbsymtb.h"
//#include "dbents.h"
//#include "dbapserv.h"
//#include "dbidmap.h"
//#include "AcExtensionModule.h"
//#include "IsActiveCmd.h"
//#include "swlock.h"
//#include "migrtion.h"



//#define	_R14_	// ACAD R2000 부터는 제외.  ???//#define _OVER_ACAD14_

//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef _R15_
#ifndef _ACR14
#define	CTemporaryResourceOverride	CAcModuleResourceOverride
#endif



extern "C" void DimDlg();
extern "C" void DimSetup();
extern "C" void DimPointDraw();
extern "C" void DimPointDrawH();
extern "C" void DimPointDrawV();
extern "C" void DimPointDrawA();

extern "C" void DimWindowDraw();
extern "C" void DimWindowDrawH();
extern "C" void DimWindowDrawV();
extern "C" void DimWindowDrawA();

extern "C" void DimSubDraw();
extern "C" void DimSubDrawUp();
extern "C" void DimSubDrawDn();

extern "C" void DimLineDraw();
extern "C" void DimLineDrawManu();
extern "C" void DimLineDrawAuto();

extern "C" void DimEntityDraw();
extern "C" void DimEntityDrawH();
extern "C" void DimEntityDrawV();
extern "C" void DimEntityDrawA();

extern "C" void DimRadiusDraw();
extern "C" void DimAngularDraw();
extern "C" void DimArcDraw();

extern "C" void DimBlockChange();
extern "C" void DimDivide();
extern "C" void DimUnion();	
extern "C" void DimTextChange();
extern "C" void DimTextMove();
extern "C" void DimHome();
extern "C" void DimReset();
extern "C" void DimReset2();

extern "C" void DrawCenterLine();
extern "C" void ModuleDraw();
extern "C" void InsideMeasureDim();
extern "C" void BubbleDraw();


#endif 
