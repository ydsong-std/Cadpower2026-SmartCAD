// WizardPage1.cpp : implementation file
//

#include "stdafx.h"
#include "resource.h"
#include "WizardPage2.h"
#include "CpWebAutho.h"
#include "DlgNotice.h"

//-- by iknow... 2007.4.30 --// 맥어드레스 버전..
#include <Iphlpapi.h>
#pragma comment(lib, "iphlpapi.lib")


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif


//long getHardDriveComputerID(); // diskid32.cpp
//int Encoding(CString& Number); //-- by iknow... 2005.5.20 --//


IMPLEMENT_DYNAMIC(CWizardPage2, CPropertyPage)

/////////////////////////////////////////////////////////////////////////////
// CWizardPage2 property page

CWizardPage2::CWizardPage2()
: CPropertyPage(CWizardPage2::IDD)
{
	//{{AFX_DATA_INIT(CWizardPage2)
	m_strSerial = _T("");
	m_strAutho = _T("");
	m_strApplication = _T("");
	m_strApplication1 = _T("");
	m_strAcKey = _T("");
	m_strAutoCADName = _T("");
	m_strAutoCADSN = _T("");
	//}}AFX_DATA_INIT

	m_psp.dwFlags |= PSP_DEFAULT;
	m_psp.dwFlags |= PSP_USEHEADERTITLE;	//-- by iknow... 2005.5.21 --//
	m_psp.dwFlags |= PSP_USEHEADERSUBTITLE;
	m_psp.dwFlags &= ~PSP_HASHELP;

	m_psp.pszHeaderTitle = STRING_HEADER_BOLD;
	m_psp.pszHeaderSubTitle = STRING_HEADER_SUB;

	m_pAC = NULL;
}

CWizardPage2::~CWizardPage2()
{
}

void CWizardPage2::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWizardPage2)
	DDX_Text(pDX, IDC_EDIT_SERIAL, m_strSerial);
	DDX_Text(pDX, IDC_EDIT_AUTHO, m_strAutho);
	DDX_Text(pDX, IDC_EDIT_AC1, m_strApplication);
	DDX_Text(pDX, IDC_EDIT_AC2, m_strApplication1);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_EDIT_AC1, m_ctlAC1);
	DDX_Control(pDX, IDC_EDIT_AC2, m_ctlAC2);
}


BEGIN_MESSAGE_MAP(CWizardPage2, CPropertyPage)
	//{{AFX_MSG_MAP(CWizardPage2)
	ON_EN_CHANGE(IDC_EDIT_SERIAL, OnChangeEditSerial)
	ON_EN_CHANGE(IDC_EDIT_AUTHO, OnChangeEditAutho)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


BOOL CWizardPage2::CallUserDlg()
{
//-- by iknow... 2007.4.25 --//
// MBCS 및 UNICODE 모률의 공통 사용을 위해.. 파라미터를 MBCS 로 고정..
// 호출시, 유니코드 모듈을 위해, CT2A 매크로 사용...
	typedef int (*CallFunc) (LPCSTR, LPCSTR, LPCSTR, LPCSTR);

	CString DllPath = acpxLocation(2);
	if (DllPath.Right(1) != _T("\\"))	DllPath += _T("\\");
	DllPath += USER_FILE_NAME;

	HMODULE hModule = ::LoadLibrary(DllPath);
	if (!hModule) return FALSE;

	CallFunc pFunc = (CallFunc)::GetProcAddress(hModule, "CallUserDlg");  
	if (!pFunc) return FALSE;

	int ret = pFunc(CT2A(m_strAutoCADName), CT2A(m_strSerial), CT2A(m_strApplication), CT2A(m_strApplication1));

	::FreeLibrary(hModule);
	return TRUE;
}

BOOL CWizardPage2::GetMacAddress(CString& strMacAddress)
{
	DWORD MACaddress = 0;
	IP_ADAPTER_INFO AdapterInfo[16];       // Allocate information
	// for up to 16 NICs
	DWORD dwBufLen = sizeof(AdapterInfo);  // Save memory size of buffer

	DWORD dwStatus = GetAdaptersInfo(      // Call GetAdapterInfo
		AdapterInfo,                 // [out] buffer to receive data
		&dwBufLen);                  // [in] size of receive data buffer

	//assert(dwStatus == ERROR_SUCCESS);  // Verify return value is

	if (dwStatus!=ERROR_SUCCESS)	return FALSE;
	// valid, no buffer overflow

	PIP_ADAPTER_INFO pAdapterInfo = AdapterInfo; // Contains pointer to
	// current adapter info

	if (pAdapterInfo) //do 
	{
		if (MACaddress == 0)
			MACaddress = pAdapterInfo->Address [5] + pAdapterInfo->Address [4] * 256 + 
			pAdapterInfo->Address [3] * 256 * 256 + 
			pAdapterInfo->Address [2] * 256 * 256 * 256;
		char szBuf [256] = {0};
		sprintf (szBuf, "%02X-%02X-%02X-%02X-%02X-%02X", pAdapterInfo->Address[0], pAdapterInfo->Address[1], 
			pAdapterInfo->Address[2], pAdapterInfo->Address[3], pAdapterInfo->Address[4], pAdapterInfo->Address[5]);

		strMacAddress = CA2T(szBuf);

		if (!strMacAddress.IsEmpty())	return TRUE;
		//pAdapterInfo = pAdapterInfo->Next;    // Progress through linked list
	}
	//while(pAdapterInfo);                    // Terminate if last adapter
	return FALSE;
}

