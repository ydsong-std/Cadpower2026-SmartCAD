// PsedDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "PsedDlg.h"
#include "TypeDlg.h"
#include "AcadColor.h"

// PsedDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(PsedDlg, CDialog)

PsedDlg::PsedDlg(PsedData* pData, CWnd* pParent /*=NULL*/)
	: CDialog(PsedDlg::IDD, pParent)
{
	m_pData = pData;
}

PsedDlg::~PsedDlg()
{
}

void PsedDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_TYPE1, m_pData->m_iType);
	DDX_Control(pDX, IDC_BTN_COLOR1, m_BtnSignColor);
	DDX_Control(pDX, IDC_SP_TSIZE, m_SpinCtrl);
	DDX_Control(pDX, IDC_SP_TSIZE2, m_SpinCtrl2);
}


BEGIN_MESSAGE_MAP(PsedDlg, CDialog)
	ON_BN_CLICKED(IDC_TYPE_BTN, OnBnClickedType)
	ON_BN_CLICKED(IDC_TYPE1, OnBnClickedType1)
	ON_BN_CLICKED(IDC_TYPE2, OnBnClickedType2)
	ON_BN_CLICKED(IDC_TYPE3, OnBnClickedType3)
	ON_BN_CLICKED(IDC_TYPE4, OnBnClickedType4)
	ON_BN_CLICKED(IDC_BTN_COLOR1, OnBnClickedBtnColor1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE2, OnDeltaposSpin2)
END_MESSAGE_MAP()


// PsedDlg 메시지 처리기입니다.

BOOL PsedDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	TypeChange(m_pData->m_iType, TRUE);
	
	int in=0;
	BOOL bChk1 = FALSE, bChk2 = FALSE;
	RgStringArray layNameList = rg_GetSymbolTableNameList(_T("LAYER"));
	for(in=0; in<layNameList.Length(); in++){
		rg_SetCombo(this, IDC_COMBO_LAYER, layNameList[in]);
		if(layNameList[in] == m_pData->m_Layer)
			bChk1 = TRUE;
	}
	if(bChk1)
		rg_SetCombo(this, IDC_COMBO_LAYER, m_pData->m_Layer);
	else
		rg_SetComboIndex(this, IDC_COMBO_LAYER, 0);
	
	RgStringArray TxtNameList =rg_GetSymbolTableNameList(_T("TEXTSTYLE"));
	for(in=0; in<TxtNameList.Length(); in++){
		rg_SetCombo(this, IDC_COMBO_TSTYLE, TxtNameList[in]);
		if(TxtNameList[in] == m_pData->m_TextStyle)
			bChk2 = TRUE;
	}
	if(bChk2)
		rg_SetCombo(this, IDC_COMBO_TSTYLE, m_pData->m_TextStyle);
	else
		rg_SetComboIndex(this, IDC_COMBO_TSTYLE, 0);
	
	rg_SetDlgData(this, IDC_EDIT_A, m_pData->m_TextA);
	rg_SetDlgData(this, IDC_EDIT_B, m_pData->m_TextB);
	rg_SetDlgData(this, IDC_EDIT_C, m_pData->m_TextC);
	rg_SetDlgData(this, IDC_EDIT_D, m_pData->m_TextD);
	rg_SetDlgData(this, IDC_EDIT_I, m_pData->m_TextI);
	rg_SetDlgData(this, IDC_EDIT_N, m_pData->m_TextN);
	
	SetColor(m_BtnSignColor, m_pData->m_SignColor);

	rg_SetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight, 1);
	rg_SetDlgData(this, IDC_EDIT_DIA, m_pData->m_Diameter);
	rg_SetDlgData(this, IDC_EDIT_TWIDTHFAC, m_pData->m_WidthFactor, 1);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void PsedDlg::OnBnClickedType()
{
	UpdateData(true);

	TypeDlg dlg;
	NARRAY& imageList = dlg.m_imageList;
	
	if(m_pData->m_iType==0) // 평면
	{
		imageList.Add(IDB_TYPE_PLN_A);
		imageList.Add(IDB_TYPE_PLN_B);
	}
	else if(m_pData->m_iType==1) // 입면
	{
		imageList.Add(IDB_TYPE_ELE_A);
		imageList.Add(IDB_TYPE_ELE_B);
	}
	else if(m_pData->m_iType==2) // 단면
	{
		imageList.Add(IDB_TYPE_SEC_A);
		imageList.Add(IDB_TYPE_SEC_B);
	}
	else if(m_pData->m_iType==3) // 전개
	{
		imageList.Add(IDB_TYPE_DEV_A1);
		imageList.Add(IDB_TYPE_DEV_A2);
		imageList.Add(IDB_TYPE_DEV_A3);
		imageList.Add(IDB_TYPE_DEV_A4);
		imageList.Add(IDB_TYPE_DEV_B1);
		imageList.Add(IDB_TYPE_DEV_B2);
		imageList.Add(IDB_TYPE_DEV_B3);
		imageList.Add(IDB_TYPE_DEV_B4);
	}

	CRect rect;
	GetDlgItem(IDC_TYPE_BTN)->GetWindowRect(rect);
	dlg.m_post = CPoint(rect.right, rect.top);
	int ret = dlg.DoModal();
	if (ret!=IDCANCEL)
	{
		m_pData->m_iTypeImg = ret;
		ResetImage();
	}	
}

