// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__9CBFAEE4_B0A3_4303_AAD1_701FDF8CEC7E__INCLUDED_)
#define AFX_STDAFX_H__9CBFAEE4_B0A3_4303_AAD1_701FDF8CEC7E__INCLUDED_


#if defined( _DEBUG) && !defined(DEBUG_AUTOCAD)
    #define _DEBUG_WAS_DEFINED
    #undef _DEBUG
#endif


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT


#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>			// MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>			// MFC DAO database classes
#endif // _AFX_NO_DAO_SUPPORT

#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


#include "../StdProjectArx.h"	//-- by iknow... 2006.5.4 --//



//#include "xac.h"	//-- by iknow... 2006.6.9 --// CommonArx의 xac.h 로 통합..

#include "CpDlgLib.h"	
#include "CpImageButton.h"

//#include "AcSlideButton.h"	//-- by iknow... 2006.6.9 --// Common의 SlideButton.h 로 통합..
//#include "CpListCtrlEx.h"
//#include "CpListCtrlEx2.h"

//#include "CpTabCtrl.h"	//-- by iknow... 2006.6.9 --// Common의 TabCtrlSS.h 로 통합..
//#include "CpTabPage.h"	//-- by iknow... 2006.6.9 --// Common의 TabPageSSL.h 로 통합..
#include "ComboLayer.h"
//#include "AcadColorButton.h"	//-- by iknow... 2006.5.15 --//
//#include "AcadColor.h"		//-- by iknow... 2004.12.13 --//	refactoring...
#include "CpBase.h"

//#include "CpRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..
//#include "CpTokenizer.h"		//-- by iknow... 2006.5.15 --//
//#include "CpOsmode.h"			//-- by iknow... 2006.5.15 --//

//#include "AcExtensionModule.h"



//-- by iknow... 2005.7.6 --//
extern bool CheckFunction();



#ifdef _DEBUG_WAS_DEFINED
    #define _DEBUG
    #undef _DEBUG_WAS_DEFINED
#endif


//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__9CBFAEE4_B0A3_4303_AAD1_701FDF8CEC7E__INCLUDED_)
