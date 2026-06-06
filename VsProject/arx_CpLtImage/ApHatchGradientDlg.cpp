#include "stdafx.h"

#if !defined (_ACR15)
	#include "ApHatchGradientDlg.h"
#endif//_ACR15

#include "ApCommonVars.h"
//#include "ApRegistry.h"	//-- by iknow... 2006.6.9 --// Common의 Registry.h 로 통합..
#include "ApAcadColorDlg.h"

// CApHatchGradientDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CApHatchGradientDlg, CTabPageSSL)

CApHatchGradientDlg::CApHatchGradientDlg(CWnd* pParent /*=NULL*/)
	: CTabPageSSL(CApHatchGradientDlg::IDD, pParent)
{	
	m_strRegPath=acpxProductKey()+_T("\\ApGradientImagePage2");	
	RegRead();	
}

void CApHatchGradientDlg::RegRead()
{
	CRegistry reg;	
	CString szPath;

	if(reg.VerifyKey(HKEY_CURRENT_USER, m_strRegPath)){
		reg.Open(HKEY_CURRENT_USER,m_strRegPath);		
		reg.ReadValue(_T("ColorNumber"),  m_nColor);	
		reg.ReadValue(_T("GradientType"), m_nType);	

		int colStart,colEnd;
		reg.ReadValue(_T("FirstColor"),   colStart);	
		reg.ReadValue(_T("SecondColor"),  colEnd);	

		m_colStart=colStart;
		m_colEnd=colEnd;
		m_nOldType=m_nType;

		reg.ReadValue(_T("GradientAngle"),m_nAng);	
		reg.ReadValue(_T("HueValue"),     m_nHue);	
		reg.ReadValue(_T("IsCenter"),     m_bCenter);		


	}
	else{

		reg.CreateKey(HKEY_CURRENT_USER, m_strRegPath);

		m_nColor=0;
		m_nType = 0;
		m_colStart = RGB(0,0,255);
		m_colEnd = RGB(255,255,153);
		m_nAng = 0;
		m_nOldType=0;
		m_nHue=240;
		m_bCenter=TRUE;

		RegWrite();

	}
}

void CApHatchGradientDlg::RegWrite()
{
	CRegistry reg;

	reg.Open(HKEY_CURRENT_USER,m_strRegPath);
	reg.WriteValue(_T("ColorNumber"),  m_nColor);	
	reg.WriteValue(_T("GradientType"), m_nType);	
	reg.WriteValue(_T("FirstColor"),   (int)m_colStart);	
	reg.WriteValue(_T("SecondColor"),  (int)m_colEnd);	
	reg.WriteValue(_T("GradientAngle"),m_nAng);	
	reg.WriteValue(_T("HueValue"),     m_nHue);	
	reg.WriteValue(_T("IsCenter"),     m_bCenter);		
	
}


CApHatchGradientDlg::~CApHatchGradientDlg()
{
}

void CApHatchGradientDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX,IDC_AP_SCROLLBAR,m_ScrollBar);
	DDX_Control(pDX,IDC_AP_ECOLOR,m_btnEndColor);
	DDX_Control(pDX,IDC_AP_ANGLE,m_cbAngle);
	DDX_Check(pDX,IDC_AP_CENTER,m_bCenter);
}


