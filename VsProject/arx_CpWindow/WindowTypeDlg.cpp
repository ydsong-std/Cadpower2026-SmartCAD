// WindowTypeDlg.cpp : implementation file
//

#include "stdafx.h"
//-- by iknow... 2004.12.13 --//	refactoring...
//#include "rxLib.h"

#include "WindowCFG.h"
#include "WindowTypeDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CWindowCFG* m_pWindowCFG;

/////////////////////////////////////////////////////////////////////////////
// CWindowTypeDlg dialog


CWindowTypeDlg::CWindowTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CWindowTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CWindowTypeDlg)
	//}}AFX_DATA_INIT
}


void CWindowTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CWindowTypeDlg)
	DDX_Control(pDX, IDC_WINDOW_TYPE9, m_WindowType9);
	DDX_Control(pDX, IDC_WINDOW_TYPE8, m_WindowType8);
	DDX_Control(pDX, IDC_WINDOW_TYPE7, m_WindowType7);
	DDX_Control(pDX, IDC_WINDOW_TYPE6, m_WindowType6);
	DDX_Control(pDX, IDC_WINDOW_TYPE5, m_WindowType5);
	DDX_Control(pDX, IDC_WINDOW_TYPE4, m_WindowType4);
	DDX_Control(pDX, IDC_WINDOW_TYPE3, m_WindowType3);
	DDX_Control(pDX, IDC_WINDOW_TYPE2, m_WindowType2);
	DDX_Control(pDX, IDC_WINDOW_TYPE10, m_WindowType10);
	DDX_Control(pDX, IDC_WINDOW_TYPE1, m_WindowType1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CWindowTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CWindowTypeDlg)
	ON_BN_CLICKED(IDC_WINDOW_TYPE1, OnWindowType1)
	ON_BN_CLICKED(IDC_WINDOW_TYPE2, OnWindowType2)
	ON_BN_CLICKED(IDC_WINDOW_TYPE3, OnWindowType3)
	ON_BN_CLICKED(IDC_WINDOW_TYPE4, OnWindowType4)
	ON_BN_CLICKED(IDC_WINDOW_TYPE5, OnWindowType5)
	ON_BN_CLICKED(IDC_WINDOW_TYPE6, OnWindowType6)
	ON_BN_CLICKED(IDC_WINDOW_TYPE7, OnWindowType7)
	ON_BN_CLICKED(IDC_WINDOW_TYPE8, OnWindowType8)
	ON_BN_CLICKED(IDC_WINDOW_TYPE9, OnWindowType9)
	ON_BN_CLICKED(IDC_WINDOW_TYPE10, OnWindowType10)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWindowTypeDlg message handlers

BOOL CWindowTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	if (!InitWindowType()) return FALSE;
		
	return TRUE;
}


BOOL CWindowTypeDlg::InitWindowType()
{
	int nDetailBitmap[] = { 
		IDB_WINDOW_DETAIL1, IDB_WINDOW_DETAIL2, IDB_WINDOW_DETAIL3, 
		IDB_WINDOW_DETAIL4, IDB_WINDOW_DETAIL5, IDB_WINDOW_DETAIL6,
		IDB_WINDOW_DETAIL7, IDB_WINDOW_DETAIL8, IDB_WINDOW_DETAIL9,
		IDB_WINDOW_DETAIL10
	}; 
	int nSimpleBitmap[] = { 
		IDB_WINDOW_SIMPLE1, IDB_WINDOW_SIMPLE2, IDB_WINDOW_SIMPLE3,
		IDB_WINDOW_SIMPLE4, IDB_WINDOW_SIMPLE5, IDB_WINDOW_SIMPLE6,
		IDB_WINDOW_SIMPLE7, IDB_WINDOW_SIMPLE8, IDB_WINDOW_SIMPLE9,
		IDB_WINDOW_SIMPLE10 
	}; 
		
	switch (m_pWindowCFG->getDetailSimple()) {
	case CWindowCFG::Detail :
		m_WindowType1.LoadBitmap(nDetailBitmap[0], false);
		m_WindowType2.LoadBitmap(nDetailBitmap[1], false);
		m_WindowType3.LoadBitmap(nDetailBitmap[2], false);
		m_WindowType4.LoadBitmap(nDetailBitmap[3], false);
		m_WindowType5.LoadBitmap(nDetailBitmap[4], false);
		m_WindowType6.LoadBitmap(nDetailBitmap[5], false);
		m_WindowType7.LoadBitmap(nDetailBitmap[6], false);
		m_WindowType8.LoadBitmap(nDetailBitmap[7], false);
		m_WindowType9.LoadBitmap(nDetailBitmap[8], false);
		m_WindowType10.LoadBitmap(nDetailBitmap[9], false);
		break;
	case CWindowCFG::Simple :
		m_WindowType1.LoadBitmap(nSimpleBitmap[0], false);
		m_WindowType2.LoadBitmap(nSimpleBitmap[1], false);
		m_WindowType3.LoadBitmap(nSimpleBitmap[2], false);
		m_WindowType4.LoadBitmap(nSimpleBitmap[3], false);
		m_WindowType5.LoadBitmap(nSimpleBitmap[4], false);
		m_WindowType6.LoadBitmap(nSimpleBitmap[5], false);
		m_WindowType7.LoadBitmap(nSimpleBitmap[6], false);
		m_WindowType8.LoadBitmap(nSimpleBitmap[7], false);
		m_WindowType9.LoadBitmap(nSimpleBitmap[8], false);
		m_WindowType10.LoadBitmap(nSimpleBitmap[9], false);
		break;
	}

	return TRUE;
}


void CWindowTypeDlg::OnWindowType1() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType1);

	OnOK();
}

void CWindowTypeDlg::OnWindowType2() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType2);

	OnOK();
}

void CWindowTypeDlg::OnWindowType3() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType3);

	OnOK();
}

void CWindowTypeDlg::OnWindowType4() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType4);

	OnOK();
}

void CWindowTypeDlg::OnWindowType5() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType5);

	OnOK();
}

void CWindowTypeDlg::OnWindowType6() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType6);

	OnOK();
}

void CWindowTypeDlg::OnWindowType7() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType7);

	OnOK();
}

void CWindowTypeDlg::OnWindowType8() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType8);

	OnOK();
}

void CWindowTypeDlg::OnWindowType9() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType9);

	OnOK();
}

void CWindowTypeDlg::OnWindowType10() 
{
	// TODO: Add your control notification handler code here
	m_pWindowCFG->setWindowType(CWindowCFG::WindowType10);

	OnOK();
}


