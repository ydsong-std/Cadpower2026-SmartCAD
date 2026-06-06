// WorkHistoryDlg.cpp : implementation file
//

#include "stdafx.h"
#include "WorkHistoryDlg.h"
#include "WorkPaletteMan.h"

// WorkHistoryDlg dialog

IMPLEMENT_DYNAMIC(WorkHistoryDlg, CDialog)

WorkHistoryDlg::WorkHistoryDlg(CWnd* pParent /*=NULL*/)
	: CDialog(WorkHistoryDlg::IDD, pParent)
{

}

WorkHistoryDlg::~WorkHistoryDlg()
{
}

void WorkHistoryDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_WORKLIST, m_WorkListCtrl);
	DDX_Control(pDX, IDC_BTN_ADD, m_BtnAdd);
	DDX_Control(pDX, IDC_BTN_INSERT, m_BtnInsert);
	DDX_Control(pDX, IDC_BTN_DEL, m_BtnDel);
	DDX_Control(pDX, IDC_BTN_DROP, m_BtnDrop);
}


BEGIN_MESSAGE_MAP(WorkHistoryDlg, CDialog)
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_ADD, OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_INSERT, OnBnClickedBtnInsert)
	ON_BN_CLICKED(IDC_BTN_DEL, OnBnClickedBtnDel)
	ON_BN_CLICKED(IDC_BTN_DROP, OnBnClickedBtnDrop)
	ON_NOTIFY(NM_DBLCLK, IDC_WORKLIST, OnNMDblclkListStlay)
	ON_NOTIFY(LVN_KEYDOWN, IDC_WORKLIST, OnLvnKeydownWorkList)
END_MESSAGE_MAP()


