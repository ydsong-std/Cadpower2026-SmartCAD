// MyDebuger.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "MyDebuger.h"
#include "MyDebugerDlg.h"

#include "RegSettings.h"



#import "../ord_CpAutho-cp2007-vc71-mbcs try/test/CpAutho.dll" no_namespace

#include "Release/CpAutho.tlh"




#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMyDebugerApp

BEGIN_MESSAGE_MAP(CMyDebugerApp, CWinApp)
	//{{AFX_MSG_MAP(CMyDebugerApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMyDebugerApp construction

CMyDebugerApp::CMyDebugerApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CMyDebugerApp object

CMyDebugerApp theApp;

//
//#define PROGID	OLESTR("CpAutho.ComCpAutho.1")
//
//
//void test()
//{
//	CString strResult;
//
//	CLSID clsid;
//	HRESULT hResult = ::CLSIDFromProgID(PROGID, &clsid);
//	if (FAILED(hResult)) return strResult;
//
//	hResult = CoInitialize(NULL);
//	if (FAILED(hResult)) return strResult;
//
//
//	IComCpReg* pIComCpReg;
//	hResult = CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER, IID_IComCpReg, (LPVOID*) &pIComCpReg);
//
//	if (FAILED(hResult)) { CoUninitialize(); return strResult; }
//
//	hResult = pIComCpReg->IsOpen();
//	if (FAILED(hResult)) { pIComCpReg->Release(); CoUninitialize(); return strResult; }
//
//	BSTR bstrVersion;
//	hResult = pIComCpReg->get_Version(&bstrVersion);
//	pIComCpReg->Release();
//	CoUninitialize();
//	if (SUCCEEDED(hResult)) {
//		//strResult.SetSysString(&bstrVersion);
//		strResult = (LPCWSTR)bstrVersion;
//		::SysFreeString(bstrVersion);
//	}
//
//	return strResult;
//}


void COMERRORMSG(const _com_error &e)
{

	CString sMsg, errMsg;	
	// Com errors.
	_bstr_t bstrSource(e.Source());
	_bstr_t bstrDescription(e.Description());
	errMsg.Format("%08lx : %s\n", e.Error(), e.ErrorMessage());
	sMsg += errMsg;
	errMsg.Format("Source = %s\n", (LPCSTR) bstrSource);
	sMsg += errMsg;
	errMsg.Format("Description = %s", (LPCSTR) bstrDescription);
	sMsg += errMsg;
	AfxMessageBox(sMsg, MB_ICONSTOP);

}


/////////////////////////////////////////////////////////////////////////////
// CMyDebugerApp initialization

BOOL CMyDebugerApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	::CoInitialize(NULL);
	try 
	{
		IComAuthoPtr ptr = IComAuthoPtr( __uuidof( ComAutho ) );

		AfxMessageBox(ptr->GenAuthoCode(("1723456"), ("525276518d")));	// 989QS0273
		AfxMessageBox(ptr->GenAuthoCode(("2700000"), ("525276518d")));	// 609XV6940		
		AfxMessageBox(ptr->GenAuthoCode(("7100035"), ("765182df2g")));	// 136YZ3019
		AfxMessageBox(ptr->GenAuthoCode(("8112345"), ("865182df2h")));	// 346ZB4126
	}	
	catch (const _com_error& e)
	{
		COMERRORMSG(e);
	}
	::CoUninitialize();


	return FALSE;


	CMyDebugerDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
