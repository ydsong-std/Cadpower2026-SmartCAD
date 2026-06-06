// Default.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <afxdllx.h>
#include "scalechecker.h"
#include "adslib.h"
#include "dbmain.h"
#include "dbents.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "AcExtensionModule.h"

extern "C" void ScaleCheck()
{
 // When resource from this ARX app is needed, just
 // instantiate a local CTemporaryResourceOverride
	CAcModuleResourceOverride thisResource;
	CScaleChecker SCDlg(CWnd::FromHandle(adsw_acadMainWnd()));

	SCDlg.DoModal();
}

/* Paper size
A0(841x1189mm)
A1(594x841mm)
A2(420x594mm)
A3(297x420mm)
A4(210x297mm)
**************/
/************END of COMMAND***********************************/