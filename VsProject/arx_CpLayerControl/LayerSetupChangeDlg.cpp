// LayerSetupChangeDlg.cpp : implementation file
//

#include "stdafx.h"
#include <fstream>	//-- by iknow... 2006.5.15 --//		#include <fstream.h>
#include "LayerSetupChangeDlg.h"


//#include "cpReg.h" 
//#include "CpVersion.h" // modified by lado

#include "tLayer.h"

//#include "proFileFunc.h"

#include "dbsymtb.h"
#include "acestext.h"

//#include "CpCoVariable.h" // added by lado

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLayerSetupChangeDlg dialog
//LayerconvertDlg.cpp내부의 함수들.////////////////////
extern void SpliteDefaultLahString(TCHAR *SourceStr, tLAYER *pLayer, BOOL getINFO);	
extern int SortLayerNameFunc(void *pLayer1, void *pLayer2);
/////////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNCREATE(CLayerSetupChangeDlg, CPropertyPage)

CLayerSetupChangeDlg::CLayerSetupChangeDlg()
	: CPropertyPage(CLayerSetupChangeDlg::IDD)
{
	//{{AFX_DATA_INIT(CLayerSetupChangeDlg)
	m_source = 0;
	m_worktype = 2;
	//}}AFX_DATA_INIT
//	m_curLayer = _T("Default"); // blocked by lado
	if (m_psp.dwFlags & PSP_HASHELP)
		m_psp.dwFlags = m_psp.dwFlags & ~PSP_HASHELP;
	m_psp.dwFlags |= PSP_USEHICON;
	m_psp.hIcon = AfxGetApp()->LoadIcon(IDI_LAYERCHANGE);
}

CLayerSetupChangeDlg::~CLayerSetupChangeDlg()
{
	m_StateImageList.DeleteImageList();
}


void CLayerSetupChangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerSetupChangeDlg)
	DDX_Control(pDX, IDC_LAYERNAME, m_comboctrl);
	DDX_Control(pDX, IDC_LAYERLIST, m_listctrl);
	DDX_Radio(pDX, IDC_LAYER_ALL, m_source);
	DDX_Radio(pDX, IDC_LAYER_ADD, m_worktype);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerSetupChangeDlg, CPropertyPage)
	//{{AFX_MSG_MAP(CLayerSetupChangeDlg)
	ON_BN_CLICKED(IDC_LAYER_APPLY, OnLayerApply)
	ON_BN_CLICKED(IDC_SEL_ALL, OnSelAll)
	ON_BN_CLICKED(IDC_UNSEL_ALL, OnUnselAll)
	ON_CBN_SELCHANGE(IDC_LAYERNAME, OnSelchangeLayername)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLayerSetupChangeDlg message handlers

