// EldDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "EldDlg.h"
//#include "AcadColor.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h" // modified by lado
//#include "layer.h"
//#include "profilefunc.h"
//#include "aced.h"
//#include "CpVersion.h" // modified by lado
//#include "CpCoVariable.h" // added by lado

//#include "getAppPath.h" // blocked by lado
#include "dbsymtb.h" // added by lado       
//#include "cpReg.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEldDlg dialog


CEldDlg::CEldDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CEldDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CEldDlg)
	m_anchor = 0;
	m_drawmode = 0;
	m_drawtype = 0;
	m_type = 0;
	//}}AFX_DATA_INIT
	m_select = 0;
//	m_layer = _getLayerName("C15"); // blocked by lado
	m_color = 256;
}

CEldDlg::~CEldDlg()
{
	m_preview.DeleteObject();
}

void CEldDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEldDlg)
	DDX_Control(pDX, IDC_LIST, m_list);
	DDX_Control(pDX, IDC_COMBO, m_combo);
	DDX_Radio(pDX, IDC_ANCHOR_NORMAL, m_anchor);
	DDX_Radio(pDX, IDC_DRAW_DIRECT, m_drawmode);
	DDX_Radio(pDX, IDC_DRAW_SIMPLE, m_drawtype);
	DDX_Radio(pDX, IDC_TYPE_NORMAL, m_type);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CEldDlg, CDialog)
	//{{AFX_MSG_MAP(CEldDlg)
	ON_CBN_SELCHANGE(IDC_COMBO, OnSelchangeCombo)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST, OnEndlabeleditList)
	ON_BN_CLICKED(IDC_COLOR, OnColor)
	ON_BN_CLICKED(IDC_ADD, OnAdd)
	ON_BN_CLICKED(IDC_DELETE, OnDelete)
	ON_BN_CLICKED(IDC_ANCHOR_GOLD, OnDrawOption)
	ON_BN_CLICKED(IDC_ANCHOR_NORMAL, OnDrawOption)
	ON_BN_CLICKED(IDC_DRAW_DETAIL, OnDrawOption)
	ON_BN_CLICKED(IDC_DRAW_DIRECT, OnDrawOption)
	ON_BN_CLICKED(IDC_DRAW_INSERT, OnDrawOption)
	ON_BN_CLICKED(IDC_DRAW_SIMPLE, OnDrawOption)
	ON_BN_CLICKED(IDC_TYPE_NORMAL, OnDrawOption)
	ON_BN_CLICKED(IDC_TYPE_TRUNK, OnDrawOption)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEldDlg message handlers

BOOL CEldDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_bmpBtn[0].SetInfo(IDC_ADD, this, IDB_INSERT, false);
	m_bmpBtn[0].SetToolTip(_T("자료 추가"));	
	m_bmpBtn[1].SetInfo(IDC_DELETE, this, IDB_DELETE, false);
	m_bmpBtn[1].SetToolTip(_T("자료 삭제"));	

	COLORREF color;
	color = GetRGBColor(m_color);
	m_colorBtn.Attach(IDC_COLOR, this, color);

	m_list.SetFullRowSel(TRUE);

	LoadProfile();
	UpdateData(false);

	if (!isLayerExist(m_layer.GetBuffer(0))) m_layer = _T("0");

	LoadType();

	InitLayerList();

	SetColor();

	OnDrawOption();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CEldDlg::OnSelchangeCombo() 
{
	int index = m_combo.GetCurSel();
	if (index == CB_ERR) return;
	m_combo.GetLBText(index, m_layer);
	m_color = 256; //ByLayer로..
	SetColor();
}

void CEldDlg::OnEndlabeleditList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	*pResult = 0;

	//UINT code = pDispInfo->hdr.code;
	LV_ITEM Item = pDispInfo->item;
	UINT code = Item.state;
	if (code == NM_KILLFOCUS || code == NM_RETURN) {
		if (!Item.pszText) return;
		for (UINT i=0; i<_tcslen(Item.pszText); i++)	
			if (!_istdigit(*(Item.pszText+i))) return;	
		m_list.SetItemText(Item.iItem, Item.iSubItem, Item.pszText);
	}
}

