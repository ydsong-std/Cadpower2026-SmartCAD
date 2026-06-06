// StdAfx.h : include file for standard system include files,
//      or project specific include files that are used frequently,
//      but are changed infrequently

#if !defined(AFX_STDAFX_H__E58150C3_5ADA_4619_92B9_79B2021CBFF0__INCLUDED_)
#define AFX_STDAFX_H__E58150C3_5ADA_4619_92B9_79B2021CBFF0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma warning(disable: 4786)

#define STRICT
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif

// 'DEBUG workaround' below prevents the MFC or ATL #include-s 
// from pulling in "afx.h" that would force the debug CRT through
// #pragma-s.
#if defined(_DEBUG)
#define _DEBUG_WAS_DEFINED
#undef _DEBUG
#endif

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT

#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>          // MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>         // MFC DAO database classes
#endif // _AFX_NO_DAO_SUPPORT

#include <afxdtctl.h>       // MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>         // MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT




#include "../StdProjectArx.h"	//-- by iknow... 2006.5.4 --//



// AutoCAD MFC Extensions:
//#include "adui.h"
//#include "acui.h"
//#include "acuiComboBox.h"
//#include "acuiDialog.h"
//#include "Resource.h"

#include "adslib.h"
#include "adsdlg.h"
#include "geassign.h"

//#include "AcadColorButton.h"
#include "BUBBLE.h"
//#include "CBButton.h"
//#include "COLORBTN.h"
#include "CommonFunc.h"
#include "CpDimensionFunc.h"
#include "DimBlk.h"
#include "DimMake.h"
#include "DimMod.h"
#include "DIMPLIST.h"
#include "DimstyleFunc.h"
#include "Drs.h"
#include "Ed.h"
#include "IconComboBox.h"
#include "IMD.h"
#include "ImportFunc.h"
#include "LayerComboBox.h"
#include "Ld.h"
#include "ListCtrlEX.h"
#include "PD.h"
//#include "postToDb.h"
#include "Sd.h"
//#include "SymbolTableCombo.h"
#include "textstyle.h"
#include "Wd.h"

#include "DrsDlg.h"
#include "DimMainDlg.h"
#include "ModuleSetupDlg.h"



//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#ifdef _DEBUG_WAS_DEFINED
#define _DEBUG
#undef _DEBUG_WAS_DEFINED
#endif

#include "stdarx.h"


#endif // !defined(AFX_STDAFX_H__E58150C3_5ADA_4619_92B9_79B2021CBFF0__INCLUDED)
