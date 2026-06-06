//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__EC7330C7_3CD3_44BE_BE81_82D27B68B080__INCLUDED_)
#define AFX_STDARX_H__EC7330C7_3CD3_44BE_BE81_82D27B68B080__INCLUDED_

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
void StdLayerManage();
void StdLayerChange();
void StdInspection();

void StdLayerMake();
void StdLayerEntity();
void StdLayerCurrent();

void ComPaletteCur();
void ComPaletteOff();
void ComPaletteFreez();
void ComPaletteLock();

void SignNameDwg();
void SignRoomName();
void SignSpread();
void SignWindow();
	
void DrawCloudeBox();
void ChangeFromSpLineToPLine();
void MultipleDistance();

void WorkHistoryPalette();
void SelectToolPalette();
void LayerMgrPalette();
void WorkPaletteMgr();

void InversSelection();

void UnitPlanDraw();

void test();
//--- JGKang 2012.2.29
void CreateStdSheet();
void ModifyStdSheet();

void DrawLandBorder();
void DrawRealLandBorder();
void DrawExceptedArea();
void DrawRoad();
void DrawCenterRoad();
void DrawArch();
void DrawCenterOutline();
void DrawOutline();
void DrawPublicArea();
void DrawDistToArch();
void DrawDistToLandBorder();
void DrawLandscapeArea();
void DrawFloorArea();

void CheckLandBorder();
void CheckRealLandArea();
void CheckExceptedArea();
void CheckRoad();
void CheckCenterRoad();
void CheckArch();
void CheckCenterOutline();
void CheckOutline();
void CheckPublicArea();
void CheckDistToArch();
void CheckDistToLandBorder();
void CheckLandscape();
void CheckFloorArea();

void RemoveAttribute();
void InspectLegalDWG();
void StdLegalityPalette();

//}}AFX_ARX_FUNC

// TODO: Here you can add your own includes / declarations
#endif 