void CEldDlg::OnColor() 
{
	int nColor = m_color;
	if (acedSetColorDialog(nColor, 
		Adesk::kTrue, 
		getLayerColor(m_layer.GetBuffer(m_layer.GetLength()))) == Adesk::kTrue) {
		m_color = nColor;
		SetColor();
	}
}

void CEldDlg::OnAdd() 
{
	int count = m_list.GetItemCount();
	int index = m_list.InsertItem(count, _T("0"));	
	m_list.SetItemText(index, 1, _T("0"));	
	m_list.SetItemText(index, 2, _T("0"));	
	m_list.SetItemText(index, 3, _T("0"));	
	if (m_type) {
		m_list.SetItemText(index, 4, _T("0"));	
		m_list.SetItemText(index, 5, _T("0"));	
	}
	
	m_list.SelectItem(index);
	m_list.EditSubLabel(index, 0);
}

void CEldDlg::OnDelete() 
{
	int index = m_list.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) return;
	m_list.DeleteItem(index);
	if (--index == -1) index = 0;
	m_list.SelectItem(index);
}

void CEldDlg::OnDrawOption() 
{
	int oldType = m_type;
	UpdateData(true);

	int nID[2][2][2] = {
		{	{IDB_STANDARD_NS, IDB_STANDARD_ND},
			{IDB_STANDARD_SS, IDB_STANDARD_SD}	},
		{	{IDB_TRUNK_NS, IDB_TRUNK_ND},
			{IDB_TRUNK_SS, IDB_TRUNK_SD}	}
	};

	m_preview.DeleteObject();
	m_preview.LoadBitmap(nID[m_type][m_anchor][m_drawtype]);
	((CStatic *)GetDlgItem(IDC_PREVIEW))->SetBitmap((HBITMAP)m_preview);
	if (oldType != m_type) {
		m_type = !m_type;
		SaveType();
		m_type = !m_type;
		m_select = 0;
		LoadType();
	}
}

void CEldDlg::OnOK() 
{
	UpdateData(true);

	int index = m_list.GetNextItem(-1, LVNI_FOCUSED);
	if (index == -1) {
		AfxMessageBox(_T("작업할 엘리베이터 정보를 선택하십시요."), MB_ICONSTOP);	
		return;
	}
	m_select = index;
	CString data;
	for (int i=0; i<6; i++) {
		if (!m_type && i==4) break; //일반형이면 더이상 불필요
		data = m_list.GetItemText(index, i);
		m_Data[i] = _ttoi(data.GetBuffer(0));	
	}
	
	SaveProfile();
	SaveType();

	CDialog::OnOK();
}

COLORREF CEldDlg::GetRGBColor(int acadcolor)
{
	COLORREF color;
	int layercolor = getLayerColor(m_layer.GetBuffer(m_layer.GetLength()));

	if (acadcolor == 0 || acadcolor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(acadcolor);
	return color;
}

void CEldDlg::SetColor()
{
	COLORREF color;
	color = GetRGBColor(m_color);
	m_colorBtn.SetBkColor(color);

	//CString colorText = AcadColorTextMake(m_color, TRUE); //ByBlock 허용 안함
	CString colorText = AcadColorText(m_color, TRUE); // modified by lado
	if (colorText.IsEmpty()) return;
	GetDlgItem(IDC_COLOR_DISPLAY)->SetWindowText(colorText);
}

void CEldDlg::LoadProfile()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
	CString inifile = acpxDataLocation(8); // modified by lado
	if (inifile.Right(1) != _T("\\")) inifile += _T("\\");	
//	inifile += "Info\\ELEVATOR.info";
	inifile += _T("ELEVATOR.info"); // modified by lado	

	TCHAR section[50] = _T("ELEVATOR DIALOG");	
	_LoadPro(section, _T("TYPE"), m_type, m_type, inifile); //일반형 or 운구형	
	_LoadPro(section, _T("DRAWTYPE"), m_drawtype, m_drawtype, inifile); //간단히 or 자세히	
	_LoadPro(section, _T("DRAWMODE"), m_drawmode, m_drawmode, inifile); //직접 or 삽입	
	_LoadPro(section, _T("ANCHOR"), m_anchor, m_anchor, inifile); //일반틀 or 고급틀	
	_LoadPro(section, _T("LAYER"), m_layer, m_layer, inifile);	
	_LoadPro(section, _T("COLOR"), m_color, m_color, inifile);	
	_LoadPro(section, _T("SELECT"), m_select, 0, inifile);	
}

