// CpGlassWallDlg.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpGlassWallDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpGlassWallDlg dialog


CpGlassWallDlg::CpGlassWallDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpGlassWallDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpGlassWallDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strRegPath=acpxProductKey()+_T("\\GlassWall");	
	RegRead();	

	xacCreateLayer(m_strGlassLayer,4);
	xacCreateLayer(m_strFrameLayer,4);
	xacCreateLayer(m_strSillLayer,4);
}

CpGlassWallDlg::~CpGlassWallDlg()
{
}

void CpGlassWallDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;	

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		 
		reg.ReadValue(_T("Type"),		m_nType); 
		reg.ReadValue(_T("DrawPos"),	m_nDrawPos); 
		reg.ReadValue(_T("FrameMode"),	m_nFrameMode); 
		reg.ReadValue(_T("FrameOffset"),m_nFrameOffset); 	
		reg.ReadValue(_T("FrameNum"),	m_nFrameNum); 
		reg.ReadValue(_T("FrameThick"),	m_nFrameThick); 
		reg.ReadValue(_T("FrameWidth"),	m_nFrameWidth); 
		reg.ReadValue(_T("FrameType"),	m_nFrameType); 	
		reg.ReadValue(_T("WinAlign"),	m_nWinAlign); 
		reg.ReadValue(_T("DrawType"),	m_nDrawType); 
		reg.ReadValue(_T("Detail"),		m_nDetail);	 
		reg.ReadValue(_T("PanThick"),	m_nPanThick); 	
		reg.ReadValue(_T("Sill"),		m_bSill); 
		reg.ReadValue(_T("GlassLayer"),	m_strGlassLayer); 		
		reg.ReadValue(_T("FrameLayer"),	m_strFrameLayer); 		
		reg.ReadValue(_T("SillLayer"),	m_strSillLayer); 		
		reg.ReadValue(_T("GlassColor"),	m_nGlassColor);	 	
		reg.ReadValue(_T("FrameColor"),	m_nFrameColor);	 	
		reg.ReadValue(_T("SillColor"),	m_nSillColor);	 	
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType=0;
		m_nDrawPos=1;
		m_nFrameMode=0;
		m_nFrameOffset=200;
		m_nFrameNum=5;
		m_nFrameThick=30;
		m_nFrameWidth=60;
		m_nFrameType=0;
		m_nWinAlign=1;
		m_nDrawType=0;
		m_nDetail=0;
		m_nPanThick=20;
		m_bSill=TRUE;
		
		m_strGlassLayer=_T("PAN"); 
		m_strFrameLayer=_T("PAN"); 
		m_strSillLayer=_T("PAN"); 
		
		m_nGlassColor=BYLAYER;
		m_nFrameColor=BYLAYER;
		m_nSillColor=BYLAYER;	

		RegWrite();
	}
	
}


void CpGlassWallDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),		 m_nType); 
	reg.WriteValue(_T("DrawPos"),	 m_nDrawPos); 
	reg.WriteValue(_T("FrameMode"),	 m_nFrameMode); 
	reg.WriteValue(_T("FrameOffset"),m_nFrameOffset); 	
	reg.WriteValue(_T("FrameNum"),	 m_nFrameNum); 
	reg.WriteValue(_T("FrameThick"), m_nFrameThick); 
	reg.WriteValue(_T("FrameWidth"), m_nFrameWidth); 
	reg.WriteValue(_T("FrameType"),	 m_nFrameType); 	
	reg.WriteValue(_T("WinAlign"),	 m_nWinAlign); 
	reg.WriteValue(_T("DrawType"),	 m_nDrawType); 
	reg.WriteValue(_T("Detail"),	 m_nDetail); 	
	reg.WriteValue(_T("PanThick"),	 m_nPanThick); 	
	reg.WriteValue(_T("Sill"),		 m_bSill); 
	reg.WriteValue(_T("GlassLayer"), m_strGlassLayer); 		
	reg.WriteValue(_T("FrameLayer"), m_strFrameLayer); 		
	reg.WriteValue(_T("SillLayer"),	 m_strSillLayer); 		
	reg.WriteValue(_T("GlassColor"), m_nGlassColor); 		
	reg.WriteValue(_T("FrameColor"), m_nFrameColor); 		
	reg.WriteValue(_T("SillColor"),	 m_nSillColor); 		

}

void CpGlassWallDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpGlassWallDlg)
//	DDX_Text(pDX,IDC_GWD_OFFSET_VAL,	m_nFrameOffset);
//	DDX_Text(pDX,IDC_GWD_NUM_VAL,		m_nFrameNum);
	DDX_Text(pDX,IDC_GWD_FRAME_THICK,	m_nFrameThick);
	DDX_Text(pDX,IDC_GWD_FRAME_WIDTH,	m_nFrameWidth);
	DDX_Text(pDX,IDC_GWD_THICK,			m_nPanThick);
	DDX_Check(pDX,IDC_GWD_SILL,			m_bSill);
	DDX_Control(pDX, IDC_GWD_GLASS_LAYER,	m_cbGlassLayer);
	DDX_Control(pDX, IDC_GWD_FRAME_LAYER,	m_cbFrameLayer);
	DDX_Control(pDX, IDC_GWD_SILL_LAYER,	m_cbSillLayer);
	DDX_Control(pDX, IDC_GWD_GLASS_COLOR,	m_bcGlassColor);
	DDX_Control(pDX, IDC_GWD_FRAME_COLOR,	m_bcFrameColor);
	DDX_Control(pDX, IDC_GWD_SILL_COLOR,	m_bcSillColor);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpGlassWallDlg, CDialog)
	//{{AFX_MSG_MAP(CpGlassWallDlg)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_GWD_CURTAIN,IDC_GWD_DRY,OnChangeType)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_GWD_LEFT,IDC_GWD_RIGHT,OnChangeSide)
//	ON_CONTROL_RANGE(BN_CLICKED,IDC_GWD_OFFSET,IDC_GWD_NUM,OnChangeFrameMode)
	ON_CBN_SELCHANGE(IDC_GWD_FRAME_TYPE, OnChangeFrameType)
	ON_CBN_SELCHANGE(IDC_GWD_METHOD, OnChangeMethodType)
	ON_CBN_SELCHANGE(IDC_GWD_SHOW,   OnChangeShowType)
	ON_CBN_SELCHANGE(IDC_GWD_POS,    OnChangePosType)
	ON_BN_CLICKED(IDC_GWD_GLASS_COLOR, OnButtonGlassColor)
	ON_BN_CLICKED(IDC_GWD_FRAME_COLOR, OnButtonFrameColor)
	ON_BN_CLICKED(IDC_GWD_SILL_COLOR, OnButtonSillColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)


END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpGlassWallDlg message handlers



BOOL CpGlassWallDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.


	m_btnType.SubclassDlgItem(IDC_GWD_IMAGE,this);

	CheckRadioButton(IDC_GWD_CURTAIN, IDC_GWD_DRY, IDC_GWD_CURTAIN+m_nType);	
	CheckRadioButton(IDC_GWD_LEFT, IDC_GWD_RIGHT, IDC_GWD_LEFT+m_nDrawPos);	
//	CheckRadioButton(IDC_GWD_OFFSET, IDC_GWD_NUM, IDC_GWD_OFFSET+m_nFrameMode);	

	InitImage();
	InitFrameMode();
	CurtainMode();
	SillMode();

	dlgComboSetCurSel(this,IDC_GWD_FRAME_TYPE,m_nFrameType);
	dlgComboSetCurSel(this,IDC_GWD_METHOD,m_nDrawType);
	dlgComboSetCurSel(this,IDC_GWD_SHOW,m_nDetail);
	dlgComboSetCurSel(this,IDC_GWD_POS,m_nWinAlign);

	m_cbGlassLayer.Init(m_strGlassLayer);
	m_cbFrameLayer.Init(m_strFrameLayer);
	m_cbSillLayer.Init(m_strSillLayer);

	SetColor(m_cbGlassLayer,m_bcGlassColor,m_nGlassColor);
	SetColor(m_cbFrameLayer,m_bcFrameColor,m_nFrameColor);
	SetColor(m_cbSillLayer,m_bcSillColor,m_nSillColor);



	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CpGlassWallDlg::InitImage()
{
	CString szTemp;

	szTemp.Format(_T("%s(*gwdtype%d*)"),acpxLocation(7) + _T("\\cpx"),m_nType+1);	

	m_btnType.SetSlide(szTemp);	
	m_btnType.Invalidate();	

	return TRUE;
}


void CpGlassWallDlg::InitFrameMode()
{
/*	switch(m_nFrameMode){
	case 0: dlgEnableWindow(this,IDC_GWD_OFFSET_VAL,TRUE);
			dlgEnableWindow(this,IDC_GWD_NUM_VAL,FALSE);
			break;

	case 1: dlgEnableWindow(this,IDC_GWD_OFFSET_VAL,FALSE);
			dlgEnableWindow(this,IDC_GWD_NUM_VAL,TRUE);
			break;
	}
	*/
}

void CpGlassWallDlg::CurtainMode()
{
	switch(m_nType){
	case 0: dlgEnableWindow(this,IDC_GWD_POS,TRUE);			
			break;

	default: dlgEnableWindow(this,IDC_GWD_POS,FALSE);			
			break;
	}
}


