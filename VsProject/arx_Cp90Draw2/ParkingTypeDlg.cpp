// ParkingTypeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "aced.h"

#include "ParkingDrawProc.h"
#include "ParkingTypeDlg.h"

extern CpParking* m_pParkingCFG;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CParkingTypeDlg dialog


CParkingTypeDlg::CParkingTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CParkingTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CParkingTypeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	/*m_nType = m_pParkingCFG->getType();
	
	if (m_pParkingCFG->getPattern() == CpParking::kParkingPatternA) {
		if (m_nType > CpParking::kParkingType2)
			m_nType = CpParking::kParkingType2;
	}*/
}


void CParkingTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CParkingTypeDlg)
	DDX_Control(pDX, IDC_PARKING_TYPE5, m_ParkingType5);
	DDX_Control(pDX, IDC_PARKING_TYPE4, m_ParkingType4);
	DDX_Control(pDX, IDC_PARKING_TYPE3, m_ParkingType3);
	DDX_Control(pDX, IDC_PARKING_TYPE2, m_ParkingType2);
	DDX_Control(pDX, IDC_PARKING_TYPE1, m_ParkingType1);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CParkingTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CParkingTypeDlg)
	ON_BN_CLICKED(IDC_PARKING_TYPE1, OnParkingType1)
	ON_BN_CLICKED(IDC_PARKING_TYPE2, OnParkingType2)
	ON_BN_CLICKED(IDC_PARKING_TYPE3, OnParkingType3)
	ON_BN_CLICKED(IDC_PARKING_TYPE4, OnParkingType4)
	ON_BN_CLICKED(IDC_PARKING_TYPE5, OnParkingType5)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CParkingTypeDlg message handlers

BOOL CParkingTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	switch(m_pParkingCFG->getPattern()) {
	case CpParking::kParkingPatternA:
		m_ParkingType1.LoadBitmap(IDB_PARKING_TYPE_A1, false);
		m_ParkingType2.LoadBitmap(IDB_PARKING_TYPE_A2, false);
		m_ParkingType3.LoadBitmap(IDB_PARKING_TYPE_A3, false);
		m_ParkingType4.LoadBitmap(IDB_PARKING_TYPE_A4, false);
		m_ParkingType5.LoadBitmap(IDB_PARKING_TYPE_A5, false);
		break;
	case CpParking::kParkingPatternB:
		m_ParkingType1.LoadBitmap(IDB_PARKING_TYPE_B1, false);
		m_ParkingType2.LoadBitmap(IDB_PARKING_TYPE_B2, false);
		m_ParkingType3.ShowWindow(SW_HIDE);
		m_ParkingType4.ShowWindow(SW_HIDE);
		m_ParkingType5.ShowWindow(SW_HIDE);
		break;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CParkingTypeDlg::OnParkingType1() 
{
	// TODO: Add your control notification handler code here
	//m_nType = CpParking::kParkingType1;
	m_pParkingCFG->setType(CpParking::kParkingType1);

	OnOK();
}

void CParkingTypeDlg::OnParkingType2() 
{
	// TODO: Add your control notification handler code here
	//m_nType = CpParking::kParkingType2;
	m_pParkingCFG->setType(CpParking::kParkingType2);

	OnOK();
}

void CParkingTypeDlg::OnParkingType3() 
{
	// TODO: Add your control notification handler code here
	//m_nType = CpParking::kParkingType3;
	m_pParkingCFG->setType(CpParking::kParkingType3);

	OnOK();
}

void CParkingTypeDlg::OnParkingType4() 
{
	// TODO: Add your control notification handler code here	
	//m_nType = CpParking::kParkingType4;
	m_pParkingCFG->setType(CpParking::kParkingType4);

	OnOK();
}

void CParkingTypeDlg::OnParkingType5() 
{
	// TODO: Add your control notification handler code here
	//m_nType = CpParking::kParkingType5;
	m_pParkingCFG->setType(CpParking::kParkingType5);

	OnOK();
}

void CParkingTypeDlg::OnOK() 
{
	// TODO: Add extra validation here
	//m_pParkingCFG->setType((CpParking::parkingType)m_nType);
	
	CDialog::OnOK();
}
