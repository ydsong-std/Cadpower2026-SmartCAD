// AttributeDlg.cpp : implementation file
//


#include "stdafx.h"
#include "aced.h"
#include "dbsymtb.h"
#include "AttributeDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadColor.h"
//#include "CpVersion.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


const TCHAR AttrDatFile[] = _T("AttrData.dat");  

/////////////////////////////////////////////////////////////////////////////
// CAttributeDlg dialog


CAttributeDlg::CAttributeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAttributeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAttributeDlg)
	//}}AFX_DATA_INIT
	m_mapAttribute.RemoveAll();

	//-- by iknow... 2003.10.28 --//
	m_dHeight = 3.0;
	m_IniReader.setINIFileName(acpxDataLocation(8)+_T("\\")+AttrDatFile);  
}

CAttributeDlg::~CAttributeDlg()
{
	POSITION pos = m_mapAttribute.GetStartPosition();
	while (pos) {
		CString key;
		ATTRDATA* pData;
		m_mapAttribute.GetNextAssoc(pos, key, pData);
		delete pData;
	}
	m_mapAttribute.RemoveAll();
}

void CAttributeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAttributeDlg)
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_COMBO_STYLE, m_cbStyle);
	DDX_Control(pDX, IDC_LIST_ATTRIBUTE, m_lcAttribute);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_dHeight);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAttributeDlg, CDialog)
	//{{AFX_MSG_MAP(CAttributeDlg)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ATTRIBUTE, OnItemchangedListAttribute)
	ON_BN_CLICKED(IDC_BUTTON_COLOR, OnButtonColor)
	ON_NOTIFY(NM_CLICK, IDC_LIST_ATTRIBUTE, OnClickListAttribute)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_DEL, OnButtonDel)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOSTYLE_SELCHANGE, OnStyleSelChanged)
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAttributeDlg message handlers

void CAttributeDlg::GetAttribute(CMapStringToAttrData& map)
{
	POSITION pos;
	pos = m_mapAttribute.GetStartPosition();
	while (pos) {
		CString key;
		ATTRDATA* pData;
		m_mapAttribute.GetNextAssoc(pos, key, pData);
		map.SetAt(key, pData);
	}
}

void CAttributeDlg::SetAttribute(const CMapStringToAttrData& map)
{
	POSITION pos;
	pos = map.GetStartPosition();
	while (pos) {
		CString key;
		ATTRDATA* pData;
		map.GetNextAssoc(pos, key, pData);
		m_mapAttribute.SetAt(key, pData);
	}
}

BOOL CAttributeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	if (!m_strBlockName.IsEmpty()) {
		CString str;
		GetWindowText(str);
		SetWindowText(str + _T(" - ") + m_strBlockName);
	}

	m_lcAttribute.SetExtendedStyle(m_lcAttribute.GetExtendedStyle()
									| LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	InitListAttr();

	m_cbLayer.Init();
	m_cbStyle.Init();

	SetColor();

	m_lcAttribute.m_strList.AddTail(_T("(NONE)"));  

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

//-- by iknow... 2003.10.28 --//
static int _List_Type( int col )
{
//	if ( col == 0 )
//		return CEditList::eLast;
//	// else :
//	return CEditList::eCombo;
	if ( col == 1 )
		return CEditList::eCombo;
	return NULL;
}

BOOL CAttributeDlg::InitListAttr()
{
	if (m_mapAttribute.IsEmpty()) return FALSE;

	CRect rect;
	m_lcAttribute.GetClientRect(&rect);
//-- by iknow... 2003.10.28 --//
	m_lcAttribute.InsertColumn(0, _T("Tag"), LVCFMT_LEFT, 120);  
	m_lcAttribute.InsertColumn(1, _T("Value"), LVCFMT_LEFT, rect.Width()-120);  
//	m_lcAttribute.InsertColumn(0, "Tag", LVCFMT_CENTER, 120);
//	m_lcAttribute.InsertColumn(1, "Value", LVCFMT_CENTER, rect.Width()-120);

	POSITION pos;
	int i = 0;
	pos = m_mapAttribute.GetStartPosition();
	while (pos) {
		CString key;
		ATTRDATA* pData;
		m_mapAttribute.GetNextAssoc(pos, key, pData);

		m_lcAttribute.InsertItem(i, key);
		m_lcAttribute.SetItemText(i, 1, pData->pszValue);
		i++;
	}
//-- by iknow... 2003.10.28 --//
	// set functionality of list according to column
	m_lcAttribute.SetColumnType ( (fGetType)_List_Type );
	return TRUE;
}

void CAttributeDlg::SetColor(int nColor)
{
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	m_bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 256) m_bcColor.SetBkColor(AcadRgb(nLayerColor));
	else if (nColor == 0) m_bcColor.SetBkColor(AcadRgb(m_nBlockColor));
	else m_bcColor.SetBkColor(AcadRgb(nColor));
}