void CEldDlg::SaveProfile()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
	CString inifile = acpxDataLocation(8); // modified by lado
	if (inifile.Right(1) != _T("\\")) inifile += _T("\\");	
//	inifile += "Info\\ELEVATOR.info";
	inifile += _T("ELEVATOR.info"); // modified by lado	

	TCHAR section[50] = _T("ELEVATOR DIALOG");	
	_SavePro(section, _T("TYPE"), m_type, inifile); //일반형 or 운구형	
	_SavePro(section, _T("DRAWTYPE"), m_drawtype, inifile); //간단히 or 자세히	
	_SavePro(section, _T("DRAWMODE"), m_drawmode, inifile); //직접 or 삽입	
	_SavePro(section, _T("ANCHOR"), m_anchor, inifile); //일반틀 or 고급틀	
	_SavePro(section, _T("LAYER"), m_layer, inifile);	
	_SavePro(section, _T("COLOR"), m_color, inifile);	
	_SavePro(section, _T("SELECT"), m_select, inifile);	
}

void CEldDlg::LoadType()
{
	UpdateData(true);
	
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
	CString inifile = acpxDataLocation(8); // modified by lado
	if (inifile.Right(1) != _T("\\")) inifile += _T("\\");	
//	inifile += "Info\\ELEVATOR.info";
	inifile += _T("ELEVATOR.info");	
	TCHAR section[2][50] = {_T("ELEVATOR STANDARD"), _T("ELEVATOR TRUNK")};	
	int count;
	while (m_list.DeleteColumn(0));
	m_list.DeleteAllItems();
	m_list.InsertColumn(0, _T("인원"), LVCFMT_CENTER, 40, 0);
	m_list.InsertColumn(1, _T("A"), LVCFMT_CENTER, 60, 0);
	m_list.InsertColumn(2, _T("B"), LVCFMT_CENTER, 60, 0);
	m_list.InsertColumn(3, _T("입구"), LVCFMT_CENTER, 60, 0);
	if (m_type) {
		m_list.InsertColumn(4, _T("W"), LVCFMT_CENTER, 60, 0);
		m_list.InsertColumn(5, _T("D"), LVCFMT_CENTER, 60, 0);
	}
	_LoadPro(section[m_type], _T("COUNT"), count, 0, inifile);	
	if (count == 0) { //초기화
		InitList();
		return;
	}
	TCHAR title[30];	
	CString data;
	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i);	
		_LoadPro(section[m_type], title, data, _T(""), inifile);
		if (!data.IsEmpty()) 
			DataAppend(data);
	}

	m_list.SelectItem(m_select);
}

void CEldDlg::SaveType()
{
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
	CString inifile = acpxDataLocation(8); // modified by lado
	if (inifile.Right(1) != _T("\\")) inifile += _T("\\");	
//	inifile += "Info\\ELEVATOR.info";
	inifile += _T("ELEVATOR.info"); // modified by lado	
	TCHAR section[2][50] = {_T("ELEVATOR STANDARD"), _T("ELEVATOR TRUNK")};	
	TCHAR title[50];	
	CString data;
	int count;
	count = m_list.GetItemCount();
	_SavePro(section[m_type], _T("COUNT"), count, inifile);	
	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i);	
		data.Empty();
		for (int j=0; j<4; j++) {
			data += m_list.GetItemText(i, j);
			if (j!=3) data+=_T(",");	
		}
		if (m_type) {//Trunk
			data += _T(",") + m_list.GetItemText(i, 4);	
			data += _T(",") + m_list.GetItemText(i, 5);	
		}
		_SavePro(section[m_type], title, data, inifile);
	}
}

