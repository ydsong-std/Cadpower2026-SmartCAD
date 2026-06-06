//
// StdArx.h : include file for ObjectARX/DBX include files
// this file is only included once by your stdafx.h

#if !defined(AFX_STDARX_H__73181697_095C_4180_8A55_D0788C46EE35__INCLUDED_)
#define AFX_STDARX_H__73181697_095C_4180_8A55_D0788C46EE35__INCLUDED_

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
//}}AFX_ARX_FUNC


// TODO: Here you can add your own includes / declarations


#include "dbents.h"
#include "dbsymtb.h"
#include "acgi.h"
#include "actrans.h"
#include "geassign.h"


#include "rxdebug.h"

#include "gs.h"				// GsPreview
#include "acgs.h"
#include "AcGsManager.h"

#include "Dlg_SelectItem.h"


#include "LeaderUiFunc.h"
#include "LeaderJig.h"

#include "CpAoLeaderDlg.h"
#include "CpAoLeaderMatchProperties.h"

#include "migrtion.h"



extern "C"	void LeaderDraw2();
extern "C"	void LeaderEdit();
extern "C"	void LeaderArrowMod();
extern "C"	void LeaderArrowAdd();
extern "C"	void LeaderArrowRem();

extern		void LeaderEdit(AcDbObjectId ledId);
extern		void LeaderArrowMod(AcDbObjectId ledId);
extern		void LeaderArrowAdd(AcDbObjectId ledId);
extern		void LeaderArrowRem(AcDbObjectId ledId);

extern		bool addArrow(AcDbObjectId ledId, AcGePoint3d pnt);
extern		bool removeArrow(AcDbObjectId ledId, AcGePoint3d pnt);
extern		bool removeArrowArray(AcDbObjectId ledId);



#endif 
