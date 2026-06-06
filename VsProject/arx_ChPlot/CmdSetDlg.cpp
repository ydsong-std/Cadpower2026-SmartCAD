// CmdSetDlg.cpp : implementation file
//

#include "stdafx.h"
#include "CmdSetDlg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CCmdSetDlg dialog

CCmdSetDlg::CCmdSetDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCmdSetDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCmdSetDlg)
	//}}AFX_DATA_INIT

}

CCmdSetDlg::~CCmdSetDlg()
{	
	
}


void CCmdSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCmdSetDlg)
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_PP_CMDEDIT, m_CmdEdit);
	DDX_Control(pDX, IDC_PP_CMDLIST, m_CmdCombo);
}

BEGIN_MESSAGE_MAP(CCmdSetDlg, CDialog)
	//{{AFX_MSG_MAP(CCmdSetDlg)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_PP_SAVE, OnBnClickedPpSave)
	ON_CBN_SELCHANGE(IDC_PP_CMDLIST, OnCbnSelchangePpCmdlist)
	ON_BN_CLICKED(IDC_PP_DEL, OnBnClickedPpDel)
	ON_WM_CLOSE()
	ON_CBN_CLOSEUP(IDC_PP_CMDLIST, OnCbnCloseupPpCmdlist)
	ON_CBN_EDITUPDATE(IDC_PP_CMDLIST, OnCbnEditupdatePpCmdlist)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCmdSetDlg message handlers

BOOL CCmdSetDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.11.1 --// 아이콘 추가.

	LoadFileData();
	ReloadList();

	CpCoVariable LastSel(_T("CmdUtil\\nLastSel"));  // Unicode 2006.05	
	int nLastSel = (LastSel.Type()==CpCoVariable::VTINT)?(int)LastSel:0;
	m_CmdCombo.SetCurSel(nLastSel);

	OnCbnSelchangePpCmdlist();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CCmdSetDlg::LoadFileData()
{
	try
	{
		CString strData = acpxDataLocation() + _T("\\cmddata.dat");  // Unicode 2006.05	
		CFile file;
		if (file.Open(strData, CFile::modeRead))
		{
			CArchive ar(&file, CArchive::load);
			m_MapCmd.Serialize(ar);
			file.Close();
		}	
	}
	catch (CException* e) 
	{
		e->ReportError();
		e->Delete();
	}
}

void CCmdSetDlg::SaveFileData()
{
	try
	{
		CString strData = acpxDataLocation() + _T("\\cmddata.dat");  // Unicode 2006.05	
		CFile file;
		if (file.Open(strData, CFile::modeCreate | CFile::modeWrite))
		{
			CArchive ar(&file, CArchive::store);
			m_MapCmd.Serialize(ar);
		}	
		file.Close();
	}
	catch (CException* e) 
	{
		e->ReportError();
		e->Delete();
	}
}


void CCmdSetDlg::GetCommandArray(CStringArray& rFnameArray, CStringArray& rCmdArray)
{
	// 지정 문자 변환... 우선 제외..

	// 배열에 추가...
	int nLen = rFnameArray.GetSize();
	for (int i=0;i<nLen;i++)
		rCmdArray.Add(rFnameArray.GetAt(i) + m_strCmd);
}

void CCmdSetDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	// 에디트 저장..
	CString strCon;
	m_CmdEdit.GetWindowText(strCon);
	strCon.Replace(_T("\r\n"), _T("|"));   // Unicode 2006.05	
	//-- by iknow... 2006.2.3 --//    마지막을 파이프로 수정..
	m_strCmd.Format(_T("|%s|"), strCon);
	//m_strCmd = "|";
	//m_strCmd += strCon;

	SaveFileData();

	OnOK();
}

void CCmdSetDlg::OnBnClickedPpSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strName;
	m_CmdCombo.GetWindowText(strName);
	if (strName.IsEmpty())	return;

	CString strCon;
	m_CmdEdit.GetWindowText(strCon);
	if (strCon.IsEmpty())	return;
	
	m_MapCmd.SetAt(strName, strCon);

	ReloadList();

	m_CmdCombo.SetCurSel(m_CmdCombo.FindString(0, strName));

	SaveFileData();
}

void CCmdSetDlg::OnBnClickedPpDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CString strName;
	m_CmdCombo.GetWindowText(strName);
	if (strName.IsEmpty())	return;

	m_CmdEdit.SetWindowText(_T(""));  // Unicode 2006.05	

	m_MapCmd.RemoveKey(strName);

	ReloadList();
}

void CCmdSetDlg::ReloadList()
{
	m_CmdCombo.ResetContent();

	CString strKey, strVal;
	POSITION pos = m_MapCmd.GetStartPosition();
	while (pos)
	{
		m_MapCmd.GetNextAssoc(pos, strKey, strVal);
		m_CmdCombo.AddString(strKey);
	}	
}

void CCmdSetDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CDialog::OnClose();
}

void CCmdSetDlg::OnCbnCloseupPpCmdlist()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CCmdSetDlg::OnCbnEditupdatePpCmdlist()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CCmdSetDlg::OnCbnSelchangePpCmdlist()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CString strName, strCon;
	m_CmdCombo.GetLBText(m_CmdCombo.GetCurSel(), strName);
	if (strName.IsEmpty())	return;

	m_MapCmd.Lookup(strName, strCon);
	m_CmdEdit.SetWindowText(strCon);

    // 사용 항목 저장..
	CpCoVariable LastSel(_T("CmdUtil\\nLastSel"));  // Unicode 2006.05	
	LastSel = m_CmdCombo.GetCurSel();
}


