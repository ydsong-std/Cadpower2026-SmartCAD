// StdAfx.h : include file for standard system include files,
//      or project specific include files that are used frequently,
//      but are changed infrequently

#if !defined(AFX_STDAFX_H__ED29B52F_6194_4A9D_91C9_D3D84B4ABC4E__INCLUDED_)
#define AFX_STDAFX_H__ED29B52F_6194_4A9D_91C9_D3D84B4ABC4E__INCLUDED_

#if _MSC_VER > 1000
//#pragma once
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


//// AutoCAD MFC Extensions:
//#include "adui.h"
//#include "acui.h"
//#include "acuiComboBox.h"
//#include "acuiDialog.h"
//
//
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


//-- by iknow... 2005.6.28 --//
#include "../StdProjectArx.h"
#include "../arx_CpAoLeader-dbx/CpUtFiler.h"
#include "../arx_CpAoLeader-dbx/CpAoLeader.h"


//-- by iknow... 2007.1.22 --//
// 컴파일러 버전에 따른 LIB 자동 링크...  R14, R15, R16 -> MBCS, R17 -> UNICODE
//////////////////////////////////////////////////////////////////////////

// define...
#define _AUTO_LINK_FILE "CpAoLeader.lib"
#define _AUTO_LINK_PATH "../../@Bin/Leader/"//#define _AUTO_LINK_PATH "../../arx_CpAoLeader-dbx/VC8/"

// make path...
#if defined(_WIN64)
#define _AUTO_LINK_PATH_SUFFIX0 "x64_"
#else
#define _AUTO_LINK_PATH_SUFFIX0 "Win32_"
#endif

#define _AUTO_LINK_PATH_SUFFIX1 "Release"

#if defined(_ACR15)
#define _AUTO_LINK_PATH_SUFFIX2 "_R15"
#elif defined(_ACR16)
#define _AUTO_LINK_PATH_SUFFIX2 "_R16"
#elif defined(_ACR17)
#define _AUTO_LINK_PATH_SUFFIX2 "_R17"
#elif defined(_ACR18)
#define _AUTO_LINK_PATH_SUFFIX2 "_R18"
#elif defined(_ACR19)
#define _AUTO_LINK_PATH_SUFFIX2 "_R19"
#elif defined(_ACR23)
#define _AUTO_LINK_PATH_SUFFIX2 "_R22"
#endif
#if defined(_MT) && defined(_DLL)
#define _AUTO_LINK_PATH_SUFFIX3 ""
#else
#define _AUTO_LINK_PATH_SUFFIX3 "_MT"
#endif

#define _AUTO_LINK_PATH_SUFFIX _AUTO_LINK_PATH_SUFFIX0 _AUTO_LINK_PATH_SUFFIX1 _AUTO_LINK_PATH_SUFFIX2 _AUTO_LINK_PATH_SUFFIX3
#define _AUTO_LINK_FULL_PATH _AUTO_LINK_PATH _AUTO_LINK_PATH_SUFFIX "/" _AUTO_LINK_FILE

// link..
#pragma message("Automatically include CpVersion library header & link with " _AUTO_LINK_FULL_PATH)
#pragma comment(lib, _AUTO_LINK_FULL_PATH)

// clean up...
#undef _AUTO_LINK_FILE
#undef _AUTO_LINK_FULL_PATH
#undef _AUTO_LINK_PATH
#undef _AUTO_LINK_PATH_SUFFIX
#undef _AUTO_LINK_PATH_SUFFIX0
#undef _AUTO_LINK_PATH_SUFFIX1
#undef _AUTO_LINK_PATH_SUFFIX2
#undef _AUTO_LINK_PATH_SUFFIX3

//////////////////////////////////////////////////////////////////////////


#include "stdarx.h"


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#ifdef _DEBUG_WAS_DEFINED
#define _DEBUG
#undef _DEBUG_WAS_DEFINED
#endif

extern HINSTANCE _hdllInstance ;


#ifdef _FULLDEBUG_
#pragma message ("Warning! You should better not run this application in a Standard AutoCAD release.")
#pragma message ("         Due to the memory managment constraints.")
#endif

// Include this here to speed up the compile times
#include "stdarx.h"

#endif // !defined(AFX_STDAFX_H__ED29B52F_6194_4A9D_91C9_D3D84B4ABC4E__INCLUDED)
