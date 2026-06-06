// LayerEditDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LayerEditDlg.h"
#include <fstream>	//-- by iknow... 2006.5.15 --//		#include <fstream.h>

#include <adslib.h>
#include <acdb.h>
#include <dbsymtb.h>
#include <aced.h>

//#include "profilefunc.h"

#include "getLayerNameDlg.h"


//#include "CpVersion.h" // added by lado
//#include "CpCoVariable.h" // added by lado

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//LayerconvertDlg.cpp내부의 함수들.////////////////////
extern void SpliteDefaultLahString(TCHAR *SourceStr, tLAYER *pLayer, BOOL getINFO);	
extern int SortLayerNameFunc(void *pLayer1, void *pLayer2);
/////////////////////////////////////////////////////////////////////////////
// CLayerEditDlg property page

IMPLEMENT_DYNCREATE(CLayerEditDlg, CPropertyPage)

CLayerEditDlg::CLayerEditDlg() : CPropertyPage(CLayerEditDlg::IDD)
{
	//{{AFX_DATA_INIT(CLayerEditDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	if (m_psp.dwFlags & PSP_HASHELP)
		m_psp.dwFlags = m_psp.dwFlags & ~PSP_HASHELP;
	m_psp.dwFlags |= PSP_USEHICON;
	m_psp.hIcon = AfxGetApp()->LoadIcon(IDI_LAYERSET);
}

CLayerEditDlg::~CLayerEditDlg()
{
	m_layerlist.FreeAll();
	m_linetypelist.FreeAll();
}

void CLayerEditDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerEditDlg)
	DDX_Control(pDX, IDC_DELLAYER, m_dellayer);
	DDX_Control(pDX, IDC_NEWLAYER, m_newlayer);
	DDX_Control(pDX, IDC_LAYERLIST, m_layerlistctrl);
	DDX_Control(pDX, IDC_LAYERNAME, m_comboctrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerEditDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CLayerEditDlg)
	ON_NOTIFY(LVN_GETDISPINFO, IDC_LAYERLIST, OnGetdispinfoLayerlist)
	ON_CBN_SELCHANGE(IDC_LAYERNAME, OnSelchangeLayername)
	ON_NOTIFY(NM_DBLCLK, IDC_LAYERLIST, OnDblclkLayerlist)
	ON_BN_CLICKED(IDC_CURLAYER, OnCurlayer)
	ON_BN_CLICKED(IDC_MAKELAYER, OnMakelayer)
	ON_BN_CLICKED(IDC_NEWLAYER, OnNewlayer)
	ON_BN_CLICKED(IDC_DELLAYER, OnDellayer)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, OnButtonSave)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_LISTEX_NOTIFY, OnListExNotify)
	ON_MESSAGE(WM_LISTITEM_EDITED, OnEndlabeleditList)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerEditDlg message handlers

BOOL CLayerEditDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	m_newlayer.LoadBitmap(IDB_INSERT, false);
	m_newlayer.SetToolTip(_T("새로운 도면층 추가"));	
	m_dellayer.LoadBitmap(IDB_DELETE, false);
	m_dellayer.SetToolTip(_T("선택한 도면층 삭제"));	
	// TODO: Add extra initialization here
	m_Edited = FALSE;
//	m_curLayer = "Default"; // blocked by lado
	InitLayerCombo();
	InitListCtrl();
	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();
	InitLineType();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerEditDlg::InitLineType()
{
	m_linetypelist.FreeAll();
	
	Acad::ErrorStatus es;
	AcDbLinetypeTable* pTable;
	es = acdbCurDwg()->getLinetypeTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) {
		AfxMessageBox(_T("선종류 테이블을 열지 못했습니다."), MB_ICONSTOP);	
		return;
	}

	AcDbLinetypeTableIterator* pIter;
	pTable->newIterator(pIter);
	AcDbLinetypeTableRecord* pRecord;	
	TCHAR* szName=NULL;	
	for( ;!pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}
		pRecord->getName(szName);
		// 심볼 이름을 리스트에 추가한다.
		if (_tcsicmp(szName, _T("BYBLOCK")) != 0 && _tcsicmp(szName, _T("BYLAYER")) != 0)	
		{
			tLINETYPE *pLType = new tLINETYPE;
			pLType->name = _tcsupr(szName);	
			m_linetypelist.Add(pLType);
		}
		free(szName);
		pRecord->close();
	}
	delete pIter;
	pTable->close();
}

