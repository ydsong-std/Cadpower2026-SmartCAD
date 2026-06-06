// DetectiveDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "DetectiveDlg.h"

#ifdef _ACR15
	#include <acad15.h>
	#include <acad15_i.c>
#else
	#include <acadi.h>
	#include <acadi_i.c>
#endif //_ACR15

#include <COMDEF.H>

// DetectiveDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(DetectiveDlg, CDialog)

DetectiveDlg::DetectiveDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DetectiveDlg::IDD, pParent)
{

}

DetectiveDlg::~DetectiveDlg()
{
}

void DetectiveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(DetectiveDlg, CDialog)
	ON_MESSAGE(WM_USER+1000, OnDetectiveMessage)
END_MESSAGE_MAP()


// DetectiveDlg 메시지 처리기입니다.
BOOL DetectiveDlg::Create(CWnd* pParent)
{
	return CDialog::Create(DetectiveDlg::IDD, pParent);
}

void openSyncDocHelper(void* pData)
{
    if (acDocManager->isApplicationContext()) {
        acDocManager->appContextOpenDocument((const TCHAR*)pData);
    }
}

LRESULT DetectiveDlg::OnDetectiveMessage(WPARAM wParam, LPARAM lParam)
{
	WCHAR dwgPath[MAX_PATH] = {0}; 

    ATOM atom = (ATOM)wParam; 
    GlobalGetAtomNameW(atom, dwgPath, MAX_PATH); 

	CWinApp* pWinApp = acedGetAcadWinApp();
	if(!pWinApp)
		return 0;
	
	CComPtr<IDispatch> pDisp = pWinApp->GetIDispatch(TRUE);
	if(!pDisp)
		return 0;    
	
	CComPtr<IAcadApplication> pComApp;   
	HRESULT hr = pDisp->QueryInterface(IID_IAcadApplication,(void**)&pComApp);
	if(FAILED(hr)) 
		return 0;
	
	CComPtr<IAcadDocuments> pDocs;   
	hr = pComApp->get_Documents(&pDocs);
	if(FAILED(hr)) 
		return 0;
	
	_variant_t b(VARIANT_FALSE);
	CComPtr<IAcadDocument> pDoc1; 
	hr = pDocs->Open(dwgPath, b, b, &pDoc1);
	if(FAILED(hr))        
		acutPrintf(_T("\nFailed to open the dwg file."));

	return 1;
}