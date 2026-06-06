// CpCeilFrameDlg.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpCeilFrameDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpCeilFrameDlg dialog


CpCeilFrameDlg::CpCeilFrameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpCeilFrameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpCeilFrameDlg)
	m_nType = 0;
	m_nBanPos = 0;
	m_nDalPos = 0;
	//}}AFX_DATA_INIT
	m_strRegPath=acpxProductKey()+_T("\\CeilFrame");	
	RegRead();	

	xacCreateLayer(m_strLayer,7);
	
}

CpCeilFrameDlg::~CpCeilFrameDlg()
{
}


void CpCeilFrameDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;	

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("Type"),		m_nType); 	
		reg.ReadValue(_T("DalDist"),	m_nDalDist); 	
		reg.ReadValue(_T("DalOffset"),	m_nDalOffset); 
		reg.ReadValue(_T("DalThick"),	m_nDalThick); 	
		reg.ReadValue(_T("DalPos"),		m_nDalPos); 	
		reg.ReadValue(_T("DalSize"),	m_nDalSize); 	
		reg.ReadValue(_T("CurLeft"),	m_bCurLeft); 	
		reg.ReadValue(_T("CurRight"),	m_bCurRight); 
		reg.ReadValue(_T("CurHor"),		m_nCurHor);	 
		reg.ReadValue(_T("CurVer"),		m_nCurVer);	 
		reg.ReadValue(_T("IsCurThick"),	m_bCurThick); 	
		reg.ReadValue(_T("CurThick"),	m_nCurThick); 	
		reg.ReadValue(_T("BanPos"),		m_nBanPos); 	
		reg.ReadValue(_T("BanSize1"),	m_nBanSize1); 
		reg.ReadValue(_T("BanSize2"),	m_nBanSize2); 
		reg.ReadValue(_T("FinThick"),	m_nFinThick); 
		reg.ReadValue(_T("Layer"),		m_strLayer);  		
		reg.ReadValue(_T("Color"),		m_nColor); 			
		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_nType = 	0;
		m_nDalDist = 900;	
		m_nDalOffset = 900;
		m_nDalThick = 30;
		m_nDalPos = 1;	
		m_nDalSize = 50;	
		m_bCurLeft = TRUE;	
		m_bCurRight = TRUE;
		m_nCurHor = 100; 	
		m_nCurVer = 100;	
		m_bCurThick = FALSE;
		m_nCurThick = 20;
		m_nBanPos = 1;	
		m_nBanSize1 = 30;
		m_nBanSize2 = 100;
		m_nFinThick = 20;

		m_strLayer=CpGetDefaultLayer(_T("C20"));	
		if(m_strLayer.GetLength()==0){
			m_strLayer=_T("SYM");	
		}

		m_nColor=BYLAYER;

		RegWrite();
	}
	
}


void CpCeilFrameDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("Type"),		m_nType); 	
	reg.WriteValue(_T("DalDist"),	m_nDalDist); 	
	reg.WriteValue(_T("DalOffset"),	m_nDalOffset); 
	reg.WriteValue(_T("DalThick"),	m_nDalThick); 	
	reg.WriteValue(_T("DalPos"),	m_nDalPos); 	
	reg.WriteValue(_T("DalSize"),	m_nDalSize); 	
	reg.WriteValue(_T("CurLeft"),	m_bCurLeft); 	
	reg.WriteValue(_T("CurRight"),	m_bCurRight); 
	reg.WriteValue(_T("CurHor"),	m_nCurHor); 	
	reg.WriteValue(_T("CurVer"),	m_nCurVer); 	
	reg.WriteValue(_T("IsCurThick"),m_bCurThick); 	
	reg.WriteValue(_T("CurThick"),	m_nCurThick); 	
	reg.WriteValue(_T("BanPos"),	m_nBanPos); 	
	reg.WriteValue(_T("BanSize1"),	m_nBanSize1); 
	reg.WriteValue(_T("BanSize2"),	m_nBanSize2); 
	reg.WriteValue(_T("FinThick"),	m_nFinThick); 
	reg.WriteValue(_T("Layer"),		m_strLayer);  		
	reg.WriteValue(_T("Color"),		m_nColor); 			

}

void CpCeilFrameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpCeilFrameDlg)
	DDX_Text(pDX,IDC_CFD_DAL_DIST,		m_nDalDist);
	DDX_Text(pDX,IDC_CFD_DAL_OFFSET,	m_nDalOffset);
	DDX_Text(pDX,IDC_CFD_DAL_THICK,		m_nDalThick);
	DDX_Text(pDX,IDC_CFD_DAL_SIZE,		m_nDalSize);
	DDX_Text(pDX,IDC_CFD_CUR_HOR,		m_nCurHor);
	DDX_Text(pDX,IDC_CFD_CUR_VER,		m_nCurVer);
	DDX_Text(pDX,IDC_CFD_CUR_THICK,		m_nCurThick);
	DDX_Text(pDX,IDC_CFD_BAN_SIZE1,		m_nBanSize1);
	DDX_Text(pDX,IDC_CFD_BAN_SIZE2,		m_nBanSize2);
	DDX_Text(pDX,IDC_CFD_FIN_THICK,		m_nFinThick);
	DDX_Check(pDX,IDC_CFD_CUR_LEFT,		m_bCurLeft);
	DDX_Check(pDX,IDC_CFD_CUR_RIGHT,	m_bCurRight);
	DDX_Check(pDX,IDC_CFD_CUR_IS_THICK,	m_bCurThick);
	DDX_Control(pDX, IDC_CFD_LAYER,		m_cbLayer);
	DDX_Control(pDX, IDC_CFD_COLOR,		m_bcColor);	
	DDX_Radio(pDX, IDC_CFD_WOOD, m_nType);
	DDX_Radio(pDX, IDC_CFD_BAN_LEFT, m_nBanPos);
	DDX_Radio(pDX, IDC_CFD_DAL_LEFT, m_nDalPos);
	//}}AFX_DATA_MAP
//-- by iknow... 2004.01.28 --//
//	대화상자 클래스를 프로젝트에서 인식하도록 수정.
//	DoDataExchange 에서.. DDX_Radio 항목 추가.
}


BEGIN_MESSAGE_MAP(CpCeilFrameDlg, CDialog)
	//{{AFX_MSG_MAP(CpCeilFrameDlg)
	ON_BN_CLICKED(IDC_CFD_COLOR, OnButtonColor)		
	ON_BN_CLICKED(IDC_CFD_CUR_IS_THICK, OnButtonCurThick)	
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
//-- by iknow... 2004.01.28 --//	라디오 버튼 오작동으로 수정..
	ON_BN_CLICKED(IDC_CFD_WOOD, OnRadioClicked)
	ON_BN_CLICKED(IDC_CFD_BAN_LEFT, OnRadioClicked)
	ON_BN_CLICKED(IDC_CFD_DAL_LEFT, OnRadioClicked)
	ON_BN_CLICKED(IDC_CFD_STEEL, OnRadioClicked)
	ON_BN_CLICKED(IDC_CFD_BAN_RIGHT, OnRadioClicked)
	ON_BN_CLICKED(IDC_CFD_DAL_RIGHT, OnRadioClicked)
//	ON_CONTROL_RANGE(BN_CLICKED,IDC_CFD_WOOD,IDC_CFD_STEEL,OnChangeType)
//	ON_CONTROL_RANGE(BN_CLICKED,IDC_CFD_DAL_LEFT,IDC_CFD_DAL_RIGHT,OnChangeDalPos)
//	ON_CONTROL_RANGE(BN_CLICKED,IDC_CFD_BAN_LEFT,IDC_CFD_BAN_RIGHT,OnChangeBanPos)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpCeilFrameDlg message handlers



BOOL CpCeilFrameDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_btnType.SubclassDlgItem(IDC_CFD_IMAGE,this);

	CheckRadioButton(IDC_CFD_WOOD, IDC_CFD_STEEL, IDC_CFD_WOOD+m_nType);	
	CheckRadioButton(IDC_CFD_DAL_LEFT, IDC_CFD_DAL_RIGHT, IDC_CFD_DAL_LEFT+m_nDalPos);	
	CheckRadioButton(IDC_CFD_BAN_LEFT, IDC_CFD_BAN_RIGHT, IDC_CFD_BAN_LEFT+m_nBanPos);	

	InitImage();
	ResetTypeMode();

	dlgEnableWindow(this,IDC_CFD_CUR_THICK,m_bCurThick);
	
	m_cbLayer.Init(m_strLayer);	
	SetColor(m_cbLayer,m_bcColor,m_nColor);

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CpCeilFrameDlg::InitImage()
{
#ifdef _DEBUG
	return;	//-- by iknow... 2004.01.28 --//	디버깅시 슬라이이드 표시 안함.
#endif//_DEBUG

	CString szTemp;
	szTemp.Format(_T("%s(*cfdtype%d*)"),acpxLocation(7) + _T("\\cpx"),m_nType+1); 		
	m_btnType.SetSlide(szTemp);	
	m_btnType.Invalidate();		
}


