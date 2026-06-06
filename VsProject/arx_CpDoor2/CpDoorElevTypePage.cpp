// CpDoorElevTypePage.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDoorElevTypePage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevTypePage dialog


CpDoorElevTypePage::CpDoorElevTypePage(CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CpDoorElevTypePage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpDoorElevTypePage)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_nType=0;
	
}


void CpDoorElevTypePage::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDoorElevTypePage)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpDoorElevTypePage, CTabPageSSL)
	//{{AFX_MSG_MAP(CpDoorElevTypePage)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DOD_IMAGE0, IDC_DOD_IMAGE7, OnSelType)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevTypePage message handlers

BOOL CpDoorElevTypePage::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	CString strTemp;

#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	for(int i=0;i<8;i++){
		m_btnType[i].SubclassDlgItem(IDC_DOD_IMAGE0+i,this);
		m_btnType[i].SetSelectType(RGB(255,255,0),2);
		
		strTemp.Format(_T("%s(*dodtype%d*)"),acpxLocation(7) + _T("\\cpx"),i+1);	
		m_btnType[i].SetSlide(strTemp);	
	}

#endif

	//btnType[0].SetCheck(TRUE);
	//SetDoorType();
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpDoorElevTypePage::SetDoorType(BOOL mode)
{
	m_btnType[m_nType].SetCheck(mode);
}

void CpDoorElevTypePage::OnSelType(UINT nID)
{
	m_btnType[m_nType].SetCheck(FALSE);
	m_nType=nID-IDC_DOD_IMAGE0;	
	m_btnType[m_nType].SetCheck(TRUE);	
}
