// CHatchTypeDlg.cpp : implementation file
//

#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include "CpHatchTypeDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHatchTypeDlg dialog


CHatchTypeDlg::CHatchTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHatchTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHatchTypeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	
	m_strRegPath=acpxProductKey()+_T("\\WallHatchDraw"); 
	RegRead();	
}

CHatchTypeDlg::~CHatchTypeDlg()
{
}


void CHatchTypeDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(gcpHKEY, m_strRegPath)){
		reg.Open(gcpHKEY,m_strRegPath);		
		reg.ReadValue(_T("HatchType"),	m_strHatchName); 
		
		if(m_strHatchName.GetLength()>0){
			reg.ReadValue(_T("HatchLayer"),	m_szLayer); 
			reg.ReadValue(_T("HatchColor"),	m_nColor); 
			reg.ReadValue(_T("HatchScale"),	m_dScale); 
		}
		else{
			m_strHatchName=_T("ANSI31"); 
			m_szLayer=_T("HAT"); 
			m_nColor=256;				
			m_dScale=1.0;		
		}
		
	}
	else{
		reg.CreateKey(gcpHKEY, m_strRegPath);

		m_strHatchName=_T("ANSI31"); 
		m_szLayer=_T("HAT"); 
		m_nColor=256;		
		m_dScale=1.0;


		RegWrite();
	}
}


void CHatchTypeDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(gcpHKEY,m_strRegPath);
	reg.WriteValue(_T("HatchType"),	m_strHatchName); 
	reg.WriteValue(_T("HatchLayer"),	m_szLayer); 
	reg.WriteValue(_T("HatchColor"),	m_nColor);	 
	reg.WriteValue(_T("HatchScale"),	m_nColor); 
	
}

void CHatchTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHatchTypeDlg)
	DDX_Control(pDX,IDC_WHD_HLIST2,m_hlistCtrl);
	DDX_Control(pDX, IDC_WHD_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_WHD_COLOR, m_bcColor);
	DDX_Text(pDX,IDC_WHD_HSCALE,m_dScale);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CHatchTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CHatchTypeDlg)
	ON_LBN_SELCHANGE(IDC_WHD_HLIST2, OnSelchangeWhdHlist2)
	ON_BN_CLICKED(IDC_WHD_COLOR,  OnButtonColor)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOLAYER_SELCHANGE, OnLayerSelChanged)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHatchTypeDlg message handlers



BOOL CHatchTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.


	m_hImage.SubclassDlgItem(IDC_WHD_HIMAGE2,this);

	InitHatchPattern();
	
	m_cbLayer.Init(m_szLayer);
	SetColor(m_cbLayer,m_bcColor,m_nColor);

	UpdateData(FALSE);	
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}



void CHatchTypeDlg::InitHatchPattern()
{
	POSITION pos;		

	m_hlistCtrl.AddString(_T("$단열재1")); 
	m_hlistCtrl.AddString(_T("$단열재2")); 
	m_hlistCtrl.AddString(_T("$VOID")); 
	
	pos=m_hpatList.GetHeadPosition();
	
	while(pos){
		CString strTemp=(CString)m_hpatList.GetNext(pos);
		if(m_hlistCtrl.FindString(0,strTemp)<0){
			//strTemp.MakeUpper();
			m_hlistCtrl.AddString(strTemp);		
		}
	}

	if(m_strHatchName.GetLength()>0){
		int index=m_hlistCtrl.FindString(0,m_strHatchName);
		if(index>=0){
			m_hlistCtrl.SetCurSel(index);
			InitImage(m_strHatchName);
		}
		
	}

}

void CHatchTypeDlg::InitImage(CString strName)
{
	CString szTemp;	
	
	if(strName.CompareNoCase(_T("$단열재1"))==0){ 
		szTemp.Format(_T("%s\\CADP2(*INS0*)"),acpxLocation(7));	 

		dlgShowWindow(this,IDC_WHD_HSCALE,FALSE);
		dlgShowWindow(this,IDC_WHD_HSTEXT,FALSE);
	
	}else if(strName.CompareNoCase(_T("$단열재2"))==0){ 
		szTemp.Format(_T("%s\\CADP2(*INS2*)"),acpxLocation(7));	 

		dlgShowWindow(this,IDC_WHD_HSCALE,FALSE);
		dlgShowWindow(this,IDC_WHD_HSTEXT,FALSE);
		
	}else if(strName.CompareNoCase(_T("$VOID"))==0){ 
		szTemp=_T(""); 
		dlgShowWindow(this,IDC_WHD_HSCALE,FALSE);
		dlgShowWindow(this,IDC_WHD_HSTEXT,FALSE);
	}
	else{
		dlgShowWindow(this,IDC_WHD_HSCALE,TRUE);
		dlgShowWindow(this,IDC_WHD_HSTEXT,TRUE);

		szTemp.Format(_T("%s\\ACAD(*%s*)"),acpxLocation(),strName);	 
	}
	
	m_hImage.SetSlide(szTemp);	
	m_hImage.Invalidate();		

}



void CHatchTypeDlg::OnOK() 
{
	UpdateData(TRUE);
	
	RegWrite();

	CDialog::OnOK();
}
	

void CHatchTypeDlg::OnSelchangeWhdHlist2() 
{
	UpdateData(TRUE);	
	
	int curSel=m_hlistCtrl.GetCurSel();

	CString strText;
	m_hlistCtrl.GetText(curSel,strText);	
	
	m_strHatchName=strText;
	InitImage(strText);	
}

void CHatchTypeDlg::SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor)
{
	int nLayerColor = cbLayer.GetSelLayerColor();

	bcColor.SetWindowText(AcadColorText(nColor, TRUE));

	if (nColor == 0) bcColor.SetBkColor(AcadRgb(0));
	else if (nColor == 256) bcColor.SetBkColor(AcadRgb(nLayerColor));
	else bcColor.SetBkColor(AcadRgb(nColor));
}


void CHatchTypeDlg::OnButtonColor()
{
	int color = m_nColor;
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if (!acedSetColorDialog(color, true, nLayerColor)) return;

	m_nColor = color;
	SetColor(m_cbLayer,m_bcColor,m_nColor);	
}

LRESULT CHatchTypeDlg::OnLayerSelChanged(WPARAM wParam, LPARAM lParam)
{	
	int nLayerColor = m_cbLayer.GetSelLayerColor();

	if ((UINT)wParam == IDC_WHD_LAYER) {
		m_szLayer = m_cbLayer.GetName();

		if(m_nColor==256){
			m_bcColor.SetBkColor(AcadRgb(nLayerColor));
			m_bcColor.SetWindowText(_T("ByLayer"));
		}		
	}

	return 1L;
}