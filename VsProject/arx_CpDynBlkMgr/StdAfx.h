// StdAfx.h : include file for standard system include files,
//      or project specific include files that are used frequently,
//      but are changed infrequently

#if !defined(AFX_STDAFX_H__4F5BB017_C177_461B_9784_6A0602702516__INCLUDED_)
#define AFX_STDAFX_H__4F5BB017_C177_461B_9784_6A0602702516__INCLUDED_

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

// 16.2 부터의 추가 기능이므로 별도 처리...
#include "dbdynblk.h"
// Additional directory...
//$(OARX2K6)\Inc;$(MSVC7)\Include;$(MSVC7)\ATLMFC\Include;$(MSVC7)\PlatformSDK\Include
//$(OARX2K6)\Lib;$(MSVC7)\Lib;$(MSVC7)\ATLMFC\Lib;$(MSVC7)\PlatformSDK\Lib


#include "../LibPropTreeLibrary.h"



//#include "ads.h"
//#include "adslib.h"
//#include "dbmain.h"
//#include "dbidar.h"
//#include "acutads.h"
//#include "acedads.h"
//#include "dbdynblk.h"

#define XPI				3.141592653589793238462643383279502884197169399375105820974944
#define XDTR(d)			(XPI/180.0)*d
#define XRTD(r)			(180.0/XPI)*r


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.


#endif // !defined(AFX_STDAFX_H__4F5BB017_C177_461B_9784_6A0602702516__INCLUDED)
