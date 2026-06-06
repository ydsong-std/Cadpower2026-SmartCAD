// StdAfx.h : include file for standard system include files,
//      or project specific include files that are used frequently,
//      but are changed infrequently

#if !defined(AFX_STDAFX_H__8F7FA067_74E9_4FFC_81CF_61F79BF1B3B1__INCLUDED_)
#define AFX_STDAFX_H__8F7FA067_74E9_4FFC_81CF_61F79BF1B3B1__INCLUDED_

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

#include "../LibKcrxLibrary.h"




// AutoCAD MFC Extensions:
//#include "adui.h"
//#include "acui.h"
//#include "acuiComboBox.h"
//#include "acuiDialog.h"
//
//#include "accmd.h"
//#include "acdb.h"
//#include "acdbabb.h"
//#include "aced.h"
//#include "acestext.h"
//#include "acgi.h"
//#include "acgiutil.h"
//#include "actrans.h"
//#include "adesk.h"
//#include "adeskabb.h"
//#include "ads.h"
//#include "adscodes.h"
//#include "adsdef.h"
//#include "adsdlg.h"
//#include "adslib.h"
//#include "adsrxdef.h"
//#include "appinfo.h"
//
//#include "dbents.h"
//#include "dbsymtb.h"
//#include "geassign.h"
//
//#include "migrtion.h"

//
//
//
////{{AFX_INSERT_LOCATION}}
//// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
//
//#ifdef _DEBUG_WAS_DEFINED
//#define _DEBUG
//#undef _DEBUG_WAS_DEFINED
//#endif
//
//
//extern HINSTANCE _hdllInstance ;
//#include "rxdebug.h"
//// RX Includes
//#include "acdb.h"               // acdb definitions
//#include "rxregsvc.h"           // ARX linker
//#include "dbapserv.h"           // Host application services
//#include "aced.h"               // aced stuff
//#include "adslib.h"             // RXADS definitions
//#include "acdocman.h"           // MDI document manager
//#include "rxmfcapi.h"           // ObjectARX MFC support
//#include "AcExtensionModule.h"  // Utility class for extension dlls



#endif // !defined(AFX_STDAFX_H__8F7FA067_74E9_4FFC_81CF_61F79BF1B3B1__INCLUDED)