LRESULT CAttributeDlg::OnStyleSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;

	AcDbObjectId styleId;
	styleId.setFromOldId((Adesk::IntDbId)m_cbStyle.GetItemData(nIndex)); // 2007.1 x64 Migration

	AcDbTextStyleTableRecord *pRecord;
	if (acdbOpenObject(pRecord, styleId, AcDb::kForRead) == Acad::eOk) {
		m_dHeight = pRecord->textSize();
		pRecord->close();
	}

	return 1L;
}

LRESULT CAttributeDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_COMBO_LAYER) {
		m_bcColor.SetBkColor(AcadRgb(nLayerColor));
		m_bcColor.SetWindowText(_T("ByLayer"));
	}

	return 1L;
}

void CAttributeDlg::OnButtonColor() 
{
	// TODO: Add your control notification handler code here
	int color = RgbAcad(m_bcColor.GetBkColor());
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;
//	if (!ColorSelect((UINT&)color, TRUE, nLayerColor, m_nBlockColor)) return;

	SetColor(color);
}

void CAttributeDlg::OnItemchangedListAttribute(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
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
	CString key = m_lcAttribute.GetItemText(pNMListView->iItem, 0);
	ATTRDATA* pData = NULL;

	if ((uOld & LVIS_SELECTED) && !(uNew & LVIS_SELECTED)) { // 선택 해제시..
		if (!m_mapAttribute.Lookup(key, pData) || !pData) { *pResult = 0; return; }

		pData->idTextStyle.setFromOldId((Adesk::IntDbId)m_cbStyle.GetItemData(m_cbStyle.GetCurSel()));  // 2007.1 x64 Migration
		pData->dTextSize = m_dHeight;
		pData->idLayer.setFromOldId((Adesk::IntDbId)m_cbLayer.GetItemData(m_cbLayer.GetCurSel())); // 2007.1 x64 Migration
		CString strTemp;
		m_bcColor.GetWindowText(strTemp);
		if (strTemp.CompareNoCase(_T("ByLayer"))==0) pData->nColor = 256;
		else if (strTemp.CompareNoCase(_T("ByBlock"))==0) pData->nColor = 0;
		else pData->nColor = RgbAcad(m_bcColor.GetBkColor());
	//	m_mapAttribute.SetAt(key, pData);
	}

	if (!(uOld & LVIS_SELECTED) && (uNew & LVIS_SELECTED)) { // 선택시..
		if (!m_mapAttribute.Lookup(key, pData) || !pData) { *pResult = 0; return; }

		m_cbStyle.SetCurrentSelect(pData->idTextStyle);
		m_dHeight = pData->dTextSize;
		m_cbLayer.SetCurrentSelect(pData->idLayer);
		SetColor(pData->nColor);
	}

	UpdateData(FALSE);
	*pResult = 0;
}

void CAttributeDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE); // added for Patch v1.0

	SaveListAttr();

	int nIndex = m_lcAttribute.GetNextItem(-1, LVNI_SELECTED);
	while (nIndex != -1)
	{
		ATTRDATA* pData = NULL;
		CString key = m_lcAttribute.GetItemText(nIndex, 0);
		if (m_mapAttribute.Lookup(key, pData) && pData) {
			pData->idTextStyle.setFromOldId((Adesk::IntDbId)m_cbStyle.GetItemData(m_cbStyle.GetCurSel())); // 2007.1 x64 Migration
			pData->dTextSize = m_dHeight;
			pData->idLayer.setFromOldId((Adesk::IntDbId)m_cbLayer.GetItemData(m_cbLayer.GetCurSel())); // 2007.1 x64 Migration
			CString strTemp;
			m_bcColor.GetWindowText(strTemp);
			if (strTemp.CompareNoCase(_T("ByLayer"))==0) pData->nColor = 256;
			else if (strTemp.CompareNoCase(_T("ByBlock"))==0) pData->nColor = 0;
			else pData->nColor = RgbAcad(m_bcColor.GetBkColor());
		//	m_mapAttribute.SetAt(key, pData);
		}
		nIndex = m_lcAttribute.GetNextItem(nIndex, LVNI_SELECTED);
	}

	SaveListAttr();

	CDialog::OnOK();
}

