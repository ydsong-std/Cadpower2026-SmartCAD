// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__60BCA6B3_A0D7_4BD2_B54A_EF6757096FC6__INCLUDED_)
#define AFX_STDAFX_H__60BCA6B3_A0D7_4BD2_B54A_EF6757096FC6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT



//-- by iknow... 2004.12.13 --//	refactoring...
//
// 'DEBUG workaround' below prevents the MFC or ATL #include-s 
// from pulling in "afx.h" that would force the debug CRT through
// #pragma-s.
#if defined(_DEBUG) && !defined(_FULLDEBUG_)
#define _DEBUG_WAS_DEFINED
#undef _DEBUG
#pragma message ("     Compiling MFC header files in release mode.")
#endif


//-- by iknow... 2006.4.26 --//
#include "../StdProject.h"


//#include "../lib_Version/RegIO.h"
//#include "../lib_Version/CpAcInfo.h"
//#include "../lib_Version/CpVersion.h"



//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__60BCA6B3_A0D7_4BD2_B54A_EF6757096FC6__INCLUDED_)
