// CpDoorElevDataPage.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDoorElevDataPage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpDoorElevDataPage dialog


CpDoorElevDataPage::CpDoorElevDataPage(CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CpDoorElevDataPage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpDoorElevDataPage)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT	

	m_strRegPath = acpxProductKey() + _T("\\DoorElev");	
	RegRead();

	xacCreateLayer(m_strDodLayer,4);

}

void CpDoorElevDataPage::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Type"),		m_nType);	
		reg.ReadValue(_T("Width"),		m_dWidth);	
		reg.ReadValue(_T("Height"),		m_dHeight);	
		reg.ReadValue(_T("BottomDraw"),	m_bBottomDraw);		
		reg.ReadValue(_T("Dir"),		m_nDir);		
		reg.ReadValue(_T("FixUpper"),	m_bFixUpper);		
		reg.ReadValue(_T("FixLeft"),	m_bFixLeft);	
		reg.ReadValue(_T("FixRight"),	m_bFixRight);		
		reg.ReadValue(_T("FixWidth"),	m_dFixWidth);		
		reg.ReadValue(_T("FixHeight"),	m_dFixHeight);	
		reg.ReadValue(_T("Hinge"),		m_bHinge);	
		reg.ReadValue(_T("HingeMode"),	m_nHingeMode);	
		reg.ReadValue(_T("Handle"),		m_nHandle);		
		reg.ReadValue(_T("Xpos"),		m_dXpos);	
		reg.ReadValue(_T("Ypos"),		m_dYpos);	
		reg.ReadValue(_T("DodLayer"),	m_strDodLayer);	
		reg.ReadValue(_T("DodColor"),	m_nDodColor);	
		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType=0;				// 문유형
		m_dWidth=900;			// 폭
		m_dHeight=2100;			// 높이
		m_bBottomDraw=TRUE;		// 문틀그리기
		m_nDir=0;				// 개폐방향(0:왼쪽,1:오른쪽)
		m_bFixUpper=FALSE;		// 고정창 상부
		m_bFixLeft=FALSE;		// 고정창 왼쪽
		m_bFixRight=FALSE;		// 고정창 오른쪽
		m_dFixWidth=300;		// 고정창 폭
		m_dFixHeight=300;		// 고정창 높이
		m_bHinge=FALSE;			// 힌지 그리기
		m_nHingeMode=0;			// 힌지 갯수(0:2개,1:3개)
		m_nHandle=2;			// 손잡이 종류
		m_dXpos=0;				// x간격
		m_dYpos=0;				// y간격

		m_strDodLayer=CpGetDefaultLayer(_T("C07"));	
		if(m_strDodLayer.GetLength()==0){
			m_strDodLayer=_T("WID");	
		}

		//m_strDodLayer="DOOR";
		m_nDodColor=BYLAYER;


		RegWrite();
	}
}

void CpDoorElevDataPage::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),		m_nType);	
	reg.WriteValue(_T("Width"),		m_dWidth);	
	reg.WriteValue(_T("Height"),	m_dHeight);	
	reg.WriteValue(_T("BottomDraw"),m_bBottomDraw);			
	reg.WriteValue(_T("Dir"),		m_nDir);		
	reg.WriteValue(_T("FixUpper"),	m_bFixUpper);		
	reg.WriteValue(_T("FixLeft"),	m_bFixLeft);		
	reg.WriteValue(_T("FixRight"),	m_bFixRight);		
	reg.WriteValue(_T("FixWidth"),	m_dFixWidth);		
	reg.WriteValue(_T("FixHeight"),	m_dFixHeight);	
	reg.WriteValue(_T("Hinge"),		m_bHinge);	
	reg.WriteValue(_T("HingeMode"),	m_nHingeMode);	
	reg.WriteValue(_T("Handle"),	m_nHandle);		
	reg.WriteValue(_T("Xpos"),		m_dXpos);	
	reg.WriteValue(_T("Ypos"),		m_dYpos);	
	reg.WriteValue(_T("DodLayer"),	m_strDodLayer);	
	reg.WriteValue(_T("DodColor"),	m_nDodColor);	
}



