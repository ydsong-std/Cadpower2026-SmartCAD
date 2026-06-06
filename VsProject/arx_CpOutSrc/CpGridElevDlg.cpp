// CpGridElevDlg.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpGridElevDlg.h"
//#include "CpTokenizer.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpGridElevDlg dialog


CpGridElevDlg::CpGridElevDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpGridElevDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpGridElevDlg)
	//}}AFX_DATA_INIT
	m_strRegPath=acpxProductKey()+_T("\\GridElev");	
	RegRead();

	xacCreateLayer(m_strCenLayer,1);
	xacCreateLayer(m_strSymLayer,7);
	xacCreateLayer(m_strTxtLayer,3);
	xacCreateLayer(m_strDimLayer,7);
	
}

CpGridElevDlg::~CpGridElevDlg()
{
}

void CpGridElevDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("UpperLevel"),		m_strUpperLevel);		
		reg.ReadValue(_T("BottomLevel"),	m_strBottomLevel)	;	
		reg.ReadValue(_T("Bubble"),			m_strBubble);			
		reg.ReadValue(_T("IsBubbleDraw"),	m_bBubbleDraw);			
		reg.ReadValue(_T("SymType"),		m_nSymType);				
		reg.ReadValue(_T("SymPos"),			m_nSymPos);				
		//reg.ReadValue("LevelPos",		m_nLevelPos);		
		reg.ReadValue(_T("SymTextStyle"),	m_strSymTextStyle);		
		reg.ReadValue(_T("SymTextHeight"),	m_dSymTextHeight);		
		reg.ReadValue(_T("GLPos"),			m_dGlPos);				
		reg.ReadValue(_T("DimLeft"),		m_bDimLeft);				
		reg.ReadValue(_T("DimRight"),		m_bDimRight);	;			
		reg.ReadValue(_T("DimTop"),			m_bDimTop);				
		reg.ReadValue(_T("DimBottom"),		m_bDimBottom);			
		reg.ReadValue(_T("DimStyle"),		m_strDimStyle);			
		reg.ReadValue(_T("BubDia"),			m_dBubDia);			
		reg.ReadValue(_T("BubLen"),			m_dBubLen);			
		reg.ReadValue(_T("TextHeight"),		m_dBubTextHeight);	
		reg.ReadValue(_T("BubType"),		m_nBubType);			
		reg.ReadValue(_T("CenLayer"),		m_strCenLayer);     
		reg.ReadValue(_T("SymLayer"),		m_strSymLayer);       
		reg.ReadValue(_T("TxtLayer"),		m_strTxtLayer);       
		reg.ReadValue(_T("DimLayer"),		m_strDimLayer);       		
		reg.ReadValue(_T("CenColor"),		m_nCenColor);     
		reg.ReadValue(_T("SymColor"),		m_nSymColor);       
		reg.ReadValue(_T("TxtColor"),		m_nTxtColor);       
		reg.ReadValue(_T("DimColor"),		m_nDimColor);      
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_strUpperLevel		= _T("4500*2,4000*3,2700");	
		m_strBottomLevel	= _T("2700*2,3500");  	
		m_strBubble			= _T("6000,7500*3,6000"); 	
		m_bBubbleDraw		= TRUE;		
		m_nSymType			= 0;			
		m_nSymPos			= 0;			
		//m_nLevelPos			= 1;		
		m_strSymTextStyle	= _T("STANDARD");	
		m_dSymTextHeight	= 3;	
		m_dGlPos			= 300;			
		m_bDimLeft			= FALSE;
		m_bDimRight			= FALSE;
		m_bDimTop			= TRUE;
		m_bDimBottom		= FALSE;

		m_strDimStyle		= _T("STANDARD");		
		m_dBubDia			= 11;			
		m_dBubLen			= 5;			
		m_dBubTextHeight	= 3;	
		m_nBubType			= 0;			
		
		m_strCenLayer=CpGetDefaultLayer(_T("C01"));	
		if(m_strCenLayer.GetLength()==0){
			m_strCenLayer=_T("CEN");	
		}

		m_strSymLayer=CpGetDefaultLayer(_T("C20"));	
		if(m_strSymLayer.GetLength()==0){
			m_strSymLayer=_T("SYM");  	
		}
		m_strTxtLayer=CpGetDefaultLayer(_T("C17"));	
		if(m_strTxtLayer.GetLength()==0){
			m_strTxtLayer=_T("TEX");	
		}
		m_strDimLayer=CpGetDefaultLayer(_T("C21"));	
		if(m_strDimLayer.GetLength()==0){
			m_strDimLayer=_T("DIM");	
		}

		m_nCenColor=BYLAYER;     
		m_nSymColor=BYLAYER;       
		m_nTxtColor=BYLAYER;       
		m_nDimColor=BYLAYER;       

		RegWrite();

	}
}


void CpGridElevDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);

	reg.WriteValue(_T("UpperLevel"),	m_strUpperLevel);		
	reg.WriteValue(_T("BottomLevel"),	m_strBottomLevel);		
	reg.WriteValue(_T("Bubble"),		m_strBubble);		
	reg.WriteValue(_T("IsBubbleDraw"),	m_bBubbleDraw);		
	reg.WriteValue(_T("SymType"),		m_nSymType);			
	reg.WriteValue(_T("SymPos"),		m_nSymPos);			
	//reg.WriteValue("LevelPos",		m_nLevelPos);		
	reg.WriteValue(_T("SymTextStyle"),	m_strSymTextStyle);	
	reg.WriteValue(_T("SymTextHeight"),	m_dSymTextHeight);	
	reg.WriteValue(_T("GLPos"),			m_dGlPos);			
	reg.WriteValue(_T("DimLeft"),		m_bDimLeft);			
	reg.WriteValue(_T("DimRight"),		m_bDimRight);			
	reg.WriteValue(_T("DimTop"),		m_bDimTop);			
	reg.WriteValue(_T("DimBottom"),		m_bDimBottom);			
	reg.WriteValue(_T("DimStyle"),		m_strDimStyle);		
	reg.WriteValue(_T("BubDia"),		m_dBubDia);			
	reg.WriteValue(_T("BubLen"),		m_dBubLen);		
	reg.WriteValue(_T("TextHeight"),	m_dBubTextHeight);	
	reg.WriteValue(_T("BubType"),		m_nBubType); 			
	reg.WriteValue(_T("CenLayer"),		m_strCenLayer);     
	reg.WriteValue(_T("SymLayer"),		m_strSymLayer);       
	reg.WriteValue(_T("TxtLayer"),		m_strTxtLayer);       
	reg.WriteValue(_T("DimLayer"),		m_strDimLayer);       		
	reg.WriteValue(_T("CenColor"),		m_nCenColor);     
	reg.WriteValue(_T("SymColor"),		m_nSymColor);       
	reg.WriteValue(_T("TxtColor"),		m_nTxtColor);       
	reg.WriteValue(_T("DimColor"),		m_nDimColor);       

}


void CpGridElevDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpGridElevDlg)
	DDX_Text(pDX,IDC_DSE_UDATA,			m_strUpperLevel);
	DDX_Text(pDX,IDC_DSE_BDATA,			m_strBottomLevel);
	DDX_Text(pDX,IDC_DSE_BUBBLE,		m_strBubble);
	DDX_Text(pDX,IDC_DSE_SYM_THEIGHT,	m_dSymTextHeight);
	DDX_Text(pDX,IDC_DSE_GL_POS,		m_dGlPos);
	DDX_Text(pDX,IDC_DSE_BUB_DIA,		m_dBubDia);
	DDX_Text(pDX,IDC_DSE_BUB_LEN,		m_dBubLen);
	DDX_Text(pDX,IDC_DSE_BUB_THEIGHT,	m_dBubTextHeight);
	DDX_Check(pDX,IDC_DSE_BUB_DRAW,		m_bBubbleDraw);
	DDX_Check(pDX,IDC_DSE_DIM_LEFT,		m_bDimLeft);
	DDX_Check(pDX,IDC_DSE_DIM_RIGHT,	m_bDimRight);
	DDX_Check(pDX,IDC_DSE_DIM_TOP,		m_bDimTop);
	DDX_Check(pDX,IDC_DSE_DIM_BOTTOM,	m_bDimBottom);
	DDX_Control(pDX, IDC_DSE_CEN_LAYER,	 m_cbCenLayer);
	DDX_Control(pDX, IDC_DSE_SYM_LAYER,	 m_cbSymLayer);
	DDX_Control(pDX, IDC_DSE_TXT_LAYER,	 m_cbTxtLayer);
	DDX_Control(pDX, IDC_DSE_DIM_LAYER,	 m_cbDimLayer);
	DDX_Control(pDX, IDC_DSE_CEN_COLOR,	 m_bcCenColor);
	DDX_Control(pDX, IDC_DSE_SYM_COLOR,  m_bcSymColor);
	DDX_Control(pDX, IDC_DSE_TXT_COLOR,  m_bcTxtColor);
	DDX_Control(pDX, IDC_DSE_DIM_COLOR,  m_bcDimColor);

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CpGridElevDlg, CDialog)
	//{{AFX_MSG_MAP(CpGridElevDlg)
	ON_CBN_SELCHANGE(IDC_DSE_SYM_TYPE,	OnSelchangeSymbolType)
	ON_CBN_SELCHANGE(IDC_DSE_SYM_POS,	OnSelchangeSymbolPos)
