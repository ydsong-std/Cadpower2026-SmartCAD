// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__2B7C1815_FD8C_4F80_A9ED_C1515C9ACC3C__INCLUDED_)
#define AFX_STDAFX_H__2B7C1815_FD8C_4F80_A9ED_C1515C9ACC3C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


#include "../StdProject.h"	//-- by iknow... 2006.5.4 --//



#ifdef _DEBUG
   #define MODULE_TRACE()  TRACE(_T("%s(%d) : Module State nInst = 0x%X\n"), _T(__FILE__), __LINE__, AfxGetModuleState()->m_hCurrentInstanceHandle) 
   #define THREAD_TRACE()  TRACE(_T("%s(%d) : Thread State Address = 0x%X\n"), _T(__FILE__), __LINE__, AfxGetThreadState()) 
   #else
   #define MODULE_TRACE()
   #define THREAD_TRACE()
#endif  //_DEBUG 

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__2B7C1815_FD8C_4F80_A9ED_C1515C9ACC3C__INCLUDED_)
