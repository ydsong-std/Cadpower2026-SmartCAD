// LayerConvertDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LayerConvertDlg.h"
#include "layercontroldlg.h"

//#include "profilefunc.h"

#include <fstream>	//-- by iknow... 2006.5.15 --//		#include <fstream.h>

#include <adslib.h>
#include <acdb.h>
#include <dbsymtb.h>
#include <aced.h>

//#include "getAppPath.h"
//#include "CpVersion.h" // modified by lado

#define LAYERINFOFILE _T("CPLayerInfo.info") // added by lado	

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


///////////////////////////COMMON FUNCTION//////////////////////////////////////

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...  처리 루틴도...
void SpliteDefaultLahString(TCHAR *SourceStr, tLAYER *pLayer, BOOL getINFO)		
{
	pLayer->Title.Empty();
	pLayer->Name.Empty();
	pLayer->NameFrom.Empty();
	pLayer->Color = 0;
	pLayer->LineType.Empty();

	char* pszSourceStr = strdup(CT2A(SourceStr));	
	int len = strlen(pszSourceStr);	
	if (len == 0) return;
	
	char Code[10] = {0};	
	char Title[40] = {0};		
	char Name[20] = {0};	
	char LineType[20] = {0};	
	char Colors[12] = {0};	
	int i;
	for (i = 0; i < len; i++)		//-- by iknow... 2006.6.9 --// MBCS 로 다루어야 호환 가능...
	{
		if (i < 3) 
			Code[i] = pszSourceStr[i];
		else if (i >= 3 && i < 36) 
			Title[i - 3] = pszSourceStr[i];
		else if (i >= 36 && i < 51) 
			Name[i - 36] = pszSourceStr[i];
		else if (i >= 51 && i < 63) 
			Colors[i - 51] = pszSourceStr[i];
		else if (i >= 63) 
			LineType[i - 63] = pszSourceStr[i];
	}
	free(pszSourceStr);

	len = strlen(Title);	
	for (i = len - 1; i >= 0; i--)
	{
		if (Title[i] == ' ') 
			Title[i] = '\0';	
		else 
			break;
	}

	len = strlen(Name);	
	for (i = len - 1; i >= 0; i--) 
	{
		if (Name[i] == ' ')
			Name[i] = '\0';	
		else
			break;
	}

	len = strlen(Colors);	
	for (i = len - 1; i >= 0; i--)
	{
		if (Colors[i] == ' ') 
			Colors[i] = '\0';	
		else 
			break;
	}
	int Color = atoi(Colors);

	len = strlen(LineType);	
	for (i = len - 1; i >= 0; i--)
	{
		if (LineType[i] == ' ')
			LineType[i] = '\0';	
		else 
			break;
	}

	if (getINFO) 
	{
		// 기존도면에 Layer가 있으면 color값을 얻는다.
		Acad::ErrorStatus es;
		AcDbLayerTable* pTable;
		es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;

		AcDbLayerTableRecord* pRecord = NULL;
		AcDbObjectId lineId;
		es = pTable->getAt(CA2T(Name), pRecord, AcDb::kForRead);
		if (es == Acad::eOk) {
			AcCmColor color = pRecord->color();
			Color = color.colorIndex();
			lineId = pRecord->linetypeObjectId();
			pRecord->close();
			AcDbSymbolTableRecord *pEnt = NULL;
			es = acdbOpenObject(pEnt, lineId, AcDb::kForRead);
			if (es == Acad::eOk) {
				TCHAR *szName=NULL;	
				pEnt->getName(szName);
				_stprintf(CA2T(LineType), _T("%s"), _tcsupr(szName));	
				free(szName);
				pEnt->close();
			}
		}
		pTable->close();
	}

	pLayer->Code = CA2T(Code);
	pLayer->Title = CA2T(Title);
	pLayer->Name = CA2T(Name);
	pLayer->LineType = CA2T(LineType);
	pLayer->Color = Color;
}

