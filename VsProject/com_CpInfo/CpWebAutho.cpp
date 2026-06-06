// CpWebAutho.cpp : implementation file
//

#include "stdafx.h"
#include "CpWebAutho.h"
#include "CSmtp.h"
#include "base64.h"



//-- by iknow... 2005.7.10 --//
//long getHardDriveComputerID(); // diskid32.cpp


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpWebAutho dialog


CpWebAutho::CpWebAutho(CWnd* pParent /*=NULL*/)
	: CDialog(CpWebAutho::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpWebAutho)
	m_strUser = _T("");
	m_strCompanyRegno = _T("");
	m_strCompany = _T("");
	m_strDealer = _T("");
	m_strEmail = _T("");
	m_strFax = _T("");
	m_strProduct = _T("");
	m_strSerial = _T("");
	m_strTel = _T("");
	//}}AFX_DATA_INIT
}


void CpWebAutho::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpWebAutho)
	DDX_Text(pDX, IDC_EDIT_COMPANYREGNO, m_strCompanyRegno);
	DDX_Text(pDX, IDC_EDIT_USER, m_strUser);
	DDX_Text(pDX, IDC_EDIT_COMPANY, m_strCompany);
	DDX_Text(pDX, IDC_EDIT_DEALER, m_strDealer);
	DDX_Text(pDX, IDC_EDIT_EMAIL, m_strEmail);
	DDX_Text(pDX, IDC_EDIT_FAX, m_strFax);
	DDX_Text(pDX, IDC_EDIT_PRODUCT, m_strProduct);
	DDX_Text(pDX, IDC_EDIT_SERIAL, m_strSerial);
	DDX_Text(pDX, IDC_EDIT_TEL, m_strTel);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpWebAutho, CDialog)
	//{{AFX_MSG_MAP(CpWebAutho)
	ON_BN_CLICKED(IDC_BUTTON_CHECK, OnButtonCheck)
	ON_BN_CLICKED(IDC_BUTTON_REQUEST, OnButtonRequest)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpWebAutho message handlers

BOOL CpWebAutho::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_strProduct = acpxProductName();
	m_strSerial = acpxSerialNumber();
	m_strAppcode = acpxAppCode1();
	m_strAppcode1 = acpxAppCode2();
	m_strHdd = acpxHddID();
	UpdateData(FALSE);

	CString strCap = STRING_PROPSHT_CAPTION;
	SetWindowText(m_strProduct + _T(" ") + strCap);

	//setFormReadOnly(TRUE);

	GetDlgItem(IDC_BUTTON_REQUEST)->EnableWindow(TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpWebAutho::OnButtonCheck()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_strProduct.IsEmpty() || m_strSerial.IsEmpty())
	{
		AfxMessageBox(_T("필수 항목이 모두 기입되었는지 확인하세요!"));  
		return;
	}



	if (validUserCheck()) {	// 등록된 사용자 일 경우.
		UpdateData(FALSE);
		
		//ryu - 다우 프로모션을 위해
		//if(m_strSerial.GetAt(m_strSerial.GetLength()-1) != _T('5'))
		setFormReadOnly(FALSE);

		GetDlgItem(IDC_BUTTON_REQUEST)->EnableWindow(TRUE);
		GetDlgItem(IDC_BUTTON_CHECK)->EnableWindow(FALSE);
		GetDlgItem(IDC_BUTTON_CHECK)->SetWindowText(_T("사용자 인증 완료!!"));
	}
	else {
		UpdateData(TRUE);
	}

	if (!m_strErrMsg.IsEmpty()) {			// 메시지 확장. 에러 아닐때도 메시지 필요 출력
		AfxMessageBox(m_strErrMsg);
		m_strErrMsg = _T("");
	}
}

