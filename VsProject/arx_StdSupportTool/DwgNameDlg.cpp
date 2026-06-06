// DwgNameDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DwgNameDlg.h"
#include "TypeDlg.h"
#include "AcadColor.h"

// DwgNameDlg dialog

IMPLEMENT_DYNAMIC(DwgNameDlg, CDialog)

DwgNameDlg::DwgNameDlg(DwgNameData* pData, CWnd* pParent /*=NULL*/)
	: CDialog(DwgNameDlg::IDD, pParent)
{
	m_pData = pData;
}

DwgNameDlg::~DwgNameDlg()
{
}

void DwgNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_TYPE1, m_pData->m_iType);
	DDX_Control(pDX, IDC_BTN_COLOR, m_BtnColor);
	DDX_Control(pDX, IDC_SP_TSIZE1, m_SpinCtrl1);
	DDX_Control(pDX, IDC_SP_TSIZE2, m_SpinCtrl2);
	DDX_Control(pDX, IDC_SP_TSIZE3, m_SpinCtrl3);
}


BEGIN_MESSAGE_MAP(DwgNameDlg, CDialog)
	ON_BN_CLICKED(IDC_TYPE1, OnBnClickedType1)
	ON_BN_CLICKED(IDC_TYPE2, OnBnClickedType2)
	ON_BN_CLICKED(IDC_BTN_COLOR, OnBnClickedBtnColor)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE1, OnDeltaposSpin1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE2, OnDeltaposSpin2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE3, OnDeltaposSpin3)
END_MESSAGE_MAP()

// DwgNameDlg 메시지 처리기입니다.

BOOL DwgNameDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	TypeChange(m_pData->m_iType);
	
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

	rg_SetDlgData(this, IDC_EDIT_I, m_pData->m_TextI);
	rg_SetDlgData(this, IDC_EDIT_N, m_pData->m_TextN);
	rg_SetDlgData(this, IDC_EDIT_DIA, m_pData->m_TagDia);
	rg_SetDlgData(this, IDC_EDIT_DWGNAME, m_pData->m_DwgName);
	rg_SetDlgData(this, IDC_EDIT_SCALE, m_pData->m_Scale, 1);
	
	SetColor(m_BtnColor, m_pData->m_Color);

	rg_SetDlgData(this, IDC_EDIT_THEIGHT1, m_pData->m_TextHeight1, 1);
	rg_SetDlgData(this, IDC_EDIT_THEIGHT2, m_pData->m_TextHeight2, 1);
	rg_SetDlgData(this, IDC_EDIT_WIDTHFACTOR, m_pData->m_TagWidthFactor, 1);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void DwgNameDlg::TypeChange(int type)
{
	m_TypeImg.DeleteObject();

	if(m_pData->m_iType==0) // A Type
	{
		TypeDlg::LoadBitmap(m_TypeImg, IDB_TYPE_NAME_A);
		GetDlgItem(IDC_EDIT_N)->EnableWindow(TRUE);
	}
	else if(m_pData->m_iType==1) // B Type
	{
		TypeDlg::LoadBitmap(m_TypeImg, IDB_TYPE_NAME_B);
		GetDlgItem(IDC_EDIT_N)->EnableWindow(FALSE);
	}

	((CStatic*)GetDlgItem(IDC_STC_IMG))->SetBitmap(m_TypeImg);
}

void DwgNameDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

void DwgNameDlg::OnBnClickedType1()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void DwgNameDlg::OnBnClickedType2()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void DwgNameDlg::OnBnClickedBtnColor()
{
	if (!acedSetColorDialog(m_pData->m_Color, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnColor, m_pData->m_Color);	
}

void DwgNameDlg::OnDeltaposSpin1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	rg_GetDlgData(this, IDC_EDIT_THEIGHT1, m_pData->m_TextHeight1);

    if(pNMUpDown->iDelta > 0) 
	{
	  m_pData->m_TextHeight1 -= 0.1;
	  if(m_pData->m_TextHeight1 < 0.1 ) m_pData->m_TextHeight1 = 0.1;
	}
	else
	{	  
      m_pData->m_TextHeight1 += 0.1;
	  if(m_pData->m_TextHeight1 > 100.0 ) m_pData->m_TextHeight1 = 100.0;
    }

	rg_SetDlgData(this, IDC_EDIT_THEIGHT1, m_pData->m_TextHeight1, 1);
	*pResult = 0;
}

void DwgNameDlg::OnDeltaposSpin2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	rg_GetDlgData(this, IDC_EDIT_THEIGHT2, m_pData->m_TextHeight2);

    if(pNMUpDown->iDelta > 0) 
	{
	  m_pData->m_TextHeight2 -= 0.1;
	  if(m_pData->m_TextHeight2 < 0.1 ) m_pData->m_TextHeight2 = 0.1;
	}
	else
	{	  
      m_pData->m_TextHeight2 += 0.1;
	  if(m_pData->m_TextHeight2 > 100.0 ) m_pData->m_TextHeight2 = 100.0;
    }

	rg_SetDlgData(this, IDC_EDIT_THEIGHT2, m_pData->m_TextHeight2, 1);
	*pResult = 0;
}

void DwgNameDlg::OnDeltaposSpin3(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	rg_GetDlgData(this, IDC_EDIT_WIDTHFACTOR, m_pData->m_TagWidthFactor);

    if(pNMUpDown->iDelta > 0) 
	{
	  m_pData->m_TagWidthFactor -= 0.1;
	  if(m_pData->m_TagWidthFactor < 0.1 ) m_pData->m_TagWidthFactor = 0.1;
	}
	else
	{	  
      m_pData->m_TagWidthFactor += 0.1;
	  if(m_pData->m_TagWidthFactor > 2.0 ) m_pData->m_TagWidthFactor = 2.0;
    }

	rg_SetDlgData(this, IDC_EDIT_WIDTHFACTOR, m_pData->m_TagWidthFactor, 1);
	*pResult = 0;
}

void DwgNameDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_I, m_pData->m_TextI);
	rg_GetDlgData(this, IDC_EDIT_N, m_pData->m_TextN);
	rg_GetDlgData(this, IDC_EDIT_DIA, m_pData->m_TagDia);

	rg_GetDlgData(this, IDC_EDIT_DWGNAME, m_pData->m_DwgName);
	rg_GetDlgData(this, IDC_EDIT_SCALE, m_pData->m_Scale);

	rg_GetCombo(this, IDC_COMBO_LAYER, m_pData->m_Layer);
	rg_GetCombo(this, IDC_COMBO_TSTYLE, m_pData->m_TextStyle);

	rg_GetDlgData(this, IDC_EDIT_THEIGHT1, m_pData->m_TextHeight1);
	rg_GetDlgData(this, IDC_EDIT_THEIGHT2, m_pData->m_TextHeight2);
	rg_GetDlgData(this, IDC_EDIT_WIDTHFACTOR, m_pData->m_TagWidthFactor);
	
	if(m_pData->m_Scale <= 0){
		AfxMessageBox(_T("Scale은 0보다 작거나 같을 수 없습니다."));
		return;
	}

	CDialog::OnOK();
}