int SortLayerNameFunc(void *pLayer1, void *pLayer2)
{
	tLAYER *layer1 = (tLAYER *)pLayer1;
	tLAYER *layer2 = (tLAYER *)pLayer2;
	
	return(layer1->Name.CompareNoCase(layer2->Name));
}

int CompareLayerName(void *pLayer, void *LayerName)
{
	tLAYER *player = (tLAYER *)pLayer;
	TCHAR *name = (TCHAR *)LayerName;	
	int rc = player->Name.CompareNoCase(name);
	if (rc == 0) return(rc);
	if (player->NameFrom.IsEmpty()) return(rc);

	rc = -1;
	CString str;
	str = player->NameFrom;
	TCHAR *pStr = str.GetBuffer(str.GetLength()+1);	
	TCHAR *ps = _tcstok(pStr, _T(","));	
	while (ps)
	{
		rc = _tcsicmp(name, ps);	
		if (rc == 0) return(rc);
		ps = _tcstok(NULL, _T(","));	
	}

	return(rc);
}
///////////////////////END COMMON FUNCTION//////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
// CLayerConvertDlg property page

IMPLEMENT_DYNCREATE(CLayerConvertDlg, CPropertyPage)

CLayerConvertDlg::CLayerConvertDlg() : CPropertyPage(CLayerConvertDlg::IDD)
{
	//{{AFX_DATA_INIT(CLayerConvertDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	if (m_psp.dwFlags & PSP_HASHELP)
		m_psp.dwFlags = m_psp.dwFlags & ~PSP_HASHELP;
	m_psp.dwFlags |= PSP_USEHICON;
	m_psp.hIcon = AfxGetApp()->LoadIcon(IDI_LAYERCONVERT);
}

CLayerConvertDlg::~CLayerConvertDlg()
{
	m_layerlist.FreeAll();
}

void CLayerConvertDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerConvertDlg)
	DDX_Control(pDX, IDC_LIST2, m_curlayerctrl);
	DDX_Control(pDX, IDC_LIST1, m_layerlistctrl);
	DDX_Control(pDX, IDC_LAYERCOMBO, m_comboctrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerConvertDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CLayerConvertDlg)
	ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST1, OnGetdispinfoList1)
	ON_BN_CLICKED(IDC_BUTTON_BACK, OnButtonBack)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, OnButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_SEND, OnButtonSend)
	ON_BN_CLICKED(IDC_CONVERT, OnConvert)
	ON_CBN_SELCHANGE(IDC_LAYERCOMBO, OnSelchangeLayercombo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerConvertDlg message handlers

BOOL CLayerConvertDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
	m_Convert = FALSE;
//	m_curLayer = "Default"; // blocked by lado
	InitBmpBtn();
	InitLayerCombo();
	InitListCtrl();
	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();
	//도면층 정보에 따른 현 도면층 정보 등록.
	InitCurLayerList();
	m_curlayerctrl.SetBkColor(RGB(0xFF, 0xFF, 0xE0));
	m_curlayerctrl.SetTextBkColor(RGB(0xFF, 0xFF, 0xE0));
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerConvertDlg::InitBmpBtn()
{
	int nID[3] = { IDC_BUTTON_SEND, IDC_BUTTON_BACK, IDC_BUTTON_CLEAR };
	int rID[3] = { IDB_MOVELEFT, IDB_MOVERIGHT, IDB_CLEAR };
	TCHAR sMSG[3][40] = { _T("변환할 도면층에 등록"), _T("변환할 도면층에서 제거"),		
		_T("변환할 도면층 정보 모두 삭제")};	

	for (int i=0; i<3; i++) {
		m_bmpbtn[i].SetInfo(nID[i], this, rID[i], false);
		m_bmpbtn[i].SetToolTip(sMSG[i]);
	}
}

void CLayerConvertDlg::InitLayerCombo()
{
	m_comboctrl.ResetContent();
	CString path;
	//path.Format("%s*.lah", _GetCadpowerFolder());
	path.Format(_T("%s\\*.lah"), acpxDataLocation(8)); // modified by lado	

	CString filename;
	CFileFind ff;
	BOOL bOk = ff.FindFile(path);
	while (bOk)	{
		bOk = ff.FindNextFile();
		filename = ff.GetFileTitle();
		filename.MakeUpper();
		if (!filename.IsEmpty()) m_comboctrl.AddString(filename);
	}
	ff.Close();

	int index = m_comboctrl.FindString(-1, m_curLayer);
	if (index != CB_ERR) m_comboctrl.SetCurSel(index);
	else if (m_comboctrl.GetCount()) m_comboctrl.SetCurSel(0);
}

void CLayerConvertDlg::InitListCtrl()
{
	CGfxColumnManager *pManager = m_layerlistctrl.CreateColumnManager();
	pManager->DefineColumn(0, _T(""), NULL, LVCFMT_LEFT, 0, fhNoSortArrow|fhNoResizeColumn);	
	pManager->DefineColumn(1, _T("코드"), NULL, LVCFMT_LEFT, 40, fhSortAble);	
	pManager->DefineColumn(2, _T("설명"), NULL, LVCFMT_LEFT, 210, fhEdit|fhSortAble);	
	pManager->DefineColumn(3, _T("LayerTo"), NULL, LVCFMT_LEFT, 70, fhEdit|fhSortAble);	
	pManager->DefineColumn(4, _T("LayerFrom"), NULL, LVCFMT_LEFT, 80, fhEdit);	
	pManager->DefineColumn(5, _T("색"), NULL, LVCFMT_LEFT, 30, NULL);	
	pManager->DefineColumn(6, _T("선종류"), NULL, LVCFMT_LEFT, 110, NULL);	
	int _DEFCOLS[] = { 0,1,2,3,4,5,6 };
	pManager->DefineDefaultColumns(sizeof(_DEFCOLS)/sizeof(int), _DEFCOLS);
	m_layerlistctrl.DontDrawSortArrow(1);
	m_layerlistctrl.DontDrawSortArrow(2);
	m_layerlistctrl.DontDrawSortArrow(3);
	m_layerlistctrl.OnInit();
	m_layerlistctrl.ModifyFlag(0,fHighRowSelect|fVertGrid|fHorizGrid|fAutoSort,0);
	m_layerlistctrl.SetupColumnData();
	
	// List control Head Title
	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt = LVCFMT_LEFT;
	col.pszText = _T("도면층");	
	col.iSubItem =0;
	col.cx = 100;
	m_curlayerctrl.InsertColumn(0, &col);
	m_curlayerctrl.SetFullRowSel(true);
}

void CLayerConvertDlg::InitLayerList()
{
	m_layerlist.FreeAll();

	TCHAR fpath[_MAX_PATH];	
	
	//sprintf(fpath, "%s%s.lah", _GetCadpowerFolder(), m_curLayer);
	_stprintf(fpath, _T("%s\\%s.lah"), acpxDataLocation(8), m_curLayer); // modified by lado	

	// 정의된 Layer File을 읽고 목록을 만든다.
	ifstream fin;
	fin.open(fpath);
	if (fin.good())
	{
		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
		USES_CONVERSION;
		char buf[100] = {0}, ch;
		bool ok = true;
		while (ok) {
			fin.get(buf, 100).get(ch);
			if (strlen(buf) == 0) 
			{
				ok = false;
				break;
			}
			tLAYER *pLayer = new tLAYER;
			SpliteDefaultLahString(CA2T(buf), pLayer, TRUE);
			m_layerlist.Add(pLayer);
		}
		fin.close();
	}
	
	LoadInfo();

	m_layerlistctrl.DeleteAllItems();
	int count = m_layerlist.Count();
	m_layerlistctrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_layerlistctrl.InsertItemEx(t,t);
	m_layerlistctrl.SetItemHeight(20);
}

void CLayerConvertDlg::GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs)
{
	tLAYER *pLayer = m_layerlist.Goto(lCode);
	if (pLayer == NULL) return;

	cs = _T("");	
	int rc = m_layerlistctrl.GetColumnIndex(iSubItem);

	switch (rc) 
	{
	case 1:  cs =  pLayer->Code; break;	
	case 2:  cs =  pLayer->Title; break;	
	case 3:  cs =  pLayer->Name; break;	
	case 4:  cs =  pLayer->NameFrom; break;	
	case 5:  cs.Format(_T("%d"), pLayer->Color); break;	
	case 6:  cs =  pLayer->LineType; break;	
	}

}

