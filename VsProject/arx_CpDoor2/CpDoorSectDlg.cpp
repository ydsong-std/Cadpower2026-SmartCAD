// CpDoorSectDlg.cpp : implementation file
//
#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpDoorSectDlg.h"

/*#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif*/

/////////////////////////////////////////////////////////////////////////////
// CpDoorSectDlg dialog

CpDoorSectDlg::CpDoorSectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpDoorSectDlg::IDD, pParent)
{

	m_strRegPath=acpxProductKey()+_T("\\DoorSect");	
	RegRead();

	xacCreateLayer(m_strDoorLayer,4);
	xacCreateLayer(m_strCenLayer,1);
}

void CpDoorSectDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Offset"),		m_nOffset);	
		reg.ReadValue(_T("CapDist"),	m_nCapDist);	
		reg.ReadValue(_T("Size"),		m_nSize);	
		reg.ReadValue(_T("FrameWidth"),	m_nFrameWidth);			
		reg.ReadValue(_T("FrameThk"),	m_nFrameThk);		
		reg.ReadValue(_T("FrameExt"),	m_nFrameExt);		
		reg.ReadValue(_T("FrameAlign"),	m_nFrameAlign);		
		reg.ReadValue(_T("BottomFrame"),m_bBottomFrame);		
		reg.ReadValue(_T("Sill"),		m_bSill);	
		reg.ReadValue(_T("WallBreak"),	m_bWallBreak);	
		reg.ReadValue(_T("Select"),		m_nSelect);	
		reg.ReadValue(_T("Center"),		m_bCenter);		
		reg.ReadValue(_T("Hand"),		m_bHand);	
		reg.ReadValue(_T("HandPos"),	m_nHandPos);	
		reg.ReadValue(_T("Fix"),		m_bFix);	
		reg.ReadValue(_T("FixHeight"),	m_nFixHeight);	
		reg.ReadValue(_T("CenLayer"),	m_strCenLayer);	
		reg.ReadValue(_T("WallType"),	m_nWallType);	
		reg.ReadValue(_T("FrameType"),	m_nFrameType);	
		reg.ReadValue(_T("DoorLayer"),	m_strDoorLayer);	
		reg.ReadValue(_T("DoorColor"),	m_nDoorColor);	
		reg.ReadValue(_T("FrameColor"),	m_nFrameColor);	
		reg.ReadValue(_T("SillColor"),	m_nSillColor);	
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nOffset     = 1000;
		m_nCapDist	  = 70;	
		m_nSize		  = 2100;
		m_nFrameWidth = 150;
		m_nFrameThk	  = 30;
		m_nFrameExt	  = 0;
		m_nFrameAlign = 0;
		m_bBottomFrame= TRUE;
		m_bSill		  = TRUE;
		m_bWallBreak  = TRUE;
		m_nSelect	  = 0;
		m_bCenter	  = TRUE;
		m_bHand       = TRUE;
		m_nHandPos    = 900;	
		m_bFix	      = FALSE;
		m_nFixHeight  = 300;
		m_nWallType	  = 0;
		m_nFrameType  = 0;	

		m_strCenLayer=CpGetDefaultLayer(_T("C01"));	
		if(m_strCenLayer.GetLength()==0){
			m_strCenLayer=_T("CEN");	
		}
		
		m_strDoorLayer=CpGetDefaultLayer(_T("C09"));	
		if(m_strDoorLayer.GetLength()==0){
			m_strDoorLayer=_T("CEN");	
		}
		
		m_nDoorColor  = BYLAYER;
		m_nFrameColor = BYLAYER;
		m_nSillColor  = BYLAYER;

		RegWrite();
	}
}


void CpDoorSectDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Offset"),	 m_nOffset);	
	reg.WriteValue(_T("CapDist"),	 m_nCapDist);	
	reg.WriteValue(_T("Size"),		 m_nSize);	
	reg.WriteValue(_T("FrameWidth"), m_nFrameWidth);			
	reg.WriteValue(_T("FrameThk"),	 m_nFrameThk);			
	reg.WriteValue(_T("FrameExt"),	 m_nFrameExt);			
	reg.WriteValue(_T("FrameAlign"), m_nFrameAlign);			
	reg.WriteValue(_T("BottomFrame"),m_bBottomFrame);		
	reg.WriteValue(_T("Sill"),		 m_bSill);	
	reg.WriteValue(_T("WallBreak"),	 m_bWallBreak);	
	reg.WriteValue(_T("Select"),	 m_nSelect);	
	reg.WriteValue(_T("Center"),	 m_bCenter);		
	reg.WriteValue(_T("Hand"),		 m_bHand);	
	reg.WriteValue(_T("HandPos"),	 m_nHandPos);	
	reg.WriteValue(_T("Fix"),		 m_bFix);	
	reg.WriteValue(_T("FixHeight"),	 m_nFixHeight);	
	reg.WriteValue(_T("CenLayer"),	 m_strCenLayer);	
	reg.WriteValue(_T("WallType"),	 m_nWallType);	
	reg.WriteValue(_T("FrameType"),	 m_nFrameType);	
	reg.WriteValue(_T("DoorLayer"),	 m_strDoorLayer);	
	reg.WriteValue(_T("DoorColor"),	 m_nDoorColor);	
	reg.WriteValue(_T("FrameColor"), m_nFrameColor);	
	reg.WriteValue(_T("SillColor"),	 m_nSillColor);	

}