//	ON_CBN_SELCHANGE(IDC_DSE_LEVEL_POS, OnSelchangeLevelPos)
	ON_CBN_SELCHANGE(IDC_DSE_SYM_TSTYLE,OnSelchangeSymbolTextStyle)
	ON_CBN_SELCHANGE(IDC_DSE_DIM_STYLE, OnSelchangeDimStyle)
	ON_CBN_SELCHANGE(IDC_DSE_BUB_TYPE,	OnSelchangeBubbleType)
	ON_EN_KILLFOCUS(IDC_DSE_UDATA,		OnKillfocusUpperLevel)
	ON_EN_KILLFOCUS(IDC_DSE_BDATA,		OnKillfocusBottomLevel)
	ON_BN_CLICKED(IDC_DSE_CEN_COLOR,	OnButtonCenColor)
	ON_BN_CLICKED(IDC_DSE_SYM_COLOR,	OnButtonSymColor)
	ON_BN_CLICKED(IDC_DSE_TXT_COLOR,	OnButtonTxtColor)
	ON_BN_CLICKED(IDC_DSE_DIM_COLOR,	OnButtonDimColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpGridElevDlg message handlers



BOOL CpGridElevDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnType.SubclassDlgItem(IDC_DSE_SYM_IMAGE,this);

	dlgSetTextStyleList(this,IDC_DSE_SYM_TSTYLE,  m_strSymTextStyle);	
	dlgSetDimStyleList(this, IDC_DSE_DIM_STYLE,   m_strDimStyle);

	dlgComboSetCurSel(this,IDC_DSE_SYM_TYPE,	m_nSymType);
	dlgComboSetCurSel(this,IDC_DSE_SYM_POS,		m_nSymPos);
	//dlgComboSetCurSel(this,IDC_DSE_LEVEL_POS,	m_nLevelPos);	
	dlgComboSetCurSel(this,IDC_DSE_BUB_TYPE,	m_nBubType);
	
	SetSumData(IDC_DSE_SUM1,m_strUpperLevel,m_strBottomLevel);
	SetSumData(IDC_DSE_SUM2,m_strBubble,_T(""));	
	
	InitSymType();

	m_cbCenLayer.Init(m_strCenLayer);
	m_cbSymLayer.Init(m_strSymLayer);
	m_cbTxtLayer.Init(m_strTxtLayer);
	m_cbDimLayer.Init(m_strDimLayer);

	SetColor(m_cbCenLayer,m_bcCenColor,m_nCenColor);
	SetColor(m_cbSymLayer,m_bcSymColor,m_nSymColor);
	SetColor(m_cbTxtLayer,m_bcTxtColor,m_nTxtColor);
	SetColor(m_cbDimLayer,m_bcDimColor,m_nDimColor);


	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CpGridElevDlg::InitSymType()
{
	CString strTemp;
	
	//strTemp.Format("%s\\cp10(dodtype%d)",m_strSlidePath,m_nType+1);	
	strTemp.Format(_T("%s(*dsesym%d*)"),acpxLocation(7) + _T("\\cpx"),m_nSymType+1);	
	m_btnType.SetSlide(strTemp);	
	m_btnType.Invalidate();
}


void CpGridElevDlg::SetSumData(int nId,CString strTemp1,CString strTemp2)
{
	int sum;

	sum=CalSum(strTemp1);
	if(strTemp2!=_T("")){	
		sum+=CalSum(strTemp2);
	}

	CString szSum;
	szSum.Format(_T("%d"),sum);	
	dlgSetWindowText(this,nId,szSum);
}

int CpGridElevDlg::CalSum(CString strTemp)
{
	CTokenizer tok(strTemp, _T(","));
	CString cs;
	int sum=0;

	while(tok.Next(cs)){
		sum+=CalOneSum(cs);
	}

	return sum;
}

int CpGridElevDlg::CalOneSum(CString strTemp)
{
	int  sum=0;
	CTokenizer tok(strTemp, _T("*"));
	CString cs1,cs2;

	tok.Next(cs1);
	tok.Next(cs2);
	
	if(cs2.GetLength()>0){
		sum=_ttoi((LPCTSTR)cs1)*_ttoi((LPCTSTR)cs2);		
	}
	else{
		sum=_ttoi((LPCTSTR)cs1);	
	}

	return sum;
}

void CpGridElevDlg::OnKillfocusUpperLevel() 
{
	UpdateData(TRUE);
	SetSumData(IDC_DSE_SUM1,m_strUpperLevel,m_strBottomLevel);	
}

void CpGridElevDlg::OnKillfocusBottomLevel() 
{
	UpdateData(TRUE);
	SetSumData(IDC_DSE_SUM1,m_strUpperLevel,m_strBottomLevel);	
}



void CpGridElevDlg::OnSelchangeSymbolType()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSE_SYM_TYPE);
	m_nSymType=pCombo->GetCurSel();
	InitSymType();
}

void CpGridElevDlg::OnSelchangeSymbolPos()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSE_SYM_POS);
	m_nSymPos=pCombo->GetCurSel();

}

void CpGridElevDlg::OnSelchangeLevelPos()
{
//	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSE_LEVEL_POS);
//	m_nLevelPos=pCombo->GetCurSel();
}

void CpGridElevDlg::OnSelchangeSymbolTextStyle()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSE_SYM_TSTYLE);
	int curSel=pCombo->GetCurSel();
	pCombo->GetLBText(curSel,m_strSymTextStyle);	
}


void CpGridElevDlg::OnSelchangeDimStyle()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSE_DIM_STYLE);
	int curSel=pCombo->GetCurSel();
	pCombo->GetLBText(curSel,m_strDimStyle);	
}

void CpGridElevDlg::OnSelchangeBubbleType()
{
	CComboBox* pCombo=(CComboBox*)GetDlgItem(IDC_DSE_BUB_TYPE);
	m_nBubType=pCombo->GetCurSel();
}

void CpGridElevDlg::OnOK() 
{
	// TODO: Add your control notification handler code here
	CDialog::OnOK();

	UpdateData(TRUE);

	RegWrite();	
}

void CpGridElevDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