// WorkHistoryDlg message handlers
// WorkSelectDlg message handlers
BOOL WorkHistoryDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnAdd.SetBitmapMode(IDB_BITMAP_ADD, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnInsert.SetBitmapMode(IDB_BITMAP_INSERT, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnDel.SetBitmapMode(IDB_BITMAP_DEL, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnDrop.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnAdd.SetTooltipText(_T("추가"));
	m_BtnInsert.SetTooltipText(_T("삽입"));
	m_BtnDel.SetTooltipText(_T("삭제"));
	m_BtnDrop.SetTooltipText(_T("열기"));

	m_BtnAdd.SetFlat(true);
	m_BtnInsert.SetFlat(true);
	m_BtnDel.SetFlat(true);
	m_BtnDrop.SetFlat(true);

	InitList();
	ResetList();

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void WorkHistoryDlg::InitList()
{
	m_WorkListCtrl.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	m_WorkListCtrl.SetGridLines(FALSE);
	m_WorkListCtrl.SetSortable(FALSE);
	m_WorkListCtrl.SetTitletipEnable(TRUE);
	m_WorkListCtrl.SetTitletipByLow(TRUE);
	m_WorkListCtrl.InsertColumn(0, _T("최근 작업 도면"), LVCFMT_LEFT);
}

void WorkHistoryDlg::ResetList()
{
	CStringList strlist;
	WorkPaletteMan::GetResentFile(strlist);
	m_WorkListCtrl.DeleteAllItems();

	POSITION pos = strlist.GetHeadPosition();
	while (pos) {
		CString sItem = strlist.GetNext(pos); 
		int index = m_WorkListCtrl.InsertItem(m_WorkListCtrl.GetItemCount(), rg_getFileName(sItem));
		m_WorkListCtrl.SetItemTitletip(index, sItem, false);
	}
}

bool WorkHistoryDlg::InsertHistory(CString sFile, int index)
{
	if (!rg_ExistFile(sFile)) return false;    

	int CNT = m_WorkListCtrl.GetItemCount();
	for(int in=0; in<CNT; in++)
	{
        CString sTT = m_WorkListCtrl.GetItemTitletip(in);
		if (sFile.CompareNoCase(sTT)==0)
			m_WorkListCtrl.DeleteItem(in);
	}

	int nItem=0;
	if(index == WorkPaletteMan::SM_HEAD)
	{
		nItem = m_WorkListCtrl.InsertItem(0, rg_getFileName(sFile));
		m_WorkListCtrl.SetItemTitletip(nItem, sFile, false);

		return WorkPaletteMan::RegResentFile(sFile.GetBuffer(sFile.GetLength()-1), WorkPaletteMan::SM_HEAD);
	}
	else if(index == WorkPaletteMan::SM_TAIL)
	{
		nItem = m_WorkListCtrl.InsertItem(m_WorkListCtrl.GetItemCount(), rg_getFileName(sFile));
		m_WorkListCtrl.SetItemTitletip(nItem, sFile, false);

		return WorkPaletteMan::RegResentFile(sFile.GetBuffer(sFile.GetLength()-1), WorkPaletteMan::SM_TAIL);
	}
	else
	{
		nItem = m_WorkListCtrl.InsertItem(index, rg_getFileName(sFile));
		m_WorkListCtrl.SetItemTitletip(nItem, sFile, false);

		return WorkPaletteMan::RegResentFile(sFile.GetBuffer(sFile.GetLength()-1), index);
	}

	return false;
}

void WorkHistoryDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	
	CRect cRC;
	GetClientRect(&cRC);	
	
	cRC.top += 23;
	m_WorkListCtrl.MoveWindow(cRC);

	m_WorkListCtrl.SetColumnWidth(0, cRC.Width());
}

BOOL WorkHistoryDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN){
		if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void WorkHistoryDlg::OnBnClickedBtnAdd()
{
	TCHAR szFilter[] = _T("AutoCad File Format(.DWG) | *.DWG||");
	CFileDialog dlg(true, _T("DWG"),_T(".dwg"), OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST, szFilter);
		
	CString sFile;
	dlg.m_ofn.lpstrFile = sFile.GetBuffer(1000 * (MAX_PATH+1) + 1);
	dlg.m_ofn.nMaxFile = 1000 * (MAX_PATH+1) + 1;

	if(IDOK == dlg.DoModal())
	{
		POSITION pos = dlg.GetStartPosition();
		while(pos)
		{
			CString sPath = dlg.GetNextPathName(pos);
			InsertHistory(sPath, WorkPaletteMan::SM_TAIL);
		}
	}
}

void WorkHistoryDlg::OnBnClickedBtnInsert()
{
	// TODO: Add your control notification handler code here
	TCHAR szFilter[] = _T("AutoCad File Format(.DWG) | *.DWG||");
	CFileDialog dlg(true, _T("DWG"),_T(".dwg"), OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT | OFN_FILEMUSTEXIST, szFilter);
		
	DWORD anSelIndexe = -1;
	POSITION pos = m_WorkListCtrl.GetFirstSelectedItemPosition();
	anSelIndexe = m_WorkListCtrl.GetNextSelectedItem(pos);
		
	if(anSelIndexe == -1)
		return;

	if(IDOK == dlg.DoModal())
	{
		pos = dlg.GetStartPosition();
		while(pos)
		{
			CString sPath = dlg.GetNextPathName(pos);
			InsertHistory(sPath, anSelIndexe);
		}
	}
}

void WorkHistoryDlg::OnBnClickedBtnDel()
{
	CDWordArray anSelIndexes;
    POSITION pos = m_WorkListCtrl.GetFirstSelectedItemPosition();
    while (pos)
    {
        anSelIndexes.Add(m_WorkListCtrl.GetNextSelectedItem(pos));
    }

    int nSize = anSelIndexes.GetSize();    
	while( nSize-- ){
        CString sTT = m_WorkListCtrl.GetItemTitletip(anSelIndexes[nSize]);
		m_WorkListCtrl.DeleteItem( anSelIndexes[nSize] );
		WorkPaletteMan::DelResentFile(sTT);
	}
}

void WorkHistoryDlg::OnBnClickedBtnDrop()
{
	CDWordArray anSelIndexes;
    POSITION pos = m_WorkListCtrl.GetFirstSelectedItemPosition();
    while (pos)
    {
        anSelIndexes.Add(m_WorkListCtrl.GetNextSelectedItem(pos));
    }

	int nSize = anSelIndexes.GetSize();    
	while( nSize-- ){
        CString sTT = m_WorkListCtrl.GetItemTitletip(anSelIndexes[nSize]);
		WorkPaletteMan::OpenDoc(sTT);
	}	
}

void WorkHistoryDlg::OnNMDblclkListStlay(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	DWORD anSelIndexe = -1;
	anSelIndexe = pNMListView->iItem;

	if(anSelIndexe == -1)
		return;
	
	CString sTT = m_WorkListCtrl.GetItemTitletip(anSelIndexe);
	WorkPaletteMan::OpenDoc(sTT);

}

void WorkHistoryDlg::OnLvnKeydownWorkList(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	
	 if (pLVKeyDow->wVKey == VK_DELETE)
     {
          OnBnClickedBtnDel();
     }
	
	*pResult = 0;
}