void PsedDlg::ResetImage()
{
	m_TypeImg.DeleteObject();
	
	TypeDlg::LoadBitmap(m_TypeImg, m_pData->m_iTypeImg);
	CButton* TypeBtnCtrl = (CButton*)GetDlgItem(IDC_TYPE_BTN);

	TypeBtnCtrl->SetBitmap(m_TypeImg);
	
	CtrlEnable(m_pData->m_iTypeImg);
}

void PsedDlg::CtrlEnable(int imgType)
{
	GetDlgItem(IDC_EDIT_A)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_B)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_C)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_D)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_I)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_N)->EnableWindow(TRUE);

	switch (imgType)
	{
	case IDB_TYPE_DEV_A1:
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_I)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_A2:
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_I)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_A3:
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_I)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_A4:
						 GetDlgItem(IDC_EDIT_I)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_B1:
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_B2:
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_B3:
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_DEV_B4:
						 break;
	case IDB_TYPE_ELE_A:
						 GetDlgItem(IDC_EDIT_A)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_ELE_B:
						 GetDlgItem(IDC_EDIT_A)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_PLN_A:
						 GetDlgItem(IDC_EDIT_A)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_PLN_B:
						 GetDlgItem(IDC_EDIT_A)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_SEC_A:
						 GetDlgItem(IDC_EDIT_A)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
						 break;
	case IDB_TYPE_SEC_B:
						 GetDlgItem(IDC_EDIT_A)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_B)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_C)->EnableWindow(FALSE);
						 GetDlgItem(IDC_EDIT_D)->EnableWindow(FALSE);
						 break;
	}
}

void PsedDlg::TypeChange(int type, BOOL bInit)
{
	if(!bInit)
	{
		if(m_pData->m_iType==0) // 평면
		{
			m_pData->m_iTypeImg = IDB_TYPE_PLN_A;
		}
		else if(m_pData->m_iType==1) // 입면
		{
			m_pData->m_iTypeImg = IDB_TYPE_ELE_A;
		}
		else if(m_pData->m_iType==2) // 단면
		{
			m_pData->m_iTypeImg = IDB_TYPE_SEC_A;
		}
		else if(m_pData->m_iType==3) // 전개
		{
			m_pData->m_iTypeImg = IDB_TYPE_DEV_A1;
		}
	}

	ResetImage();
}

//평면
void PsedDlg::OnBnClickedType1()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

//입면
void PsedDlg::OnBnClickedType2()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

//단면
void PsedDlg::OnBnClickedType3()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

//전개
void PsedDlg::OnBnClickedType4()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void PsedDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

void PsedDlg::OnBnClickedBtnColor1()
{
	if (!acedSetColorDialog(m_pData->m_SignColor, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnSignColor, m_pData->m_SignColor);	
}

void PsedDlg::OnDeltaposSpin(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	rg_GetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight);

    if(pNMUpDown->iDelta > 0) 
	{
	  m_pData->m_TextHeight -= 0.1;
	  if(m_pData->m_TextHeight < 0.1 ) m_pData->m_TextHeight = 0.1;
	}
	else
	{	  
      m_pData->m_TextHeight += 0.1;
	  if(m_pData->m_TextHeight > 100.0 ) m_pData->m_TextHeight = 100.0;
    }

	rg_SetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight, 1);
	*pResult = 0;
}

void PsedDlg::OnDeltaposSpin2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	rg_GetDlgData(this, IDC_EDIT_TWIDTHFAC, m_pData->m_WidthFactor);

    if(pNMUpDown->iDelta > 0) 
	{
	  m_pData->m_WidthFactor -= 0.1;
	  if(m_pData->m_WidthFactor < 0.1 ) m_pData->m_WidthFactor = 0.1;
	}
	else
	{	  
      m_pData->m_WidthFactor += 0.1;
	  if(m_pData->m_WidthFactor > 2.0 ) m_pData->m_WidthFactor = 2.0;
    }

	rg_SetDlgData(this, IDC_EDIT_TWIDTHFAC, m_pData->m_WidthFactor, 1);
	*pResult = 0;
}

void PsedDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_A, m_pData->m_TextA);
	rg_GetDlgData(this, IDC_EDIT_B, m_pData->m_TextB);
	rg_GetDlgData(this, IDC_EDIT_C, m_pData->m_TextC);
	rg_GetDlgData(this, IDC_EDIT_D, m_pData->m_TextD);
	rg_GetDlgData(this, IDC_EDIT_I, m_pData->m_TextI);
	rg_GetDlgData(this, IDC_EDIT_N, m_pData->m_TextN);

	rg_GetCombo(this, IDC_COMBO_LAYER, m_pData->m_Layer);
	rg_GetCombo(this, IDC_COMBO_TSTYLE, m_pData->m_TextStyle);

	rg_GetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight);
	rg_GetDlgData(this, IDC_EDIT_DIA, m_pData->m_Diameter);
	rg_GetDlgData(this, IDC_EDIT_TWIDTHFAC, m_pData->m_WidthFactor);
	
	CDialog::OnOK();
}
