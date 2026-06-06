// CpSectDataPage.cpp : implementation file
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpSectDataPage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpSectDataPage dialog


CpSectDataPage::CpSectDataPage(CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CpSectDataPage::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpSectDataPage)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT


	m_strRegPath=acpxProductKey()+_T("\\WindowSect");  
	RegRead();

	xacCreateLayer(m_strWindowLayer,4);
	xacCreateLayer(m_strCenLayer,1);

}

void CpSectDataPage::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Type"),			m_nType);  
		reg.ReadValue(_T("FrameType"),		m_nFrameType);  
		reg.ReadValue(_T("SillDraw"),		m_bSill);  
		reg.ReadValue(_T("WallBreak"),		m_bWallBreak);	 	
		reg.ReadValue(_T("Detail"),			m_bDetail);	 	
		reg.ReadValue(_T("Offset"),			m_nOffset);  		
		reg.ReadValue(_T("CapDist"),		m_nCapDist);  		
		reg.ReadValue(_T("Size"),			m_nSize);  		
		reg.ReadValue(_T("FrameWidth1"),	m_nFrameWidth1);  
		reg.ReadValue(_T("FrameWidth2"),	m_nFrameWidth2);  
		reg.ReadValue(_T("FrameThick"),		m_nFrameThk);  
		reg.ReadValue(_T("FrameExt"),		m_nFrameExt);  
		reg.ReadValue(_T("FrameAlign"),		m_nFrameAlign);	 	
		reg.ReadValue(_T("Select"),			m_nSelect);  
		reg.ReadValue(_T("Center"),			m_bCenter);  
		reg.ReadValue(_T("CenLayer"),		m_strCenLayer);  
		reg.ReadValue(_T("WallType"),		m_nWallType);  
		reg.ReadValue(_T("WindowLayer"),	m_strWindowLayer);  
		reg.ReadValue(_T("WindowColor"),	m_nWindowColor);  
		reg.ReadValue(_T("FrameColor"),		m_nFrameColor);  
		reg.ReadValue(_T("SillColor"),		m_nSillColor);  
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType		    = 0;
		m_nFrameType    = 0;
		m_bSill         = TRUE;
		m_bWallBreak    = TRUE;
		m_bDetail		= TRUE;
		m_nOffset       = 1000;
		m_nCapDist	    = 70;
		m_nSize		    = 1200;
		m_nFrameWidth1  = 120;
		m_nFrameWidth2  = 100;
		m_nFrameThk	    = 30;
		m_nFrameExt	    = 0;
		m_nFrameAlign   = 0;
		m_nSelect	    = 0;
		m_bCenter	    = TRUE;
		
		m_strCenLayer=CpGetDefaultLayer(_T("C01"));  
		if(m_strCenLayer.GetLength()==0){
			m_strCenLayer=_T("CEN");  
		}
		//m_strCenLayer   = "CEN";

		m_nWallType	    = 0;

		m_strWindowLayer=CpGetDefaultLayer(_T("C09"));  
		if(m_strWindowLayer.GetLength()==0){
			m_strWindowLayer=_T("WID");  
		}
		//m_strWindowLayer= "WIN";
		m_nWindowColor  = BYLAYER;
		m_nFrameColor   = BYLAYER;
		m_nSillColor    = BYLAYER;

		RegWrite();
	}
}


