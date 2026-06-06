//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
// 
//	2002/02/08  by iknow
//
//
// Release 1 :
// Release 2 :
// ...

#if !defined(AFX_ARX_H__21090106_CE9A_11D3_BD73_004845807D0F__INCLUDED_)
#define AFX_ARX_H__21090106_CE9A_11D3_BD73_004845807D0F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

//#include "resource.h"
#include "adesk.h"




/////////////////////////////////////////////////////////////////////////////
// See Arx.cpp for the implementation of this class
//
#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

//extern CStringArray array;
typedef enum CHRTYPE {NUMBER,
					  PLUS,
					  MINUS,
					  TIME,
					  DIVIDE,
					  OPEN,
					  CLOSE,
					  COMMA,
					  DOT,
					  QUESTION,
					  EQUAL,
					  UNKNOWN_C
//					  UNKNOWN			//-- by iknow... 2004.12.13 --//	refactoring...
};

//static int outOption;

int CheckFunction();		//-- by iknow... 2003.11.05 --//

extern Adesk::Boolean startDlg();
extern Adesk::Boolean endDlg();

#endif