void CEldDlg::InitList()
{
	int index, count1, count2;
	TCHAR LIST[2][13][6][20] = {	
		{{_T("06"), _T("1450"), _T("1032"), _T("800"), },	
		{_T("08"), _T("1450"), _T("1212"), _T("800"), },	
		{_T("09"), _T("1450"), _T("1282"), _T("800"), },	
		{_T("10"), _T("1450"), _T("1432"), _T("800"), },	
		{_T("11"), _T("1450"), _T("1532"), _T("800"), },	
		{_T("13"), _T("1650"), _T("1532"), _T("900"), },	
		{_T("15"), _T("1650"), _T("1682"), _T("900"), },	
		{_T("17"), _T("1890"), _T("1700"), _T("1000"), },	
		{_T("17"), _T("2090"), _T("1547"), _T("1100"), },	
		{_T("20"), _T("1890"), _T("1897"), _T("1000"), },	
		{_T("20"), _T("2090"), _T("1700"), _T("1100"), },	
		{_T("24"), _T("2090"), _T("1947"), _T("1100"), },	
		{_T("24"), _T("2240"), _T("1797"), _T("1100"), }},	

		{{_T("08"), _T("1450"), _T("1212"), _T("800"), _T("800"), _T("750")},	
		{_T("11"), _T("1450"), _T("1532"), _T("800"), _T("800"), _T("750")},	
		{_T("13"), _T("1650"), _T("1532"), _T("900"), _T("800"), _T("750")},	
		{_T("15"), _T("1650"), _T("1682"), _T("900"), _T("800"), _T("600")},	
		{_T("17"), _T("1890"), _T("1700"), _T("1000"), _T("800"), _T("600")},	
		}
	};
	if (m_type) { //if Trunk
		count1 = 5;
		count2 = 6;
	} else { //standard
		count1 = 13;
		count2 = 4;
	}
	for (int i=0; i<count1; i++) {
		index = m_list.InsertItem(i, LIST[m_type][i][0]);
		for (int j=1; j<count2; j++) 
			m_list.SetItemText(index, j, LIST[m_type][i][j]);
	}
}

void CEldDlg::DataAppend(CString data)
{
	TCHAR seps[] = _T(", ");	
	TCHAR *token=NULL;	
	int count, index;

	token = _tcstok(data.GetBuffer(0), seps);	

	count = 0;
	while( token != NULL ) {
		if (!count) index = m_list.InsertItem(0, token);
		else {
			if (!m_type && count == 4) break;
			m_list.SetItemText(index, count, token);
		}
		count++;
		token = _tcstok( NULL, seps );	
	}
}

void CEldDlg::InitLayerList()
{
	///////////////Initialize layer list////////////////////////////////////
	AcDbLayerTable* pTable=NULL;
    Acad::ErrorStatus es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
    if (es != Acad::eOk) return;

	AcDbLayerTableIterator *pIter=NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}
	CStringList layerList;
	AcDbLayerTableRecord *pRecord = NULL;
	for (;!pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}
		TCHAR *name=NULL;	
		if (pRecord->getName(name)==Acad::eOk) {
			CString N;
			N =  name;		// x64...
			layerList.AddTail(N);
			delete name;
		}
		pRecord->close();
	}
	delete pIter;
    pTable->close();

	POSITION POS = layerList.GetHeadPosition();
	while (POS) m_combo.AddString(layerList.GetNext(POS));
	if (m_combo.GetCount() == 0) return;
	if (m_layer.IsEmpty()) 
		m_combo.SetCurSel(0);
	else m_combo.SelectString(-1, m_layer);
}
