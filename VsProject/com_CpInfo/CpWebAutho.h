#if !defined(AFX_CPWEBAUTHO_H__D6420DE1_E6C7_40DB_9828_65213210C522__INCLUDED_)
#define AFX_CPWEBAUTHO_H__D6420DE1_E6C7_40DB_9828_65213210C522__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpWebAutho.h : header file
//
#include "resource.h"


/////////////////////////////////////////////////////////////////////////////
// CpWebAutho dialog

class CpWebAutho : public CDialog
{
// Construction
public:
	BOOL validUserCheck();
	BOOL requestAuthoCodeByEmail();
	BOOL requestAuthoCode();
	BOOL parsingRetData();
	void setFormReadOnly(BOOL bReadOnly);

	CString m_strRet;
	CString m_strErrCode;
	CString m_strErrMsg;
//  인증 정보
	CString	m_strProduct;
	CString	m_strSerial;
	CString	m_strCompany;	// 학교(회사)명

//  추가 입력정보
	CString	m_strCompanyRegno;    //사업자등록번호 또는 주민번호
	CString	m_strUser;    //사용자 - 필수
	CString	m_strEmail;   //EMail - 필수
//	CString	m_strAddress; //주소 - 필수
	CString	m_strTel;	  //전화번호 - 필수
//	CString	m_strZipcode; //우편번호
	CString	m_strFax;     //팩스
	CString	m_strDealer;  //공급자

//  Hidden1
	CString m_strAppcode;	//-- by iknow... 2005.6.29 --//
	CString m_strAppcode1;
	CString m_strHdd;
//  Hidden2
	CString m_strCustomCode;
//  권한코드
	//CString	m_strAutho;

	CpWebAutho(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CpWebAutho)
	enum { IDD = IDD_DIALOG_WEBAUTHO };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpWebAutho)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpWebAutho)
	afx_msg void OnButtonCheck();
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonRequest();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPWEBAUTHO_H__D6420DE1_E6C7_40DB_9828_65213210C522__INCLUDED_)