CpDoorSectDlg::~CpDoorSectDlg()
{
}

void CpDoorSectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpDoorSectDlg)		
	
	DDX_Text(pDX, IDC_DSD_OFFSET,		 m_nOffset);
	DDX_Text(pDX, IDC_DSD_CAP_DIST,		 m_nCapDist);	
	DDX_Text(pDX, IDC_DSD_DOOR_SIZE,	 m_nSize);
	DDX_Text(pDX, IDC_DSD_FRAME_WIDTH,	 m_nFrameWidth);
	DDX_Text(pDX, IDC_DSD_FRAME_THK,	 m_nFrameThk);
	DDX_Text(pDX, IDC_DSD_EXT_DIST,		 m_nFrameExt);
	DDX_Text(pDX, IDC_DSD_HAND_POS,		 m_nHandPos);	
	DDX_Text(pDX, IDC_DSD_FIX_HEIGHT,	 m_nFixHeight);
	DDX_Check(pDX,IDC_DSD_SILL,			 m_bSill);
	DDX_Check(pDX,IDC_DSD_WALL_BREAK,    m_bWallBreak);
	DDX_Check(pDX,IDC_DSD_FIX,			 m_bFix);
	DDX_Check(pDX,IDC_DSD_CEN_OFF,       m_bCenter);
	DDX_Check(pDX,IDC_DSD_HAND,          m_bHand);
	DDX_Check(pDX,IDC_DSD_BOTTOM,        m_bBottomFrame);
	DDX_Control(pDX, IDC_DSD_LAYER,		 m_cbLayer);
	DDX_Control(pDX, IDC_DSD_DOOR_COLOR, m_bcDoorColor);
	DDX_Control(pDX, IDC_DSD_FRAME_COLOR, m_bcFrameColor);
	DDX_Control(pDX, IDC_DSD_SILL_COLOR, m_bcSillColor);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpDoorSectDlg, CDialog)
	//{{AFX_MSG_MAP(CpDoorSectDlg)	
	
	ON_CBN_SELCHANGE(IDC_DSD_CEN_LAYER, OnSelchangeDsdCenLayer)	
	ON_BN_CLICKED(IDC_DSD_WALL_BREAK, OnDsdWallBreak)
	ON_BN_CLICKED(IDC_DSD_HAND, OnDsdHand)
	ON_BN_CLICKED(IDC_DSD_CEN_OFF, OnDsdCenOff)	
	ON_BN_CLICKED(IDC_DSD_FIX, OnDsdFix)	
	ON_CBN_SELCHANGE(IDC_DSD_FRAME_ALIGN, OnSelchangeDsdFrameAlign)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DSD_1P,IDC_DSD_3P,OnChangeSelect)	
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DSD_WALL_TYPE1, IDC_DSD_WALL_TYPE4, OnSelWallType)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DSD_FRAME_TYPE1, IDC_DSD_FRAME_TYPE4, OnSelFrameType)
	ON_BN_CLICKED(IDC_DSD_DOOR_COLOR, OnButtonDoorColor)
	ON_BN_CLICKED(IDC_DSD_FRAME_COLOR, OnButtonFrameColor)
	ON_BN_CLICKED(IDC_DSD_SILL_COLOR, OnButtonSillColor)
	
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpDoorSectDlg message handlers