BOOL CWizardPage2::GetHardDiskID(CString& strDiskID)
{
//-- by iknow... 2007.1.9 --//
	strDiskID = acpxHddID();
	if (strDiskID.GetLength() < 10)
		strDiskID.Format(_T("5968742136"));	 //-- by iknow... 2007.4.30 --// 숫자로 갱신..
	else
		strDiskID = strDiskID.Right(10);
	//long result = acpxHddIdNum();	//	long result = getHardDriveComputerID();
	//if (result>0) strDiskID.Format(_T("%07x"), result); // 7자리를 지켜야 함...
	//else strDiskID.Format(_T("3a54de2")); // for SCSI Drive...
//
	return TRUE;
}

BOOL CWizardPage2::GetRegData()
{
	m_strSerial = acpxSerialNumber();
	m_strApplication = acpxAppCode1();
	m_strApplication1 = acpxAppCode2();
	m_strAutho = acpxAuthoCode();
	return TRUE;
}

BOOL CWizardPage2::PutRegData()
{
	acpxSetSerialNumber(m_strSerial);
	acpxSetAppCode1(m_strApplication);
	acpxSetAppCode2(m_strApplication1);
	acpxSetAuthoCode(m_strAutho);
	return TRUE;
}

int CWizardPage2::GetMethoType(void)
{

	return 0;   // 무조건 웹을통한 권한코드 요청으로 수정 2014-12-16 by gslee

	CWizardSheet* pSheet = (CWizardSheet*)GetParent();
	if (!pSheet)
		return 0;
	else
		return pSheet->m_Page10.m_nRadio1;
}

BOOL CWizardPage2::OnSetActive() 
{
	// TODO: Add your specialized code here and/or call the base class
	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);

//	pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT);

	CpAcInfo ac(m_strAcKey);
	m_strAutoCADName = ac.ProductName();
	m_strAutoCADSN = ac.SerialNumber();

	CString msg;
	switch(GetMethoType())
	{
	case 0:
		msg.Format(_T("※ 발급 안내\
					  \r\n\r\n 1. 일련번호 입력후, \"다음\" 버튼을 눌러 웹 권한부여 창을 표시합니다.\
					  \r\n\r\n 2. \"구입내역 검색\" 버튼을 눌러 발급 입력 사항을 활성화 시킵니다.\
					  \r\n\r\n 3. 활성화된 발급 입력사항을 기입 후 \"발급 요청\"을 눌러 권한코드 발급을 요청합니다."));
		break;
	case 1:
		msg.Format(_T("※ 발급 안내\
					  \r\n\r\n 1. 일련번호 입력후, \"다음\" 버튼을 눌러 고객카드발급 창을 표시합니다.\
					  \r\n\r\n 2. 내용 작성후 \"인쇄\" 버튼을 눌러 인쇄. 팩스로 보냅니다.(02-587-1803)\
					  \r\n\r\n 3. 접수 및 전화 확인후 권한코드를 발급해드립니다."));
		break;
	case 2:
		msg.Format(_T("※ 발급 안내\
					  \r\n\r\n - PC가 바뀌지 않을경우 권한코드는 항상 동일합니다.\
					  \r\n\r\n - 설치된 사용자의 PC가 바뀐 경우에만 해당하는 항목입니다.\
					  \r\n\r\n - 일련번호 입력후, \"다음\" 버튼을 눌러 표시된 재발급 절차대로 진행합니다."));
		break;
	default:
		break;
	}
	GetDlgItem(IDC_EDIT1)->SetWindowText(msg);

	GetRegData();

	if (m_strSerial.GetLength() == 7) {
		UpdateData(FALSE);
		OnChangeEditSerial();
		OnChangeEditAutho(); //-- by iknow... 2004.07.20 --//
	//	GetDlgItem(IDC_EDIT_SERIAL)->EnableWindow(FALSE); // 이게 필요한 지는 다시 생각을..
	}

	return CPropertyPage::OnSetActive();
}

void CWizardPage2::OnChangeEditSerial() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here

