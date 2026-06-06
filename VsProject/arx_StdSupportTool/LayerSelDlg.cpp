// LayerSelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LayerSelDlg.h"
#include "AcadColor.h"

// LayerSelDlg dialog

IMPLEMENT_DYNAMIC(LayerSelDlg, CDialog)

LayerSelDlg::LayerSelDlg(int mode, CWnd* pParent /*=NULL*/)
	: CDialog(LayerSelDlg::IDD, pParent)
{
	m_iExeMode = mode;
}

LayerSelDlg::~LayerSelDlg()
{
}

void LayerSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_STLAY, m_SLayListCtrl);
}


BEGIN_MESSAGE_MAP(LayerSelDlg, CDialog)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_STLAY, OnNMDblclkListStlay)
	ON_CBN_SELCHANGE(IDC_CB_BIG, OnCbnSelchangeCbBig)
	ON_CBN_SELCHANGE(IDC_CB_MID, OnCbnSelchangeCbMid)
END_MESSAGE_MAP()


// LayerSelDlg message handlers
BOOL LayerSelDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	if(m_iExeMode == 0)
		SetWindowText(_T("표준 레이어 생성"));
	else if(m_iExeMode == 1)
		SetWindowText(_T("객체 표준 레이어 변경"));
	else
		SetWindowText(_T("현재 표준 레이어 변경"));

	if(!InitStdLayerList()){
		return FALSE;
	}

	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");

	POSITION pos = m_stdLayList.GetHeadPosition();
	STDLAY* pFirstLay = m_stdLayList.GetAt(pos);
	sTempGroup1 = pFirstLay->sGroup1;
	rg_SetCombo(this, IDC_CB_BIG, pFirstLay->sGroup1);
	sTempGroup2 = pFirstLay->sGroup2;
	rg_SetCombo(this, IDC_CB_MID, pFirstLay->sGroup2);
	while(pos){
		STDLAY* pLay = m_stdLayList.GetNext(pos);	
		if(sTempGroup1 != pLay->sGroup1){
			rg_SetCombo(this, IDC_CB_BIG, pLay->sGroup1);
			sTempGroup1 = pLay->sGroup1;
		}
		if(sTempGroup2 != pLay->sGroup2){
			rg_SetCombo(this, IDC_CB_MID, pLay->sGroup2);
			sTempGroup2 = pLay->sGroup2;
		}
	}

	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	rg_GetCombo(this, IDC_CB_MID, sTempGroup2);

	SetSTListData(sTempGroup1, sTempGroup2, true);

	return TRUE;
}

