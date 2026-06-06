// DoorTypeDlg.cpp : implementation file
//

#include "stdafx.h"
//#include "aced.h"
#include "DoorCFG.h"
#include "DoorTypeDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CDoorCFG* m_pDoorCFG;

/////////////////////////////////////////////////////////////////////////////
// CDoorTypeDlg dialog


CDoorTypeDlg::CDoorTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDoorTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDoorTypeDlg)
	//}}AFX_DATA_INIT
}


void CDoorTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDoorTypeDlg)
	DDX_Control(pDX, IDC_DOOR_TYPE12, m_DoorType12);
	DDX_Control(pDX, IDC_DOOR_TYPE11, m_DoorType11);
	DDX_Control(pDX, IDC_DOOR_TYPE10, m_DoorType10);
	DDX_Control(pDX, IDC_DOOR_TYPE9, m_DoorType9);
	DDX_Control(pDX, IDC_DOOR_TYPE8, m_DoorType8);
	DDX_Control(pDX, IDC_DOOR_TYPE7, m_DoorType7);
	DDX_Control(pDX, IDC_DOOR_TYPE6, m_DoorType6);
	DDX_Control(pDX, IDC_DOOR_TYPE5, m_DoorType5);
	DDX_Control(pDX, IDC_DOOR_TYPE4, m_DoorType4);
	DDX_Control(pDX, IDC_DOOR_TYPE3, m_DoorType3);
	DDX_Control(pDX, IDC_DOOR_TYPE2, m_DoorType2);
	DDX_Control(pDX, IDC_DOOR_TYPE1, m_DoorType1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDoorTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CDoorTypeDlg)
	ON_BN_CLICKED(IDC_DOOR_TYPE1, OnDoorType1)
	ON_BN_CLICKED(IDC_DOOR_TYPE2, OnDoorType2)
	ON_BN_CLICKED(IDC_DOOR_TYPE3, OnDoorType3)
	ON_BN_CLICKED(IDC_DOOR_TYPE4, OnDoorType4)
	ON_BN_CLICKED(IDC_DOOR_TYPE5, OnDoorType5)
	ON_BN_CLICKED(IDC_DOOR_TYPE6, OnDoorType6)
	ON_BN_CLICKED(IDC_DOOR_TYPE7, OnDoorType7)
	ON_BN_CLICKED(IDC_DOOR_TYPE8, OnDoorType8)
	ON_BN_CLICKED(IDC_DOOR_TYPE9, OnDoorType9)
	ON_BN_CLICKED(IDC_DOOR_TYPE10, OnDoorType10)
	ON_BN_CLICKED(IDC_DOOR_TYPE11, OnDoorType11)
	ON_BN_CLICKED(IDC_DOOR_TYPE12, OnDoorType12)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDoorTypeDlg message handlers

BOOL CDoorTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_DoorType1.SetToolTip(_T("Single Flush Door"));	
	m_DoorType2.SetToolTip(_T("Double Flush Door"));	
	m_DoorType3.SetToolTip(_T("Single Flush Door 45 Opening"));	
	m_DoorType4.SetToolTip(_T("Double Flush Door 45 Opening"));	
	m_DoorType5.SetToolTip(_T("Single Swing Door"));	
	m_DoorType6.SetToolTip(_T("Double Swing Door"));	
	m_DoorType7.SetToolTip(_T("Folding Door"));	
	m_DoorType8.SetToolTip(_T("Revolving Door"));	
	m_DoorType9.SetToolTip(_T("Single Flush Door 180 Opening"));	
	m_DoorType10.SetToolTip(_T("Double Flush Door 180 Opening"));	
	m_DoorType11.SetToolTip(_T("Double Flush Door Different Size"));	
	m_DoorType12.SetToolTip(_T("Sliding Door"));	
	
	InitDoorType();
	
	return TRUE;
}


