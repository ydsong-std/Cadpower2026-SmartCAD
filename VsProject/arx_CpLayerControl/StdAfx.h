// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__A2C6DD48_4406_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_STDAFX_H__A2C6DD48_4406_11D2_8DD1_0000C05171EC__INCLUDED_

#if defined( _DEBUG) && !defined(DEBUG_AUTOCAD)
    #define _DEBUG_WAS_DEFINED
    #undef _DEBUG
#endif

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC OLE automation classes
#endif // _AFX_NO_OLE_SUPPORT

#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <vfw.h> 

#include <afxdlgs.h>


#include "../StdProjectArx.h"	//-- by iknow... 2006.5.4 --//


//-- by iknow... 2007.4.20 --// x64 Migration... dao °È¾î³»±â
#include "../CRecordset4Gfx.h"



// Turn on the _DEBUG symbol if it was defined, before including
// non-MFC header files.
//
//#include "gepnt3d.h"
//#include "adslib.h"
//#include "acdb.h" 
//#include "geassign.h"
//#include "adeskabb.h"
//#include "rxmfcapi.h"
////#include "dbmain.h"
//#include "rxobject.h"
//#include "dbid.h"
//#include "dbsymtb.h"
//#include "dbents.h"
//#include "aced.h"
//
//#include "migrtion.h"
//#include "dbapserv.h"
//#include "acedads.h"


//-- by iknow... 2006.5.15 --//
//#include "../lib_ComFiles/XHeaderCtrl.h"
//#include "../lib_ComFiles/XListCtrl.h"
//#include "../lib_ComFiles/XComboList.h"


#include "resource.h"

extern void InitMFC();
extern void EndMFC();

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

#ifdef _DEBUG_WAS_DEFINED
    #define _DEBUG
    #undef _DEBUG_WAS_DEFINED
#endif

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__A2C6DD48_4406_11D2_8DD1_0000C05171EC__INCLUDED_)