void CpWebAutho::OnButtonRequest()
{
	UpdateData(TRUE);
	if (m_strProduct.IsEmpty() || m_strSerial.IsEmpty() ||
//-- by iknow... 2005.6.28 --// 사업자 번호가 없는 경우도 지원...
		m_strCompany.IsEmpty() ||
		m_strCompanyRegno.IsEmpty() || m_strUser.IsEmpty() ||
		m_strEmail.IsEmpty() || m_strTel.IsEmpty() )
	{
		AfxMessageBox(_T("필수 항목이 모두 기입되었는지 확인하세요!"));  
		return;
	}

	//if (requestAuthoCode()) {   // 웹페이지요청
	if (requestAuthoCodeByEmail()) { // 메일 요청
		
		UpdateData(FALSE);
		setFormReadOnly(TRUE);

		GetDlgItem(IDC_BUTTON_REQUEST)->SetWindowText(_T("요청 완료"));
		GetDlgItem(IDC_BUTTON_REQUEST)->EnableWindow(FALSE);
		MessageBox(_T("발급요청이 정상적으로 접수되었습니다.\r요청하신 활성화 코드는 확인 후 기재해주신 이메일로 신속히 전송하도록 하겠습니다."), m_strProduct, MB_OK);

		
	}
	else {
		UpdateData(TRUE);
	}

	if (!m_strErrMsg.IsEmpty()) {			// 메시지 확장. 에러 아닐때도 메시지 필요 출력
		AfxMessageBox(m_strErrMsg);
		m_strErrMsg = _T("");
	}
}
//

BOOL CpWebAutho::validUserCheck()
{
	// 전송.
	TCHAR szData[512];
// 인증정보
	_tcscpy(szData, _T("p_ver="));
	_tcscat(szData, m_strProduct);
	_tcscat(szData, _T("&p_sn="));  
	_tcscat(szData, m_strSerial);
//	_tcscat(szData, _T("&custom_company=")); 
//	_tcscat(szData, m_strCompany);
// hidden
	_tcscat(szData, _T("&com_hardid="));  
	_tcscat(szData, m_strHdd);
	_tcscat(szData, _T("&p_ucode1="));	//-- by iknow... 2005.6.29 --//         
	_tcscat(szData, m_strAppcode);
	_tcscat(szData, _T("&p_ucode2=")); 
	_tcscat(szData, m_strAppcode1); 
	
	HttpFormSender sender(PRODUCT_AUTHO_URL, PRODUCT_PRE_AUTHO_OBJ);
	

	//DWORD ret = sender.sendForm(szData, m_strRet);	
	DWORD ret = sender.sendFormHttps(szData, m_strRet);	

	if(ret<200 || ret>299) {
		m_strRet.Empty();
		return FALSE;
	}
	m_strRet.Remove('\r');
	m_strRet.Remove('\n');

	if(m_strRet.CompareNoCase(_T("true"))!=0) return FALSE;

	//parsingRetData();	// 리턴 값 분석하여 각 변수에 입력.
	//if (m_strErrCode.CompareNoCase(_T("0"))!=0) 
	//	return FALSE;

	return TRUE;
}


