// StructListDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "StructListDlg.h"

#include "RgExcelListCtrl.h"
#include "ImportExcelDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profilefunc.h"
//#include "CpVersion.h"
//#include "CpCoVariable.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void AFXAPI DDX_Tab(CDataExchange* pDX, int nIDC, int& value)
{
	HWND hWndCtrl = pDX->PrepareCtrl(nIDC);
	CTabCtrl* pTab = (CTabCtrl*) CWnd::FromHandle(hWndCtrl);

	if (pDX->m_bSaveAndValidate) {
		int nTab = pTab->GetCurSel();

		if (nTab == -1) pDX->Fail();
		else value = nTab;
	}
	else {
		if (value >= 0) pTab->SetCurSel(value);
		else pDX->Fail();
	}
}

/////////////////////////////////////////////////////////////////////////////
// CStructListDlg dialog


CStructListDlg::CStructListDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStructListDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStructListDlg)
	m_nColumn = 0;
	m_nRow = 0;
	//}}AFX_DATA_INIT

	m_strDwgPath = acpxDataLocation(8) + _T("\\Struct\\"); 
	m_strINIFile = acpxDataLocation(8) + _T("\\StructList.info"); 
} 


void CStructListDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStructListDlg)
	DDX_Control(pDX, IDC_STATIC_THUMB, m_scThumb);
	DDX_Control(pDX, IDC_LIST_STRUCTDATA, m_lcStructData);
	DDX_Control(pDX, IDC_COMBO_TEXTSTYLE, m_cbTextStyle);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_COMBO_DIMSTYLE, m_cbDimStyle);
	DDX_Text(pDX, IDC_EDIT_COLUMN, m_nColumn);
	DDX_Text(pDX, IDC_EDIT_ROW, m_nRow);
	//}}AFX_DATA_MAP
	DDX_Tab(pDX, IDC_TAB_STRUCTPART, m_nTab);
}


BEGIN_MESSAGE_MAP(CStructListDlg, CDialog)
	//{{AFX_MSG_MAP(CStructListDlg)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_STRUCTPART, OnSelchangeTabStructpart)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_STRUCTDATA, OnItemchangedListStructdata)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST_STRUCTDATA, OnEndlabeleditListStructdata)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DEL, OnButtonDel)
	ON_BN_CLICKED(IDC_BUTTON_DRAW, OnButtonDraw)
	ON_NOTIFY(TCN_SELCHANGING, IDC_TAB_STRUCTPART, OnSelchangingTabStructpart)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_EXPORT, &CStructListDlg::OnBnClickedButtonExport)
	ON_BN_CLICKED(IDC_BUTTON_IMPORT, &CStructListDlg::OnBnClickedButtonImport)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStructListDlg message handlers

BOOL CStructListDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// Setting 가져오기 1..
	CpCoVariable varRow(_T("CpStructure\\Row"), false); 
	CpCoVariable varColumn(_T("CpStructure\\Column"), false); 
	if (varRow.Type()) m_nRow = (int)varRow;
	if (varColumn.Type()) m_nColumn = (int)varColumn;

	// initialize 'StructPart' tab control
	TCHAR tabname[6][16] = {
		_T("기초"), _T("Pile기초"),_T("기둥"),_T("보"),_T("슬라브"),_T("벽체"), 
	};

	CTabCtrl *pTabCtrl = (CTabCtrl*)GetDlgItem(IDC_TAB_STRUCTPART);
	for (int i=0; i<6; i++)
		//m_tcStructPart.InsertItem(i, tabname[i]);
		pTabCtrl->InsertItem(i, tabname[i]);

	//m_tcStructPart.SetCurSel(m_nTab);
	UpdateData(FALSE);

	// set controls' size data
	CRect ListRect, ThumbRect;
	m_lcStructData.GetWindowRect(&ListRect);
	m_scThumb.GetWindowRect(&ThumbRect);
	ScreenToClient(&ListRect);
	m_ListWidth1 = ListRect.left;
	m_ListWidth2 = ListRect.left + ThumbRect.Width() + 16;
