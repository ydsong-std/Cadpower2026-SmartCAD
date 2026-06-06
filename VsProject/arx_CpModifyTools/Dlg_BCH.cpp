// Dlg_BCH.cpp : implementation file
//

#include "stdafx.h"
#include "Dlg_BCH.h"
#include "maarx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "maBlockItem.h"
/////////////////////////////////////////////////////////////////////////////
// Dlg_BCH dialog


Dlg_BCH::Dlg_BCH(CWnd* pParent /*=NULL*/)
	: CDialog(Dlg_BCH::IDD, pParent)
{
	//{{AFX_DATA_INIT(Dlg_BCH)
	m_nSelOpt = -1;
	m_stNew = _T("");
	m_stOld = _T("");
	//}}AFX_DATA_INIT
	m_psaBlock = NULL;
}


void Dlg_BCH::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(Dlg_BCH)
	DDX_Control(pDX, IDC_BCH_LIST, m_ctrlBlockList);
	DDX_Radio(pDX, IDC_RADIO_OLD, m_nSelOpt);
	DDX_Text(pDX, IDC_EDIT_NEW, m_stNew);
	DDX_Text(pDX, IDC_EDIT_OLD, m_stOld);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(Dlg_BCH, CDialog)
	//{{AFX_MSG_MAP(Dlg_BCH)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_BCH_LIST, OnItemchangedChyList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Dlg_BCH message handlers

void Dlg_BCH::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData();
//-- by iknow... 2003.05.23 --//
	if(m_stOld.IsEmpty() || m_stNew.IsEmpty())
//	if(m_stNew.IsEmpty() || m_stNew.IsEmpty())
	{
		AfxMessageBox(_T("Old Name 또는 New Name에 정보가 없습니다."));	
		return;
	}
//-- by iknow... 2003.05.23 --//
	if(!IsInsertBlock(m_stOld))
//	if(!IsInsertBlock(m_stOld) || !IsInsertBlock(m_stNew))
	{
		AfxMessageBox(_T("작업 도면에 삽입된 Block이 아닙니다."));	
		return;
	}	
	CDialog::OnOK();
}

void Dlg_BCH::InitMatListHeader()
{
	// Setting ListCtrl Header
	//
	int i;
	int nColNum = 1;
	int colWid[] = {150};
	//int iItem = 0, iSubItem, iActualItem;
	LV_COLUMN	lvcolumn;
	//LV_ITEM lvitem;
	TCHAR rgtsz[1][15] = {
			_T("Block Name")
	};


	for(i=0; i<nColNum; i++){
		lvcolumn.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH | LVCF_ORDER;
		lvcolumn.fmt = LVCFMT_LEFT;
		lvcolumn.pszText = rgtsz[i];
		lvcolumn.iSubItem = i;
		lvcolumn.iOrder = i;
		lvcolumn.cx = colWid[i];//rect.Width() / 4;  
		m_ctrlBlockList.InsertColumn(i, &lvcolumn);  
	}
}

void Dlg_BCH::InitMatList()
{
	// Setting ListCtrl Header
	int iItem = 0, iSubItem, iActualItem;
	LV_ITEM lvitem;
	CString msg;
	iActualItem = 0;

	if(m_psaBlock == NULL)
		return;
	for(int i=0; i<m_psaBlock->GetSize(); i++)
	{
		lvitem.mask = LVIF_TEXT | (iSubItem == 0? LVIF_IMAGE : 0);
		lvitem.iItem = i;//(iSubItem == 0)? iItem : iActualItem;
		lvitem.iSubItem = 0;
		lvitem.iImage = (iItem%2)?0:2;

		// Data Setting LV_ITEM;
		msg =  m_psaBlock->GetAt(i);		// x64...
		lvitem.pszText = msg.GetBuffer(msg.GetLength());

		// Insert Data from ListCtrl
		iActualItem = m_ctrlBlockList.InsertItem(&lvitem);
	}
}

BOOL Dlg_BCH::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	InitMatListHeader();
	InitMatList();	
	m_nSelOpt = 0;
	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void Dlg_BCH::OnItemchangedChyList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	int nSel = pNMListView->iItem;
	CString strText = m_ctrlBlockList.GetItemText(nSel,0);
	UpdateData();
	if(m_nSelOpt == 0)
	{
		m_stOld = strText;
	}
	else if (m_nSelOpt == 1)
	{
		m_stNew = strText;
	}
	UpdateData(false);
	*pResult = 0;
}

bool Dlg_BCH::IsInsertBlock(const CString &blockName)
{
	return maarx::IsInsertedBlockReference(blockName);
}

void Dlg_BCH::SetBlockNamePtr(CStringArray *psaName)
{
	m_psaBlock = psaName;
}