//-- by iknow... 2007.1.9 --//	// 마침버튼 반영..
	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);
	pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT);	

	UpdateData(TRUE);

	//????
	CString strPol = acpxProductSnPol();
	//CString strPol = acpxIsLT()?SERIAL_POL_STR2:SERIAL_POL_STR1;	
	if ( m_strSerial.GetLength()!=7 || 
		(m_strSerial.Left(2).CompareNoCase(strPol)!=0) ) 
	{
		m_ctlAC1.ShowWindow(SW_HIDE);
		m_ctlAC2.ShowWindow(SW_HIDE);
		m_strApplication.Empty();
		m_strApplication1.Empty();
		UpdateData(FALSE);
		return;
	}else{
		m_ctlAC1.ShowWindow(SW_SHOW);
		m_ctlAC2.ShowWindow(SW_SHOW);
	}

	m_strSerial.MakeUpper();  // 사용자가 입력한 일련번호는 무조건 대문자로 취급한다. 2014.12.08 by kslee


//-- by iknow... 2007.4.30 --// 맥어드레스를 1순위로.. 2순위는 하드디스크 ID로 수정..
	CString strDiskID;
	if (!GetMacAddress(strDiskID) || strDiskID.GetLength()<9)
	{
		if (!GetHardDiskID(strDiskID)) return;
	}

	m_strApplication = CAuthorizationCode::CalcApplicationCode(strDiskID);

//-- by iknow... 2005.5.20 --//
	TCHAR szAcadSn[16] = {0};
	_tcscpy(szAcadSn, m_pAC->GetOnlyNumber(m_strAutoCADSN));
	if (_tcslen(szAcadSn) == 11) {
		for (int i=0; i<4; i++) 
			if (!Encoding(szAcadSn)) break;
	}
	m_strApplication1 = szAcadSn;

	UpdateData(FALSE);

	OnChangeEditAutho();	//-- by iknow... 2007.1.9 --//	// 마침버튼 반영..
}

void CWizardPage2::OnChangeEditAutho() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);
	if (!m_strAutho.IsEmpty() && m_strAutho.GetLength() == 9) 
	{
//-- by iknow... 2007.1.9 --// 권한코드 일치시만 마침 표시하도록. 수정..
		
		CString strAutho = CAuthorizationCode::CalcAuthorizationCode(m_strSerial, m_strApplication);

		if (m_strAutho.Compare(strAutho) == 0)
			pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_FINISH);
		else
			pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT);
	}
	else
		pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_NEXT);
}

BOOL CWizardPage2::OnWizardFinish() 
{
	// TODO: Add your specialized code here and/or call the base class
	UpdateData(TRUE);

	CString strAutho = CAuthorizationCode::CalcAuthorizationCode(m_strSerial, m_strApplication);
	if (m_strAutho.Compare(strAutho) == 0)
	{
		m_pAC->SetSerialNumber(m_strSerial);
		m_pAC->SetAutoCADSerialNumber(m_strApplication1);
		m_pAC->SetApplicationCode(m_strSerial);
		m_pAC->SetAuthorizationCode(m_strAutho);
		m_pAC->SaveInfo();

		PutRegData();	// 레지스트리 보조 기록...

//-- by iknow... 2007.4.25 --// 프로모션 한정판 을 위한 함수..
		if (m_strSerial.Mid(2, 1)==DAOU_EDITION_SN_KEYNUM_5)
			AfxMessageBox(LIMITED_EDITION_MSG_1(), MB_OK|MB_ICONINFORMATION);
		if (m_strSerial.Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_7)
			AfxMessageBox(LIMITED_EDITION_MSG_2(), MB_OK | MB_ICONINFORMATION);
		if (m_strSerial.Mid(2, 1) == DAOU_EDITION_SN_KEYNUM_9)
			AfxMessageBox(LIMITED_EDITION_MSG_3(), MB_OK | MB_ICONINFORMATION);


		CAuthorizationCode test;
		test.LoadInfo();
	}
	else
	{
		AfxMessageBox(_T("권한코드가 올바르지 않습니다."));
		return FALSE;
	}

	return CPropertyPage::OnWizardFinish();
}




LRESULT CWizardPage2::OnWizardNext()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData(TRUE);

	//CString strPol = acpxIsLT()?SERIAL_POL_STR2:SERIAL_POL_STR1;
	CString strPol = acpxProductSnPol();
	if ( m_strSerial.GetLength()!=7 || 
		(m_strSerial.Left(2).CompareNoCase(strPol)!=0) ) 
	{
		AfxMessageBox(_T("일련번호가 올바르지 않습니다.")); 
		return 0l;
	}

	PutRegData();

	CpWebAutho autho;

	DlgNotice dlg;
	CPropertySheet* pSheet = (CPropertySheet*)GetParent();
	ASSERT_KINDOF(CPropertySheet, pSheet);

	switch(0 /*GetMethoType()*/)
	{
	case 0:
		autho.DoModal();
		//m_strAutho = autho.m_strAutho;
		//PutRegData();

		if (!m_strAutho.IsEmpty()) 
		{
			pSheet->SetWizardButtons(PSWIZB_BACK | PSWIZB_FINISH);
			return 0l;
		}

		break;
	case 1:
		CallUserDlg();
		break;
	case 2:
		dlg.DoModal();
		break;
	default:
		break;
	}

	return CPropertyPage::OnWizardNext();
}