BOOL CLayerSetupChangeDlg::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	m_listctrl.SetFullRowSel(TRUE);
	m_StateImageList.Create(IDB_STATEICONS, 16, 1, RGB(255, 0, 0));
	m_listctrl.SetImageList(&m_StateImageList, LVSIL_STATE);

	//////////////////////////////////////////////////////////////////
	{ ///ListCtrl Title Input...........
		_TCHAR* _ColumnLabel[4]= {
			_T("도면층"), _T("설명"),	_T("색상"), _T("선종류")
		};
		int _ColumnSize[4]= {
			70, 210, 50, 110
		};
		for (int i=0; i<4; i++)
			m_listctrl.InsertColumn(i, _ColumnLabel[i], LVCFMT_LEFT, _ColumnSize[i]);
	}
	////////////////////////////////////////////////////////
	///////////Init Bmp Button//////////////////////////////////////////
	int nID[2] = { IDC_SEL_ALL, IDC_UNSEL_ALL };
	int rID[2] = { IDB_SELECT_ALL, IDB_UNSELECT_ALL };
	_TCHAR* cTip[2] = { _T("모두 선택"), _T("모두 해제") };
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<2; i++) {
		m_bmpbtn[i].SetInfo(nID[i], this, rID[i], false);
		m_bmpbtn[i].SetToolTip(cTip[i]);
	}
	////////////////////////////////////////////////////////////////////
	///////////Init ToolTips////////////////////////////////////////////
	int tID[6] = { IDC_LAYER_ALL, IDC_LAYER_SELECTION, IDC_LAYER_ADD,
		IDC_LAYER_CHANGE, IDC_LAYER_ADD_CHANGE, IDC_LAYER_APPLY };
	_TCHAR *ctTip[6] = { _T("현 도면층 목록을 기준으로.."),
		_T("선택된 도면층을 기준으로.."),
		_T("현재 작업 도면에 해당 레이어가 없으면 추가.."),
		_T("현재 작업 도면에 해당 레이어가 있으면 설정 내용 변경.."),
		_T("현재 작업 도면에 해당 레이어가 없으면 추가, 있으면 설정 내용 변경.."),
		_T("현재 작업 도면에 설정 내용 적용")
	};
	for (i=0; i<6; i++) {
		m_ToolTip[i].Attach(tID[i], this);
		m_ToolTip[i].SetToolTip(ctTip[i]);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLayerSetupChangeDlg::OnLayerApply() 
{
	UpdateData(true);
	int index, count;
	CString layer, linetype;
	int color;
	AcDbLayerTable *pTable=NULL;
	AcDbObjectId objId;
	Acad::ErrorStatus es;
	if (m_listctrl.GetItemCount()) {
		if (m_source) { //Selection
			count = 0;
			index = -1;
			while (1) {
				index = m_listctrl.GetNextCheckedItem(index);
				if (index == -1) break;
				count++;
				layer = m_listctrl.GetItemText(index, 0);
				color = _ttoi(m_listctrl.GetItemText(index, 2));	
				linetype = m_listctrl.GetItemText(index, 3);
				if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) {
					AfxMessageBox(_T("Can not open LAYER TABLE"), MB_ICONSTOP);	
					return;
				}
				switch (m_worktype) {
				case 0 : //Add
					//es = pTable->getAt(layer.GetBuffer(0), objId);
					es = pTable->getAt(layer, objId); // modified by lado
					pTable->close();
					if (es == Acad::eKeyNotFound) 
						CreateLayer(layer, color, linetype);
					break;
				case 1 : //Change
					//es = pTable->getAt(layer.GetBuffer(0), objId);
					es = pTable->getAt(layer, objId); // modified by lado
					pTable->close();
					if (es == Acad::eOk) 
						ChangeLayer(objId, layer, color, linetype);
					break;
				case 2 : //Add & Change
					//es = pTable->getAt(layer.GetBuffer(0), objId);
					es = pTable->getAt(layer, objId); // modified by lado
					pTable->close();
					if (es == Acad::eKeyNotFound) 
						CreateLayer(layer, color, linetype);
					else 
						ChangeLayer(objId, layer, color, linetype);
					break;
				default :
					pTable->close();
				}
			} 
			if (!count) AfxMessageBox(_T("선택된 도면층이 없습니다."), MB_ICONSTOP);	
		} else { //All 
			for (int i=0; i<m_listctrl.GetItemCount(); i++) {
				layer = m_listctrl.GetItemText(i, 0);
				color = _ttoi(m_listctrl.GetItemText(i, 2));	
				linetype = m_listctrl.GetItemText(i, 3);
				if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) {
					AfxMessageBox(_T("Can not open LAYER TABLE"), MB_ICONSTOP);	
					return;
				}
				switch (m_worktype) {
				case 0 : //Add
					//es = pTable->getAt(layer.GetBuffer(0), objId);
					es = pTable->getAt(layer, objId); // modified by lado
					pTable->close();
					if (es == Acad::eKeyNotFound) 
						CreateLayer(layer, color, linetype);
					break;
				case 1 : //Change
					//es = pTable->getAt(layer.GetBuffer(0), objId);
					es = pTable->getAt(layer, objId); // modified by lado
					pTable->close();
					if (es == Acad::eOk) 
						ChangeLayer(objId, layer, color, linetype);
					break;
				case 2 : //Add & Change
					//es = pTable->getAt(layer.GetBuffer(0), objId);
					es = pTable->getAt(layer, objId); // modified by lado
					pTable->close();
					if (es == Acad::eKeyNotFound) 
						CreateLayer(layer, color, linetype);
					else 
						ChangeLayer(objId, layer, color, linetype);
					break;
				default :
					pTable->close();
				} //end switch
			} //end for
		} //end else
	}
}

void CLayerSetupChangeDlg::OnSelAll() 
{
	m_listctrl.CheckAll();
}

void CLayerSetupChangeDlg::OnUnselAll() 
{
	m_listctrl.UnCheckAll();
}

void CLayerSetupChangeDlg::InitLayerCombo()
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

void CLayerSetupChangeDlg::InitLayerList()
{
	m_listctrl.DeleteAllItems();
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
			{
				LV_ITEM item;
				int nCount = m_listctrl.GetItemCount(), index;
				CString str;

				item.mask = LVIF_TEXT | LVIF_PARAM;
				item.state = 0;
				item.stateMask = 0;
				item.iSubItem = 0;
				item.pszText = pLayer->Name.GetBuffer(0);
				item.iItem = nCount;
				item.lParam = (LPARAM)nCount;
				index = m_listctrl.InsertItem(&item);

				item.mask = LVIF_TEXT;
				item.iSubItem = 1;
				item.iItem = index;
				item.pszText = pLayer->Title.GetBuffer(0);
				m_listctrl.SetItem(&item);
				
				item.iSubItem = 2;
				item.iItem = index;
				CString data;
				data.Format(_T("%d"), pLayer->Color);	
				item.pszText = data.GetBuffer(0);
				m_listctrl.SetItem(&item);
				
				item.iSubItem = 3;
				item.iItem = index;
				item.pszText = pLayer->LineType.GetBuffer(0);
				m_listctrl.SetItem(&item);
			}
		}
		fin.close();
	}
}