void CLayerEditDlg::InitLayerCombo()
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

void CLayerEditDlg::InitListCtrl()
{
	CGfxColumnManager *pManager = m_layerlistctrl.CreateColumnManager();
	pManager->DefineColumn(0, _T(""), NULL, LVCFMT_LEFT, 0, fhNoSortArrow|fhNoResizeColumn);	
	pManager->DefineColumn(1, _T("코드"), NULL, LVCFMT_LEFT, 40, fhSortAble);	
	pManager->DefineColumn(2, _T("설명"), NULL, LVCFMT_LEFT, 210, fhEdit|fhSortAble);	
	pManager->DefineColumn(3, _T("도면층"), NULL, LVCFMT_LEFT, 70, fhEdit|fhSortAble);	
	pManager->DefineColumn(4, _T("색"), NULL, LVCFMT_LEFT, 50, NULL);	
	pManager->DefineColumn(5, _T("선종류"), NULL, LVCFMT_LEFT, 110, fhComboBox);	
	int _DEFCOLS[] = { 0,1,2,3,4,5 };
	pManager->DefineDefaultColumns(sizeof(_DEFCOLS)/sizeof(int), _DEFCOLS);
	m_layerlistctrl.DontDrawSortArrow(1);
	m_layerlistctrl.DontDrawSortArrow(2);
	m_layerlistctrl.DontDrawSortArrow(3);
	m_layerlistctrl.OnInit();
	m_layerlistctrl.ModifyFlag(0,fHighRowSelect|fVertGrid|fHorizGrid|fAutoSort,0);
	m_layerlistctrl.SetupColumnData();
}

void CLayerEditDlg::InitLayerList()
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
			SpliteDefaultLahString(CA2T(buf), pLayer, FALSE);
			m_layerlist.Add(pLayer);
		}
		fin.close();
	}
	
	m_layerlistctrl.DeleteAllItems();
	int count = m_layerlist.Count();
	m_layerlistctrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_layerlistctrl.InsertItemEx(t,t);
	m_layerlistctrl.SetItemHeight(20);
}

LRESULT CLayerEditDlg::OnListExNotify(WPARAM wParam, LPARAM lParam)
{
#ifdef _DEBUG
	TRACE0("OnListExNotify\n");
#endif
	LXHDREX * pLx = (LXHDREX *) lParam;
	ASSERT(pLx);
	tLINETYPE *pLineType;

	switch(pLx->iNotifyCode)
	{
	case NTEX_ITEMINFO:
		if (pLx->iSubItem == 2)	{
			pLx->dwFlag |= LXHDREX::exTextColor;
			pLx->crText = RGB(255,0,0);
		}
		return 1;
		break;
	case NTEX_COMBOREQUEST:
		pLineType = m_linetypelist.Top();
		while (pLineType)
		{
			pLx->pComboArray->Add(pLineType->name);
			pLineType = m_linetypelist.Next();
		}
		return 1;
		break;
	case NTEX_SETTEXT:
		m_layerlistctrl.SetItemText(pLx->iItem, pLx->iSubItem, pLx->csText);
		return 1;
	};

	return 0L;
}

LRESULT CLayerEditDlg::OnEndlabeleditList(WPARAM wParam, LPARAM lParam) 
{
	LV_ITEM	*plvItem = (LV_ITEM	*)wParam;
	int objCode = lParam;

	tLAYER *pLayer = m_layerlist.Goto(objCode);
	if (pLayer == NULL) return(0);

	if (plvItem->iSubItem == 2) {
		if (pLayer->Title.CompareNoCase(plvItem->pszText) != 0) {
			m_Edited = TRUE;
			pLayer->Title = plvItem->pszText;
		}
	}
	if (plvItem->iSubItem == 3) {
		if (pLayer->Name.CompareNoCase(plvItem->pszText) != 0) {
			m_Edited = TRUE;
			pLayer->Name = plvItem->pszText;
		}
	}
	if (plvItem->iSubItem == 5) {
		if (pLayer->LineType.CompareNoCase(plvItem->pszText) != 0) {
			m_Edited = TRUE;
			pLayer->LineType = plvItem->pszText;
		}
	}

	return(1);
}

