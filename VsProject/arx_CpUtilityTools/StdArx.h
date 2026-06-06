//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__25050AC2_F297_4811_A37D_9C958B432554__INCLUDED_)
#define AFX_STDARX_H__25050AC2_F297_4811_A37D_9C958B432554__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


//{{AFX_ARX_INC_SELECTED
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
//{{AFX_ARX_FUNC
extern "C" void AboutCP();	//-- by iknow... 2003.10.02 --//

extern "C" void AperturePickbox();
extern "C" void SnapUCSMode();
extern "C" void Zoom1();
extern "C" void Zoom2();
extern "C" void Zoom3();
extern "C" void Zoom4();
extern "C" void Zoom5();
extern "C" void ZoomX();

// from  CpmaBaseFunc...
extern "C" void ListBlockName();
extern "C" void ListEntityName();
extern "C" void ListLinetypeName();
extern "C" void ListTextStyle();
extern "C" void ListColorNumber();
extern "C" void LimitsUpdate();
//}}AFX_ARX_FUNC

extern bool CheckFunction();

extern void ListLayerName();
extern void DraworderUtility();
extern void DivideMeasurePost();
extern void TextNameChange();
extern void FileNameChange();

//-- by iknow... 2005.10.6 --// 추가기능.
extern void ExplodeByLayer();

// ryu code (2009.04.01) : 추가
extern void OsnapSet();
extern void OSNAP1();
extern void OSNAP2();
extern void OSNAP3();
extern void OSNAP4();
extern void OSNAP5();
extern void OSNAP6();
extern void OSNAP7();
extern void OSNAP8();
extern void OSNAP9();
extern void OSNAP0();

/*
// TODO: Here you can add your own includes / declarations
#include "accmd.h"	//added by iknow
#include "acdb.h"
#include "acdbabb.h"
#include "aced.h"
#include "acestext.h"
#include "acgi.h"
#include "acgiutil.h"
#include "acgs.h"
#include "actrans.h"
#include "adesk.h"
#include "adeskabb.h"
#include "ads.h"
#include "adscodes.h"
#include "adsdef.h"
#include "adsdlg.h"
#include "adslib.h"
#include "adsrxdef.h"
#include "appinfo.h"
#include "dbacis.h"
#include "dbaudita.h"
#include "dbbody.h"
#include "dbboiler.h"
#include "dbcfilrs.h"
#include "dbcurve.h"
#include "dbdate.h"
#include "dbdict.h"
#include "dbelipse.h"
#include "dbents.h"
#include "dbfcf.h"
#include "dbfiler.h"
#include "dbframe.h"
#include "dbgroup.h"
#include "dbhandle.h"
#include "dbhatch.h"
#include "dbid.h"
#include "dbidapps.h"
#include "dbidar.h"
#include "dbidmap.h"
#include "dbid_ops.h"
#include "dbimage.h"
#include "dbintar.h"
#include "dbjig.h"
#include "dblead.h"
#include "dbmain.h"
#include "dbmline.h"
#include "dbmstyle.h"
#include "dbmtext.h"
#include "dbole.h"
#include "dbpl.h"
#include "dbproxy.h"
#include "dbptrar.h"
#include "dbray.h"
#include "dbregion.h"
#include "dbsol3d.h"
#include "dbspline.h"
#include "dbsubeid.h"
#include "dbsymtb.h"
#include "dbxline.h"
#include "dbxrecrd.h"
#include "dbxutil.h"
#include "geassign.h"
#include "gept2dar.h"
 
*/


#include "migrtion.h"

#include "maarx.h"
//#include "IsActiveCmd.h"



#endif 







