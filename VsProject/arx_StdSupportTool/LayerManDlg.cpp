// LayerManDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LayerManDlg.h"
#include "AcadColor.h"

#include "LayerManPropDlg.h"

// LayerManDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(LayerManDlg, CDialog)

LayerManDlg::LayerManDlg(CWnd* pParent /*=NULL*/)
	: CDialog(LayerManDlg::IDD, pParent)
{

}

LayerManDlg::~LayerManDlg()
{
}

void LayerManDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_EDIT, m_BtnEdit);
	DDX_Control(pDX, IDC_BTN_ADD, m_BtnAdd);
	DDX_Control(pDX, IDC_BTN_INSERT, m_BtnInsert);
	DDX_Control(pDX, IDC_BTN_DEL, m_BtnDel);
	DDX_Control(pDX, IDC_LIST_STLAY, m_SLayListCtrl);
}


BEGIN_MESSAGE_MAP(LayerManDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_EDIT, OnBnClickedBtnEdit)
	ON_BN_CLICKED(IDC_BTN_ADD, OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_BTN_INSERT, OnBnClickedBtnInsert)
	ON_BN_CLICKED(IDC_BTN_DEL, OnBnClickedBtnDel)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_STLAY, OnNMDblclkListStlay)
	ON_CBN_SELCHANGE(IDC_CB_BIG, OnCbnSelchangeCbBig)
	ON_CBN_SELCHANGE(IDC_CB_MID, OnCbnSelchangeCbMid)
END_MESSAGE_MAP()

// LayerManDlg 메시지 처리기입니다.