//	m_ListWidth1 = ListRect.Width() + 30;// 왜 30을 더할까? 없애고 보면 알아..
//	m_ListWidth2 = ListRect.Width() - ThumbRect.Width() + 12;// 12도 마찬가지.

	ChangeCtrlState();

	// initialize 'StructData' list control
	//m_lcStructData.SetFullRowSel(TRUE);
	m_lcStructData.SetExtendedStyle(m_lcStructData.GetExtendedStyle()
									| LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	InitList();
	InitListData();

	// initialize 'Thumb' static control
	m_scThumb.SetBkColor(RGB(255,255,255));

	// initialize combo boxes...
	m_cbTextStyle.Init();
	m_cbDimStyle.Init();
	m_cbLayer.Init();

	// Setting 가져오기 2..
	CpCoVariable varTextStyle(_T("CpStructure\\TextStyle"), false); 
	CpCoVariable varDimStyle(_T("CpStructure\\DimStyle"), false); 
	CpCoVariable varLayer(_T("CpStructure\\Layer"), false);  
	if (varTextStyle.Type()) m_cbTextStyle.SelectString(-1, varTextStyle);
	if (varDimStyle.Type()) m_cbDimStyle.SelectString(-1, varDimStyle);
	if (varLayer.Type()) m_cbLayer.SelectString(-1, varLayer);

	m_lcStructData.SelectItem(0);
	m_lcStructData.SetFocus();

	// TODO: Add extra initialization here

	return FALSE;
	//return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CStructListDlg::ChangeCtrlState()
{
	BOOL bList, bEdit;
	if (m_nTab == 0 || m_nTab == 1 || m_nTab == 4 || m_nTab == 5) bList = TRUE;
	else bList = FALSE;

	if (m_nTab > 0 && m_nTab < 4) bEdit = TRUE;
	else bEdit = FALSE;

	CWnd *pEditRow = GetDlgItem(IDC_EDIT_ROW);
	CWnd *pEditCol = GetDlgItem(IDC_EDIT_COLUMN);

	m_scThumb.ShowWindow(bList ? SW_SHOW : SW_HIDE);
	pEditRow->EnableWindow(bEdit);
	pEditCol->EnableWindow(bEdit);

	CRect ListRect;//, ThumbRect;
	m_lcStructData.GetWindowRect(&ListRect);
	//m_Thumb.GetWindowRect(&ThumbRect);
	//ListRect.right -= 100;
	ScreenToClient(&ListRect);
	//CPoint DialogPt(DialogRect.left +3, DialogRect.top + 23);
	//ListRect -= DialogPt;
	//if(m_nTab == 0 || m_nTab == 1 || m_nTab == 4 || m_nTab == 5)
	if (bList)
		ListRect.left = m_ListWidth2;
	//if(m_Thumb.IsWindowVisible()) ListRect.right = m_ListWidth2;
	else ListRect.left = m_ListWidth1;

	m_lcStructData.MoveWindow(&ListRect);
}

void CStructListDlg::InitList()
{
	while (m_lcStructData.DeleteColumn(0));

	switch (m_nTab) {
	case 0 : // Footing
		m_lcStructData.InsertColumn(0, _T("부재명"), LVCFMT_CENTER, 80);
		m_lcStructData.InsertColumn(1, _T("종류"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(2, _T("단변(Lx)"), LVCFMT_CENTER, 50);
		m_lcStructData.InsertColumn(3, _T("장변(Ly)"), LVCFMT_CENTER, 50);
		m_lcStructData.InsertColumn(4, _T("두께(D)"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(5, _T("배근①"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(6, _T("배근②"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(7, _T("배근③"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(8, _T("배근④"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(9, _T("배근⑤"), LVCFMT_CENTER, 70);
		break;
	case 1 : // PileFoot
		m_lcStructData.InsertColumn(0, _T("부재명"), LVCFMT_CENTER, 80);
		m_lcStructData.InsertColumn(1, _T("pile수"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(2, _T("pile지름"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(3, _T("pile길이"), LVCFMT_CENTER, 56);
		break;
	case 2 : // Column
		m_lcStructData.InsertColumn(0, _T("부재명"), LVCFMT_CENTER, 80);
		m_lcStructData.InsertColumn(1, _T("종류"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(2, _T("단변"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(3, _T("장변"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(4, _T("주근"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(5, _T("-수량"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(6, _T("-배근"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(7, _T("대근"), LVCFMT_CENTER, 64);
		m_lcStructData.InsertColumn(8, _T("부대근"), LVCFMT_CENTER, 64);
		m_lcStructData.InsertColumn(9, _T("-형식"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(10, _T("형강"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(11, _T("형강폭"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(12, _T("형강춤"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(13, _T("web"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(14, _T("flange"), LVCFMT_CENTER, 56);
		break;
	case 3 : // Girder
		m_lcStructData.InsertColumn(0, _T("부재명"), LVCFMT_CENTER, 80);
		m_lcStructData.InsertColumn(1, _T("종류"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(2, _T("보폭"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(3, _T("보춤"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(4, _T("주근"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(5, _T("배근1"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(6, _T("배근2"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(7, _T("배근3"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(8, _T("늑근"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(9, _T("간격1"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(10, _T("간격2"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(11, _T("간격3"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(12, _T("보조근"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(13, _T("수량1"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(14, _T("수량2"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(15, _T("수량3"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(16, _T("형강"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(17, _T("형강폭"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(18, _T("형강춤"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(19, _T("web"), LVCFMT_CENTER, 56);
		m_lcStructData.InsertColumn(20, _T("flange"), LVCFMT_CENTER, 56);
		break;
	case 4 : // Slab
		m_lcStructData.InsertColumn(0, _T("부재명"), LVCFMT_CENTER, 80);
		m_lcStructData.InsertColumn(1, _T("종류"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(2, _T("두께"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(3, _T("단변근1"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(4, _T("단변근2"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(5, _T("단변근3"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(6, _T("단변근4"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(7, _T("단변근5"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(8, _T("장변근1"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(9, _T("장변근2"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(10, _T("장변근3"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(11, _T("장변근4"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(12, _T("장변근5"), LVCFMT_CENTER, 70);
		break;
	case 5 : // Wall
		m_lcStructData.InsertColumn(0, _T("부재명"), LVCFMT_CENTER, 80);
		m_lcStructData.InsertColumn(1, _T("종류"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(2, _T("두께"), LVCFMT_CENTER, 46);
		m_lcStructData.InsertColumn(3, _T("수직근1"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(4, _T("수직근2"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(5, _T("수직근3"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(6, _T("수직근4"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(7, _T("수직근5"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(8, _T("수평근1"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(9, _T("수평근2"), LVCFMT_CENTER, 70);
		m_lcStructData.InsertColumn(10, _T("수평근3"), LVCFMT_CENTER, 70);
		break;
	default :
		break;
	}
}

BOOL CStructListDlg::InitListData()
{
	m_lcStructData.DeleteAllItems();

	int count;  
	CString section = GetCurSection();
	_LoadPro(section, _T("COUNT"), count, -1, m_strINIFile);  
	if (count == -1) {
		AfxMessageBox(_T("data file을 찾을 수 없습니다 !!"), MB_ICONSTOP | MB_OK);
		return FALSE;
	}

	TCHAR title[16];
	//CString data; // CString 썼다가 엄청나게 고생했다.. --;
	TCHAR data[256];
	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i);
		_LoadPro(section, title, data, _T(""), m_strINIFile);

		//if (!data.IsEmpty()) 
		if (_tcscmp(data, _T("")))
			DataAppend(data, i);
	}

	return TRUE;
}

CString CStructListDlg::GetCurSection()
{
//	m_nTab = m_tcStructPart.GetCurSel();

	switch (m_nTab) {
	case 0 :
		return CString(_T("FOOTING LIST"));
	case 1:
		return CString(_T("PILE-FOOT LIST"));
	case 2:
		return CString(_T("COLUMN LIST"));
	case 3:
		return CString(_T("GIRDER LIST"));
	case 4:
		return CString(_T("SLAB LIST"));
	case 5:
		return CString(_T("WALL LIST"));
	default: 
		return CString(_T(""));
	}
}

BOOL CStructListDlg::DataAppend(LPCTSTR data, int index)
{
	TCHAR seps[] = _T("_");
	int count = 0;

	TCHAR* temp = _tcsdup(data);
	TCHAR* token = _tcstok(temp, seps);

	while (token) {
		if (_tcscmp(token, _T(" ")) == 0) _tcscpy(token, _T(""));

		if (count == 0) index = m_lcStructData.InsertItem(index, token);
		else m_lcStructData.SetItemText(index, count, token);

		token = _tcstok(NULL, seps);
		count++;
	}

	free(temp);
	return TRUE;
}

BOOL CStructListDlg::Save()
{
	UpdateData(TRUE);

	TCHAR title[16];
	TCHAR data[256];
	int count = m_lcStructData.GetItemCount();
	CString section = GetCurSection();

	// 세상에... 이거 이렇게 해야 되는 건줄은 꿈에도 몰랐지...	
	//CHeaderCtrl *pHeader = (CHeaderCtrl *)GetDlgItem(IDC_LIST_STRUCTDATA)->GetDlgItem(0);
	//int nCol = pHeader->GetItemCount();
	int nCol = m_lcStructData.GetHeaderCtrl()->GetItemCount();

	_SavePro(section, _T("COUNT"), count, m_strINIFile);
	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i);
		data[0] = _T('\0');

		for (int j=0; j<nCol; j++) {
			TCHAR temp[16];
			m_lcStructData.GetItemText(i, j, temp, 16);
			CharUpper(temp);

			if (lstrlen(temp) < 1) _tcscat(data, _T(" "));
			else _tcscat(data, temp);

			_tcscat(data, _T("_"));
		}
	
		_SavePro(section, title, data, m_strINIFile);
	}

	return TRUE;
}

void CStructListDlg::OnSelchangingTabStructpart(NMHDR* pNMHDR, LRESULT* pResult) 
{
	Save(); //<- UpdateData(TRUE);

	*pResult = 0;
}

void CStructListDlg::OnSelchangeTabStructpart(NMHDR* pNMHDR, LRESULT* pResult) 
{
//	Save(); //<- UpdateData(TRUE);
	UpdateData(TRUE);

	ChangeCtrlState();

	InitList();
	InitListData();

	m_lcStructData.SelectItem(0);
	m_lcStructData.SetFocus();

	*pResult = 0;
}

BOOL CStructListDlg::SetThumbnail(LPCTSTR lpszType, LPCTSTR lpszSize)
{
	TCHAR dwgfile[16];

	switch (m_nTab) {
	case 0 :
		_stprintf(dwgfile, _T("%s_FOOT.DWG"), lpszType);
		break;
	case 1 :
		_stprintf(dwgfile, _T("PF%s_%s.DWG"), lpszSize, lpszType);
		break;
	case 2 :
	case 3 :
		return FALSE;
	case 4 :
		_stprintf(dwgfile, _T("SLAB_%s.DWG"), lpszType);
		break;
	case 5 :
		_stprintf(dwgfile, _T("WALL_%s.DWG"), lpszType);
		break;
	default:
		return FALSE;
	}

	m_scThumb.SetInfo(IDC_STATIC_THUMB, this, m_strDwgPath + dwgfile, FALSE);
	return TRUE;
}

void CStructListDlg::OnItemchangedListStructdata(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	if (pNMListView->uChanged != LVIF_STATE) {
		*pResult = 0;
		return;
	}

	UINT uOld = pNMListView->uOldState;
	UINT uNew = pNMListView->uNewState;
	if (!(uOld & LVIS_SELECTED) && (uNew & LVIS_SELECTED)) ;
	else {
		*pResult = 0;
		return;
	}

	int nSel = pNMListView->iItem;
	TCHAR type[16], size[16];
	m_lcStructData.GetItemText(nSel, 1, type, 16);
	m_lcStructData.GetItemText(nSel, 2, size, 16);

	SetThumbnail(type, size);

	*pResult = 0;
}

void CStructListDlg::OnEndlabeleditListStructdata(NMHDR* pNMHDR, LRESULT* pResult) 
{
//	m_lcStructData.SendNotifyMessage(LVN_ENDLABELEDIT, (WPARAM)pNMHDR, (LPARAM)pResult);

	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	LV_ITEM item = pDispInfo->item;

	if(item.pszText != NULL)
		m_lcStructData.SetItemText(item.iItem, item.iSubItem, item.pszText);

	UpdateData(TRUE);

	if ((item.iSubItem == 1) ||
		(item.iSubItem == 2 && m_nTab == 1)) {
		TCHAR type[16], size[16];
		m_lcStructData.GetItemText(item.iItem, 1, type, 16);
		m_lcStructData.GetItemText(item.iItem, 2, size, 16);

		SetThumbnail(type, size);
	}

	*pResult = 0;
}

void CStructListDlg::OnButtonAdd() 
{
	int index = m_lcStructData.GetItemCount();
	int nSel = m_lcStructData.GetNextItem(-1, LVNI_SELECTED);
	//CString data;
	TCHAR data[256];

	_LoadPro(GetCurSection(), _T("DATA0"), data, _T(""), m_strINIFile);
	if (index==nSel+1) DataAppend(data, index);
	else DataAppend(data, nSel+1);

/*	int index = m_lcStructData.InsertItem(count, NULL);
	for(int i=1; i<8; i++)
		m_lcStructData.SetItemText(index, i, NULL);
*/		
	m_lcStructData.SelectItem(nSel+1);
	m_lcStructData.EditSubLabel(nSel+1, 0);
}

void CStructListDlg::OnButtonDel() 
{
	int index = m_lcStructData.GetNextItem(-1, LVNI_SELECTED);
	if (index == -1) return;
	int nItem = m_lcStructData.GetItemCount();

	m_lcStructData.DeleteItem(index);
	if (index == nItem-1) index--;

	m_lcStructData.SelectItem(index);
	m_lcStructData.SetFocus();
}

void CStructListDlg::OnOK() 
{
	Save(); //<- UpdateData(TRUE);

	// Setting 저장...
	CpCoVariable varRow(_T("CpStructure\\Row"), false); 
	CpCoVariable varColumn(_T("CpStructure\\Column"), false); 
	CpCoVariable varTextStyle(_T("CpStructure\\TextStyle"), false); 
	CpCoVariable varDimStyle(_T("CpStructure\\DimStyle"), false); 
	CpCoVariable varLayer(_T("CpStructure\\Layer"), false); 
	varRow = (int)m_nRow;
	varColumn = (int)m_nColumn;
	varTextStyle = (LPCTSTR)m_cbTextStyle.GetStyleName();
	varDimStyle = (LPCTSTR)m_cbDimStyle.GetStyleName();
	varLayer = (LPCTSTR)m_cbLayer.GetName();

	CDialog::OnOK();
}

void CStructListDlg::OnButtonDraw() 
{
	UpdateData(TRUE);
	int count = m_lcStructData.GetItemCount();

	if (m_nTab == 1 || m_nTab == 2 || m_nTab == 3) {
		if (m_nRow*m_nColumn < (UINT)count) {
			MessageBox(_T("표의 셀 수가 항목 수보다 적습니다."),
				_T("Error"), MB_ICONERROR | MB_OK);
			return;
		}
	}

	Save();

	// Setting 저장...
	CpCoVariable varRow(_T("CpStructure\\Row"), false); 
	CpCoVariable varColumn(_T("CpStructure\\Column"), false); 
	CpCoVariable varTextStyle(_T("CpStructure\\TextStyle"), false); 
	CpCoVariable varDimStyle(_T("CpStructure\\DimStyle"), false); 
	CpCoVariable varLayer(_T("CpStructure\\Layer"), false); 
	varRow = (int)m_nRow;
	varColumn = (int)m_nColumn;
	varTextStyle = (LPCTSTR)m_cbTextStyle.GetStyleName();
	varDimStyle = (LPCTSTR)m_cbDimStyle.GetStyleName();
	varLayer = (LPCTSTR)m_cbLayer.GetName();

	EndDialog(IDOK + count*10);
}

void CStructListDlg::OnBnClickedButtonExport()
{
	UpdateData(TRUE);

	RgExcelListCtrl ExList;
	
	int ncol = m_lcStructData.GetHeaderCtrl()->GetItemCount();

	RgXRange range;
	range.set(1, 1, ncol, 1);
	
	ExList.makeReportHeader(&m_lcStructData, range, 0.1);
	range.NextRow();

	int count = m_lcStructData.GetItemCount();
	for (int row=0; row<count; row++)
	{
		ExList.makeReportRecord(&m_lcStructData, row, range);
		range.NextRow();
	}
	
	ExList.Export();
}

void CStructListDlg::OnBnClickedButtonImport()
{
	ImportExcelDlg dlg(m_nTab, &m_lcStructData);

	if(!dlg.GetExcelFile() || dlg.DoModal() != IDOK)
		return;
}
