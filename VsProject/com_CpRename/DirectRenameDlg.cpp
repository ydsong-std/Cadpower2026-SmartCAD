// DirectRenameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CpRename.h"
#include "DirectRenameDlg.h"
#include "Token.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DirectRenameDlg dialog


DirectRenameDlg::DirectRenameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(DirectRenameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(DirectRenameDlg)
	//}}AFX_DATA_INIT

	m_nMode = 0;
}


void DirectRenameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DirectRenameDlg)
	DDX_Control(pDX, IDC_EDIT1, m_editNames);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DirectRenameDlg, CDialog)
	//{{AFX_MSG_MAP(DirectRenameDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DirectRenameDlg message handlers

BOOL DirectRenameDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	m_editNames.SetWindowText(m_strNames);
	
	if(m_nMode==1){
		SetWindowText(_T("결과레포트")); 
		m_editNames.SetReadOnly();
		
		CWnd* pWnd = GetDlgItem(IDOK);

		if(pWnd!=NULL) pWnd->SetWindowText(_T("확인")); 
	}
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void DirectRenameDlg::OnOK() 
{
	UpdateData(TRUE);
	
	if(m_nMode==0)
	{

		CString strText;
		m_editNames.GetWindowText(strText);
		
		strText.Replace(_T("\r\n"),_T("|")); 

		CToken tok((LPCTSTR)strText, _T("|"));
		TSTDSTRING token;	// 2007.1 x64 Migration
		
		while(tok.Next(token)){	
			CString strLine;

			strLine = token.c_str();	// x64...
			m_strArr.Add(strLine);
		}
	}

	CDialog::OnOK();
}


void DirectRenameDlg::GetLineStr(CStringArray& strArr)
{
	strArr.Append(m_strArr);
}