void CLayerConvertDlg::OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	// TODO: Add your control notification handler code here
	long index = pDispInfo->item.iItem;
	long subItem = pDispInfo->item.iSubItem;
	long objCode = pDispInfo->item.lParam;

	if(pDispInfo->item.mask & LVIF_TEXT)
	{
		CString cs;
		GetTextCallback(index, subItem, objCode, cs);
		lstrcpyn(pDispInfo->item.pszText, cs, pDispInfo->item.cchTextMax);
		*pResult = 1;
	}
	
	//set image to first in list
	if(pDispInfo->item.mask & LVIF_IMAGE) pDispInfo->item.iImage = 0;
	
	*pResult = 0;
}

void CLayerConvertDlg::InitCurLayerList()
{
	m_curlayerctrl.DeleteAllItems();

	//도면의 Layer Table을 읽어 목록에 없는것은 목록에 추가한다.
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		AfxMessageBox(_T("도면층 정보를 열지 못했습니다."), MB_ICONSTOP);	
		return;
	}

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		AfxMessageBox(_T("도면층 정보를 열지 못했습니다."), MB_ICONSTOP);	
		return;
	}

	TCHAR* szName;	
	AcDbLayerTableRecord* pRecord;
	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}

		pRecord->getName(szName);
		if (_tcscmp(szName, _T("0")) != 0 && _tcsicmp(szName, _T("DEFPOINTS")) != 0) {	
			tLAYER *cpLayer = m_layerlist.Find(CompareLayerName, szName);
			if (cpLayer == NULL) {
				LV_ITEM item;
				item.mask = LVIF_TEXT;
				item.iItem = 0;
				item.iSubItem = 0;
				item.pszText = szName;
				m_curlayerctrl.InsertItem(&item);
			}
		}
		free(szName);
		pRecord->close();
	}

	delete pIter;
	pTable->close();
}

void CLayerConvertDlg::OnButtonBack() 
{
	int GfxId = m_layerlistctrl.GetNextItem(-1, LVNI_SELECTED);
	if (GfxId == -1) {
		AfxMessageBox(_T("대상을 선택하십시요."), MB_ICONSTOP);	
		return;
	}

	DWORD objCode = m_layerlistctrl.GetItemData(GfxId);
	tLAYER *pLayer = m_layerlist.Goto((int)objCode);
	if (pLayer == NULL) return;

	if (pLayer->NameFrom.IsEmpty()) return;

	pLayer->NameFrom.Empty();
	m_layerlistctrl.Update(GfxId);

	InitCurLayerList();
}

void CLayerConvertDlg::OnButtonClear() 
{
	int status = AfxMessageBox(_T("변환 정보를 다 소각하시겠습니까?"),	
		MB_YESNO | MB_ICONQUESTION);
	if (status != IDYES) return;

	int count = m_layerlist.Count();
	tLAYER *pLayer=NULL;
	for (int i=0; i<count; i++) {
		pLayer = m_layerlist.Goto(i);
		if (pLayer == NULL) return;
		pLayer->NameFrom.Empty();
		m_layerlistctrl.Update(i);
	}
	InitCurLayerList();
}

void CLayerConvertDlg::OnButtonSend() 
{
	int GfxId = m_layerlistctrl.GetNextItem(-1, LVNI_SELECTED);
	if (GfxId == -1) {
		AfxMessageBox(_T("대상을 선택하십시요."), MB_ICONSTOP);	
		return;
	}

	DWORD objCode = m_layerlistctrl.GetItemData(GfxId);
	tLAYER *pLayer = m_layerlist.Goto((int)objCode);
	if (pLayer == NULL) return;

	int id = m_curlayerctrl.GetNextItem(-1, LVNI_SELECTED);
	while (id >= 0)	{
		CString sLayer = m_curlayerctrl.GetItemText(id, 0);
		if (pLayer->NameFrom.IsEmpty())
			 pLayer->NameFrom = sLayer;
		else {
			pLayer->NameFrom += _T(",");	
			pLayer->NameFrom += sLayer;
		}
		id = m_curlayerctrl.GetNextItem(id, LVNI_SELECTED);
	}

	InitCurLayerList();
	m_layerlistctrl.Update(GfxId);
}