BOOL LayerManDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnEdit.SetBitmapMode(IDB_BITMAP_EDIT, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnAdd.SetBitmapMode(IDB_BITMAP_ADD, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnInsert.SetBitmapMode(IDB_BITMAP_INSERT, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnDel.SetBitmapMode(IDB_BITMAP_DEL, 0, RGB(255,255,255), bkColor, 0); 

	m_BtnEdit.SetFlat(true);
	m_BtnAdd.SetFlat(true);
	m_BtnInsert.SetFlat(true);
	m_BtnDel.SetFlat(true);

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

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void LayerManDlg::SetSTListData(CString sGroup1, CString sGroup2, BOOL binit)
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

BOOL LayerManDlg::InitStdLayerList()
{
	CString strmap = acpxDataLocation(8) + _T("\\") + _T("std_layer.map");
	return m_stdLayList.Load(strmap);
}

void LayerManDlg::OnBnClickedBtnEdit()
{
	LayerManPropDlg dlg;
	dlg.m_title = _T("표준 레이어 수정");
	dlg.m_DlgMode = 1;

	DWORD anSelIndexe;
    POSITION pos = m_SLayListCtrl.GetFirstSelectedItemPosition();
    anSelIndexe = m_SLayListCtrl.GetNextSelectedItem(pos);

	if(anSelIndexe == -1)
		return;

	CString sLay;
	STDLAY  LayInfo;
	sLay = m_SLayListCtrl.GetItemText(anSelIndexe,2);
	STDLAY* pData = m_stdLayList.GetData(sLay);
	if(pData == NULL)
		return;
	
	LayInfo.Set(pData);

	dlg.m_LayInfo = &LayInfo;
	dlg.m_stdLayList.clear();
	dlg.m_stdLayList.Append(m_stdLayList);
	if(dlg.DoModal() == IDOK)
	{
		pData->sLevel = dlg.m_LayInfo->sLevel;
		pData->sLayer = dlg.m_LayInfo->sLayer;
		pData->sType  = dlg.m_LayInfo->sType;
		pData->sColor = dlg.m_LayInfo->sColor;
		pData->sLweight = dlg.m_LayInfo->sLweight;
		pData->sDoc = dlg.m_LayInfo->sDoc;

		SetSTListData(dlg.m_LayInfo->sGroup1, dlg.m_LayInfo->sGroup2);
	}
}

void LayerManDlg::OnBnClickedBtnAdd()
{
	CString sGroup1 = _T(""), sGroup2 = _T("");
	LayerManPropDlg dlg;
	dlg.m_title = _T("표준 레이어 추가");
	dlg.m_DlgMode = 2;

	CString sLay;
	STDLAY  LayInfo;
	POSITION pos;
	/*POSITION pos = m_SLayListCtrl.GetFirstSelectedItemPosition();
    anSelIndexe = m_SLayListCtrl.GetNextSelectedItem(pos);
	if(anSelIndexe == -1){*/
		rg_GetCombo(this, IDC_CB_BIG, sGroup1);
		rg_GetCombo(this, IDC_CB_MID, sGroup2);
		LayInfo.Set(_T("1"), _T(""), LAY_T_DEF, LAY_C_DEF, LAY_L_DEF, LAY_W_DEF, _T(""), sGroup1, sGroup2, m_SLayListCtrl.GetItemText(0, 0));
	/*}else{
		sLay = m_SLayListCtrl.GetItemText(anSelIndexe,2);
		STDLAY* pData = m_stdLayList.GetData(sLay);
		LayInfo.Set(pData);
	}*/
	
	dlg.m_LayInfo = &LayInfo;
	dlg.m_stdLayList.clear();
	dlg.m_stdLayList.Append(m_stdLayList);
	if(dlg.DoModal() == IDOK)
	{
		int iCHK = 0;
		CString sTempGp2 = _T(""), sTempGp3 = _T("");

		pos = m_stdLayList.GetHeadPosition();
		while(pos)
		{
			STDLAY* pData = m_stdLayList.GetAt(pos);
			if(iCHK == 0 && pData->sGroup2 == dlg.m_LayInfo->sGroup2){
				sTempGp2 = pData->sGroup2;
				iCHK = 1;
			}
			if(iCHK == 1 && pData->sGroup3 == dlg.m_LayInfo->sGroup3){
				sTempGp3 = pData->sGroup3;
				iCHK = 2;
			}

			if((iCHK == 1 && pData->sGroup2 != sTempGp2) || 
				(iCHK == 2 && pData->sGroup3 != sTempGp3))
			{
				STDLAY* newdata = new STDLAY;
				newdata->Set(dlg.m_LayInfo);
				m_stdLayList.InsertBefore(pos, newdata);
				SetSTListData(dlg.m_LayInfo->sGroup1, dlg.m_LayInfo->sGroup2);
				return;
			}

			m_stdLayList.GetNext(pos);
		}
		m_stdLayList.Append(*dlg.m_LayInfo);
		SetSTListData(dlg.m_LayInfo->sGroup1, dlg.m_LayInfo->sGroup2);
	}
}

void LayerManDlg::OnBnClickedBtnInsert()
{
	LayerManPropDlg dlg;
	dlg.m_title = _T("표준 레이어 삽입");
	dlg.m_DlgMode = 3;

	DWORD anSelIndexe = -1;
	POSITION pos = m_SLayListCtrl.GetFirstSelectedItemPosition();
	anSelIndexe = m_SLayListCtrl.GetNextSelectedItem(pos);

	if(anSelIndexe == -1)
		return;

	CString sLay;
	STDLAY  LayInfo;
	sLay = m_SLayListCtrl.GetItemText(anSelIndexe,2);
	STDLAY* pData = m_stdLayList.GetData(sLay);
	if(pData == NULL)
		return;
	
	LayInfo.Set(pData);
	
	dlg.m_LayInfo = &LayInfo;
	dlg.m_stdLayList.clear();
	dlg.m_stdLayList.Append(m_stdLayList);
	if(dlg.DoModal() == IDOK)
	{
		pos = m_stdLayList.GetHeadPosition();
		while(pos)
		{
			STDLAY* pLay = m_stdLayList.GetNext(pos);
			if(pLay->sLayer == pData->sLayer)
			{
				STDLAY* newdata = new STDLAY;
				newdata->Set(dlg.m_LayInfo);
				m_stdLayList.InsertBefore(pos, newdata);
				SetSTListData(dlg.m_LayInfo->sGroup1, dlg.m_LayInfo->sGroup2);
				return;
			}
		}
	}
}

void LayerManDlg::OnBnClickedBtnDel()
{
	DWORD anSelIndexe = -1;
	POSITION pos = m_SLayListCtrl.GetFirstSelectedItemPosition();
	anSelIndexe = m_SLayListCtrl.GetNextSelectedItem(pos);

	if(anSelIndexe == -1)
		return;

	CString sLay;
	STDLAY  LayInfo;
	sLay = m_SLayListCtrl.GetItemText(anSelIndexe,2);
	STDLAY* pData = m_stdLayList.GetData(sLay);
	if(pData == NULL)
		return;

	pos = m_stdLayList.GetHeadPosition();
	while(pos)
	{
		STDLAY* pLay = m_stdLayList.GetAt(pos);
		if(pLay->sLayer == pData->sLayer)
		{
			m_stdLayList.RemoveAt(pos);
			SetSTListData(pData->sGroup1, pData->sGroup2);
			return;
		}
		m_stdLayList.GetNext(pos);
	}
}

void LayerManDlg::OnNMDblclkListStlay(NMHDR *pNMHDR, LRESULT *pResult)
{
	
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	LayerManPropDlg dlg;
	dlg.m_title = _T("표준 레이어 수정");
	dlg.m_DlgMode = 1;

	DWORD anSelIndexe = -1;
	anSelIndexe = pNMListView->iItem;

	if(anSelIndexe == -1)
		return;

	CString sLay = _T("");
	STDLAY  LayInfo;
	sLay = m_SLayListCtrl.GetItemText(anSelIndexe,2);
	STDLAY* pData = m_stdLayList.GetData(sLay);
	if(pData == NULL)
		return;

	LayInfo.Set(pData);
	
	dlg.m_LayInfo = &LayInfo;
	dlg.m_stdLayList.clear();
	dlg.m_stdLayList.Append(m_stdLayList);
	if(dlg.DoModal() == IDOK)
	{
		pData->sLevel = dlg.m_LayInfo->sLevel;
		pData->sLayer = dlg.m_LayInfo->sLayer;
		pData->sType = dlg.m_LayInfo->sType;
		pData->sColor = dlg.m_LayInfo->sColor;
		pData->sLweight = dlg.m_LayInfo->sLweight;
		pData->sDoc = dlg.m_LayInfo->sDoc;

		SetSTListData(dlg.m_LayInfo->sGroup1, dlg.m_LayInfo->sGroup2);
	}
}

void LayerManDlg::OnCbnSelchangeCbBig()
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

void LayerManDlg::OnCbnSelchangeCbMid()
{
	CString sTempGroup1 = _T(""), sTempGroup2 = _T("");
	rg_GetCombo(this, IDC_CB_BIG, sTempGroup1);
	rg_GetCombo(this, IDC_CB_MID, sTempGroup2);
	
	SetSTListData(sTempGroup1, sTempGroup2);	
}

void LayerManDlg::OnOK()
{
	CString strmap = acpxDataLocation(8) + _T("\\") + _T("std_layer.map");
	if(!m_stdLayList.Save(strmap)){
		AfxMessageBox(_T("표준 레이어 저장에 실패했습니다."));
		return;
	}else
		AfxMessageBox(_T("표준 레이어를 저장했습니다."));

	CDialog::OnOK();
}


