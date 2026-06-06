// SelLayerDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SelLayer.h"
#include "SelLayerDlg.h"
#include "dbsymtb.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSelLayerDlg dialog


CSelLayerDlg::CSelLayerDlg(AcDbDatabase* pDB, CWnd* pParent /*=NULL*/)
	: CDialog(CSelLayerDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSelLayerDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pDB = pDB;
	m_curLayer.Empty();
}


void CSelLayerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSelLayerDlg)
	DDX_Control(pDX, IDC_LIST, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSelLayerDlg, CDialog)
	//{{AFX_MSG_MAP(CSelLayerDlg)
	ON_LBN_DBLCLK(IDC_LIST, OnDblclkList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelLayerDlg message handlers

BOOL CSelLayerDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	POINT PT;
	::GetCursorPos(&PT);
	CRect rect;
	GetWindowRect(&rect);
	MoveWindow(PT.x, PT.y, rect.Width(), rect.Height(), FALSE);

	InitLayerList();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

CString CSelLayerDlg::layer()
{
	return m_Layer;
}

void CSelLayerDlg::OnOK() 
{
	//int index = m_List.GetCurSel();
	m_lstLayer.RemoveAll();

	int count = m_List.GetSelCount();
	if (count <= 0) return;

	int index = m_List.GetCaretIndex();
	if (index == CB_ERR) return;
	m_List.GetText(index, m_Layer);

	int* rnSelect = new int [count];
	m_List.GetSelItems(count, rnSelect);
	count--;
	for (; count>=0; count--) {
		CString temp;
		m_List.GetText(rnSelect[count], temp);
		m_lstLayer.AddTail(temp);
	}
	delete [] rnSelect;
	
	CDialog::OnOK();
}

void CSelLayerDlg::InitLayerList()
{
	///////////////Initialize layer list////////////////////////////////////
	AcDbLayerTable* pTable=NULL;
    Acad::ErrorStatus es = m_pDB->getLayerTable(pTable, AcDb::kForRead);
    if (es != Acad::eOk) return;

	AcDbLayerTableIterator *pIter=NULL;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}
	AcDbLayerTableRecord *pRecord = NULL;
	for (;!pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}
		TCHAR *name=NULL; 
		pRecord->getName(name);
		m_List.AddString(name);
		//free(name); //코드를 넣으면 죽는다. 이유는? ListBox에서 메모리 관리를 하는 
		//모양인데 등록후 메모리 해제를 해버려서 그런것 같다.
	}
	delete pIter;
    pTable->close();

	if (m_List.GetCount() == 0) return;
	if (m_curLayer.IsEmpty()) 
		//m_List.SetCurSel(0);
		m_List.SetSel(0);
	//else m_List.SelectString(-1, m_curLayer);
	else m_List.SetSel(m_List.FindString(-1, m_curLayer));
}

void CSelLayerDlg::OnDblclkList() 
{
	OnOK();
}

void CSelLayerDlg::setLayer(const TCHAR * layer) 
{
	m_curLayer = layer;
}

int CSelLayerDlg::GetLayerList(CStringList &lstList)
{
	lstList.RemoveAll();
	if (m_lstLayer.GetCount() <= 0) return 0;

	POSITION pos = m_lstLayer.GetHeadPosition();
	while (pos)
		lstList.AddTail(m_lstLayer.GetNext(pos));
	return lstList.GetCount();
}

int CSelLayerDlg::GetLayerList(TCHAR *lstList) 
{
	if (m_lstLayer.GetCount() <= 0) return 0;

	int nCount = 0;
	lstList[0] = _T('\0'); 
	POSITION pos = m_lstLayer.GetHeadPosition();
	while (pos) {
		_tcscat(lstList, m_lstLayer.GetNext(pos)); 
		_tcscat(lstList, _T(";")); 
		nCount++;
	}
	lstList[_tcslen(lstList)-1] = _T('\0'); 

	return nCount;
}