BOOL CpWebAutho::requestAuthoCodeByEmail()
{
	BOOL bRC = FALSE;
	// 전송.
	char szData[1024];

	try
	{
		CSmtp mail;
		mail.SetCharSet("euc-kr");

		mail.SetSMTPServer("cdcdcd.co.kr", 587);
		mail.SetSecurityType(NO_SECURITY);

		mail.SetLogin("cp@cdcdcd.co.kr");

		const std::string strEnc("MXEydzNlNHI=");
		std::string strDec = base64_decode(strEnc);
		mail.SetPassword(strDec.c_str());

		mail.SetSenderName("cp");
		mail.SetSenderMail("cp@cdcdcd.co.kr");
		mail.SetReplyTo("cp@cdcdcd.co.kr");  // 회신주소
		mail.SetSubject("Cadpower 2026 권한코드 요청");
		// julyjj@naver.com / webmaster@cdcdcd.co.kr

		mail.AddRecipient("julyjj@naver.com");
		mail.AddRecipient("webmaster@cdcdcd.co.kr");
		mail.SetXPriority(XPRIORITY_NORMAL);
		mail.SetXMailer("The Bat! (v3.02) Professional");
		//------------------------------------------------------------------------------------------
		const char * pszTemp = CT2A(m_strProduct);
		sprintf(szData, "		           제품명 : %s", pszTemp);	// 프로그램명
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strSerial);
		sprintf(szData, "	          시리얼 번호 : %s", pszTemp);	// 시리얼 번호
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strHdd);
		sprintf(szData, "                  HDD ID : %s", pszTemp);	// HDD ID
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strAppcode);
		sprintf(szData, "     응용프로그램 코드-1 : %s", pszTemp);	// ApplicationCode1
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strAppcode1);
		sprintf(szData, "     응용프로그램 코드-2 : %s", pszTemp);	// ApplicationCode2
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strCompany);
		// 추가입력정보
		sprintf(szData, "            회사(학교)명 : %s", pszTemp);	// 학교 또는 회사명
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strCompanyRegno);
		sprintf(szData, "사업자등록번호(주민번호) : %s", pszTemp);	// 사업자등록번호 또는 주민번호
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strUser);
		sprintf(szData, "               사용자 명 : %s", pszTemp);	// 사용자 명
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strEmail);
		sprintf(szData, "                  이메일 : %s", pszTemp);	// 이메일 
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strTel);
		sprintf(szData, "                    전화 : %s", pszTemp);	// 전화번호 
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strFax);
		sprintf(szData, "                    팩스 : %s", pszTemp);	// 팩스 
		mail.AddMsgLine(szData);
		pszTemp = CT2A(m_strDealer);
		sprintf(szData, "             제품 공급자 : %s", pszTemp);	// 제품 공급자 
		mail.AddMsgLine(szData);
		mail.Send();
		bRC = TRUE;
	}
	catch (ECSmtp e)
	{
		bRC = FALSE;
		//CString str;
		//str.Format(_T("오류:%s"), e.GetErrorText().c_str());

	}



	return bRC;
}

BOOL CpWebAutho::requestAuthoCode()
{
	// 전송.
	TCHAR szData[2048];
// 인증정보
	_tcscpy(szData, _T("p_ver="));				// 제품명
	_tcscat(szData, m_strProduct);
	_tcscat(szData, _T("&p_sn="));				// 시리얼 번호
	_tcscat(szData, m_strSerial);

	// hidden1
	_tcscat(szData, _T("&com_hardid="));        // HDD ID
	_tcscat(szData, m_strHdd);
	_tcscat(szData, _T("&p_ucode1="));			// ApplicationCode1
	_tcscat(szData, m_strAppcode);
	_tcscat(szData, _T("&p_ucode2="));          // ApplicationCode2
	_tcscat(szData, m_strAppcode1);
// 추가입력정보
	_tcscat(szData, _T("&custom_company="));	 // 학교 또는 회사명
	_tcscat(szData, m_strCompany);
	_tcscat(szData, _T("&custom_companyrn="));   // 사업자등록번호 또는 주민번호
	_tcscat(szData, m_strCompanyRegno);
	_tcscat(szData, _T("&custom_username="));   // 사용자 명
	_tcscat(szData, m_strUser);
	_tcscat(szData, _T("&custom_useremail="));  // 이메일 
	_tcscat(szData, m_strEmail);
	_tcscat(szData, _T("&custom_tel="));        // 전화번호
	_tcscat(szData, m_strTel);
	_tcscat(szData, _T("&custom_fax="));        // 팩스
	_tcscat(szData, m_strFax);
	_tcscat(szData, _T("&custom_dealer="));     // 제품 공급자
	_tcscat(szData, m_strDealer);

		
	HttpFormSender sender(PRODUCT_AUTHO_URL, PRODUCT_AUTHO_OBJ);	
	DWORD ret = sender.sendFormHttps(szData, m_strRet);		//  sender.sendForm(szData, m_strRet);
	if(ret<200 || ret>299) {
		m_strRet.Empty();
		return FALSE;
	}

	m_strRet.Remove('\r');
	m_strRet.Remove('\n');
	if(m_strRet.CompareNoCase(_T("true"))!=0) return FALSE;
	//parsingRetData();	// 리턴 값 분석하여 각 변수에 입력.
	//if (m_strErrCode.CompareNoCase(_T("0"))!=0) 
	//	return FALSE;

	return TRUE;
}

