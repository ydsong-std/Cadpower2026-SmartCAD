// DLayerSelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "adslib.h"
#include "DLayerSelDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDLayerSelDlg dialog


CDLayerSelDlg::CDLayerSelDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDLayerSelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDLayerSelDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CDLayerSelDlg::~CDLayerSelDlg()
{
	m_StateImageList.DeleteImageList();
}

void CDLayerSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDLayerSelDlg)
	DDX_Control(pDX, IDC_LAYERLIST, m_list);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDLayerSelDlg, CDialog)
	//{{AFX_MSG_MAP(CDLayerSelDlg)
	ON_BN_CLICKED(IDC_ENTITY_SEL, OnEntitySel)
	ON_BN_CLICKED(IDC_ENTITY_SEL_ALL, OnEntitySelAll)
	ON_BN_CLICKED(IDC_ENTITY_UNSEL_ALL, OnEntityUnselAll)
	ON_BN_CLICKED(IDC_ENTITY_UNSEL, OnEntityUnsel)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDLayerSelDlg message handlers

BOOL CDLayerSelDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	InitBmp();
	m_list.SetFullRowSel(TRUE);
	m_StateImageList.Create(IDB_STATEICONS, 16, 1, RGB(255, 0, 0));
	m_list.SetImageList(&m_StateImageList, LVSIL_STATE);

	//Insert Hidden Column
	CRect rect;
	m_list.GetClientRect(&rect);
	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	lvc.iSubItem = 0;
	lvc.pszText = _T("HiddenColumn");	
	lvc.cx = rect.Width();
	lvc.fmt = LVCFMT_LEFT;
	m_list.InsertColumn(0,&lvc);
	//////////////////////////////////

	InitLayer();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDLayerSelDlg::OnOK() 
{
	m_sList.RemoveAll();
	int index=-1;
	if (m_list.GetItemCount()) {
		do {
			index = m_list.GetNextCheckedItem(index);
			if (index != -1)
				m_sList.AddTail(m_list.GetItemText(index, 0));
		} while (index != -1);
	}
	
	CDialog::OnOK();
}

void CDLayerSelDlg::InitBmp()
{
	int nID[4] = {IDC_ENTITY_SEL, IDC_ENTITY_UNSEL, 
				IDC_ENTITY_SEL_ALL, IDC_ENTITY_UNSEL_ALL};
	int rID[4] = {IDB_ENTITY_SELECT, IDB_ENTITY_UNSELECT,
				IDB_ENTITY_SELECT_ALL, IDB_ENTITY_UNSELECT_ALL};
	TCHAR msg[4][50] = {_T("선택한 개체의 레이어를 선택\0"), _T("선택한 개체의 레이어를 제외\0"),	
					_T("모두 선택\0"), _T("모두 해제\0")};	
	for (int i=0; i<4; i++) {
		m_entselbtn[i].SetInfo(nID[i], this, rID[i], false);
		m_entselbtn[i].SetToolTip(msg[i]);
	}
}

void CDLayerSelDlg::OnEntitySel() 
{
	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());

	pWnd->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);
	CString str = getEntLayer();
	if (!str.IsEmpty()) {
		LV_FINDINFO FI;
		FI.flags = LVFI_STRING;
		FI.psz = (LPCTSTR)str;	
		int index;
		index = m_list.FindItem(&FI);
		if (index == -1) {
			CString msg;
			msg.Format(_T("선택한 개체들 중에는 [%s] 레이어가 없습니다."), str);	
			MessageBox(msg, _T("레이어 선택 에러"), MB_ICONSTOP);	
		} else m_list.CheckItem(index);
	}
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}

void CDLayerSelDlg::OnEntityUnsel() 
{
	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());

	pWnd->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);
	CString str = getEntLayer();
	if (!str.IsEmpty()) {
		LV_FINDINFO FI;
		FI.flags = LVFI_STRING;
		FI.psz = (LPCTSTR)str;	
		int index;
		index = m_list.FindItem(&FI);
		if (index == -1) {
			CString msg;
			msg.Format(_T("선택한 개체들 중에는 [%s] 레이어가 없습니다."), str);	
			MessageBox(msg, _T("레이어 선택 에러"), MB_ICONSTOP);	
		} else m_list.UnCheckItem(index);
	}
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}

CString CDLayerSelDlg::getEntLayer()
{
	CString retStr;
	retStr.Empty();

	ads_point pt;
	ads_name ename;
	int status = EntSel(_T("\n개체 선택: "), ename, pt);	
	if (status != RTNORM) return retStr;

	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;

	if (acdbGetObjectId(objId, ename) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
		return retStr;
	}
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
		return retStr;
	}
	retStr =  pEnt->layer();		// x64...
	pEnt->close();

	return retStr;
}

void CDLayerSelDlg::OnEntitySelAll() 
{
	m_list.CheckAll();	
}

void CDLayerSelDlg::OnEntityUnselAll() 
{
	m_list.UnCheckAll();	
}

void CDLayerSelDlg::InitLayer()
{
	m_list.DeleteAllItems();

	int index;

	if (!m_sList.GetCount()) {
		Acad::ErrorStatus es;
		AcDbLayerTable* pTable;
		es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;

		AcDbLayerTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) {
			pTable->close();
			return;	
		}

		TCHAR* szName=NULL;	
		AcDbLayerTableRecord* pRecord;

		for( ; !pIter->done(); pIter->step()) 
		{
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) {
				delete pIter;
				pTable->close();
				return;
			}

			pRecord->getName(szName);
			index = m_list.InsertItem(0, szName);
			m_list.SetItemState(index, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
			free(szName);
			pRecord->close();
		}
		delete pIter;
		pTable->close();
	} else {
		POSITION POS = m_sList.GetHeadPosition();
		while (POS) {
			index = m_list.InsertItem(0, m_sList.GetNext(POS));
			m_list.SetItemState(index, INDEXTOSTATEIMAGEMASK(1), LVIS_STATEIMAGEMASK);
		}
	}

}

void CDLayerSelDlg::SetStringList(CStringList& sList)
{
	POSITION POS = sList.GetHeadPosition();
	m_sList.RemoveAll();
	while (POS) 
		m_sList.AddTail(sList.GetNext(POS));
}

void CDLayerSelDlg::GetStringList(CStringList& sList)
{
	sList.RemoveAll();
	POSITION POS = m_sList.GetHeadPosition();
	while (POS) 
		sList.AddTail(m_sList.GetNext(POS));
}