BEGIN_MESSAGE_MAP(CApHatchGradientDlg, CTabPageSSL)
	ON_BN_CLICKED(IDC_AP_HATCH1, OnBnClickedApHatch1)
	ON_BN_CLICKED(IDC_AP_HATCH2, OnBnClickedApHatch2)
	ON_BN_CLICKED(IDC_AP_HATCH3, OnBnClickedApHatch3)
	ON_BN_CLICKED(IDC_AP_HATCH4, OnBnClickedApHatch4)
	ON_BN_CLICKED(IDC_AP_HATCH5, OnBnClickedApHatch5)
	ON_BN_CLICKED(IDC_AP_HATCH6, OnBnClickedApHatch6)
	ON_BN_CLICKED(IDC_AP_HATCH7, OnBnClickedApHatch7)
	ON_BN_CLICKED(IDC_AP_HATCH8, OnBnClickedApHatch8)
	ON_BN_CLICKED(IDC_AP_HATCH9, OnBnClickedApHatch9)
	ON_BN_CLICKED(IDC_AP_SCOLOR, OnBnClickedApScolor)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_AP_ONECOLOR, OnBnClickedApOnecolor)
	ON_BN_CLICKED(IDC_AP_TWOCOLOR, OnBnClickedApTwocolor)
	ON_BN_CLICKED(IDC_AP_ECOLOR, OnBnClickedApEcolor)
	ON_BN_CLICKED(IDC_AP_CENTER, OnBnClickedApCenter)
	ON_CBN_SELCHANGE(IDC_AP_ANGLE, OnCbnSelchangeApAngle)
	ON_CBN_EDITCHANGE(IDC_AP_ANGLE, OnCbnEditchangeApAngle)
END_MESSAGE_MAP()


// CApHatchGradientDlg 메시지 처리기입니다.

