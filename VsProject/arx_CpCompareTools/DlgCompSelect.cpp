// DlgCompSelect.cpp : implementation file
//

#include "stdafx.h"
#include "DlgCompSelect.h"




BOOL ShellExec(LPCTSTR lpszExe, LPCTSTR lpszParam, LPCTSTR lpszDir, WORD wShowWindow)
{
	SHELLEXECUTEINFO execInfo;
	BOOL bResult;
	::ZeroMemory(&execInfo, sizeof(SHELLEXECUTEINFO));
	execInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	execInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
	execInfo.lpFile = lpszExe;
	execInfo.lpVerb = __TEXT("open");
	execInfo.lpParameters = lpszParam;
	execInfo.lpDirectory = lpszDir;
	execInfo.nShow = (int)wShowWindow;
	bResult = ::ShellExecuteEx(&execInfo);
	return bResult;
}

// DlgCompSelect dialog

IMPLEMENT_DYNAMIC(DlgCompSelect, CDialog)

DlgCompSelect::DlgCompSelect(CWnd* pParent /*=NULL*/)
	: CDialog(DlgCompSelect::IDD, pParent)
{
}

DlgCompSelect::~DlgCompSelect()
{
}

void DlgCompSelect::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_CBString(pDX, IDC_COMP_COMBO1, m_strCombo1);
	DDX_CBString(pDX, IDC_COMP_COMBO2, m_strCombo2);
	DDX_Control(pDX, IDC_COMP_COMBO1, m_Combo1);
	DDX_Control(pDX, IDC_COMP_COMBO2, m_Combo2);
}


BEGIN_MESSAGE_MAP(DlgCompSelect, CDialog)
	ON_BN_CLICKED(IDC_COMP_BUTTON1, OnBnClickedCompButton1)
	ON_BN_CLICKED(IDC_COMP_BUTTON2, OnBnClickedCompButton2)
	ON_CBN_SELENDOK(IDC_COMP_COMBO1, OnCbnSelendokCompCombo1)
	ON_CBN_SELENDOK(IDC_COMP_COMBO2, OnCbnSelendokCompCombo2)
END_MESSAGE_MAP()


BOOL DlgCompSelect::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  Add extra initialization here
	// 도면명 기록
	LoadComboData();

	LoadProfile(TRUE);
	m_Combo1.SetWindowText(m_strCombo1);
	m_Combo2.SetWindowText(m_strCombo2);

	UpdateData(TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void DlgCompSelect::LoadProfile(BOOL bLoad)
{
	CString strSec = _T("DlgCompare");
	CString strIni = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");
	if (bLoad)
	{
		_LoadPro(strSec, _T("strCombo1"), m_strCombo1, _T(""), strIni);
		_LoadPro(strSec, _T("strCombo2"), m_strCombo2, _T(""), strIni);
		_LoadPro(strSec, _T("strExplorerUsed"), m_strExplorerUsed, _T(""), strIni);
	}
	else
	{
		_SavePro(strSec, _T("strCombo1"), m_strCombo1, strIni);
		_SavePro(strSec, _T("strCombo2"), m_strCombo2, strIni);
		_SavePro(strSec, _T("strExplorerUsed"), m_strExplorerUsed, strIni);
	}
}

void DlgCompSelect::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class

	m_Combo1.GetWindowText(m_strCombo1);
	m_Combo2.GetWindowText(m_strCombo2);

	// 도면 검사..
	if (m_strCombo1.CollateNoCase(m_strCombo2)==0)
	{
		AfxMessageBox(_T("동일한 도면이 선택되었습니다."));
		return;
	}
	CString strMsg;
	CFileFind ff;
	if (!ff.FindFile(m_strCombo1))
	{		
		strMsg.Format(_T("도면을 찾을수 없습니다!\n%s"), m_strCombo1);
		AfxMessageBox(strMsg);
		return;
	}
	if (!ff.FindFile(m_strCombo2))
	{		
		strMsg.Format(_T("도면을 찾을수 없습니다!\n%s"), m_strCombo2);
		AfxMessageBox(strMsg);
		return;
	}

	LoadProfile(FALSE);

	CString strTarget;
	strTarget.Format(_T("\"%s\\compdwg\\compdwg.exe\""), acpxLocation());

	CString strParam;
	strParam.Format(_T("/file1:\"%s\" /file2:\"%s\" /key:\"CP5981486\"") , m_strCombo1, m_strCombo2);

	ShellExec(strTarget, strParam, _T(""), SW_SHOWNORMAL);

	CDialog::OnOK();
}

