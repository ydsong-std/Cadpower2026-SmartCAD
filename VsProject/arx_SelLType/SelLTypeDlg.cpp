// SelLTypeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SelLType.h"
#include "SelLTypeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSelLTypeDlg dialog


CSelLTypeDlg::CSelLTypeDlg(AcDbDatabase* pDB, CWnd* pParent /*=NULL*/)
	: CDialog(CSelLTypeDlg::IDD, pParent), m_pDB(pDB)
{
	//{{AFX_DATA_INIT(CSelLTypeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_curLType.Empty();
}


void CSelLTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSelLTypeDlg)
	DDX_Control(pDX, IDC_LIST, m_List);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSelLTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CSelLTypeDlg)
	ON_LBN_DBLCLK(IDC_LIST, OnDblclkList)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelLTypeDlg message handlers

BOOL CSelLTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	POINT PT;
	::GetCursorPos(&PT);
	CRect rect;
	GetWindowRect(&rect);
	MoveWindow(PT.x, PT.y, rect.Width(), rect.Height(), FALSE);

	InitLTypeList();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSelLTypeDlg::InitLTypeList()
{
	AcDbLinetypeTable *pLtTable  = NULL;
	if (m_pDB->getLinetypeTable(pLtTable, AcDb::kForRead) != Acad::eOk)
		return;

	AcDbLinetypeTableIterator *pLtIterator = NULL;
	if(pLtTable->newIterator(pLtIterator) != Acad::eOk) {
		pLtTable->close();
		return;
	}

	AcDbLinetypeTableRecord *pLtTableRec = NULL;
	for(; !pLtIterator->done(); pLtIterator->step()) {
		if(pLtIterator->getRecord(pLtTableRec, AcDb::kForRead) != Acad::eOk) {
			delete pLtIterator;			
			pLtTable->close();
			return;
		}

		TCHAR *pLtName; 
		pLtTableRec->getName(pLtName);
		pLtTableRec->close();

		m_List.AddString(pLtName);
		//free(name); //코드를 넣으면 죽는다. 이유는? ListBox에서 메모리 관리를 하는 
		//모양인데 등록후 메모리 해제를 해버려서 그런것 같다.
	}

	delete pLtIterator;
	pLtTable->close();
	return;
}

void CSelLTypeDlg::OnOK() 
{
	// TODO: Add extra validation here
	//int index = m_List.GetCurSel();
	m_lstLType.RemoveAll();

	int count = m_List.GetSelCount();
	if (count <= 0) return;

	int index = m_List.GetCaretIndex();
	if (index == CB_ERR) return;
	m_List.GetText(index, m_LType);

	int* rnSelect = new int [count];
	m_List.GetSelItems(count, rnSelect);
	count--;
	for (; count>=0; count--) {
		CString temp;
		m_List.GetText(rnSelect[count], temp);
		m_lstLType.AddTail(temp);
	}
	delete [] rnSelect;

	CDialog::OnOK();
}

void CSelLTypeDlg::OnDblclkList() 
{
	// TODO: Add your control notification handler code here
	OnOK();
}

CString CSelLTypeDlg::LType()
{
	return m_LType;
}

void CSelLTypeDlg::SetLType(const TCHAR* LType) 
{
	m_curLType = LType;
}

int CSelLTypeDlg::GetLTypeList(CStringList &lstLType)
{
	lstLType.RemoveAll();
	if (m_lstLType.GetCount() <= 0) return 0;

	POSITION pos = m_lstLType.GetHeadPosition();
	while (pos)
		lstLType.AddTail(m_lstLType.GetNext(pos));
	return lstLType.GetCount();
}

int CSelLTypeDlg::GetLTypeList(TCHAR *lstLType) 
{
	if (m_lstLType.GetCount() <= 0) return 0;

	int nCount = 0;
	lstLType[0] = _T('\0'); 
	POSITION pos = m_lstLType.GetHeadPosition();
	while (pos) {
		_tcscat(lstLType, m_lstLType.GetNext(pos)); 
		_tcscat(lstLType, _T(";")); 
		nCount++;  
	}
	lstLType[_tcslen(lstLType)-1] = _T('\0'); 

	return nCount;
}