BOOL CAttributeDlg::SaveListAttr()
{
	UpdateData(TRUE);

	int nCount = m_lcAttribute.GetItemCount();
	if (nCount < 1) m_mapAttribute.RemoveAll();

	for (int i=0; i<nCount; i++) {
		CString key = m_lcAttribute.GetItemText(i, 0);
		CString value = m_lcAttribute.GetItemText(i, 1);

		ATTRDATA* pData = NULL;
		if (!m_mapAttribute.Lookup(key, pData) || !pData) continue;
		_tcscpy(pData->pszValue, value);  
	//	m_mapAttribute.SetAt(key, pData);
	}

	return TRUE;
}

//-- by iknow... 2003.10.28 --//
void CAttributeDlg::OnClickListAttribute(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	TCHAR szCurSel[256] = _T("\0");  
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	m_lcAttribute.GetItemText(pNMListView->iItem, 0, szCurSel, 256);

	if (_tcslen(szCurSel)) {  
		m_lcAttribute.m_strList.RemoveAll();

		GetItemList(szCurSel);

		m_lcAttribute.m_strList.AddTail(&m_StrList);	//-- by iknow... 2003.11.03 --//
		if (!m_lcAttribute.m_strList.GetCount())
			m_lcAttribute.m_strList.AddTail(_T("(NONE)"));  
	}	


	*pResult = 0;
}

//	ok 누르면. 섹션마다. 현재의 값으로 추가 하는 프로세스...추가..할것..
//	섹션과 키값을 주면. 해당 값이 있는지 확인후. 저장. 카운트 리턴..
//	카운트를 항상 동기화, 최대 카운트 제어. 할수 있는 제어 장치. 요.

void CAttributeDlg::OnButtonAdd() 
{
	// TODO: Add your control notification handler code here
	TCHAR szKey[256] = _T("\0");  
	TCHAR szVal[256] = _T("\0");  

	POSITION pos;
	pos = m_lcAttribute.GetFirstSelectedItemPosition();
	int nItem = m_lcAttribute.GetNextSelectedItem(pos);
	if (nItem==-1)	return;

	m_lcAttribute.GetItemText(nItem, 0, szKey, 256);
	m_lcAttribute.GetItemText(nItem, 1, szVal, 256);	
	if (_tcslen(szKey)==0 || _tcslen(szVal)==0 || !_tcsicmp(szVal, _T("(NONE)")))	return;    

	GetItemList(szKey);

	if((pos=m_StrList.Find(szVal))==NULL) {
		m_StrList.AddTail(szVal);
		m_lcAttribute.m_strList.AddTail(szVal);
		
		CString str;
		pos=m_StrList.GetHeadPosition();
		int i=1;
		while(pos) {
			str.Format(_T("ITEM%02d"), i);   
			m_IniReader.setKey(m_StrList.GetNext(pos), str, szKey);
			++i;
		}
	}


}

void CAttributeDlg::OnButtonDel() 
{
	// TODO: Add your control notification handler code here
	TCHAR szKey[256] = _T("\0");  
	TCHAR szVal[256] = _T("\0");  

	POSITION pos;
	pos = m_lcAttribute.GetFirstSelectedItemPosition();
	int nItem = m_lcAttribute.GetNextSelectedItem(pos);
	if (nItem==-1)	return;

	m_lcAttribute.GetItemText(nItem, 0, szKey, 256);
	m_lcAttribute.GetItemText(nItem, 1, szVal, 256);	
	if (_tcslen(szKey)==0 || _tcslen(szVal)==0)	return;   
 
	m_lcAttribute.SetItemText(nItem, 1, _T(""));  

	GetItemList(szKey);
	pos=m_StrList.Find(szVal);

	CString str;
	if(pos) {
		m_StrList.RemoveAt(pos);
		m_lcAttribute.m_strList.RemoveAll();
		m_lcAttribute.m_strList.AddTail(&m_StrList);		
		m_IniReader.clrSectionData(szKey);
		pos=m_StrList.GetHeadPosition();
		int i=1;
		while(pos) {
			str.Format(_T("ITEM%02d"), i);  
			m_IniReader.setKey(m_StrList.GetNext(pos), str, szKey);
			++i;
		}
	}


}

//	더블클릭시 사용할 아이템 목록을 저장. 리턴.
void CAttributeDlg::GetItemList(const TCHAR* szSection)  
{	
	if(szSection==NULL)		return;
	m_StrList.RemoveAll();
	m_StrList.AddTail(m_IniReader.getSectionData(szSection));

	POSITION pos = m_StrList.GetHeadPosition();
	if (pos==NULL)		return;

	CString buf;
	while (TRUE) {
		buf = m_StrList.GetAt(pos);

		if (buf.GetLength() > 7)	buf = buf.Mid(7);
		else						buf = _T("");
		m_StrList.SetAt(pos, buf);
		m_StrList.GetNext(pos);

		if (pos==NULL)	break;
	}
}