BOOL CpDoorSectDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_btnType.SubclassDlgItem(IDC_DSD_DOOR_TYPE,this);
	
	for(int i=0;i<4;i++){
		m_btnWallType[i].SubclassDlgItem(IDC_DSD_WALL_TYPE1+i,this);	
		m_btnWallType[i].SetSelectType(RGB(255,0,0),1);

		m_btnFrameType[i].SubclassDlgItem(IDC_DSD_FRAME_TYPE1+i,this);	
		m_btnFrameType[i].SetSelectType(RGB(255,0,0),1);
	}	

	InitDoorType();
	InitWallType();
	InitFrameType();

	CheckRadioButton(IDC_DSD_1P, IDC_DSD_3P, IDC_DSD_1P+m_nSelect);	

	dlgSetLayerList(this,IDC_DSD_CEN_LAYER,     m_strCenLayer);
	
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSD_FRAME_ALIGN);
	pCombo->SetCurSel(m_nFrameAlign);
	
	dlgEnableWindow(this,IDC_DSD_CEN_LAYER, m_bCenter);
	dlgEnableWindow(this,IDC_DSD_HAND_POS,  m_bHand);	
	dlgEnableWindow(this,IDC_DSD_FIX_HEIGHT,  m_bFix);	

	SetOffsetOnOff();
	SetDoorDataOnOff();
	SetFrameDataOnOff();

	m_cbLayer.Init(m_strDoorLayer);
	SetColor(m_cbLayer,m_bcDoorColor,m_nDoorColor);
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);
	SetColor(m_cbLayer,m_bcSillColor,m_nSillColor);

	
	UpdateData(FALSE);


	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpDoorSectDlg::InitDoorType()
{
#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;	
	//strTemp.Format("%s\\cp10(dodtype%d)",m_strSlidePath,m_nType+1);	
	strTemp.Format(_T("%s(*dsdtype*)"),acpxLocation(7) + _T("\\cpx"));	
	m_btnType.SetSlide(strTemp);	
	m_btnType.Invalidate();
#endif
}

void CpDoorSectDlg::InitWallType()
{
#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;	
	for(int i=0;i<4;i++){
		//strTemp.Format("%s\\wallopen%d",m_strSlidePath,i+1);	
		strTemp.Format(_T("%s(*wallopen%d*)"),acpxLocation(7) + _T("\\cpx"),i+1);	
		m_btnWallType[i].SetSlide(strTemp);	
	}
	m_btnWallType[m_nWallType].SetCheck(TRUE);
#endif
}

void CpDoorSectDlg::InitFrameType()
{
#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;	
	for(int i=0;i<4;i++){
		//strTemp.Format("%s\\dsdfrm%d",m_strSlidePath,i+1);	
		strTemp.Format(_T("%s(*dsdfrm%d*)"),acpxLocation(7) + _T("\\cpx"),i+1);	
		m_btnFrameType[i].SetSlide(strTemp);	
	}
	m_btnFrameType[m_nFrameType].SetCheck(TRUE);
#endif
}


void CpDoorSectDlg::SetDoorDataOnOff()
{
	if(m_nSelect==0) dlgEnableWindow(this,IDC_DSD_OFFSET,FALSE);
	else dlgEnableWindow(this,IDC_DSD_OFFSET, m_bWallBreak);	
	
	dlgEnableWindow(this,IDC_DSD_1P,       m_bWallBreak);
	dlgEnableWindow(this,IDC_DSD_3P,       m_bWallBreak);
	dlgEnableWindow(this,IDC_DSD_CAP_DIST, m_bWallBreak);	
	dlgEnableWindow(this,IDC_DSD_DOOR_SIZE,m_bWallBreak);
}

void CpDoorSectDlg::SetOffsetOnOff()
{
	if(m_nSelect==1){
		if(m_bWallBreak) dlgEnableWindow(this,IDC_DSD_OFFSET,TRUE);
		else dlgEnableWindow(this,IDC_DSD_OFFSET,FALSE);
	}
	else dlgEnableWindow(this,IDC_DSD_OFFSET,FALSE); 
}

void CpDoorSectDlg::SetFrameDataOnOff()
{
	if(m_nFrameAlign==0) dlgEnableWindow(this,IDC_DSD_FRAME_WIDTH,FALSE);
	else                 dlgEnableWindow(this,IDC_DSD_FRAME_WIDTH,TRUE);
	
	if(m_nFrameAlign==3) dlgEnableWindow(this,IDC_DSD_EXT_DIST,FALSE);
	else                 dlgEnableWindow(this,IDC_DSD_EXT_DIST,TRUE);
}

void CpDoorSectDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}



void CpDoorSectDlg::OnOK() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();

	UpdateData(TRUE);

	RegWrite();
	
	//xmcPrompt(MSG_EXIT);
	
}

void CpDoorSectDlg::OnCancel() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnCancel();
	//xmcPrompt(MSG_EXIT);
	
}