void CpSectDataPage::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),			m_nType);  
	reg.WriteValue(_T("FrameType"),		m_nFrameType);  
	reg.WriteValue(_T("SillDraw"),		m_bSill);  
	reg.WriteValue(_T("WallBreak"),		m_bWallBreak);  		
	reg.WriteValue(_T("Detail"),		m_bDetail);	  	
	reg.WriteValue(_T("Offset"),		m_nOffset);	  	
	reg.WriteValue(_T("CapDist"),		m_nCapDist);  		
	reg.WriteValue(_T("Size"),			m_nSize);  		
	reg.WriteValue(_T("FrameWidth1"),	m_nFrameWidth1);  
	reg.WriteValue(_T("FrameWidth2"),	m_nFrameWidth2);  
	reg.WriteValue(_T("FrameThick"),	m_nFrameThk);  
	reg.WriteValue(_T("FrameExt"),		m_nFrameExt);  
	reg.WriteValue(_T("FrameAlign"),	m_nFrameAlign);	  	
	reg.WriteValue(_T("Select"),		m_nSelect);  
	reg.WriteValue(_T("Center"),		m_bCenter);  
	reg.WriteValue(_T("CenLayer"),		m_strCenLayer);  
	reg.WriteValue(_T("WallType"),		m_nWallType);  
	reg.WriteValue(_T("WindowLayer"),	m_strWindowLayer);  
	reg.WriteValue(_T("WindowColor"),	m_nWindowColor);  
	reg.WriteValue(_T("FrameColor"),	m_nFrameColor);  
	reg.WriteValue(_T("SillColor"),		m_nSillColor);  


}

void CpSectDataPage::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSectDataPage)
	DDX_Text(pDX, IDC_DSW_OFFSET,		 m_nOffset);
	DDX_Text(pDX, IDC_DSW_CAP_DIST,		 m_nCapDist);
	DDX_Text(pDX, IDC_DSW_WINDOW_SIZE,	 m_nSize);
	DDX_Text(pDX, IDC_DSW_FRAME_WIDTH,	 m_nFrameWidth1);
	DDX_Text(pDX, IDC_DSW_FRAME_WIDTH2,	 m_nFrameWidth2);
	DDX_Text(pDX, IDC_DSW_FRAME_THK,	 m_nFrameThk);
	DDX_Text(pDX, IDC_DSW_EXT_DIST,		 m_nFrameExt);
	DDX_Check(pDX,IDC_DSW_SILL,          m_bSill);
	DDX_Check(pDX,IDC_DSW_WALL_BREAK,    m_bWallBreak);
	DDX_Check(pDX,IDC_DSW_SHOW_DETAIL,   m_bDetail);
	DDX_Check(pDX,IDC_DSW_CEN_OFF,       m_bCenter);	
	DDX_Control(pDX, IDC_DSW_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_DSW_WINDOW_COLOR, m_bcWindowColor);
	DDX_Control(pDX, IDC_DSW_FRAME_COLOR, m_bcFrameColor);
	DDX_Control(pDX, IDC_DSW_SILL_COLOR, m_bcSillColor);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CpSectDataPage, CTabPageSSL)
	//{{AFX_MSG_MAP(CpSectDataPage)
	ON_CBN_SELCHANGE(IDC_DSW_FRAME_ALIGN, OnSelchangeDswFrameAlign)
	ON_CBN_SELCHANGE(IDC_DSW_CEN_LAYER, OnSelchangeDswCenLayer)
	ON_BN_CLICKED(IDC_DSW_WALL_BREAK, OnDswWallBreak)
	ON_BN_CLICKED(IDC_DSW_CEN_OFF, OnDswCenOff)