BOOL CApHatchGradientDlg::OnInitDialog()
{
	CTabPageSSL::OnInitDialog();

	InitType(TRUE);	
	InitGradType();
	InitColors();
	InitAngle();

	//m_colEnd=CGradientButton::ConvHLStoRGB(m_colStart,m_nHue);

	m_ScrollBar.SetScrollRange(0,240);
	m_ScrollBar.SetScrollPos(m_nHue);

	m_btnStartColor.SubclassDlgItem(IDC_AP_SCOLOR, this);
	m_btnEndColor.SubclassDlgItem(IDC_AP_ECOLOR, this);

	m_btnStartColor.SetColor(m_colStart);
	m_btnEndColor.SetColor(m_colEnd);
	
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CApHatchGradientDlg::InitAngle()
{
	m_cbAngle.AddString(_T("0"));	
	m_cbAngle.AddString(_T("15"));	
	m_cbAngle.AddString(_T("30"));	
	m_cbAngle.AddString(_T("45"));	
	m_cbAngle.AddString(_T("60"));	
	m_cbAngle.AddString(_T("75"));	
	m_cbAngle.AddString(_T("90"));	
	m_cbAngle.AddString(_T("105"));	
	m_cbAngle.AddString(_T("120"));	
	m_cbAngle.AddString(_T("135"));	
	m_cbAngle.AddString(_T("150"));	
	m_cbAngle.AddString(_T("165"));	
	m_cbAngle.AddString(_T("180"));	
	m_cbAngle.AddString(_T("195"));	
	m_cbAngle.AddString(_T("210"));	
	m_cbAngle.AddString(_T("225"));	
	m_cbAngle.AddString(_T("240"));	
	m_cbAngle.AddString(_T("255"));	
	m_cbAngle.AddString(_T("270"));	
	m_cbAngle.AddString(_T("285"));	
	m_cbAngle.AddString(_T("300"));	
	m_cbAngle.AddString(_T("315"));	
	m_cbAngle.AddString(_T("330"));	
	m_cbAngle.AddString(_T("345"));	

	CString strTemp;
	strTemp.Format(_T("%d"),m_nAng);	

	int index=m_cbAngle.FindStringExact(0,strTemp);
	
	if(index>=0) m_cbAngle.SetCurSel(index);
	else{
		//m_cbAngle.SetCurSel(0);
		m_cbAngle.SetWindowText(strTemp);
	}
	
}

void CApHatchGradientDlg::InitType(BOOL bFirst)
{	
	InitGradientButton(m_btnHatch[0],IDC_AP_HATCH1,0,bFirst);
	InitGradientButton(m_btnHatch[1],IDC_AP_HATCH2,1,bFirst);
	InitGradientButton(m_btnHatch[2],IDC_AP_HATCH3,2,bFirst);
	InitGradientButton(m_btnHatch[3],IDC_AP_HATCH4,3,bFirst);
	InitGradientButton(m_btnHatch[4],IDC_AP_HATCH5,4,bFirst);
	InitGradientButton(m_btnHatch[5],IDC_AP_HATCH6,5,bFirst);
	InitGradientButton(m_btnHatch[6],IDC_AP_HATCH7,6,bFirst);
	InitGradientButton(m_btnHatch[7],IDC_AP_HATCH8,7,bFirst);
	InitGradientButton(m_btnHatch[8],IDC_AP_HATCH9,8,bFirst);
}

void CApHatchGradientDlg::InitGradientButton(CGradientButton& button,int nId,int nType,BOOL bFirst)
{
	if(bFirst)	button.SubclassDlgItem(nId,this);

	button.SetType(nType);
	button.SetStartColor(m_colStart);
	button.SetEndColor(m_colEnd);
	button.SetAngle(XDTR(m_nAng));
	button.SetCenter(m_bCenter);
	button.SetLum(m_nHue);
	button.SetColors(m_nColor);

	if(m_nType==nType) button.SetCheck(TRUE);
	else button.SetCheck(FALSE);

	button.Redraw();		
}

void CApHatchGradientDlg::CheckButton(int nType)
{	
	m_btnHatch[m_nOldType].SetCheck(FALSE);
	m_btnHatch[m_nOldType].Redraw();
	
	m_nType=nType;
	m_btnHatch[m_nType].SetCheck(TRUE);
	m_btnHatch[m_nType].Redraw();
	
	m_nOldType=nType;
}

void CApHatchGradientDlg::InitGradType()
{
	CButton* pWnd3=(CButton*)GetDlgItem(IDC_AP_ONECOLOR);
	CButton* pWnd4=(CButton*)GetDlgItem(IDC_AP_TWOCOLOR);

	switch(m_nColor){
		case 0: //한색	
			pWnd3->SetCheck(TRUE);
			pWnd4->SetCheck(FALSE);
			break;
		case 1: // 두색			
			pWnd3->SetCheck(FALSE);
			pWnd4->SetCheck(TRUE);
			break;
	}
}

void CApHatchGradientDlg::InitColors()
{
	CWnd* pWnd=GetDlgItem(IDC_AP_ETEXT);
	CWnd* pWnd1=GetDlgItem(IDC_AP_STEXT1);
	CWnd* pWnd2=GetDlgItem(IDC_AP_STEXT2);	

	switch(m_nColor){
		case 0: //한색
			m_ScrollBar.ShowWindow(SW_SHOW);
			m_btnEndColor.ShowWindow(SW_HIDE);
			pWnd->ShowWindow(SW_HIDE);
			pWnd1->ShowWindow(SW_SHOW);
			pWnd2->ShowWindow(SW_SHOW);			
			break;
		case 1: // 두색
			m_ScrollBar.ShowWindow(SW_HIDE);
			m_btnEndColor.ShowWindow(SW_SHOW);
			pWnd->ShowWindow(SW_SHOW);
			pWnd1->ShowWindow(SW_HIDE);
			pWnd2->ShowWindow(SW_HIDE);			
			break;
	}
}



void CApHatchGradientDlg::OnBnClickedApHatch1()
{
	CheckButton(0);
}
void CApHatchGradientDlg::OnBnClickedApHatch2()
{
	CheckButton(1);
}
void CApHatchGradientDlg::OnBnClickedApHatch3()
{
	CheckButton(2);
}
void CApHatchGradientDlg::OnBnClickedApHatch4()
{
	CheckButton(3);
}
void CApHatchGradientDlg::OnBnClickedApHatch5()
{
	CheckButton(4);
}
void CApHatchGradientDlg::OnBnClickedApHatch6()
{
	CheckButton(5);
}
void CApHatchGradientDlg::OnBnClickedApHatch7()
{
	CheckButton(6);
}
void CApHatchGradientDlg::OnBnClickedApHatch8()
{
	CheckButton(7);
}
void CApHatchGradientDlg::OnBnClickedApHatch9()
{
	CheckButton(8);	
}

void CApHatchGradientDlg::OnBnClickedApScolor()
{
	/*
	AcCmColor col;
	col.setRGB(GetRValue(m_colStart),GetGValue(m_colStart),GetBValue(m_colStart));

	if(acedSetColorDialogTrueColor(col,FALSE,col)){
		if(col.isByACI()) m_colStart=acedGetRGB((int)col.colorIndex());		
		else              m_colStart=RGB(col.red(),col.green(),col.blue());
		
		m_btnStartColor.SetColor(m_colStart);		
		InitType(FALSE);	
		
	}
	*/

	ApAcadColorDlg dlg;	
	//dlg.SetColor(m_colStart);

	if(dlg.DoModal()==IDOK){
		m_colStart = dlg.GetColor();
		m_btnStartColor.SetColor(m_colStart);
		InitType(FALSE);
	}
}

void CApHatchGradientDlg::OnBnClickedApEcolor()
{
	/*
	AcCmColor col;
	col.setRGB(GetRValue(m_colStart),GetGValue(m_colStart),GetBValue(m_colStart));

	if(acedSetColorDialogTrueColor(col,FALSE,col)){
		m_colEnd=RGB(col.red(),col.green(),col.blue());
		m_btnEndColor.SetColor(m_colEnd);
		InitType(FALSE);			
	}
	*/

	ApAcadColorDlg dlg;	
	//dlg.SetColor(m_colEnd);

	if(dlg.DoModal()==IDOK){
		m_colEnd = dlg.GetColor();
		m_btnEndColor.SetColor(m_colEnd);
		InitType(FALSE);	
	}
}

void CApHatchGradientDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	if (nSBCode == SB_ENDSCROLL) return;

	int pos = pScrollBar->GetScrollPos();

	switch (nSBCode)
	{
		case SB_BOTTOM:        pos =  240;    break;
		case SB_LINEDOWN:      pos += 4;      break;
		case SB_LINEUP:        pos -= 4;      break;
		case SB_PAGEDOWN:      pos += 16;     break;
		case SB_PAGEUP:        pos -= 16;     break;
		case SB_THUMBTRACK:    pos =  nPos;   break;
		case SB_THUMBPOSITION: pos =  nPos;   break;
		case SB_TOP:           pos =  0;      break;
	}

	if (pos < 0) pos = 0;
	else if (pos > 240)	pos = 240;
	pScrollBar->SetScrollPos(pos, TRUE);	

	m_nHue=pos;
	m_colEnd=CGradientButton::ConvHLStoRGB(m_colStart,m_nHue);

	InitType(FALSE);
	

	UpdateData(FALSE);

	CTabPageSSL::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CApHatchGradientDlg::OnBnClickedApOnecolor()
{
	m_nColor=0;
	InitColors();
	InitType(FALSE);
}

void CApHatchGradientDlg::OnBnClickedApTwocolor()
{
	m_nColor=1;
	InitColors();
	InitType(FALSE);
}


void CApHatchGradientDlg::OnBnClickedApCenter()
{
	UpdateData(TRUE);
	InitType(FALSE);
}

void CApHatchGradientDlg::OnCbnSelchangeApAngle()
{
	UpdateData(TRUE);

	CString strAngle;

	int index=m_cbAngle.GetCurSel();
	if(index<0)	return;

	m_cbAngle.GetLBText(index,strAngle);

	m_nAng=_ttoi((LPCTSTR)strAngle);	
	
	InitType(FALSE);

}

void CApHatchGradientDlg::OnCbnEditchangeApAngle()
{
	UpdateData(TRUE);

	CString strAngle;
	
	m_cbAngle.GetWindowText(strAngle);
	m_nAng = _ttoi((LPCTSTR)strAngle);	

	InitType(FALSE);
}
