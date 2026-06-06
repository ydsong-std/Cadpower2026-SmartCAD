// SelLType.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "SelLType.h"

#include "Resource.h"
#include "SelLTypeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//
//	Note!
//
//		If this DLL is dynamically linked against the MFC
//		DLLs, any functions exported from this DLL which
//		call into MFC must have the AFX_MANAGE_STATE macro
//		added at the very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//

/////////////////////////////////////////////////////////////////////////////
// CSelLTypeApp

BEGIN_MESSAGE_MAP(CSelLTypeApp, CWinApp)
	//{{AFX_MSG_MAP(CSelLTypeApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelLTypeApp construction

CSelLTypeApp::CSelLTypeApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CSelLTypeApp object

CSelLTypeApp theApp;

HINSTANCE _hdllInstance;	//-- by iknow... 2006.6.27 --// dll의 경로확인 위해 arx 처럼 사용.

extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory
		acrxDynamicLinker->unlockApplication(pkt);
		acrxDynamicLinker->registerAppMDIAware(pkt);
		break;
	}
	return AcRx::kRetOK;
}

extern "C" BOOL CallSelLTypeDlg(AcDbDatabase *pDB, TCHAR *curLType, TCHAR *LType)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());	//-- by iknow... 2006.9.4 --//

	CSelLTypeDlg dlg(pDB);
	if (curLType) dlg.SetLType(curLType);
	if (dlg.DoModal() == IDOK) {
		_stprintf(LType, _T("%s"), dlg.LType()); 
		return TRUE;
	}
	return FALSE;
}

extern "C" int CallLayerDlg(AcDbDatabase *pDB, const TCHAR *curLType, TCHAR *lstLType)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());	//-- by iknow... 2006.9.4 --//

	CSelLTypeDlg dlg(pDB);
	if (curLType) dlg.SetLType(curLType);
	if (dlg.DoModal() == IDOK) 
		return dlg.GetLTypeList(lstLType);
	else return 0;
}