void CpDoorSectDlg::OnSelchangeDsdCenLayer() 
{
	int curSel;

	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSD_CEN_LAYER);
	curSel=pCombo->GetCurSel();
	pCombo->GetLBText(curSel,m_strCenLayer);	
}

void CpDoorSectDlg::OnDsdWallBreak() 
{
	UpdateData(TRUE);
	SetDoorDataOnOff();
}



void CpDoorSectDlg::OnChangeSelect(UINT nID)
{
	m_nSelect=nID-IDC_DSD_1P;
	SetOffsetOnOff();
}


void CpDoorSectDlg::OnDsdHand() 
{
	UpdateData(TRUE);

	dlgEnableWindow(this,IDC_DSD_HAND_POS, m_bHand);		
}

void CpDoorSectDlg::OnDsdCenOff() 
{
	UpdateData(TRUE);
	dlgEnableWindow(this,IDC_DSD_CEN_LAYER, m_bCenter);
}


void CpDoorSectDlg::OnDsdFix() 
{
	UpdateData(TRUE);
	dlgEnableWindow(this,IDC_DSD_FIX_HEIGHT, m_bFix);
}

void CpDoorSectDlg::OnSelchangeDsdFrameAlign() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSD_FRAME_ALIGN);
	m_nFrameAlign=pCombo->GetCurSel();
	SetFrameDataOnOff();
}


void CpDoorSectDlg::OnSelWallType(UINT nID)
{
	m_btnWallType[m_nWallType].SetCheck(FALSE);
	m_nWallType=nID-IDC_DSD_WALL_TYPE1;	
	m_btnWallType[m_nWallType].SetCheck(TRUE);	
}

void CpDoorSectDlg::OnSelFrameType(UINT nID)
{
	m_btnFrameType[m_nFrameType].SetCheck(FALSE);
	m_nFrameType=nID-IDC_DSD_FRAME_TYPE1;	
	m_btnFrameType[m_nFrameType].SetCheck(TRUE);	
}

LRESULT CpDoorSectDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_DSD_LAYER) {
		m_strDoorLayer = m_cbLayer.GetName();
		
		if(m_nDoorColor==256){
			m_bcDoorColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcDoorColor.SetWindowText(_T("ByLayer"));
		}
		
		if(m_nFrameColor==256){
			m_bcFrameColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcFrameColor.SetWindowText(_T("ByLayer"));
		}
		
		if(m_nSillColor==256){
			m_bcSillColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcSillColor.SetWindowText(_T("ByLayer"));
		}

	}

	return 1L;
}

void CpDoorSectDlg::OnButtonDoorColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nDoorColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nDoorColor = color;
	SetColor(m_cbLayer,m_bcDoorColor,m_nDoorColor);	
}


void CpDoorSectDlg::OnButtonFrameColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nFrameColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nFrameColor = color;
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);	
}


void CpDoorSectDlg::OnButtonSillColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nSillColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nSillColor = color;
	SetColor(m_cbLayer,m_bcSillColor,m_nSillColor);	
}


void CpDoorSectDlg::GetDoorInfo(CpDoorSectData& doorData)
{
	doorData.m_nOffset		= m_nOffset;	  
	doorData.m_nCapDist		= m_nCapDist;	
	doorData.m_nSize		= m_nSize;	 
	doorData.m_nFrameWidth	= m_nFrameWidth; 
	doorData.m_nFrameThk	= m_nFrameThk;
	doorData.m_nFrameExt	= m_nFrameExt;
	doorData.m_nFrameAlign	= m_nFrameAlign; 
	doorData.m_bBottomFrame	= m_bBottomFrame; 
	doorData.m_bSill		= m_bSill;	
	doorData.m_bWallBreak	= m_bWallBreak;  
	doorData.m_nSelect		= m_nSelect;	  
	doorData.m_bCenter		= m_bCenter;	  
	doorData.m_bHand		= m_bHand;       
	doorData.m_nHandPos		= m_nHandPos;    	
	doorData.m_bFix			= m_bFix;	      
	doorData.m_nFixHeight	= m_nFixHeight;  
	doorData.m_strCenLayer	= m_strCenLayer; 
	doorData.m_nWallType	= m_nWallType;
	doorData.m_nFrameType	= m_nFrameType;  
	doorData.m_strDoorLayer	= m_strDoorLayer;
	doorData.m_nDoorColor	= m_nDoorColor;  
	doorData.m_nFrameColor	= m_nFrameColor; 
	doorData.m_nSillColor	= m_nSillColor;

}
