//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__BBC333EA_9CA8_4354_B0D5_C19EED18ADF6__INCLUDED_)
#define AFX_STDARX_H__BBC333EA_9CA8_4354_B0D5_C19EED18ADF6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
#include "dbsymtb.h"          // symboltables
#include "geassign.h"         // AcGe convert macros
#include "gemat3d.h"          // AcGeMatrix3d
//}}AFX_ARX_INC_SELECTED

//{{AFX_ARX_INC_OTHERS
//}}AFX_ARX_INC_OTHERS

//#include "AdskDMgr.h"         // Utility class for document data
//#include "docdata.h"          // Your document specific data
// Declare it as an extern here so that it
// becomes available in all modules
//extern AsdkDataManager<CDocData> DocVars;

extern HINSTANCE _hdllInstance ;


//
//#include "dbapserv.h"
//#include "adslib.h"
//#include "adsdlg.h"
//#include "aced.h"
//#include "dbsymtb.h"
//#include "dbents.h"
//#include "dbpl.h"
//#include "dbHatch.h"
//#include "dbelipse.h"
//#include "dbspline.h"
//#include "geassign.h"
//#include "rxmfcapi.h"
//#include "imgdef.h"
//#include "imgent.h"
//#include "AcExtensionModule.h"
//#include "migrtion.h"
//#include "swLock.h"
//#include "CpVersion.h"
//#include "isActiveCmd.h"
//#include "ProfileFunc.h"



//extern void set_var_int(char *var, int value);
//extern BOOL VarSetShort(char *sym,short s);
//extern BOOL VarGetShort(char *sym, int &s);

extern "C" {
//{{AFX_ARX_FUNC
void RelPoint();
void PickMid();
void RotateCopy();
void OffsetMove();
void RefScaleChange();
void ScaleChange();
void OverturnCopy();
void LineToPline();
void AllErase();
//}}AFX_ARX_FUNC

void ColorExceptOff();
void ColorSelectOff();
void ColorSelectOn();
void ColorErase();
void LayerErase();
void BlockErase();
void BlockCount();
void BlockChange();
void MultiBreak();
void MultiBreak2();
void MultiCopy();
void MultiBlockInsert();
void MultiMove();
void MultiOffset();
void MultiStretch();
void MultiTrim();
void MultiFillet();
void MultiExtend();
void MultiStretch2();

void LayerCopy();
void LayerMove();

void Hatch2Boundary();
void HatchTrim();

void ChamferCorner();

void MultiBreakOne();
void MultiBreakOne2();

}

// TODO: Here you can add your own includes / declarations
#include "ChangeFunc.h"
//#include "AcSelection.h"
#include "DivideMeasureOffset.h"
#include "ElevationRemove.h"
#include "InsBaseRotateScale.h"
#include "DeleteLayerFilter.h"

#endif 
