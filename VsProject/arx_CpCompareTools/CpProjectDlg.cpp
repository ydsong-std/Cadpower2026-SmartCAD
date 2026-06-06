// CpProjectDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "CpMetaData.h"
#include "CpConfigDlg.h"
#include "CpProjectDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//struct metadata input;
//CpMetaData input;

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

/////////////////////////////////////////////////////////////////////////////
// CpProjectDlg dialog


CpProjectDlg::CpProjectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpProjectDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpProjectDlg)
	m_nType = 0; // 이걸 막는다고 해서 이전의 선택값이 유지되진 않는다...
	m_strSource = _T("");
	m_lbTargetList.ResetContent();
	//}}AFX_DATA_INIT
}


void CpProjectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpProjectDlg)
	DDX_CBIndex(pDX, IDC_TYPE_COMBO, m_nType);
	DDX_Text(pDX, IDC_SOURCE_EDIT, m_strSource);
	DDX_Control(pDX, IDC_TARGET_LISTBOX, m_lbTargetList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpProjectDlg, CDialog)
	//{{AFX_MSG_MAP(CpProjectDlg)
	ON_BN_CLICKED(IDC_SOURCE_BUTTON, OnSourceButton)
	ON_BN_CLICKED(IDC_TARGET_BUTTON, OnTargetButton)
	ON_WM_VKEYTOITEM()
	ON_BN_CLICKED(IDC_CONFIG_BUTTON, OnConfigButton)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpProjectDlg message handlers

BOOL CpProjectDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	input.ReadData();
	input.ReadLTData();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpProjectDlg::OnSourceButton() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CFileDialog dialog(TRUE, _T("dwg"), m_strSource, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,	
		_T("SmartCAD Drawing File (*.dwg)|*.dwg| All files (*.*)|*.*|"));	
	dialog.m_ofn.lpstrTitle = _T("기준 도면 선택");	
	if (dialog.DoModal()!=IDOK) return;

	m_strSource = dialog.GetPathName();

	UpdateData(FALSE);
}

void CpProjectDlg::OnTargetButton() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	int count = 0;//, index = m_lbTargetList.GetCaretIndex();	
//	if (m_lbTargetList.GetCount()==0 || index < 0) index = 0;

	CFileDialog dialog(TRUE, _T("dwg"), NULL, OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT,	
		_T("SmartCAD Drawing File (*.dwg)|*.dwg| All files (*.*)|*.*|"));	
	dialog.m_ofn.lpstrTitle = _T("대상 도면 선택");	
	dialog.m_ofn.lpstrFile = new TCHAR[1016]; // 이 값이 에러 안나는 최대 값이다. 
	dialog.m_ofn.lpstrFile[0] = _T('\0');	
	dialog.m_ofn.nMaxFile = 1016; // system이 다르면 이 부분에서 문제가 생길 지도...
	UINT ret = dialog.DoModal();
	if (ret != IDOK) return;
	//if (dialog.DoModal()!=IDOK) return;

	CString buf;
	CSize size;
	int columnWidth = 0;
	CDC *pDC = m_lbTargetList.GetDC();

	POSITION pos = dialog.GetStartPosition();
	while (pos!=NULL) {
		count++;
		buf = dialog.GetNextPathName(pos);
	
	//	if (count == 1 && pos == NULL) m_lbTargetList.AddString(buf);
		// 구현상의 어려움으로, 무조건 최하단에 추가하는 것으로 한다. 
		if (m_lbTargetList.FindString(0, buf) != LB_ERR) AfxMessageBox(_T("이미 목록에 입력된 파일입니다."));	
		else m_lbTargetList.AddString(buf); // 이렇게 add로 해야 sort가 먹는다. --;
	//	if (count == 1) index = m_lbTargetList.AddString(buf);
	//	else m_lbTargetList.InsertString(index, buf);

		size = pDC->GetTextExtent(buf);
		if (size.cx > columnWidth) columnWidth = size.cx;
	}
	int nDebug = m_lbTargetList.ReleaseDC(pDC);

	m_lbTargetList.SetHorizontalExtent(columnWidth);

	delete [] dialog.m_ofn.lpstrFile;
//	UpdateData(FALSE);
}

int CpProjectDlg::OnVKeyToItem(UINT nKey, CListBox* pListBox, UINT nIndex)
{
//	int nCount = m_lbTargetList.GetSelCount();
	int nCount = pListBox->GetSelCount();
	int *intarray = new int[nCount];

//	m_lbTargetList.GetSelItems(nCount, intarray);
	pListBox->GetSelItems(nCount, intarray); 

	int nOldDel = pListBox->GetCount();
	if (nKey == VK_DELETE) {
	//	for (int i=0; i<nCount; i++) {
		for (int i=nCount; i>0; i--) { // 아래에서부터 지워야 index가 안엉킨다.
		//	int debug = intarray[i-1];

		//	m_lbTargetList.DeleteString(intarray[i]);
		//	pListBox->DeleteString(intarray[i]);
			pListBox->DeleteString(intarray[i-1]); 
		}
	}

	delete [] intarray;
	return -1;
}

void CpProjectDlg::OnConfigButton()
{
	input.m_bScriptOn = FALSE; // 파일 스크립트에서 data를 읽어오는 것을 막기 위함.

	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.20 --//
	CpConfigDlg dlg;
	dlg.DoModal();
}

void CpProjectDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();

	if (m_strSource.IsEmpty() || m_lbTargetList.GetCount() < 1) {
		AfxMessageBox(_T("유효하지 않은 경로 또는 파일명입니다."));	
		return;
	}

	input.m_nType = m_nType;
	input.m_strSource = m_strSource;
	input.m_strTargetList.RemoveAll();
	TCHAR buf[_MAX_PATH];	
	for (int i=0; i<m_lbTargetList.GetCount(); i++) {
		m_lbTargetList.GetText(i, buf);
		input.m_strTargetList.AddTail(buf);
	}
	
	CDialog::OnOK();
}
