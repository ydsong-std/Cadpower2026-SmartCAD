// CpSpiralStairDlg.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpSpiralStairDlg.h"
#include ".\cpspiralstairdlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpSpiralStairDlg dialog


CpSpiralStairDlg::CpSpiralStairDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpSpiralStairDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpSpiralStairDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_strRegPath=acpxProductKey()+_T("\\SpiralStair");	
	RegRead();

	xacCreateLayer(m_strStairLayer,4);
	xacCreateLayer(m_strSymLayer,7);
	xacCreateLayer(m_strTxtLayer,3);

}

CpSpiralStairDlg::~CpSpiralStairDlg()
{
}

void CpSpiralStairDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("StairNum"),		m_nStairNum);			
		reg.ReadValue(_T("StairWidth"),		m_nStairWidth);		
		reg.ReadValue(_T("StairDir"),		m_nStairDir);			
		reg.ReadValue(_T("NonsThick"),		m_nNonsThk);			
		reg.ReadValue(_T("NonsDist"),		m_nNonsDist);			
		reg.ReadValue(_T("ArrowSize"),		m_dArrowSize);			
		reg.ReadValue(_T("DotSize"),		m_dDotSize);				
		reg.ReadValue(_T("IsCut"),			m_bCut);				
		reg.ReadValue(_T("IsNumText"),		m_bNumText);				
		reg.ReadValue(_T("IsAlign"),		m_bAlign);				
		reg.ReadValue(_T("TextHeight"),		m_nTextHeight);		
		reg.ReadValue(_T("TextStyle"),		m_strTextStyle);	
		reg.ReadValue(_T("NonsType"),		m_nNonsType);	      
		reg.ReadValue(_T("CutType"),		m_nCutType);			 
		reg.ReadValue(_T("ArrowType"),		m_nArrowType);			
		reg.ReadValue(_T("DotType"),		m_nDotType);			 
		reg.ReadValue(_T("HandlePos"),		m_nHandPos);	       
		reg.ReadValue(_T("StairLayer"),		m_strStairLayer);   
		reg.ReadValue(_T("SymbolLayer"),	m_strSymLayer);     
		reg.ReadValue(_T("TextLayer"),		m_strTxtLayer);     
		reg.ReadValue(_T("StairColor"),		m_nStairColor);     
		reg.ReadValue(_T("SymbolColor"),	m_nSymColor);       
		reg.ReadValue(_T("TextColor"),		m_nTxtColor);       
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nStairNum		= 10;		
		m_nStairWidth	= 250;		
		m_nStairDir		= 1;		
		m_nNonsThk		= 30;		
		m_nNonsDist		= 100;		
		m_dArrowSize	= 3.5;		
		m_dDotSize		= 1.0;		
		m_bCut			= FALSE;
		m_bNumText		= TRUE;
		m_bAlign		= TRUE;			
		m_nTextHeight	= 3;		
		m_strTextStyle	= _T("STANDARD");		
		m_nNonsType		= 1;       
		m_nCutType		= 2;		 
		m_nArrowType	= 0;		
		m_nDotType		= 0;		 
		m_nHandPos		= 2;        

		m_strStairLayer=CpGetDefaultLayer(_T("C15"));	
		if(m_strStairLayer.GetLength()==0){
			m_strStairLayer=_T("COR");	
		}
		m_strSymLayer=CpGetDefaultLayer(_T("C20"));	
		if(m_strSymLayer.GetLength()==0){
			m_strSymLayer=_T("SYM");	
		}
		m_strTxtLayer=CpGetDefaultLayer(_T("C17"));	
		if(m_strTxtLayer.GetLength()==0){
			m_strTxtLayer=_T("TEX");	
		}

		m_nStairColor=BYLAYER;     
		m_nSymColor=BYLAYER;       
		m_nTxtColor=BYLAYER;       

		
		RegWrite();
	}
}


void CpSpiralStairDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("StairNum"),		m_nStairNum);			
	reg.WriteValue(_T("StairWidth"),	m_nStairWidth);			
	reg.WriteValue(_T("StairDir"),		m_nStairDir);				
	reg.WriteValue(_T("NonsThick"),		m_nNonsThk);			
	reg.WriteValue(_T("NonsDist"),		m_nNonsDist);			
	reg.WriteValue(_T("ArrowSize"),		m_dArrowSize);			
	reg.WriteValue(_T("DotSize"),		m_dDotSize);			
	reg.WriteValue(_T("IsCut"),			m_bCut);				
	reg.WriteValue(_T("IsNumText"),		m_bNumText);				
	reg.WriteValue(_T("IsAlign"),		m_bAlign);				
	reg.WriteValue(_T("TextHeight"),	m_nTextHeight);		
	reg.WriteValue(_T("TextStyle"),		m_strTextStyle);	
	reg.WriteValue(_T("NonsType"),		m_nNonsType);         
	reg.WriteValue(_T("CutType"),		m_nCutType);			 
	reg.WriteValue(_T("ArrowType"),		m_nArrowType);			
	reg.WriteValue(_T("DotType"),		m_nDotType);			 
	reg.WriteValue(_T("HandlePos"),		m_nHandPos);	       
	reg.WriteValue(_T("StairLayer"),	m_strStairLayer);   
	reg.WriteValue(_T("SymbolLayer"),	m_strSymLayer);     
	reg.WriteValue(_T("TextLayer"),		m_strTxtLayer);     
	reg.WriteValue(_T("StairColor"),	m_nStairColor);     
	reg.WriteValue(_T("SymbolColor"),	m_nSymColor);       
	reg.WriteValue(_T("TextColor"),		m_nTxtColor);       

}

void CpSpiralStairDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSpiralStairDlg)
	DDX_Text(pDX,IDC_DRS_STAIR_NUM,			m_nStairNum);
	DDX_Text(pDX,IDC_DRS_STAIR_WIDTH,		m_nStairWidth);
	DDX_Text(pDX,IDC_DRS_ARROW_SIZE,		m_dArrowSize);
	DDX_Text(pDX,IDC_DRS_DOT_SIZE,			m_dDotSize);
	DDX_Text(pDX,IDC_DRS_TEXT_HEIGHT,		m_nTextHeight);
	DDX_Check(pDX,IDC_DRS_CUTTING,			m_bCut);
	DDX_Check(pDX,IDC_DRS_NUM_TEXT,			m_bNumText);
	DDX_Check(pDX,IDC_DRS_ALIGN,			m_bAlign);
	DDX_Control(pDX, IDC_DRS_STAIR_LAYER,	m_cbStairLayer);
	DDX_Control(pDX, IDC_DRS_SYMBOL_LAYER,	m_cbSymLayer);
	DDX_Control(pDX, IDC_DRS_TEXT_LAYER,	m_cbTxtLayer);
	DDX_Control(pDX, IDC_DRS_STAIR_COLOR,	m_bcStairColor);
	DDX_Control(pDX, IDC_DRS_SYMBOL_COLOR,	m_bcSymColor);
	DDX_Control(pDX, IDC_DRS_TEXT_COLOR,	m_bcTxtColor);
	DDX_Radio(pDX, IDC_DRS_CLOCK, m_nStairDir);
	//}}AFX_DATA_MAP
}
/*
	DDX_Text(pDX,IDC_DRS_NONS_THK,			m_nNonsThk);
	DDX_Text(pDX,IDC_DRS_NONS_DIS,			m_nNonsDist);
*/
BEGIN_MESSAGE_MAP(CpSpiralStairDlg, CDialog)
	//{{AFX_MSG_MAP(CpSpiralStairDlg)
	ON_BN_CLICKED(IDC_DRS_NONS_IMAGE, OnDrsNonsImage)
	ON_BN_CLICKED(IDC_DRS_CUTT_IMAGE, OnDrsCuttImage)
	ON_BN_CLICKED(IDC_DRS_ARROW_IMAGE, OnDrsArrowImage)
	ON_BN_CLICKED(IDC_DRS_DOT_IMAGE, OnDrsDotImage)	
	ON_CBN_SELCHANGE(IDC_DRS_TEXT_STYLE, OnEditchangeDrsTextStyle)
	ON_CBN_SELCHANGE(IDC_DRS_HANDLE, OnEditchangeDrsHandle)
	ON_BN_CLICKED(IDC_DRS_STAIR_COLOR, OnButtonStairColor)
	ON_BN_CLICKED(IDC_DRS_SYMBOL_COLOR, OnButtonSymbolColor)
	ON_BN_CLICKED(IDC_DRS_TEXT_COLOR, OnButtonTextColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
//-- by iknow... 2005.12.21 --//	라디오 버튼 오작동으로 수정..
	ON_BN_CLICKED(IDC_DRS_CLOCK, OnRadioClicked)
	ON_BN_CLICKED(IDC_DRS_ANTI_CLOCK, OnRadioClicked)
//	ON_CONTROL_RANGE(BN_CLICKED,IDC_DRS_CLOCK,IDC_DRS_ANTI_CLOCK,OnChangeStairDir)
//
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpSpiralStairDlg message handlers

BOOL CpSpiralStairDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
//-- by iknow... 2005.12.21 --//	라디오 버튼 오작동으로 수정..
	//CheckRadioButton(IDC_DRS_CLOCK, IDC_DRS_ANTI_CLOCK, IDC_DRS_CLOCK+m_nStairDir);	
//
	dlgSetTextStyleList(this,IDC_DRS_TEXT_STYLE,  m_strTextStyle);	

	m_btnNonsType.SubclassDlgItem(IDC_DRS_NONS_IMAGE,this);		
	m_btnCutType.SubclassDlgItem(IDC_DRS_CUTT_IMAGE,this);		
	m_btnArrowType.SubclassDlgItem(IDC_DRS_ARROW_IMAGE,this);		
	m_btnDotType.SubclassDlgItem(IDC_DRS_DOT_IMAGE,this);		

	dlgComboSetCurSel(this,IDC_DRS_HANDLE,m_nHandPos);

	SetNonsType();
	SetCutType();
	SetArrowType();
	SetDotType();

	m_cbStairLayer.Init(m_strStairLayer);
	m_cbSymLayer.Init(m_strSymLayer);
	m_cbTxtLayer.Init(m_strTxtLayer);

	SetColor(m_cbStairLayer,m_bcStairColor,m_nStairColor);
	SetColor(m_cbSymLayer,m_bcSymColor,m_nSymColor);
	SetColor(m_cbTxtLayer,m_bcTxtColor,m_nTxtColor);


	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CpSpiralStairDlg::SetNonsType(void)
{
	CString strTemp;

	strTemp.Format(_T("%s(*drsnon%d*)"),acpxLocation(7) + _T("\\cpx"),m_nNonsType+1);	
	m_btnNonsType.SetSlide(strTemp);	
	m_btnNonsType.Invalidate();
}

void CpSpiralStairDlg::SetCutType(void)
{
	CString strTemp;

	strTemp.Format(_T("%s(*drscut%d*)"),acpxLocation(7) + _T("\\cpx"),m_nCutType+1);	
	m_btnCutType.SetSlide(strTemp);
	m_btnCutType.Invalidate();
}

void CpSpiralStairDlg::SetArrowType(void)
{
	CString strTemp;

	strTemp.Format(_T("%s(*drsarr%d*)"),acpxLocation(7) + _T("\\cpx"),m_nArrowType+1);	
	m_btnArrowType.SetSlide(strTemp);	
	m_btnArrowType.Invalidate();
}

void CpSpiralStairDlg::SetDotType(void)
{
	CString strTemp;

	strTemp.Format(_T("%s(*drsdot%d*)"),acpxLocation(7) + _T("\\cpx"),m_nDotType+1);	
	m_btnDotType.SetSlide(strTemp);	
	m_btnDotType.Invalidate();
}


void CpSpiralStairDlg::OnDrsNonsImage() 
{
	m_nNonsType++;
	if(m_nNonsType==3) m_nNonsType=0;
	SetNonsType();
}

void CpSpiralStairDlg::OnDrsCuttImage() 
{
	m_nCutType++;
	if(m_nCutType==3) m_nCutType=0;
	SetCutType();
}

void CpSpiralStairDlg::OnDrsArrowImage() 
{
	m_nArrowType++;
	if(m_nArrowType==2) m_nArrowType=0;
	SetArrowType();
}

void CpSpiralStairDlg::OnDrsDotImage() 
{
	m_nDotType++;
	if(m_nDotType==2) m_nDotType=0;
	SetDotType();
}


void CpSpiralStairDlg::OnEditchangeDrsTextStyle() 
{
	int curSel;

	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DRS_TEXT_STYLE);
	curSel=pCombo->GetCurSel();
	pCombo->GetLBText(curSel,m_strTextStyle);		
}

