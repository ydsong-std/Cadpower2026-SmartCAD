// PreviewFileDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "DwgButton.h"
#include "PreviewFileDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPreviewFileDlg

IMPLEMENT_DYNAMIC(CPreviewFileDlg, CFileDialog)

CPreviewFileDlg::CPreviewFileDlg(BOOL bOpenFileDialog, LPCTSTR lpszDefExt, LPCTSTR lpszFileName,
		DWORD dwFlags, LPCTSTR lpszFilter, CWnd* pParentWnd) :
#if (_MFC_VER < 0x0900)
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd, 0)
#else
		CFileDialog(bOpenFileDialog, lpszDefExt, lpszFileName, dwFlags, lpszFilter, pParentWnd, 0, false)
#endif
{
//-- by iknow... 2006.6.16 --//
	m_ofn.Flags = dwFlags | OFN_EXPLORER | OFN_ENABLETEMPLATE | OFN_ENABLEHOOK;
	//m_ofn.Flags |= (OFN_EXPLORER | OFN_ENABLETEMPLATE);
	m_ofn.hInstance = _hdllInstance;
	m_ofn.lpTemplateName = MAKEINTRESOURCE(IDD_DIALOG_FILEDIA);

	m_strToName = _T("");
	m_bMultiBlockSelect = FALSE;
}

void CPreviewFileDlg::DoDataExchange(CDataExchange* pDX)
{
	CFileDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_LIST_FILEBLOCK, m_lcFileBlock);
	DDX_Text(pDX, IDC_EDIT_TONAME, m_strToName);
}

BEGIN_MESSAGE_MAP(CPreviewFileDlg, CFileDialog)
	//{{AFX_MSG_MAP(CPreviewFileDlg)
	//}}AFX_MSG_MAP
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_FILEBLOCK, OnItemchangedListBlock)
	ON_EN_CHANGE(IDC_EDIT_TONAME, OnChangeEditToName)
END_MESSAGE_MAP()


BOOL CPreviewFileDlg::OnInitDialog() 
{
	CFileDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_bcPreview.Attach(IDC_DWG_PREVIEW, this);
	m_bcPreview.SetBkColor(RGB(255, 255, 255));

	if (!m_bMultiBlockSelect) m_lcFileBlock.ModifyStyle(0, LVS_SINGLESEL);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
/*
void CPreviewFileDlg::OnOK()
{
	m_strBlockList.RemoveAll();

	int nIndex = m_lcFileBlock.GetNextItem(-1, LVNI_SELECTED);
	while (nIndex >= 0) {
		m_strBlockList.AddTail(m_lcFileBlock.GetBlockName(nIndex));
		nIndex = m_lcFileBlock.GetNextItem(nIndex, LVNI_SELECTED);
	}

	CFileDialog::OnOK();
}
*/
void CPreviewFileDlg::OnFileNameChange() 
{
	CFileDialog::OnFileNameChange();

	m_bcPreview.LoadDwgBitmap(GetPathName(), false);
	m_strBlockList.RemoveAll();
	m_strBlock.Empty();
	m_strToName = GetFileTitle();

//-- by iknow... 2006.6.16 --// 
	if ( !m_strToName.IsEmpty() && (m_strToName.GetAt(1) == _T('\"')) ) 	//	if (m_strToName.GetAt(1) == _T('\"')) 
		m_strToName.Empty();

//	AcDbDatabase DB(false); // for R14
	AcDbDatabase DB(false, true); // for R15

//-- by iknow... 2005.10.5 --//		
	if (DB.readDwgFile(GetPathName(), (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare) == Acad::eOk)
//	if (DB.readDwgFile(GetPathName()) == Acad::eOk)
		m_lcFileBlock.Init(&DB);
	else m_lcFileBlock.DeleteAllItems();

	UpdateData(FALSE);
}

void CPreviewFileDlg::OnFolderChange() 
{
	CFileDialog::OnFolderChange();

	m_strBlockList.RemoveAll();
	m_strBlock.Empty();
	m_strToName.Empty();
	m_lcFileBlock.DeleteAllItems();

	UpdateData(FALSE);
}

void CPreviewFileDlg::OnItemchangedListBlock(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	if (pNMListView->uChanged != LVIF_STATE) {
		*pResult = 0;
		return;
	}

	UINT uOld = pNMListView->uOldState;
	UINT uNew = pNMListView->uNewState;
	if (!((uNew^uOld)&LVIS_SELECTED)) {
		*pResult = 0;
		return;
	}
	
	UpdateData(TRUE);

	// multi selection mode...
	m_strBlockList.RemoveAll();
	m_strBlock.Empty();
	int nIndex = m_lcFileBlock.GetNextItem(-1, LVNI_SELECTED);
	while (nIndex >= 0) {
		m_strBlockList.AddTail(m_lcFileBlock.GetBlockName(nIndex));
		nIndex = m_lcFileBlock.GetNextItem(nIndex, LVNI_SELECTED);
	}
	if (m_strBlockList.GetCount() > 1) {
		m_strBlock = m_strBlockList.GetHead();
		m_strToName.Empty();
	} else if (m_strBlockList.GetCount() == 1) {
		m_strBlock = m_strBlockList.GetHead();
		//m_strToName = m_strBlock + "@" + GetFileTitle();
		m_strToName = m_strBlock;
	} else m_strToName = GetFileTitle();
/*
	// single selection mode...
	int nIndex = m_lcFileBlock.GetNextItem(-1, LVNI_SELECTED);
	if (nIndex >= 0) {
		m_strBlock = m_lcFileBlock.GetBlockName(nIndex);
		m_strToName = m_strBlock + "@" + GetFileTitle();
	} else {
		m_strBlock.Empty();
		m_strToName = GetFileTitle();
	}
*/
	UpdateData(FALSE);

	*pResult = 0;
}

void CPreviewFileDlg::OnChangeEditToName()
{
	UpdateData(TRUE);
}