//COLOR INDEX CHANGE/////////////////////////////////////////////////////
void CLayerEditDlg::OnDblclkLayerlist(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	int columnId = m_layerlistctrl.iSubItemFocus;
	if (columnId == 4)
	{
		//call color dialog
		int id = m_layerlistctrl.GetNextItem(-1, LVNI_FOCUSED);
		DWORD objCode = m_layerlistctrl.GetItemData(id);
		tLAYER *pLayer = m_layerlist.Goto((int)objCode);
		int color = pLayer->Color;
		Adesk::Boolean bOk;
		bOk = acedSetColorDialog(color, false, pLayer->Color);
		if (bOk == Adesk::kTrue) {
			pLayer->Color = color;
			m_Edited = TRUE;
			m_layerlistctrl.Update(id);
		}

	}
	*pResult = 0;
}

void CLayerEditDlg::GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs)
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
	//case 4:  cs.Format("%s", pLayer->NameFrom); break;
	case 4:  cs.Format(_T("%d"), pLayer->Color); break;	
	case 5:  cs =  pLayer->LineType; break;	
	}

}

void CLayerEditDlg::OnGetdispinfoLayerlist(NMHDR* pNMHDR, LRESULT* pResult) 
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

void CLayerEditDlg::OnSelchangeLayername() 
{
	// TODO: Add your control notification handler code here
	int index = m_comboctrl.GetCurSel();
	if (index == CB_ERR) return;
	CString LAH;
	m_comboctrl.GetLBText(index, LAH);
	if (LAH.CompareNoCase(m_curLayer) == 0) return;
	if (m_Edited) {
		CString save;
		save.Format(_T("변경된 사항을 저장하시겠습니까?\n%s.LAH"), m_curLayer);		
		int status = AfxMessageBox(save, MB_YESNO | MB_ICONQUESTION);
		if (status == IDYES) SaveLayer();
		m_Edited = FALSE;
	}
	m_curLayer = LAH;

	//if (m_curLayer.CompareNoCase("DEFAULT")) 
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));	
	if (m_curLayer.CompareNoCase(varLayerFile)) // modified by lado
		GetDlgItem(IDC_CURLAYER)->EnableWindow(TRUE);
	else GetDlgItem(IDC_CURLAYER)->EnableWindow(FALSE);
	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();
}