void CpSpiralStairDlg::OnEditchangeDrsHandle() 
{
	int curSel;

	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DRS_HANDLE);
	curSel=pCombo->GetCurSel();
	if(curSel<0) return;

	m_nHandPos=curSel;
}

//-- by iknow... 2005.12.21 --//	라디오 버튼 오작동으로 수정..
//void CpSpiralStairDlg::OnChangeStairDir(UINT nID)
//{
//	m_nStairDir=nID-IDC_DRS_CLOCK;
//}


void CpSpiralStairDlg::OnOK() 
{
	UpdateData(TRUE);

	if(m_nStairNum<4){
		AfxMessageBox(_T("계단 단수가 너무 적습니다!"));	
		return;
	}

	RegWrite();

	CDialog::OnOK();
}

void CpSpiralStairDlg::OnButtonStairColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nStairColor;
	int nLayerColor = m_cbStairLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nStairColor = color;
	SetColor(m_cbStairLayer,m_bcStairColor,m_nStairColor);	
}


void CpSpiralStairDlg::OnButtonSymbolColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nSymColor;
	int nLayerColor = m_cbSymLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nSymColor = color;
	SetColor(m_cbSymLayer,m_bcSymColor,m_nSymColor);	
}


void CpSpiralStairDlg::OnButtonTextColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nTxtColor;
	int nLayerColor = m_cbTxtLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nTxtColor = color;
	SetColor(m_cbTxtLayer,m_bcTxtColor,m_nTxtColor);	
}

LRESULT CpSpiralStairDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor;

	if ((UINT)wParam == IDC_DRS_STAIR_LAYER) {
		nLayerColor = m_cbStairLayer.GetSelLayerColor();		
		m_strStairLayer = m_cbStairLayer.GetName();		

		if(m_nStairColor==256){
			m_bcStairColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcStairColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_DRS_SYMBOL_LAYER) {
		nLayerColor = m_cbSymLayer.GetSelLayerColor();	
		m_strSymLayer = m_cbSymLayer.GetName();		
		
		if(m_nSymColor==256){
			m_bcSymColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcSymColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_DRS_TEXT_LAYER) {
		nLayerColor = m_cbTxtLayer.GetSelLayerColor();		
		m_strTxtLayer = m_cbTxtLayer.GetName();		
		if(m_nTxtColor==256){
			m_bcTxtColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcTxtColor.SetWindowText(_T("ByLayer"));
		}	
	}

	return 1L;
}

void CpSpiralStairDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}

void CpSpiralStairDlg::GetStairInfo(CpSpiralStairData& stairData)
{

	stairData.m_nStairNum		=	m_nStairNum;	
	stairData.m_nStairWidth		=	m_nStairWidth;	
	stairData.m_nStairDir		=	m_nStairDir;	
	stairData.m_nNonsThk		=	m_nNonsThk;			
	stairData.m_nNonsDist		=	m_nNonsDist;	
	stairData.m_dArrowSize		=	m_dArrowSize;	
	stairData.m_dDotSize		=	m_dDotSize;			
	stairData.m_bCut			=	m_bCut;	
	stairData.m_bNumText		=   m_bNumText;			
	stairData.m_bAlign			=	m_bAlign;			
	stairData.m_nTextHeight		=	m_nTextHeight;	
	stairData.m_strTextStyle	=	m_strTextStyle;	
	stairData.m_nNonsType		=   m_nNonsType;                       
	stairData.m_nCutType		=	m_nCutType;			                 
	stairData.m_nArrowType		=	m_nArrowType;	                 
	stairData.m_nDotType		=	m_nDotType;			                 
	stairData.m_nHandPos		=   m_nHandPos;        
	stairData.m_strStairLayer	=   m_strStairLayer;             
	stairData.m_strSymLayer		=   m_strSymLayer;                 
	stairData.m_strTxtLayer		=   m_strTxtLayer;                  
	stairData.m_nStairColor		=   m_nStairColor;                 
	stairData.m_nSymColor		=   m_nSymColor;                     
	stairData.m_nTxtColor		=   m_nTxtColor;      

}

void CpSpiralStairDlg::OnRadioClicked()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
}