LRESULT CpGridElevDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor;

	if ((UINT)wParam == IDC_DSE_CEN_LAYER) {
		nLayerColor = m_cbCenLayer.GetSelLayerColor();		
		m_strCenLayer = m_cbCenLayer.GetName();
		if(m_nCenColor==256){
			m_bcCenColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcCenColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_DSE_SYM_LAYER) {
		nLayerColor = m_cbSymLayer.GetSelLayerColor();		
		m_strSymLayer = m_cbSymLayer.GetName();
		if(m_nSymColor==256){
			m_bcSymColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcSymColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_DSE_TXT_LAYER) {
		nLayerColor = m_cbTxtLayer.GetSelLayerColor();		
		m_strTxtLayer = m_cbTxtLayer.GetName();
		if(m_nTxtColor==256){
			m_bcTxtColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcTxtColor.SetWindowText(_T("ByLayer"));
		}	
	}
	if ((UINT)wParam == IDC_DSE_DIM_LAYER) {
		nLayerColor = m_cbDimLayer.GetSelLayerColor();		
		m_strDimLayer = m_cbDimLayer.GetName();
		if(m_nDimColor==256){
			m_bcDimColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcDimColor.SetWindowText(_T("ByLayer"));
		}	
	}

	return 1L;
}

void CpGridElevDlg::OnButtonCenColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nCenColor;
	int nLayerColor = m_cbCenLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nCenColor = color;
	SetColor(m_cbCenLayer,m_bcCenColor,m_nCenColor);	
}

void CpGridElevDlg::OnButtonSymColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nSymColor;
	int nLayerColor = m_cbSymLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nSymColor = color;
	SetColor(m_cbSymLayer,m_bcSymColor,m_nSymColor);	
}

void CpGridElevDlg::OnButtonTxtColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nTxtColor;
	int nLayerColor = m_cbTxtLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nTxtColor = color;
	SetColor(m_cbTxtLayer,m_bcTxtColor,m_nTxtColor);	
}


void CpGridElevDlg::OnButtonDimColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nDimColor;
	int nLayerColor = m_cbDimLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nDimColor = color;
	SetColor(m_cbDimLayer,m_bcDimColor,m_nDimColor);	
}

void CpGridElevDlg::GetGridInfo(CpGridElevData& gridData)
{
	gridData.m_strUpperLevel	= m_strUpperLevel;	
	gridData.m_strBottomLevel	= m_strBottomLevel;	
	gridData.m_strBubble		= m_strBubble;		
	gridData.m_bBubbleDraw		= m_bBubbleDraw;		
	gridData.m_nSymType			= m_nSymType;			
	gridData.m_nSymPos			= m_nSymPos;			
//	gridData.m_nLevelPos		= m_nLevelPos;		
	gridData.m_strSymTextStyle	= m_strSymTextStyle;	
	gridData.m_dSymTextHeight	= m_dSymTextHeight;	
	gridData.m_dGlPos			= m_dGlPos;			
	gridData.m_bDimLeft			= m_bDimLeft;			
	gridData.m_bDimRight		= m_bDimRight;			
	gridData.m_bDimTop			= m_bDimTop;			
	gridData.m_bDimBottom		= m_bDimBottom;			
	gridData.m_strDimStyle		= m_strDimStyle;		
	gridData.m_dBubDia			= m_dBubDia;			
	gridData.m_dBubLen			= m_dBubLen;			
	gridData.m_dBubTextHeight	= m_dBubTextHeight;	
	gridData.m_nBubType			= m_nBubType;			
	gridData.m_strCenLayer		= m_strCenLayer;		
	gridData.m_strSymLayer		= m_strSymLayer;		
	gridData.m_strTxtLayer		= m_strTxtLayer;		
	gridData.m_strDimLayer		= m_strDimLayer;		
	gridData.m_nCenColor		= m_nCenColor;		
	gridData.m_nSymColor		= m_nSymColor;		
	gridData.m_nTxtColor		= m_nTxtColor;		
	gridData.m_nDimColor		= m_nDimColor;		
}