void CpGlassWallDlg::SillMode()
{
	switch(m_nType){	
	case 2: dlgEnableWindow(this,IDC_GWD_SILL,FALSE);			
			break;

	default: dlgEnableWindow(this,IDC_GWD_SILL,TRUE);			
			break;
	}
}

void CpGlassWallDlg::OnChangeType(UINT nID)
{
	m_nType=nID-IDC_GWD_CURTAIN;
	InitImage();
	CurtainMode();
	SillMode();
}


void CpGlassWallDlg::OnChangeSide(UINT nID)
{
	m_nDrawPos=nID-IDC_GWD_LEFT;
}

void CpGlassWallDlg::OnChangeFrameMode(int nID)
{
	m_nFrameMode=nID-IDC_GWD_OFFSET;
	InitFrameMode();

}

void CpGlassWallDlg::OnChangeFrameType() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_GWD_FRAME_TYPE);
	m_nFrameType=pCombo->GetCurSel();	
}

void CpGlassWallDlg::OnChangeMethodType() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_GWD_METHOD);
	m_nDrawType=pCombo->GetCurSel();	
}


void CpGlassWallDlg::OnChangeShowType() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_GWD_SHOW);
	m_nDetail=pCombo->GetCurSel();	
}


void CpGlassWallDlg::OnChangePosType() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_GWD_POS);
	m_nWinAlign=pCombo->GetCurSel();	
}

void CpGlassWallDlg::OnButtonGlassColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nGlassColor;
	int nLayerColor = m_cbGlassLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nGlassColor = color;
	SetColor(m_cbGlassLayer,m_bcGlassColor,m_nGlassColor);	
}


void CpGlassWallDlg::OnButtonFrameColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nFrameColor;
	int nLayerColor = m_cbFrameLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nFrameColor = color;
	SetColor(m_cbFrameLayer,m_bcFrameColor,m_nFrameColor);	
}


void CpGlassWallDlg::OnButtonSillColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nSillColor;
	int nLayerColor = m_cbSillLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nSillColor = color;
	SetColor(m_cbSillLayer,m_bcSillColor,m_nSillColor);	
}

LRESULT CpGlassWallDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor;

	if ((UINT)wParam == IDC_GWD_GLASS_LAYER) {
		nLayerColor = m_cbGlassLayer.GetSelLayerColor();		
		m_strGlassLayer = m_cbGlassLayer.GetName();

		if(m_nGlassColor==256){
			m_bcGlassColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcGlassColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_GWD_FRAME_LAYER) {
		nLayerColor = m_cbFrameLayer.GetSelLayerColor();				
		m_strFrameLayer = m_cbFrameLayer.GetName();

		if(m_nFrameColor==256){
			m_bcFrameColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcFrameColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_GWD_SILL_LAYER) {
		nLayerColor = m_cbSillLayer.GetSelLayerColor();		
		m_strSillLayer = m_cbSillLayer.GetName();
		if(m_nSillColor==256){
			m_bcSillColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcSillColor.SetWindowText(_T("ByLayer"));
		}	
	}

	return 1L;
}

void CpGlassWallDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


void CpGlassWallDlg::OnOK() 
{
	// TODO: Add extra validation here	
	CDialog::OnOK();

	UpdateData(TRUE);

	RegWrite();
}
	

void CpGlassWallDlg::GetGlassInfo(CpGlassWallData& glassData)
{
	glassData.m_nType			= m_nType;		
	glassData.m_nDrawPos		= m_nDrawPos;		
	glassData.m_nFrameMode		= m_nFrameMode;	
	glassData.m_nFrameOffset	= m_nFrameOffset;	
	glassData.m_nFrameNum		= m_nFrameNum;	
	glassData.m_nFrameThick		= m_nFrameThick;	
	glassData.m_nFrameWidth		= m_nFrameWidth;	
	glassData.m_nFrameType		= m_nFrameType;	
	glassData.m_nWinAlign		= m_nWinAlign;	
	glassData.m_nDrawType		= m_nDrawType;	
	glassData.m_nDetail			= m_nDetail;		
	glassData.m_nPanThick		= m_nPanThick;	
	glassData.m_bSill			= m_bSill;
	glassData.m_strGlassLayer	= m_strGlassLayer;
	glassData.m_strFrameLayer	= m_strFrameLayer;
	glassData.m_strSillLayer	= m_strSillLayer;
	glassData.m_nGlassColor		= m_nGlassColor;
	glassData.m_nFrameColor		= m_nFrameColor;
	glassData.m_nSillColor		= m_nSillColor;	
}
