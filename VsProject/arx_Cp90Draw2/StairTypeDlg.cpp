// StairTypeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "aced.h"

#include "StairCFG.h"
#include "StairTypeDlg.h"

extern int st_Flag, st_Flag1;

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

extern CStairCFG* m_pStairCFG;

/////////////////////////////////////////////////////////////////////////////
// CStairTypeDlg dialog


CStairTypeDlg::CStairTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CStairTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CStairTypeDlg)
	m_nCategory = m_pStairCFG->getStairCategory()-1;
	//}}AFX_DATA_INIT
}


void CStairTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CStairTypeDlg)
	DDX_Control(pDX, IDC_STAIR_TYPE6, m_StairType6);
	DDX_Control(pDX, IDC_STAIR_TYPE5, m_StairType5);
	DDX_Control(pDX, IDC_STAIR_TYPE4, m_StairType4);
	DDX_Control(pDX, IDC_STAIR_TYPE3, m_StairType3);
	DDX_Control(pDX, IDC_STAIR_TYPE2, m_StairType2);
	DDX_Control(pDX, IDC_STAIR_TYPE1, m_StairType1);
	DDX_Radio(pDX, IDC_STAIR_DETAIL_CATEGORY, m_nCategory);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CStairTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CStairTypeDlg)
	ON_BN_CLICKED(IDC_STAIR_DETAIL_CATEGORY, OnStairDetailCategory)
	ON_BN_CLICKED(IDC_STAIR_SIMPLE_CATEGORY, OnStairSimpleCategory)
	ON_BN_CLICKED(IDC_STAIR_ELEV_CATEGORY, OnStairElevCategory)
	ON_BN_CLICKED(IDC_STAIR_SECT_CATEGORY, OnStairSectCategory)
	ON_BN_CLICKED(IDC_STAIR_TYPE1, OnStairType1)
	ON_BN_CLICKED(IDC_STAIR_TYPE2, OnStairType2)
	ON_BN_CLICKED(IDC_STAIR_TYPE3, OnStairType3)
	ON_BN_CLICKED(IDC_STAIR_TYPE4, OnStairType4)
	ON_BN_CLICKED(IDC_STAIR_TYPE5, OnStairType5)
	ON_BN_CLICKED(IDC_STAIR_TYPE6, OnStairType6)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStairTypeDlg message handlers

BOOL CStairTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	// TODO: Add extra initialization here
	UpdateData(FALSE);

	/*m_StairType1.Attach(IDC_STAIR_TYPE1, this);
	m_StairType2.Attach(IDC_STAIR_TYPE2, this);
	m_StairType3.Attach(IDC_STAIR_TYPE3, this);
	m_StairType4.Attach(IDC_STAIR_TYPE4, this);
	m_StairType5.Attach(IDC_STAIR_TYPE5, this);
	m_StairType6.Attach(IDC_STAIR_TYPE6, this);*/

	if (!InitStairType())
		return FALSE;
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CStairTypeDlg::InitStairType()
{
	int nDetailBitmap[] = { 
		IDB_STAIR_DETAIL1, IDB_STAIR_DETAIL2, IDB_STAIR_DETAIL3, 
		IDB_STAIR_DETAIL4, IDB_STAIR_DETAIL5, IDB_STAIR_DETAIL6
	}; 
	int nSimpleBitmap[] = { 
		IDB_STAIR_SIMPLE1, IDB_STAIR_SIMPLE2, IDB_STAIR_SIMPLE3, 
		IDB_STAIR_SIMPLE4, IDB_STAIR_SIMPLE5, IDB_STAIR_SIMPLE6
	}; 
	int nElevBitmap[] = { 
		IDB_STAIR_ELEV1, IDB_STAIR_ELEV2, IDB_STAIR_ELEV3, IDB_STAIR_ELEV4
	};
	int nSectBitmap[] = { 
		IDB_STAIR_SECT1, IDB_STAIR_SECT2, IDB_STAIR_SECT3, IDB_STAIR_SECT4
	};

	switch(m_nCategory+1) {
	case CStairCFG::Detail:
		m_StairType1.LoadBitmap(nDetailBitmap[0], false);
		m_StairType2.LoadBitmap(nDetailBitmap[1], false);
		m_StairType3.LoadBitmap(nDetailBitmap[2], false);
		m_StairType4.LoadBitmap(nDetailBitmap[3], false);
		m_StairType5.ShowWindow(SW_SHOW);
		m_StairType6.ShowWindow(SW_SHOW);
		m_StairType5.LoadBitmap(nDetailBitmap[4], false);		
		m_StairType6.LoadBitmap(nDetailBitmap[5], false);
		break;
	case CStairCFG::Simple:
		m_StairType1.LoadBitmap(nSimpleBitmap[0], false);
		m_StairType2.LoadBitmap(nSimpleBitmap[1], false);
		m_StairType3.LoadBitmap(nSimpleBitmap[2], false);
		m_StairType4.LoadBitmap(nSimpleBitmap[3], false);
		m_StairType5.ShowWindow(SW_SHOW);
		m_StairType6.ShowWindow(SW_SHOW);
		m_StairType5.LoadBitmap(nSimpleBitmap[4], false);		
		m_StairType6.LoadBitmap(nSimpleBitmap[5], false);
		break;
	case CStairCFG::Elevation:
		m_StairType1.LoadBitmap(nElevBitmap[0], false);
		m_StairType2.LoadBitmap(nElevBitmap[1], false);
		m_StairType3.LoadBitmap(nElevBitmap[2], false);
		m_StairType4.LoadBitmap(nElevBitmap[3], false);
		m_StairType5.ShowWindow(SW_HIDE);
		m_StairType6.ShowWindow(SW_HIDE);
		break;
	case CStairCFG::Section:
		m_StairType1.LoadBitmap(nSectBitmap[0], false);
		m_StairType2.LoadBitmap(nSectBitmap[1], false);
		m_StairType3.LoadBitmap(nSectBitmap[2], false);
		m_StairType4.LoadBitmap(nSectBitmap[3], false);
		m_StairType5.ShowWindow(SW_HIDE);
		m_StairType6.ShowWindow(SW_HIDE);
		break;
	}

	return TRUE;
}

