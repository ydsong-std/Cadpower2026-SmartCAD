#if !defined(AFX_STDAFX_H_WALL_ARX_)
#define AFX_STDAFX_H_WALL_ARX_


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



#include "../StdProjectArx.h"	//-- by iknow... 2006.5.4 --//


//
//#include "migrtion.h"
//#include "dbapserv.h"
//#include "acedads.h"
//
//#include "aced.h"
//#include "gepnt3d.h"
//#include "gevec3d.h"

#include "resource.h"


#endif // !defined(AFX_STDAFX_H_WALL_ARX_)