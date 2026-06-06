// CpSectDlg.cpp : implementation file
//
#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpSectDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CpSectDlg dialog

CpSectDlg::CpSectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpSectDlg::IDD, pParent)
{
}

CpSectDlg::~CpSectDlg()
{
}

void CpSectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSectDlg)		
	DDX_Control(pDX, IDC_DSW_TAB, m_ctrlTab);	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpSectDlg, CDialog)
	//{{AFX_MSG_MAP(CpSectDlg)
	ON_NOTIFY(NM_CLICK, IDC_DSW_TAB, OnClickDodTab)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpSectDlg message handlers

BOOL CpSectDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	// TODO: Add extra initialization here	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_tabDataPage.Create (IDD_DSW_DATA_PAGE, this);
	m_tabTypePage.Create (IDD_DSW_TYPE_PAGE, this);

	m_ctrlTab.AddSSLPage (_T("창문데이타"), 0, &m_tabDataPage);	
	m_ctrlTab.AddSSLPage (_T("창문유형"), 1, &m_tabTypePage);

	m_tabTypePage.m_nType=m_tabDataPage.m_nType;

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CpSectDlg::OnOK() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();
	m_tabDataPage.UpdateData(TRUE);

	m_tabDataPage.m_nType=m_tabTypePage.m_nType;
	m_tabDataPage.RegWrite();

	//xmcPrompt(MSG_EXIT);
	
}

void CpSectDlg::OnCancel() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnCancel();
	//xmcPrompt(MSG_EXIT);
	
}


void CpSectDlg::OnClickDodTab(NMHDR* pNMHDR, LRESULT* pResult) 
{
	int nPage=m_ctrlTab.GetCurSel();
	
	m_tabDataPage.UpdateData(TRUE);
	m_tabTypePage.UpdateData(TRUE);
	
	switch(nPage){
	case 0:
		m_tabDataPage.m_nType=m_tabTypePage.m_nType;
		m_tabDataPage.InitWindowType();
		m_tabDataPage.SetFrameTypeOnOff();
	case 1:
		m_tabTypePage.SetWindowType(FALSE);
		m_tabTypePage.m_nType=m_tabDataPage.m_nType;
		m_tabTypePage.SetWindowType(TRUE);

	}
	
	*pResult = 0;
}

void CpSectDlg::GetWindowInfo(CpSectWindowData& winData)
{
	winData.m_nType			= m_tabDataPage.m_nType;		
	winData.m_nFrameType	= m_tabDataPage.m_nFrameType;	
	winData.m_bSill			= m_tabDataPage.m_bSill;		
	winData.m_bWallBreak	= m_tabDataPage.m_bWallBreak;	
	winData.m_bDetail		= m_tabDataPage.m_bDetail;		
	winData.m_nOffset		= m_tabDataPage.m_nOffset;		 
	winData.m_nSize			= m_tabDataPage.m_nSize;		
	winData.m_nCapDist		= m_tabDataPage.m_nCapDist;		
	winData.m_nFrameWidth1	= m_tabDataPage.m_nFrameWidth1;	
	winData.m_nFrameWidth2  = m_tabDataPage.m_nFrameWidth2;  
	winData.m_nFrameThk     = m_tabDataPage.m_nFrameThk;     
	winData.m_nFrameExt     = m_tabDataPage.m_nFrameExt;     
	winData.m_nFrameAlign   = m_tabDataPage.m_nFrameAlign;   
	winData.m_nSelect       = m_tabDataPage.m_nSelect;       
	winData.m_bCenter       = m_tabDataPage.m_bCenter;       
	winData.m_strCenLayer   = m_tabDataPage.m_strCenLayer;   
	winData.m_nWallType     = m_tabDataPage.m_nWallType;     
	winData.m_strWindowLayer= m_tabDataPage.m_strWindowLayer;
	winData.m_nWindowColor  = m_tabDataPage.m_nWindowColor;  
	winData.m_nFrameColor   = m_tabDataPage.m_nFrameColor;   
	winData.m_nSillColor    = m_tabDataPage.m_nSillColor;    


}