//	ON_CONTROL_RANGE(BN_CLICKED,IDC_DSW_WALL_TYPE1,IDC_DSW_WALL_TYPE4,OnButtonWallType)
    ON_CONTROL_RANGE(BN_CLICKED,IDC_DSW_WOOD,IDC_DSW_STEEL,OnButtonFrameType)
    ON_CONTROL_RANGE(BN_CLICKED,IDC_DSW_1P,IDC_DSW_3P,OnButtonSelect)
	ON_CONTROL_RANGE(BN_CLICKED,IDC_DSW_WALL_TYPE1, IDC_DSW_WALL_TYPE4, OnSelWallType)
	ON_BN_CLICKED(IDC_DSW_WINDOW_COLOR, OnButtonWindowColor)
	ON_BN_CLICKED(IDC_DSW_FRAME_COLOR, OnButtonFrameColor)
	ON_BN_CLICKED(IDC_DSW_SILL_COLOR, OnButtonSillColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CpSectDataPage message handlers

BOOL CpSectDataPage::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	CString strTemp;

	m_btnType.SubclassDlgItem(IDC_DSW_WINDOW_TYPE,this);	
	for(int i=0;i<4;i++){
		m_btnWallType[i].SubclassDlgItem(IDC_DSW_WALL_TYPE1+i,this);	
		m_btnWallType[i].SetSelectType(RGB(255,0,0),1);
	}

	InitWindowType();	
	InitWallType();
	
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSW_FRAME_ALIGN);
	pCombo->SetCurSel(m_nFrameAlign);	

	dlgSetLayerList(this,IDC_DSW_CEN_LAYER,     m_strCenLayer);
	
	CheckRadioButton(IDC_DSW_WOOD,IDC_DSW_STEEL,IDC_DSW_WOOD+m_nFrameType);
	CheckRadioButton(IDC_DSW_1P,  IDC_DSW_3P,   IDC_DSW_1P+m_nSelect);

	dlgEnableWindow(this,IDC_DSW_CEN_LAYER, m_bCenter);

	SetOffsetOnOff();
	SetWindowDataOnOff();
	SetFrameDataOnOff();

	m_cbLayer.Init(m_strWindowLayer);
	SetColor(m_cbLayer,m_bcWindowColor,m_nWindowColor);
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);
	SetColor(m_cbLayer,m_bcSillColor,m_nSillColor);

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
	
void CpSectDataPage::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}

void CpSectDataPage::InitWindowType()
{
#ifdef NDEBUG	//-- by iknow... 2004.02.09 --//	디버깅시 슬라이이드 표시 안함.
	CString strTemp;
	
	//strTemp.Format("%s\\cp10(dodtype%d)",m_strSlidePath,m_nType+1);
	//strTemp.Format("%s\\dswtype%d",m_strSlidePath,m_nType+1);
	strTemp.Format(_T("%s(*dswtype%d*)"),acpxLocation(7)+_T("\\cpx"),m_nType+1);  
	m_btnType.SetSlide(strTemp);	
	m_btnType.Invalidate();
#endif
}

void CpSectDataPage::InitWallType()
{
	CString strTemp;
	
	for(int i=0;i<4;i++){
		//strTemp.Format("%s\\wallopen%d",m_strSlidePath,i+1);	
		strTemp.Format(_T("%s(*wallopen%d*)"),acpxLocation(7)+_T("\\cpx"),i+1);  
		m_btnWallType[i].SetSlide(strTemp);	
	}
	m_btnWallType[m_nWallType].SetCheck(TRUE);
}


void CpSectDataPage::SetWindowDataOnOff()
{
	if(m_nSelect==0) dlgEnableWindow(this,IDC_DSW_OFFSET,FALSE);
	else dlgEnableWindow(this,IDC_DSW_OFFSET, m_bWallBreak);	
	
	dlgEnableWindow(this,IDC_DSW_1P,         m_bWallBreak);
	dlgEnableWindow(this,IDC_DSW_3P,         m_bWallBreak);
	dlgEnableWindow(this,IDC_DSW_CAP_DIST,   m_bWallBreak);	
	dlgEnableWindow(this,IDC_DSW_WINDOW_SIZE,m_bWallBreak);
}

void CpSectDataPage::SetOffsetOnOff()
{
	if(m_nSelect==1){
		if(m_bWallBreak) dlgEnableWindow(this,IDC_DSW_OFFSET,TRUE);
		else dlgEnableWindow(this,IDC_DSW_OFFSET,FALSE);
	}
	else dlgEnableWindow(this,IDC_DSW_OFFSET,FALSE); 
}

void CpSectDataPage::SetFrameTypeOnOff()
{
   switch(m_nType){
      case 0: dlgEnableWindow(this,IDC_DSW_WOOD, TRUE);
		      dlgEnableWindow(this,IDC_DSW_STEEL,TRUE);
			  if(m_nFrameType==0) SetFrameWidthOnOff(WOOD_ONLY);
			  else                SetFrameWidthOnOff(STEEL_ONLY);
              break;
      case 1: dlgEnableWindow(this,IDC_DSW_WOOD, FALSE);
		      dlgEnableWindow(this,IDC_DSW_STEEL,FALSE);
			  SetFrameWidthOnOff(BOTH_ON);
              break;
      case 2:
	  case 3:
      case 4: dlgEnableWindow(this,IDC_DSW_WOOD, FALSE);
		      dlgEnableWindow(this,IDC_DSW_STEEL,TRUE);
              m_nFrameType=1;
			  CheckRadioButton(IDC_DSW_WOOD,IDC_DSW_STEEL,IDC_DSW_WOOD+m_nFrameType);
			  SetFrameWidthOnOff(STEEL_ONLY);
              break;
   }
}

