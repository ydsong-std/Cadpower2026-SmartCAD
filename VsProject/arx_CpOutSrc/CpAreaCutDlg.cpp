// CpAreaCutDlg.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpAreaCutDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpAreaCutDlg dialog


CpAreaCutDlg::CpAreaCutDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpAreaCutDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpAreaCutDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strRegPath=acpxProductKey()+_T("\\AreaCut"); 
	RegRead();	
}

CpAreaCutDlg::~CpAreaCutDlg()
{
}

void CpAreaCutDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Type"),		m_nType); 
		reg.ReadValue(_T("Side"),		m_nSide); 
		reg.ReadValue(_T("Action"),		m_nAction); 		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType=0;
		m_nSide=0;
		m_nAction=2;

		RegWrite();
	}
}


void CpAreaCutDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),		m_nType);	
	reg.WriteValue(_T("Side"),		m_nSide);	
	reg.WriteValue(_T("Action"),		m_nAction);	 		
}

void CpAreaCutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpAreaCutDlg)

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpAreaCutDlg, CDialog)
	//{{AFX_MSG_MAP(CpAreaCutDlg)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_ACT_RECT,IDC_ACT_SELECT,OnChangeType)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_ACT_INNER,IDC_ACT_OUTTER,OnChangeSide)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_ACT_COPY,IDC_ACT_TRIM,OnChangeAction)
	//}}AFX_MSG_MAP

END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpAreaCutDlg message handlers



BOOL CpAreaCutDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_btnType1.SubclassDlgItem(IDC_ACT_TYPE1,this);
	m_btnType2.SubclassDlgItem(IDC_ACT_TYPE2,this);
	m_btnType3.SubclassDlgItem(IDC_ACT_TYPE3,this);

	CheckRadioButton(IDC_ACT_RECT, IDC_ACT_SELECT, IDC_ACT_RECT+m_nType);	
	CheckRadioButton(IDC_ACT_INNER, IDC_ACT_OUTTER, IDC_ACT_INNER+m_nSide);	
	CheckRadioButton(IDC_ACT_COPY, IDC_ACT_TRIM, IDC_ACT_COPY+m_nAction);	

	InitImage();
	
	
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CpAreaCutDlg::InitImage()
{
	CString szTemp;

	szTemp.Format(_T("%s(*acttype1*)"),acpxLocation(7) + _T("\\cpx")); 	
	
	m_btnType1.SetSlide(szTemp);	
	m_btnType1.Invalidate();	

	szTemp.Format(_T("%s(*acttype2*)"),acpxLocation(7) + _T("\\cpx")); 	
	
	m_btnType2.SetSlide(szTemp);	
	m_btnType2.Invalidate();	

	szTemp.Format(_T("%s(*acttype3*)"),acpxLocation(7) + _T("\\cpx")); 	
	
	m_btnType3.SetSlide(szTemp);	
	m_btnType3.Invalidate();	

	return TRUE;
}

void CpAreaCutDlg::OnChangeType(UINT nID)
{
	m_nType=nID-IDC_ACT_RECT;
}

void CpAreaCutDlg::OnChangeSide(UINT nID)
{
	m_nSide=nID-IDC_ACT_INNER;
}

void CpAreaCutDlg::OnChangeAction(UINT nID)
{
	m_nAction=nID-IDC_ACT_COPY;
}

void CpAreaCutDlg::OnOK() 
{
	// TODO: Add extra validation here	
	CDialog::OnOK();

	UpdateData(TRUE);

	RegWrite();
}
	