// DlgCompSelect message handlers

void DlgCompSelect::OnBnClickedCompButton1()
{
	// TODO: Add your control notification handler code here
	if (Explorer(m_strCombo1))
		m_Combo1.SetWindowText(m_strCombo1);
}

void DlgCompSelect::OnBnClickedCompButton2()
{
	// TODO: Add your control notification handler code here
	if (Explorer(m_strCombo2))
		m_Combo2.SetWindowText(m_strCombo2);
}


// 콤보에 선택도면 반영..
void DlgCompSelect::LoadComboData()
{
	AcApDocumentIterator* pIter = acDocManager->newAcApDocumentIterator();

	for (;!pIter->done();pIter->step())
	{
		AcApDocument* pDoc = pIter->document();
		if (pDoc)
		{
			TCHAR szDrive[_MAX_DRIVE] = {0};  
			TCHAR szPath[_MAX_PATH] = {0};  
			TCHAR szFilename[_MAX_FNAME] = {0};   
			TCHAR szExt[_MAX_EXT] = {0};
			_tsplitpath(pDoc->docTitle(), szDrive, szPath, szFilename, szExt);  

			CString strItem(szFilename);
			strItem += szExt;
			m_Combo1.AddString(strItem);
			m_Combo2.AddString(strItem);

			m_strArrayDwgPath.Add(pDoc->fileName());			 
		}
	}
}

// 탐색후 지정한 스트링에 넣어주기...
BOOL DlgCompSelect::Explorer(CString& rString)
{
	// TODO: Add your control notification handler code here

	struct resbuf rb;
	if (acedGetFileD(_T("비교 도면 선택"), m_strExplorerUsed, _T("dwg;dwt"), 18, &rb) != RTNORM)	return FALSE;  
	rString = rb.resval.rstring;
	free(rb.resval.rstring);

	TCHAR szDrive[_MAX_DRIVE] = {0};  
	TCHAR szPath[_MAX_PATH] = {0};  
	TCHAR szFilename[_MAX_FNAME] = {0};   
	TCHAR szExt[_MAX_EXT] = {0};
	_tsplitpath(rString, szDrive, szPath, szFilename, szExt);  

	// 사용 경로 추가..
	m_strExplorerUsed = szDrive;
	m_strExplorerUsed += szPath;

	return TRUE;
}

void DlgCompSelect::OnCbnSelendokCompCombo1()
{
	// TODO: Add your control notification handler code here
	int nSel = m_Combo1.GetCurSel();
	int nSize = m_strArrayDwgPath.GetSize();
	if (nSel!=CB_ERR && nSize>nSel)
	{
		m_Combo1.DeleteString(nSize);
		m_strCombo1 = m_strArrayDwgPath.GetAt(nSel);
		m_Combo1.AddString(m_strCombo1);
		m_Combo1.SetCurSel(nSize);
		m_Combo1.SetEditSel(0, -1);
	}
}

void DlgCompSelect::OnCbnSelendokCompCombo2()
{
	// TODO: Add your control notification handler code here
	int nSel = m_Combo2.GetCurSel();
	int nSize = m_strArrayDwgPath.GetSize();
	if (nSel!=CB_ERR && nSize>nSel)
	{
		m_Combo2.DeleteString(nSize);
		m_strCombo2 = m_strArrayDwgPath.GetAt(nSel);
		m_Combo2.AddString(m_strCombo2);
		m_Combo2.SetCurSel(nSize);
		m_Combo2.SetEditSel(0, -1);
	}
}


//////////////////////////////////////////////////////////////////////////


