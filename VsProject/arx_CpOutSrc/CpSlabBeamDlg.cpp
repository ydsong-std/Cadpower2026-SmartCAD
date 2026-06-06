// CpSlabBeamDlg.cpp : implementation file
//

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "CpSlabBeamDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CpSlabBeamDlg dialog


CpSlabBeamDlg::CpSlabBeamDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CpSlabBeamDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CpSlabBeamDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_strRegPath=acpxProductKey()+_T("\\SlabBeam");	
	RegRead();

	xacCreateLayer(m_szLayer,2);
}

CpSlabBeamDlg::~CpSlabBeamDlg()
{
}

void CpSlabBeamDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("SlabThick"),		m_nSlabThick);		
		reg.ReadValue(_T("SlabPos"),		m_nSlabPos);	
		reg.ReadValue(_T("OutBeamThick"),	m_nOBeamThick);	
		reg.ReadValue(_T("OutBeamHeight"),	m_nOBeamHeight);		
		reg.ReadValue(_T("OutBeamOffset"),	m_nOBeamOffset);	
		reg.ReadValue(_T("IsCenBeam"),		m_bCBeam);		
		reg.ReadValue(_T("CenBeamThick"),	m_nCBeamThick);	
		reg.ReadValue(_T("CenBeamHeight"),	m_nCBeamHeight);		
		reg.ReadValue(_T("CenBeamOffset"),	m_nCBeamOffset);
		reg.ReadValue(_T("InBeamThick"),	m_nIBeamThick);
		reg.ReadValue(_T("InBeamHeight"),	m_nIBeamHeight);
		reg.ReadValue(_T("InBeamOffset"),	m_nIBeamOffset);
		reg.ReadValue(_T("SlabLayer"),		m_szLayer);		
		reg.ReadValue(_T("SlabColor"),		m_nColor);		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		SetSlabThick(150);
		SetSlabPos(0);
		SetOBeamThick(300);
		SetOBeamHeight(600);
		SetOBeamOffset(150);
		SetIsCBeam(FALSE);
		SetCBeamThick(300);
		SetCBeamHeight(600);
		SetCBeamOffset(150);
		SetIBeamThick(300);
		SetIBeamHeight(600);
		SetIBeamOffset(150);
		
		SetColor(BYLAYER);

		m_szLayer=CpGetDefaultLayer(_T("C02"));	
		if(m_szLayer.GetLength()==0){
			m_szLayer=_T("COL");	
		}

		RegWrite();
	}
}


void CpSlabBeamDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("SlabThick"),		m_nSlabThick);	
	reg.WriteValue(_T("SlabPos"),		m_nSlabPos);	
	reg.WriteValue(_T("OutBeamThick"),	m_nOBeamThick);	
	reg.WriteValue(_T("OutBeamHeight"),	m_nOBeamHeight);	
	reg.WriteValue(_T("OutBeamOffset"),	m_nOBeamOffset);	
	reg.WriteValue(_T("IsCenBeam"),		m_bCBeam);		
	reg.WriteValue(_T("CenBeamThick"),	m_nCBeamThick);	
	reg.WriteValue(_T("CenBeamHeight"),	m_nCBeamHeight);		
	reg.WriteValue(_T("CenBeamOffset"),	m_nCBeamOffset);
	reg.WriteValue(_T("InBeamThick"),	m_nIBeamThick);	
	reg.WriteValue(_T("InBeamHeight"),	m_nIBeamHeight);
	reg.WriteValue(_T("InBeamOffset"),	m_nIBeamOffset);
	reg.WriteValue(_T("SlabLayer"),		m_szLayer);		
	reg.WriteValue(_T("SlabColor"),		m_nColor);		
}

void CpSlabBeamDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CpSlabBeamDlg)
	DDX_Text(pDX,IDC_SLB_SLAB_THICK,	m_nSlabThick);
	DDX_Text(pDX,IDC_SLB_SLAB_POS,		m_nSlabPos);
	DDX_Text(pDX,IDC_SLB_OBEAM_THICK,	m_nOBeamThick);
	DDX_Text(pDX,IDC_SLB_OBEAM_HEIGHT,	m_nOBeamHeight);
	DDX_Text(pDX,IDC_SLB_OBEAM_OFFSET,	m_nOBeamOffset);
	DDX_Check(pDX,IDC_SLB_CBEAM_EXIST,  m_bCBeam);
	DDX_Text(pDX,IDC_SLB_CBEAM_THICK,	m_nCBeamThick);
	DDX_Text(pDX,IDC_SLB_CBEAM_HEIGHT,	m_nCBeamHeight);
	DDX_Text(pDX,IDC_SLB_CBEAM_OFFSET,	m_nCBeamOffset);
	DDX_Text(pDX,IDC_SLB_IBEAM_THICK,	m_nIBeamThick);
	DDX_Text(pDX,IDC_SLB_IBEAM_HEIGHT,	m_nIBeamHeight);
	DDX_Text(pDX,IDC_SLB_IBEAM_OFFSET,	m_nIBeamOffset);
	DDX_Control(pDX, IDC_SLB_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_SLB_COLOR, m_bcColor);

	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CpSlabBeamDlg, CDialog)
	//{{AFX_MSG_MAP(CpSlabBeamDlg)
	ON_BN_CLICKED(IDC_SLB_CBEAM_EXIST, OnSlbCbeamExist)
	ON_BN_CLICKED(IDC_SLB_COLOR, OnButtonColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CpSlabBeamDlg message handlers



BOOL CpSlabBeamDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	m_btnType.SubclassDlgItem(IDC_SLB_IMAGE,this);

	InitImage();
	ResetCenBeamData();

	m_cbLayer.Init(m_szLayer);
	SetColor(m_cbLayer,m_bcColor,m_nColor);
	
	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CpSlabBeamDlg::InitImage()
{
	CString szTemp;

	if (!GetIsCBeam())
		szTemp.Format(_T("%s(*SLBTYPE1*)"),acpxLocation(7) + _T("\\cpx"));	
	else 
		szTemp.Format(_T("%s(*SLBTYPE2*)"),acpxLocation(7) + _T("\\cpx"));	
	
	m_btnType.SetSlide(szTemp);	
	m_btnType.Invalidate();	

	return TRUE;
}

void CpSlabBeamDlg::ResetCenBeamData()
{
	dlgEnableWindow(this,IDC_SLB_CBEAM_THICK,  m_bCBeam);
	dlgEnableWindow(this,IDC_SLB_CBEAM_HEIGHT, m_bCBeam);	
	dlgEnableWindow(this,IDC_SLB_CBEAM_OFFSET, m_bCBeam);	
}

void CpSlabBeamDlg::OnSlbCbeamExist() 
{
	UpdateData(TRUE);	
	
	InitImage();
	ResetCenBeamData();
	
}


void CpSlabBeamDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


LRESULT CpSlabBeamDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_SLB_LAYER) {
		m_szLayer = m_cbLayer.GetName();
		
		if(m_nColor==256){
			m_bcColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcColor.SetWindowText(_T("ByLayer"));
		}
	}

	return 1L;
}

void CpSlabBeamDlg::OnButtonColor() 
{
	// TODO: Add your control notification handler code here
	int color = m_nColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nColor = color;
	SetColor(m_cbLayer,m_bcColor,m_nColor);	
}

void CpSlabBeamDlg::OnOK() 
{
	// TODO: Add extra validation here	
	CDialog::OnOK();

	UpdateData(TRUE);

	RegWrite();
}
	