void CLayerEditDlg::OnOK() 
{
	if (m_Edited) 
		SaveLayer();
	
	CPropertyPage::OnOK();
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void CLayerEditDlg::SaveLayer()
{
	m_Edited = FALSE;
	if (m_layerlist.Count() == 0) return;

	CString curLayer;
	curLayer.Format(_T("%s\\%s.LAH"), acpxDataLocation(8), m_curLayer); // modified by lado

	FILE *stream;
	stream = _tfopen(curLayer, _T("wt"));

	if (stream == NULL) return;

	tLAYER *pLayer = m_layerlist.Top();
	while (pLayer)
	{
		//-- by iknow... 2007.5.3 --// x64 Migration...
		char szBuf[_MAX_PATH] = {0};
		strcpy(szBuf, CT2A(pLayer->Code));
		fprintf(stream, "%-3s", szBuf);
		strcpy(szBuf, CT2A(pLayer->Title));
		fprintf(stream, "%-33s", szBuf);
		strcpy(szBuf, CT2A(pLayer->Name));
		fprintf(stream, "%-15s", szBuf);
		fprintf(stream, "%-12d", pLayer->Color);
		strcpy(szBuf, CT2A(pLayer->LineType));
		fprintf(stream, "%s\n", szBuf);
		//fprintf(stream, "%-3s", CT2A(pLayer->Code));
		//fprintf(stream, "%-33s", CT2A(pLayer->Title));
		//fprintf(stream, "%-15s", CT2A(pLayer->Name));
		//fprintf(stream, "%-12d", pLayer->Color);
		//fprintf(stream, "%s\n", CT2A(pLayer->LineType));
		pLayer = m_layerlist.Next();
	}
	fclose(stream);
}

void CLayerEditDlg::OnCurlayer() 
{
	if (m_Edited) {
		CString save;
		save.Format(_T("변경된 사항을 저장한후 바꾸시겠습니까?\n%s.LAH"), m_curLayer);	
		int status = AfxMessageBox(save, MB_YESNO | MB_ICONQUESTION);
		if (status == IDYES) SaveLayer();
		m_Edited = FALSE;
	}
/*
	CString curLayer, defaultLayer;
	//curLayer.Format("%s%s.LAH", _GetCadpowerFolder(), m_curLayer);
	curLayer.Format("%s\\%s.LAH", acpxDataLocation(8), m_curLayer); // modified by lado
	defaultLayer.Format("%sDefault.LAH", _GetCadpowerFolder());
	if (!::CopyFile(curLayer, defaultLayer, FALSE)) {
		AfxMessageBox("복사 실패!!", MB_ICONSTOP);
		return;
	}
	int index = m_comboctrl.FindString(-1, "DEFAULT");
	if (index != CB_ERR) {
		m_comboctrl.SetCurSel(index);
		m_Edited = FALSE;
		m_curLayer = "DEFAULT";
	}
*/
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile"));	
	if (m_curLayer.CompareNoCase(varLayerFile) != 0) {
		varLayerFile = m_curLayer;
	} // modified by lado

	GetDlgItem(IDC_CURLAYER)->EnableWindow(FALSE);
}

void CLayerEditDlg::OnButtonSave() 
{
	// TODO: Add your control notification handler code here
	if (m_Edited) {
		SaveLayer();
		m_Edited = FALSE;
	}
} // added by lado

void CLayerEditDlg::OnMakelayer() 
{
	if (m_Edited) {
		CString save;
		save.Format(_T("변경된 사항을 저장한후 작성시겠습니까?\n%s.LAH"), m_curLayer);	
		int status = AfxMessageBox(save, MB_YESNO | MB_ICONQUESTION);
		if (status == IDYES) SaveLayer();
		m_Edited = FALSE;
	}

	CGetLayerNameDlg dlg;

	if (dlg.DoModal() != IDOK) return;
	int index = dlg.m_name.Find(_T('.'));	
	CString name;
	if (index == -1) name = dlg.m_name;
	else name = dlg.m_name.Left(index);

	if (name.IsEmpty()) {
		AfxMessageBox(_T("입력된 내용이 없습니다."), MB_ICONSTOP);	
		return;
	}
	name.MakeUpper();
	index = m_comboctrl.FindString(-1, name);
	if (index != CB_ERR) {
		AfxMessageBox(_T("이미 존재하는 도면층 목록입니다."), MB_ICONSTOP);	
		return;
	}

	CString curLayer, targetLayer;
	//curLayer.Format("%s%s.LAH", _GetCadpowerFolder(), m_curLayer);
	curLayer.Format(_T("%s\\%s.LAH"), acpxDataLocation(8), m_curLayer); // modified by lado	
	//targetLayer.Format("%s%s.LAH", _GetCadpowerFolder(), name);
	targetLayer.Format(_T("%s\\%s.LAH"), acpxDataLocation(8), name); // modified by lado	
	if (!::CopyFile(curLayer, targetLayer, FALSE)) {
		targetLayer.MakeUpper();
		CString msg;
		msg.Format(_T("%s 파일 생성 실패!"), targetLayer);	
		AfxMessageBox(msg, MB_ICONSTOP);
		return;
	}
	index = m_comboctrl.AddString(name);
	m_comboctrl.SetCurSel(index);
	m_curLayer = name;
//	if (m_curLayer.CompareNoCase("DEFAULT")) // blocked by lado
		GetDlgItem(IDC_CURLAYER)->EnableWindow(TRUE);
//	else GetDlgItem(IDC_CURLAYER)->EnableWindow(FALSE);	// blocked by lado
}

BOOL CLayerEditDlg::OnSetActive() 
{
	InitLayerCombo();
	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();
	
	return CPropertyPage::OnSetActive();
}

BOOL CLayerEditDlg::OnKillActive() 
{
	if (m_Edited) {
		CString save;
		save.Format(_T("변경된 사항을 저장하시겠습니까?\n%s.LAH"), m_curLayer);		
		int status = AfxMessageBox(save, MB_YESNO | MB_ICONQUESTION);
		if (status == IDYES) SaveLayer();
		m_Edited = FALSE;
	}
	
	return CPropertyPage::OnKillActive();
}

void CLayerEditDlg::OnNewlayer() 
{
	//int lastId = m_layerlist.Count();
	int lastId = 0;
	TCHAR Code[3] = _T("\0");	//-- by iknow... 2005.12.6 --//	
	BOOL Exist = TRUE;
	tLAYER *pLayer = NULL;
	while (Exist) {
		lastId++;
//-- by iknow... 2005.12.6 --//
		memset(Code, 0, sizeof(Code));	
//		strset(Code, '\0');
//
		pLayer = m_layerlist.Top();
		Exist = FALSE;
		while (pLayer) {
			if (pLayer->Code.GetLength() < 3) {
				pLayer = m_layerlist.Next();
				continue;
			}
			Code[0] = pLayer->Code.GetAt(1);
			Code[1] = pLayer->Code.GetAt(2);
			if (_ttoi(Code) == lastId) {	
				Exist = TRUE;
				break;
			}
			pLayer = m_layerlist.Next();
		}
	}
	pLayer = new tLAYER;
	pLayer->Code.Format(_T("C%02d"), lastId);	
	pLayer->Name = _T("New");	
	pLayer->Title.Empty();
	pLayer->NameFrom.Empty();
	pLayer->Color = 7;
	pLayer->LineType = _T("CONTINUOUS");	
	
	m_layerlist.Add(pLayer);

	int count = m_layerlist.Count();
	m_layerlistctrl.SetItemCount(count);
	m_layerlistctrl.InsertItemEx(count-1,count-1);
	int objCode = m_layerlist.CurNo();


//-- by iknow... 2005.12.6 --//	쯧쯧... 좀 성의껏 달지...
//	CString debug;
//	debug.Format("%d", count); // for R16... 막아보면 안다.
//	AfxMessageBox(debug);
//

	/*CString cs;
	for (int iSubItem = 1; iSubItem < 6; iSubItem++)
	{
		GetTextCallback(lastId, iSubItem, objCode, cs);
		m_layerlistctrl.ModifyItemEx(lastId, iSubItem, objCode, cs);
	}*/
	
	m_layerlistctrl.SetItemState(count-1, LVIS_SELECTED|LVIS_FOCUSED, LVIS_SELECTED|LVIS_FOCUSED);
	m_layerlistctrl.EnsureVisible(count-1, FALSE);
	m_Edited = TRUE;
}

void CLayerEditDlg::OnDellayer() 
{
	int GfxId = m_layerlistctrl.GetNextItem(-1, LVNI_SELECTED);
	if (GfxId == -1) return;

	DWORD objCode = m_layerlistctrl.GetItemData(GfxId);
	tLAYER *pLayer = m_layerlist.Goto((int)objCode);
	if (pLayer == NULL) return;

	TCHAR Code[3] = _T("\0");	
//-- by iknow... 2005.12.6 --//
	memset(Code, 0, sizeof(Code));	
//	strset(Code, '\0');
//
	if (pLayer->Code.GetLength() < 3) {
		if (m_layerlist.CurNo() < 29) {
			AfxMessageBox(_T("도면층중에 C29번 이하 코드는 삭제할 수 없습니다."),	
				MB_ICONSTOP);
			return;
		}
	} else {
		Code[0] = pLayer->Code.GetAt(1);
		Code[1] = pLayer->Code.GetAt(2);
		if (_ttoi(Code) < 30) {	
			AfxMessageBox(_T("도면층중에 C29번 이하 코드는 삭제할 수 없습니다."),	
				MB_ICONSTOP);
			return;
		}
	}

	m_layerlist.SetDeleteMark();
	m_layerlist.DeleteAllMarked();
	
	m_layerlistctrl.DeleteAllItems();
	int count = m_layerlist.Count();
	m_layerlistctrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_layerlistctrl.InsertItemEx(t,t);
	m_layerlistctrl.SetItemHeight(20);

	GfxId--;
	if (GfxId == -1) GfxId = count - 1;
	if (GfxId > -1) {
		m_layerlistctrl.SetItemState(GfxId, LVIS_SELECTED|LVIS_FOCUSED, LVIS_SELECTED|LVIS_FOCUSED);
		m_layerlistctrl.EnsureVisible(GfxId, FALSE);
	}
	m_Edited = TRUE;
}
