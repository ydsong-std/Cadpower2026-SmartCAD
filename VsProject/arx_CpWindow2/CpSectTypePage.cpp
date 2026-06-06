// CpSectTypePage.cpp : implementation file
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpSectTypePage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpSectTypePage dialog


CpSectTypePage::CpSectTypePage(CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CpSectTypePage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpSectTypePage)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_nType=0;
	
}


void CpSectTypePage::DoDataExchange(CDataExchange* pDX)
{
	CTabPageSSL::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSectTypePage)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpSectTypePage, CTabPageSSL)
	//{{AFX_MSG_MAP(CpSectTypePage)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DSW_WINDOW1, IDC_DSW_WINDOW6, OnSelType)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpSectTypePage message handlers

BOOL CpSectTypePage::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	CString strTemp;

	for(int i=0;i<6;i++){
		m_btnType[i].SubclassDlgItem(IDC_DSW_WINDOW1+i,this);
		m_btnType[i].SetSelectType(RGB(255,255,0),2);
		
		strTemp.Format(_T("%s(*dswtype%d*)"),acpxLocation(7)+_T("\\cpx"),i+1);  
		//strTemp.Format("%s\\dswtype%d",m_strSlidePath,i+1);
		m_btnType[i].SetSlide(strTemp);	
	}

//	m_btnType[m_nType].SetCheck(TRUE);

	//btnType[0].SetCheck(TRUE);
	//SetDoorType();
	// TODO: Add extra initialization here
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpSectTypePage::SetWindowType(BOOL mode)
{
	m_btnType[m_nType].SetCheck(mode);
/*
	for(int i=0;i<6;i++){
		if(i==m_nType) m_btnType[i].SetCheck(TRUE);
		else m_btnType[i].SetCheck(FALSE);
	}
*/
}

void CpSectTypePage::OnSelType(UINT nID)
{
	m_btnType[m_nType].SetCheck(FALSE);
	m_nType=nID-IDC_DSW_WINDOW1;	
	m_btnType[m_nType].SetCheck(TRUE);	
}