void CpDoorElevDataPage::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDoorElevDataPage)
	DDX_Text(pDX,IDC_DOD_WIDTH,m_dWidth);
	DDX_Text(pDX,IDC_DOD_HEIGHT,m_dHeight);
	DDX_Text(pDX,IDC_DOD_FIX_WIDTH,m_dFixWidth);
	DDX_Text(pDX,IDC_DOD_FIX_HEIGHT,m_dFixHeight);
	DDX_Text(pDX,IDC_DOD_XPOS,m_dXpos);
	DDX_Text(pDX,IDC_DOD_YPOS,m_dYpos);

	DDX_Check(pDX,IDC_DOD_FIX_UPPER,m_bFixUpper);
	DDX_Check(pDX,IDC_DOD_FIX_LEFT,m_bFixLeft);
	DDX_Check(pDX,IDC_DOD_FIX_RIGHT,m_bFixRight);
	DDX_Check(pDX,IDC_DOD_CHECK,m_bBottomDraw);
	DDX_Check(pDX,IDC_DOD_HINGE_DRAW,m_bHinge);
	DDX_Control(pDX, IDC_DOD_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_DOD_COLOR, m_bcDoorColor);
	
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CpDoorElevDataPage, CTabPageSSL)
	//{{AFX_MSG_MAP(CpDoorElevDataPage)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DOD_LEFT, IDC_DOD_RIGHT, OnDirOption)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DOD_HINGE2, IDC_DOD_HINGE3, OnHingeOption)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DOD_HANDLE1, IDC_DOD_HANDLE3, OnHandleOption)
	ON_BN_CLICKED(IDC_DOD_HINGE_DRAW, OnDodHingeDraw)
	ON_BN_CLICKED(IDC_DOD_COLOR, OnButtonDoorColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CpDoorElevDataPage message handlers

BOOL CpDoorElevDataPage::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	SetDoorType();

#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.	
	CString strTemp;
	for(int i=0;i<5;i++){
		m_btnHandleType[i].SubclassDlgItem(IDC_DOD_HANDLE1+i,this);		
		m_btnHandleType[i].SetSelectType(RGB(255,0,0),1);
		//strTemp.Format("%s\\handle%d",m_strSlidePath,i+1);
		strTemp.Format(_T("%s(*handle%d*)"),acpxLocation(7) + _T("\\cpx"),i+1);	
		m_btnHandleType[i].SetSlide(strTemp);	
	}
	m_btnHandleType[m_nHandle].SetCheck(TRUE);
#endif

	m_cbLayer.Init(m_strDodLayer);
	SetColor(m_cbLayer,m_bcDoorColor,m_nDodColor);

	CheckRadioButton(IDC_DOD_LEFT, IDC_DOD_RIGHT, IDC_DOD_LEFT+m_nDir);
	CheckRadioButton(IDC_DOD_HINGE2, IDC_DOD_HINGE3, IDC_DOD_HINGE2+m_nHingeMode);

	ResetFixMode();
	ResetHingeMode();
	
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CpDoorElevDataPage::SetDoorType()
{
#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;
	m_btnType.SubclassDlgItem(IDC_DOD_TYPE,this);		
	strTemp.Format(_T("%s(*dodtype%d*)"),acpxLocation(7) + _T("\\cpx"),m_nType+1);	
	m_btnType.SetSlide(strTemp);	
	m_btnType.Invalidate();	
#endif
}

void CpDoorElevDataPage::ResetFixMode()
{
	if(m_nType<3){
		dlgEnableWindow(this,IDC_DOD_FIX_LEFT,TRUE);	
		dlgEnableWindow(this,IDC_DOD_FIX_RIGHT,TRUE);	
		dlgEnableWindow(this,IDC_DOD_FIX_WIDTH,TRUE);	
	}
	else{
		dlgEnableWindow(this,IDC_DOD_FIX_LEFT,FALSE);	
		dlgEnableWindow(this,IDC_DOD_FIX_RIGHT,FALSE);	
		dlgEnableWindow(this,IDC_DOD_FIX_WIDTH,FALSE);	
	}
}

void CpDoorElevDataPage::ResetHingeMode()
{
	dlgEnableWindow(this,IDC_DOD_HINGE2,m_bHinge);
	dlgEnableWindow(this,IDC_DOD_HINGE3,m_bHinge);
}

void CpDoorElevDataPage::OnDirOption(UINT nID)
{
	m_nDir=nID-IDC_DOD_LEFT;
}


void CpDoorElevDataPage::OnHingeOption(UINT nID)
{
	m_nHingeMode=nID-IDC_DOD_HINGE2;	
}

void CpDoorElevDataPage::OnDodHingeDraw() 
{
	UpdateData(TRUE);	
	ResetHingeMode();
}


void CpDoorElevDataPage::OnHandleOption(UINT nID)
{	
	m_btnHandleType[m_nHandle].SetCheck(FALSE);
	m_nHandle=nID-IDC_DOD_HANDLE1;	
	m_btnHandleType[m_nHandle].SetCheck(TRUE);
}

void CpDoorElevDataPage::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


LRESULT CpDoorElevDataPage::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_DOD_LAYER) {
		m_strDodLayer = m_cbLayer.GetName();
		
		if(m_nDodColor==256){
			m_bcDoorColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcDoorColor.SetWindowText(_T("ByLayer"));
		}
	}

	return 1L;
}

void CpDoorElevDataPage::OnButtonDoorColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nDodColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nDodColor = color;
	SetColor(m_cbLayer,m_bcDoorColor,m_nDodColor);	
}