BOOL CDoorTypeDlg::InitDoorType()
{
	int nDetailBitmap[] = { 
		IDB_DOOR_DETAIL1, IDB_DOOR_DETAIL2, IDB_DOOR_DETAIL3, IDB_DOOR_DETAIL4, 
		IDB_DOOR_DETAIL5, IDB_DOOR_DETAIL6, IDB_DOOR_DETAIL7, IDB_DOOR_DETAIL8, 
		IDB_DOOR_DETAIL9, IDB_DOOR_DETAIL10, IDB_DOOR_DETAIL11, IDB_DOOR_DETAIL12 
	}; 
	int nSimpleBitmap[] = { 
		IDB_DOOR_SIMPLE1, IDB_DOOR_SIMPLE2, IDB_DOOR_SIMPLE3, IDB_DOOR_SIMPLE4, 
		IDB_DOOR_SIMPLE5, IDB_DOOR_SIMPLE6, IDB_DOOR_SIMPLE7, IDB_DOOR_SIMPLE8, 
		IDB_DOOR_SIMPLE9, IDB_DOOR_SIMPLE10, IDB_DOOR_SIMPLE11, IDB_DOOR_SIMPLE12 
	}; 

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType1.LoadBitmap(nDetailBitmap[0], false) :
		m_DoorType1.LoadBitmap(nSimpleBitmap[0], false);
	
	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType2.LoadBitmap(nDetailBitmap[1], false) :
		m_DoorType2.LoadBitmap(nSimpleBitmap[1], false);
	
	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType3.LoadBitmap(nDetailBitmap[2], false) :
		m_DoorType3.LoadBitmap(nSimpleBitmap[2], false);
	
	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType4.LoadBitmap(nDetailBitmap[3], false) :
		m_DoorType4.LoadBitmap(nSimpleBitmap[3], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType5.LoadBitmap(nDetailBitmap[4], false) :
		m_DoorType5.LoadBitmap(nSimpleBitmap[4], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType6.LoadBitmap(nDetailBitmap[5], false) :
		m_DoorType6.LoadBitmap(nSimpleBitmap[5], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType7.LoadBitmap(nDetailBitmap[6], false) :
		m_DoorType7.LoadBitmap(nSimpleBitmap[6], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType8.LoadBitmap(nDetailBitmap[7], false) :
		m_DoorType8.LoadBitmap(nSimpleBitmap[7], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType9.LoadBitmap(nDetailBitmap[8], false) :
		m_DoorType9.LoadBitmap(nSimpleBitmap[8], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType10.LoadBitmap(nDetailBitmap[9], false) :
		m_DoorType10.LoadBitmap(nSimpleBitmap[9], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType11.LoadBitmap(nDetailBitmap[10], false) :
		m_DoorType11.LoadBitmap(nSimpleBitmap[10], false);

	m_pDoorCFG->getDetailSimple() == CDoorCFG::Detail ?
		m_DoorType12.LoadBitmap(nDetailBitmap[11], false) :
		m_DoorType12.LoadBitmap(nSimpleBitmap[11], false);

	return TRUE;
}

void CDoorTypeDlg::OnDoorType1() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType1);
	OnOK();
}

void CDoorTypeDlg::OnDoorType2() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType2);
	OnOK();
}

void CDoorTypeDlg::OnDoorType3() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType3);
	OnOK();
}

void CDoorTypeDlg::OnDoorType4() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType4);
	OnOK();
}

void CDoorTypeDlg::OnDoorType5() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType5);
	OnOK();
}

void CDoorTypeDlg::OnDoorType6() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType6);
	OnOK();
}

void CDoorTypeDlg::OnDoorType7() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType7);
	OnOK();
}

void CDoorTypeDlg::OnDoorType8() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType8);
	OnOK();
}

void CDoorTypeDlg::OnDoorType9() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType9);
	OnOK();
}

void CDoorTypeDlg::OnDoorType10() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType10);
	OnOK();
}

void CDoorTypeDlg::OnDoorType11() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType11);
	OnOK();
}

void CDoorTypeDlg::OnDoorType12() 
{
	m_pDoorCFG->setDoorType(CDoorCFG::DoorType12);
	OnOK();
}

void CDoorTypeDlg::OnOK() 
{
	CDialog::OnOK();
}
