// TextStyleDlg.cpp : implementation file
//

#include "StdAfx.h"
//#include "StdArx.h"
#include "resource.h"
#include "TextStyleDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTextStyleDlg dialog


CTextStyleDlg::CTextStyleDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTextStyleDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTextStyleDlg)
	//}}AFX_DATA_INIT
	m_sResult = _T(""); 
}


void CTextStyleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTextStyleDlg)
	DDX_Control(pDX, IDC_LIST1, m_lbTextStyle);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTextStyleDlg, CDialog)
	//{{AFX_MSG_MAP(CTextStyleDlg)
	ON_LBN_DBLCLK(IDC_LIST1, OnDblclkList1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTextStyleDlg message handlers

BOOL CTextStyleDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	InitTextStyle();

	struct resbuf rb;
	ads_getvar(_T("textstyle"), &rb); 
	m_lbTextStyle.SelectString(-1, rb.resval.rstring);
	m_sResult = rb.resval.rstring;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTextStyleDlg::OnOK() 
{
	// TODO: Add extra validation here
	CString temp;
	m_lbTextStyle.GetText(m_lbTextStyle.GetCurSel(), temp);

	m_sResult = temp;
//	struct resbuf * pRb = ads_buildlist(RTSTR, temp, RTNONE);
//	ads_setvar("textstyle", pRb);
	
	CDialog::OnOK();
}

void CTextStyleDlg::InitTextStyle()
{
	Acad::ErrorStatus es;
	AcDbTextStyleTable *pTable;
	AcDbTextStyleTableIterator *pIter;
	AcDbTextStyleTableRecord *pRecord;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}
	TCHAR *str=NULL; 
	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}
		pRecord->getName(str);
		m_lbTextStyle.AddString(str);
		pRecord->close();
		free(str);
	}
	delete pIter;
	pTable->close();
}

CString CTextStyleDlg::result()
{
	return m_sResult;
}

void CTextStyleDlg::OnDblclkList1() 
{
	// TODO: Add your control notification handler code here
	OnOK();
}