void CLayerSetupChangeDlg::OnSelchangeLayername() 
{
	if (m_comboctrl.GetCurSel() != LB_ERR) {
		m_comboctrl.GetLBText(m_comboctrl.GetCurSel(), m_curLayer);
		InitLayerList();
		m_listctrl.UnCheckAll();
	}
}

void CLayerSetupChangeDlg::CreateLayer(CString layer, int Color, CString linetype)
{
	AcDbObjectId linetypeId = GetLinetypeId(linetype);
	if (!linetypeId) return;
	AcDbLayerTable *pTable=NULL;
	if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForWrite) != Acad::eOk) return;
	AcDbLayerTableRecord *pRecord = NULL;
	pRecord = new AcDbLayerTableRecord;
	AcCmColor cm;
	cm.setColorIndex(Color);
	pRecord->setColor(cm);
	pRecord->setLinetypeObjectId(linetypeId);
	//pRecord->setName(layer.GetBuffer(0));
	pRecord->setName(layer); // modified by lado
	if (pTable->add(pRecord) != Acad::eOk) {
		pTable->close();
		delete pRecord;
		return;
	}
	pRecord->close();
	pTable->close();
}

void CLayerSetupChangeDlg::ChangeLayer(AcDbObjectId objId, CString layer, int Color, CString linetype)
{
	AcDbObjectId linetypeId = GetLinetypeId(linetype);
	if (!linetypeId) return;
	
	AcDbLayerTableRecord *pRecord = NULL;
	if (acdbOpenObject(pRecord, objId, AcDb::kForWrite) != Acad::eOk) return;
	//BOOL IsOff, IsLock, IsFreeze;
	//if ((IsOff = pRecord->isOff()) == Adesk::kTrue);
	AcCmColor cm;
	cm.setColorIndex(Color);
	pRecord->setColor(cm);
	pRecord->setLinetypeObjectId(linetypeId);
	pRecord->close();
}

AcDbObjectId CLayerSetupChangeDlg::GetLinetypeId(CString linetype)
{
	AcDbLinetypeTable *pTable = NULL;
	if (acdbCurDwg()->getLinetypeTable(pTable, AcDb::kForRead) != Acad::eOk) 
		return 0;
	Acad::ErrorStatus es;
	AcDbObjectId linetypeId=0;
	//es = pTable->getAt(linetype.GetBuffer(0), linetypeId);
	es = pTable->getAt(linetype, linetypeId); // modified by lado
	pTable->close();
	if (es == Acad::eKeyNotFound) {
		TCHAR fpath[_MAX_PATH];	
		//sprintf(fpath, "%sacad.lin", _GetCadpowerFolder());
		// begin-lado
		CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile"));	
		if (!varLineTypeFile.Type()) {
			ads_printf(_T("\n<*ERROR*> 선유형 파일 이름이 유효하지 않습니다"));	
			return false;
		}
		_stprintf(fpath, _T("%s\\%s.lin"), acpxLocation(4), (const TCHAR*)varLineTypeFile);	
		// end-lado - modified by lado
		//es = acdbLoadLineTypeFile(linetype.GetBuffer(0), fpath, acdbCurDwg());
		es = acdbLoadLineTypeFile(linetype, fpath, acdbCurDwg()); // modified by lado
	//	CString msg;
	//	msg.Format("%s", acadErrorStatusText(es));
	//	AfxMessageBox(msg);
	//	pTable->getAt(linetype.GetBuffer(0), linetypeId);
		if (es == Acad::eOk) 
			//pTable->getAt(linetype.GetBuffer(0), linetypeId);
			pTable->getAt(linetype, linetypeId); // modified by lado
		else {
			CString msg;
			msg.Format(_T("[%s] Linetype not exist in ACAD.LIN\nChanged \"CONTINUOUS\" Linetype!"), linetype);	
			AfxMessageBox(msg, MB_ICONSTOP);
			pTable->getAt(_T("CONTINUOUS"), linetypeId); //not exist
		}
		pTable->close();
	}
	return linetypeId;
}	

BOOL CLayerSetupChangeDlg::OnSetActive() 
{
	InitLayerCombo();
	//m_curLayer에 따라서 도면층 정보를 읽어 들인다.
	InitLayerList();

	m_listctrl.UnCheckAll();
	
	return CPropertyPage::OnSetActive();
}