void CStairTypeDlg::OnStairDetailCategory() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	DeleteObject();
	InitStairType();

	SetNonSlip();
}

void CStairTypeDlg::OnStairSimpleCategory() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	DeleteObject();
	InitStairType();

	SetNonSlip();
}

void CStairTypeDlg::OnStairElevCategory() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	DeleteObject();
	InitStairType();

	SetNonSlip();
}

void CStairTypeDlg::OnStairSectCategory() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	
	DeleteObject();
	InitStairType();

	SetNonSlip();
}

void CStairTypeDlg::OnStairType1() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setStairType(CStairCFG::StairType1);

	OnOK();
}

void CStairTypeDlg::OnStairType2() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setStairType(CStairCFG::StairType2);

	OnOK();
}

void CStairTypeDlg::OnStairType3() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setStairType(CStairCFG::StairType3);

	OnOK();
}

void CStairTypeDlg::OnStairType4() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setStairType(CStairCFG::StairType4);

	OnOK();
}

void CStairTypeDlg::OnStairType5() 
{
	// TODO: Add your control notification handler code here	
	m_pStairCFG->setStairType(CStairCFG::StairType5);

	OnOK();
}

void CStairTypeDlg::OnStairType6() 
{
	// TODO: Add your control notification handler code here
	m_pStairCFG->setStairType(CStairCFG::StairType6);

	OnOK();
}

void CStairTypeDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	m_pStairCFG->setStairCategory(m_nCategory+1);

	// st_Flag / st_Flag1
	st_Flag = m_pStairCFG->getStairCategory();
	st_Flag1 = m_pStairCFG->getStairCategory();

	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		if (m_pStairCFG->getStairType() > CStairCFG::StairType4)
			m_pStairCFG->setStairType(CStairCFG::StairType4);
		break;
	}
	
	CDialog::OnOK();
}

void CStairTypeDlg::SetNonSlip()
{
	switch(m_pStairCFG->getStairCategory()) {
	case CStairCFG::Detail:
		m_pStairCFG->setNonSlip(TRUE);
		break;
	case CStairCFG::Simple:
	case CStairCFG::Elevation:
	case CStairCFG::Section:
		m_pStairCFG->setNonSlip(FALSE);
		break;
	}
}

void CStairTypeDlg::DeleteObject()
{
	/*m_StairType1.DeleteObject();
	m_StairType2.DeleteObject();
	m_StairType3.DeleteObject();
	m_StairType4.DeleteObject();
	m_StairType5.DeleteObject();
	m_StairType6.DeleteObject();*/
}