void CpCeilFrameDlg::ResetTypeMode()
{
	switch(m_nType){
	case 0: dlgEnableWindow(this,IDC_CFD_DAL_THICK,TRUE);
			dlgEnableWindow(this,IDC_CFD_DAL_LEFT,TRUE);
			dlgEnableWindow(this,IDC_CFD_DAL_RIGHT,TRUE);
			dlgEnableWindow(this,IDC_CFD_DAL_SIZE,TRUE);
			dlgEnableWindow(this,IDC_CFD_BAN_LEFT,TRUE);
			dlgEnableWindow(this,IDC_CFD_BAN_RIGHT,TRUE);
			dlgEnableWindow(this,IDC_CFD_BAN_SIZE2,FALSE);
			break;
	case 1: dlgEnableWindow(this,IDC_CFD_DAL_THICK,FALSE);
			dlgEnableWindow(this,IDC_CFD_DAL_LEFT,FALSE);
			dlgEnableWindow(this,IDC_CFD_DAL_RIGHT,FALSE);
			dlgEnableWindow(this,IDC_CFD_DAL_SIZE,FALSE);
			dlgEnableWindow(this,IDC_CFD_BAN_LEFT,FALSE);
			dlgEnableWindow(this,IDC_CFD_BAN_RIGHT,FALSE);
			dlgEnableWindow(this,IDC_CFD_BAN_SIZE2,TRUE);
			break;
	}
}

//void CpCeilFrameDlg::OnChangeType(UINT nID)
//{
//	m_nType=nID-IDC_CFD_WOOD;
//	InitImage();	
//	ResetTypeMode();
//}
//
//void CpCeilFrameDlg::OnChangeDalPos(UINT nID)
//{
//	m_nDalPos=nID-IDC_CFD_DAL_LEFT;
//}
//
//void CpCeilFrameDlg::OnChangeBanPos(UINT nID)
//{
//	m_nBanPos=nID-IDC_CFD_BAN_LEFT;
//}

void CpCeilFrameDlg::OnButtonColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nColor = color;
	SetColor(m_cbLayer,m_bcColor,m_nColor);	
}

void CpCeilFrameDlg::OnButtonCurThick()
{
	UpdateData(TRUE);

	dlgEnableWindow(this,IDC_CFD_CUR_THICK,m_bCurThick);
}

LRESULT CpCeilFrameDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor;

	if ((UINT)wParam == IDC_CFD_LAYER) {
		nLayerColor = m_cbLayer.GetSelLayerColor();	
		m_strLayer = m_cbLayer.GetName();		
		
		if(m_nColor==256){
			m_bcColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcColor.SetWindowText(_T("ByLayer"));
		}	
	}

	return 1L;
}

void CpCeilFrameDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


	

void CpCeilFrameDlg::GetCeilFrameInfo(CpCeilFrameData& ceilData)
{
	ceilData.m_nType = 		m_nType;		
	ceilData.m_nDalDist = 	m_nDalDist;			
	ceilData.m_nDalOffset = m_nDalOffset;		
	ceilData.m_nDalThick = 	m_nDalThick;	
	ceilData.m_nDalPos = 	m_nDalPos;			
	ceilData.m_nDalSize = 	m_nDalSize;			
	ceilData.m_bCurLeft = 	m_bCurLeft;			
	ceilData.m_bCurRight =  m_bCurRight;       
	ceilData.m_nCurHor = 	m_nCurHor;			
	ceilData.m_nCurVer = 	m_nCurVer;			
	ceilData.m_bCurThick = 	m_bCurThick;	
	ceilData.m_nCurThick = 	m_nCurThick;	
	ceilData.m_nBanPos = 	m_nBanPos;			
	ceilData.m_nBanSize1 = 	m_nBanSize1;	
	ceilData.m_nBanSize2 = 	m_nBanSize2;	
	ceilData.m_nFinThick = 	m_nFinThick;	
	ceilData.m_strLayer =   m_strLayer;        
	ceilData.m_nColor = 	m_nColor;			
}

void CpCeilFrameDlg::OnOK() 
{
	// TODO: Add extra validation here	
	CDialog::OnOK();

	UpdateData(TRUE);

	RegWrite();
}

//-- by iknow... 2004.01.28 --//	라디오 버튼 오작동으로 수정..
void CpCeilFrameDlg::OnRadioClicked()
{
	UpdateData(TRUE);
	InitImage();	
	ResetTypeMode();
}