void LayerSelDlg::SetSTListData(CString sGroup1, CString sGroup2, BOOL binit)
{
	CRect rect;
	m_SLayListCtrl.GetClientRect(&rect);

	int nColWid[] = {(int)((rect.Width() - 16)*0.1), 
					 (int)((rect.Width() - 16)*0.1),
					 (int)((rect.Width() - 16)*0.2), 
					 (int)((rect.Width() - 16)*0.1), 
					 (int)((rect.Width() - 16)*0.1), 
				     (int)((rect.Width() - 16)*0.1), 
					 (int)((rect.Width() - 16)*0.1),
					 (int)((rect.Width() - 16)*0.2)}; 
	if(binit)
	{		
		m_SLayListCtrl.InsertColumn(0, _T("분류"), LVCFMT_LEFT, nColWid[0]);
		m_SLayListCtrl.InsertColumn(1, _T("레벨"), LVCFMT_LEFT, nColWid[1]);
		m_SLayListCtrl.InsertColumn(2, _T("레이어"), LVCFMT_LEFT, nColWid[2]);
		m_SLayListCtrl.InsertColumn(3, _T("요소"), LVCFMT_LEFT, nColWid[3]);
		m_SLayListCtrl.InsertColumn(4, _T("색상"), LVCFMT_LEFT, nColWid[4]);
		m_SLayListCtrl.InsertColumn(5, _T("선종류"), LVCFMT_LEFT, nColWid[5]);
		m_SLayListCtrl.InsertColumn(6, _T("선굵기"), LVCFMT_LEFT, nColWid[6]);
		m_SLayListCtrl.InsertColumn(7, _T("설명"), LVCFMT_LEFT, nColWid[7]);
		
		long wstyle = GetWindowLong(m_SLayListCtrl.m_hWnd, GWL_STYLE);
		wstyle &= ~LVS_SINGLESEL;
		if(m_iExeMode != 0)
			wstyle |= LVS_SINGLESEL;
		SetWindowLong(m_SLayListCtrl.m_hWnd, GWL_STYLE, wstyle);
		
		m_SLayListCtrl.SetExtendedStyle(LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
		m_SLayListCtrl.SetSortable(FALSE);
		
	}
	else
	{
		m_SLayListCtrl.DeleteAllItems();
	}
	
	m_SLayListCtrl.LockWindowUpdate();

	int index = 0;
	CString sTempGroup3 = _T("");
	POSITION pos = m_stdLayList.GetHeadPosition();
	while(pos){
		STDLAY* pLay = m_stdLayList.GetNext(pos);			
		if(sGroup1 == pLay->sGroup1 && sGroup2 == pLay->sGroup2)
		{
			m_SLayListCtrl.InsertItem(index, _T(""));
				
			if(sTempGroup3 != pLay->sGroup3)
			{
				m_SLayListCtrl.SetItemText(index, 0, pLay->sGroup3);
				sTempGroup3 = pLay->sGroup3;
			}
			else
			{
				m_SLayListCtrl.SetItemText(index, 0, _T(""));
			}
			
			COLORREF rgb = AcadRgb(rg_atoi(pLay->sColor));
			m_SLayListCtrl.SetItemText(index, 1, pLay->sLevel);
			m_SLayListCtrl.SetItemText(index, 2, pLay->sLayer);
			m_SLayListCtrl.SetItemText(index, 3, pLay->sType);
			m_SLayListCtrl.SetItemText(index, 4, pLay->sColor);
			m_SLayListCtrl.SetItemBkColor(index, 4, rgb, false);
			m_SLayListCtrl.SetItemTextColor(index, 4, CompleRgb(rgb), false);
			m_SLayListCtrl.SetItemText(index, 5, pLay->sLinetype);
			m_SLayListCtrl.SetItemText(index, 6, pLay->sLweight);
			m_SLayListCtrl.SetItemText(index, 7, pLay->sDoc);
			index++;
		}
	}
	
	m_SLayListCtrl.UnlockWindowUpdate();
}

BOOL LayerSelDlg::InitStdLayerList()
{
	CString strmap = acpxDataLocation(8) + _T("\\") + _T("std_layer.map");
	return m_stdLayList.Load(strmap);
}

void LayerSelDlg::OnNMDblclkListStlay(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	if(m_iExeMode != 0)
		OnOK();
}

void LayerSelDlg::OnCbnSelchangeCbBig()
{
	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");
	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	
	rg_DeleteAllCombo(this, IDC_CB_MID);;


	POSITION pos = m_stdLayList.GetHeadPosition();
	STDLAY* pFirstLay = m_stdLayList.GetAt(pos);
	sTempGroup2 = pFirstLay->sGroup2;
	rg_SetCombo(this, IDC_CB_MID, pFirstLay->sGroup2);
	while(pos){
		STDLAY* pLay = m_stdLayList.GetNext(pos);	
		if(sTempGroup1 == pLay->sGroup1 && sTempGroup2 != pLay->sGroup2){
			rg_SetCombo(this, IDC_CB_MID, pLay->sGroup2);
			sTempGroup2 = pLay->sGroup2;
		}
	}

	OnCbnSelchangeCbMid();
}

void LayerSelDlg::OnCbnSelchangeCbMid()
{
	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");
	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	rg_GetCombo(this, IDC_CB_MID, sTempGroup2);
	
	SetSTListData(sTempGroup1, sTempGroup2);	
}

void LayerSelDlg::OnOK()
{
	CDWordArray anIndexes;
    POSITION pos = m_SLayListCtrl.GetFirstSelectedItemPosition();
	while(pos){
		anIndexes.Add(m_SLayListCtrl.GetNextSelectedItem(pos));
	}
	
	m_SelLayerList.RemoveAll();

	int index = 0;
	int nSize = anIndexes.GetSize();
	while(index < nSize){
		CString sLay;
		STDLAY  LayInfo;
		sLay = m_SLayListCtrl.GetItemText(anIndexes[index++],2);
		STDLAY* pData = m_stdLayList.GetData(sLay);
		if(pData != NULL){
			m_SelLayerList.Append(*pData);
		}

	}

	CDialog::OnOK();
}