void CpSectDataPage::SetFrameWidthOnOff(int mode)
{
	switch(mode){
		case WOOD_ONLY : if(m_nFrameAlign==0) dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH, FALSE);
					     else				  dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH, TRUE);
					 	 dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH2,FALSE);
						 break;
		case STEEL_ONLY: dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH, FALSE);
						 if(m_nFrameAlign==0) dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH2,FALSE);
						 else				  dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH2,TRUE);
						 break;
		case BOTH_ON   : if(m_nFrameAlign==0){
							 dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH, FALSE);
							 dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH2,FALSE);
						 }
					     else{
							 dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH, TRUE);
							 dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH2,TRUE);
						 }
						 break;
		case BOTH_OFF  : dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH, FALSE);
						 dlgEnableWindow(this,IDC_DSW_FRAME_WIDTH2,FALSE);
						 break;
	}
}

void CpSectDataPage::SetFrameDataOnOff()
{
	SetFrameTypeOnOff();	

	if(m_nFrameAlign==3) dlgEnableWindow(this,IDC_DSW_EXT_DIST,FALSE);
	else                 dlgEnableWindow(this,IDC_DSW_EXT_DIST,TRUE);
}

void CpSectDataPage::OnSelchangeDswFrameAlign() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSW_FRAME_ALIGN);
	m_nFrameAlign=pCombo->GetCurSel();
	SetFrameDataOnOff();	
}


void CpSectDataPage::OnSelchangeDswCenLayer() 
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSW_CEN_LAYER);
	int index=pCombo->GetCurSel();
	if(index<0) return;

	CString szTemp;
	pCombo->GetLBText(index,szTemp);
	m_strCenLayer=szTemp;
	
}


void CpSectDataPage::OnDswWallBreak() 
{
	UpdateData(TRUE);	
	SetWindowDataOnOff();	
}

void CpSectDataPage::OnDswCenOff() 
{
	UpdateData(TRUE);	
	dlgEnableWindow(this,IDC_DSW_CEN_LAYER,m_bCenter);	
}

void CpSectDataPage::OnButtonFrameType(UINT nID)
{
	m_nFrameType=nID-IDC_DSW_WOOD;
	SetFrameTypeOnOff();
}

void CpSectDataPage::OnButtonSelect(UINT nID)
{
	m_nSelect=nID-IDC_DSW_1P;
	SetOffsetOnOff();
}

void CpSectDataPage::OnSelWallType(UINT nID)
{
	m_btnWallType[m_nWallType].SetCheck(FALSE);
	m_nWallType=nID-IDC_DSW_WALL_TYPE1;	
	m_btnWallType[m_nWallType].SetCheck(TRUE);	
}


LRESULT CpSectDataPage::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_DSW_LAYER) {
		m_strWindowLayer = m_cbLayer.GetName();
		
		if(m_nWindowColor==256){
			m_bcWindowColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcWindowColor.SetWindowText(_T("ByLayer"));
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

void CpSectDataPage::OnButtonWindowColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nWindowColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nWindowColor = color;
	SetColor(m_cbLayer,m_bcWindowColor,m_nWindowColor);	
}


void CpSectDataPage::OnButtonFrameColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nFrameColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nFrameColor = color;
	SetColor(m_cbLayer,m_bcFrameColor,m_nFrameColor);	
}


void CpSectDataPage::OnButtonSillColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nSillColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nSillColor = color;
	SetColor(m_cbLayer,m_bcSillColor,m_nSillColor);	
}