void CLayerConvertDlg::OnConvert() 
{
	int count = m_layerlist.Count();
	tLAYER *pLayer=NULL;
	BOOL isExistConvert = FALSE;
	for (int i=0; i<count; i++) {
		pLayer = m_layerlist.Goto(i);
		if (pLayer == NULL) return;
		if (!pLayer->NameFrom.IsEmpty()) {
			isExistConvert = TRUE;
			break;
		}
	}
	
	if (!isExistConvert) {
		AfxMessageBox(_T("변환할 도면층 정보가 없습니다."), MB_ICONSTOP);	
		return;
	}

	SaveInfo();

	m_Convert = TRUE;
	
	//CLayerControlDlg* pDlg = STATIC_DOWNCAST(CLayerControlDlg, GetParent());
	//if (pDlg) pDlg->EndDialog(IDOK);
	((CLayerControlDlg*) GetParent())->EndDialog(IDOK);
}

void CLayerConvertDlg::OnSelchangeLayercombo() 
{
	int index = m_comboctrl.GetCurSel();
	if (index == CB_ERR) return;
	CString LAH;
	m_comboctrl.GetLBText(index, LAH);
	if (LAH.CompareNoCase(m_curLayer) == 0) return;
	SaveInfo();
	m_curLayer = LAH;
	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();
	//도면층 정보에 따른 현 도면층 정보 등록.
	InitCurLayerList();
}

void CLayerConvertDlg::SaveInfo()
{
	//CString INIFILE = getAppPath("CpLayerConv.irx") + _GetLayerInfoFile();
	CString INIFILE = acpxDataLocation(8) + _T("\\") + LAYERINFOFILE; // modified by lado	
	TCHAR section[50];	
	_stprintf(section, _T("%s"), m_curLayer);	
	int count = m_layerlist.Count();
	tLAYER *pLayer=NULL;
	for (int i=0; i<count; i++) {
		pLayer = m_layerlist.Goto(i);
		if (pLayer == NULL) return;
		//_SavePro(section, pLayer->Code.GetBuffer(0), pLayer->NameFrom, INIFILE);
		_SavePro(section, pLayer->Code, pLayer->NameFrom, INIFILE); // modified by lado
	}
}

void CLayerConvertDlg::LoadInfo()
{
	//CString INIFILE = getAppPath("CpLayerConv.irx") + _GetLayerInfoFile();
	CString INIFILE = acpxDataLocation(8) + _T("\\") + LAYERINFOFILE; // modified by lado	
	TCHAR section[50];	
	_stprintf(section, _T("%s"), m_curLayer);	
	int count = m_layerlist.Count();
	tLAYER *pLayer=NULL;
	for (int i=0; i<count; i++) {
		pLayer = m_layerlist.Goto(i);
		if (pLayer == NULL) return;
		//_LoadPro(section, pLayer->Code.GetBuffer(0), pLayer->NameFrom, 
		_LoadPro(section, pLayer->Code, pLayer->NameFrom, // modified by lado
			pLayer->NameFrom, INIFILE);
	}
}

void CLayerConvertDlg::OnOK() 
{
	SaveInfo();
	
	CPropertyPage::OnOK();
}

BOOL CLayerConvertDlg::OnSetActive() 
{
	//새로이 추가되거나 삭제된경우
	InitLayerCombo();	

	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();
	//도면층 정보에 따른 현 도면층 정보 등록.
	InitCurLayerList();
	
	return CPropertyPage::OnSetActive();
}

BOOL CLayerConvertDlg::OnKillActive() 
{
	SaveInfo();
	
	return CPropertyPage::OnKillActive();
}