BOOL CpWebAutho::parsingRetData()
{
	CTokenizer tok(m_strRet, _T("|"));
	CString buf;
	CStringArray strArr;
	while(tok.Next(buf)) {
		strArr.Add(buf);
	}	
	int nCount = strArr.GetSize();
	for(int i=0;i<nCount;i++) {
		buf = strArr.GetAt(i);
		if (!buf.Find(_T("ErrCode="))) { buf.Replace(_T("ErrCode="), NULL); if (!buf.IsEmpty()) m_strErrCode = buf; } 
		else if (!buf.Find(_T("ErrMsg="))) { buf.Replace(_T("ErrMsg="), NULL); if (!buf.IsEmpty()) m_strErrMsg = buf; } 
		else if (!buf.Find(_T("p_ver="))) { buf.Replace(_T("p_ver="), NULL); if (!buf.IsEmpty()) m_strProduct = buf; } 
		else if (!buf.Find(_T("p_sn="))) { buf.Replace(_T("p_sn="), NULL); if (!buf.IsEmpty()) m_strSerial = buf; } 
//		else if (!buf.Find(_T("Custom_cd="))) { buf.Replace(_T("Custom_cd="), NULL); if (!buf.IsEmpty()) m_strCustomCode = buf; } 
		else if (!buf.Find(_T("Custom_company="))) { buf.Replace(_T("Custom_nm="), NULL); if (!buf.IsEmpty()) m_strCompany = buf; } 
		else if (!buf.Find(_T("Custom_companyrn=")))	{ buf.Replace(_T("Custom_companyrn="), NULL); if (!buf.IsEmpty()) m_strCompanyRegno = buf; } 
		else if (!buf.Find(_T("Custom_UserName=")))	{ buf.Replace(_T("Custom_UserName="), NULL); if (!buf.IsEmpty()) m_strUser = buf; } 
		else if (!buf.Find(_T("Custom_UserEmail="))){ buf.Replace(_T("Custom_UserEmail="), NULL); if (!buf.IsEmpty()) m_strEmail = buf; }  
//		else if (!buf.Find(_T("Custom_add=")))	{ buf.Replace(_T("Custom_add="), NULL); if (!buf.IsEmpty()) m_strAddress = buf; } 
		else if (!buf.Find(_T("Custom_tel=")))	{ buf.Replace(_T("Custom_tel="), NULL); if (!buf.IsEmpty()) m_strTel = buf; } 
//		else if (!buf.Find(_T("Custom_post=")))	{ buf.Replace(_T("Custom_post="), NULL); if (!buf.IsEmpty()) m_strZipcode = buf; }
		else if (!buf.Find(_T("Custom_fax=")))	{ buf.Replace(_T("Custom_fax="), NULL); if (!buf.IsEmpty()) m_strFax = buf; } 
		else if (!buf.Find(_T("Custom_dealer=")))	{ buf.Replace(_T("Custom_dealer="), NULL); if (!buf.IsEmpty()) m_strDealer = buf; } 
		//else if (!buf.Find(_T("AuthoCode=")))	{ buf.Replace(_T("AuthoCode="), NULL); if (!buf.IsEmpty()) m_strAutho = buf; }	 	
	}
	return TRUE;
}

void CpWebAutho::setFormReadOnly(BOOL bReadOnly)
{	
	((CEdit*) GetDlgItem(IDC_EDIT_COMPANY))->SetReadOnly(bReadOnly);
	((CEdit*) GetDlgItem(IDC_EDIT_COMPANYREGNO))->SetReadOnly(bReadOnly);
	((CEdit*) GetDlgItem(IDC_EDIT_USER))->SetReadOnly(bReadOnly);
	((CEdit*) GetDlgItem(IDC_EDIT_EMAIL))->SetReadOnly(bReadOnly);
	((CEdit*) GetDlgItem(IDC_EDIT_TEL))->SetReadOnly(bReadOnly);
	((CEdit*) GetDlgItem(IDC_EDIT_FAX))->SetReadOnly(bReadOnly);
	((CEdit*) GetDlgItem(IDC_EDIT_DEALER))->SetReadOnly(bReadOnly);
}

