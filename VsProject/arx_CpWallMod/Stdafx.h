// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__21090108_CE9A_11D3_BD73_004845807D0F__INCLUDED_)
#define AFX_STDAFX_H__21090108_CE9A_11D3_BD73_004845807D0F__INCLUDED_


//-- by iknow... 2004.12.13 --//	refactoring...
//#if defined( _DEBUG) && !defined(DEBUG_THIS_APP_ONLY)
//    #define DEBUG_THIS_APP_ONLY
//    #undef _DEBUG
//#endif                             
//#include <afxwin.h>         // MFC core and standard components
//#include <afxcmn.h>			// MFC support for Windows Common Controls

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma warning(disable: 4786)
//#pragma warning(disable: 4098)

#define STRICT
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif

// 'DEBUG workaround' below prevents the MFC or ATL #include-s 
// from pulling in "afx.h" that would force the debug CRT through
// #pragma-s.
#if defined(_DEBUG) && !defined(_FULLDEBUG_)
#define _DEBUG_WAS_DEFINED
#undef _DEBUG
#pragma message ("     Compiling MFC header files in release mode.")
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

//#include "migrtion.h"
//#include "dbapserv.h"
//#include "acedads.h"


// Turn on the _DEBUG symbol if it was defined, before including
// non-MFC header files.
//
#ifdef DEBUG_THIS_APP_ONLY
    #define _DEBUG
    #undef DEBUG_THIS_APP_ONLY
#endif


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__21090108_CE9A_11D3_BD73_004845807D0F__INCLUDED_)
