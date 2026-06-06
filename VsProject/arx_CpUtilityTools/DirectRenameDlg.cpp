// DirectRenameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DirectRenameDlg.h"
//#include "CpToken.h"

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

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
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
		//-- by iknow... 2006.5.25 --//	CpToken -> CTokenizer
		//CTokenizer tok(strText, _T("|"));
		CString token;		
		//while(tok.Next(token))
		//	m_strArr.Add(token);
		//[20120710]JGKang_유니코드 문자열 분리 버그 때문에 MFC 지원 함수로 대체
		int index = 0;
		while (AfxExtractSubString(token, strText, index, '|'))
		{
			if(!token.IsEmpty()) m_strArr.Add(token);
			index++;
		}
	}
	CDialog::OnOK();
}


void DirectRenameDlg::GetLineStr(CStringArray& strArr)
{
	strArr.Append(m_strArr);
}