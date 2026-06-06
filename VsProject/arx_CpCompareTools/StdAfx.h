// StdAfx.h : include file for standard system include files,
//      or project specific include files that are used frequently,
//      but are changed infrequently

#if !defined(AFX_STDAFX_H__98707D76_E05C_4732_8954_5145B74203F2__INCLUDED_)
#define AFX_STDAFX_H__98707D76_E05C_4732_8954_5145B74203F2__INCLUDED_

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

#include "resource.h"


//
//// AutoCAD MFC Extensions:
//#include "adui.h"
//#include "acui.h"
//#include "acuiComboBox.h"
//#include "acuiDialog.h"
//
//// RX Includes
//#include "acdb.h"               // acdb definitions
//#include "rxregsvc.h"           // ARX linker
//#include "dbapserv.h"           // Host application services
//#include "aced.h"               // aced stuff
//#include "adslib.h"             // RXADS definitions
//#include "acdocman.h"           // MDI document manager
//#include "rxmfcapi.h"           // ObjectARX MFC support
//#include "AcExtensionModule.h"  // Utility class for extension dlls
//#include "geassign.h"
//#include "dbsymtb.h"
//#include "dbents.h"
//#include "dbpl.h"
//#include "dbelipse.h"
//#include "dbsol3d.h"
//#include "dblead.h"
//#include "acutmem.h"


#include "afxtempl.h" // for CList

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#ifdef _DEBUG_WAS_DEFINED
#define _DEBUG
#undef _DEBUG_WAS_DEFINED
#endif


extern HINSTANCE _hdllInstance ;
#include "rxdebug.h"


// Define Global Variable
//extern CString g_donutLayerName;
//extern double g_donutInside;
//extern double g_donutOutside;
//extern double g_donutTxtHeight;

#include "CpDbObject.h"		//-- by iknow... 2004.08.19 --//
#include "CpObjPtrList.h"



#endif // !defined(AFX_STDAFX_H__98707D76_E05C_4732_8954_5145B74203F2__INCLUDED)
