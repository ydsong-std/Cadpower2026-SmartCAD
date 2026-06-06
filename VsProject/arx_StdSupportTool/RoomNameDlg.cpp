// RoomNameDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "RoomNameDlg.h"
#include "AcadColor.h"

// RoomNameDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(RoomNameDlg, CDialog)

RoomNameDlg::RoomNameDlg(RoomNameData* pData, CWnd* pParent /*=NULL*/)
	: CDialog(RoomNameDlg::IDD, pParent)
{
	m_pData = pData;
}

RoomNameDlg::~RoomNameDlg()
{
}

void RoomNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_TYPE1, m_pData->m_iType);
	DDX_Control(pDX, IDC_BTN_COLOR1, m_BtnLineColor);
}


BEGIN_MESSAGE_MAP(RoomNameDlg, CDialog)
	ON_BN_CLICKED(IDC_RADIO_TYPE1, OnBnClickedType1)
	ON_BN_CLICKED(IDC_RADIO_TYPE2, OnBnClickedType2)
	ON_BN_CLICKED(IDC_RADIO_TYPE3, OnBnClickedType3)
	ON_BN_CLICKED(IDC_RADIO_TYPE4, OnBnClickedType4)
	ON_BN_CLICKED(IDC_RADIO_TYPE5, OnBnClickedType5)
	ON_BN_CLICKED(IDC_RADIO_TYPE6, OnBnClickedType6)
	ON_BN_CLICKED(IDC_BTN_COLOR1, OnBnClickedBtnColor1)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE2, OnDeltaposSpin2)
END_MESSAGE_MAP()

// RoomNameDlg 메시지 처리기입니다.

BOOL RoomNameDlg::OnInitDialog()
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

	rg_SetDlgData(this, IDC_EDIT_N_A, m_pData->m_Text_N_A);
	rg_SetDlgData(this, IDC_EDIT_I_A, m_pData->m_Text_I_A);
	rg_SetDlgData(this, IDC_EDIT_N_B, m_pData->m_Text_N_B);
	rg_SetDlgData(this, IDC_EDIT_I_B, m_pData->m_Text_I_B);
	rg_SetDlgData(this, IDC_EDIT_H_B, m_pData->m_Text_H_B);
	rg_SetDlgData(this, IDC_EDIT_N_C, m_pData->m_Text_N_C);
	rg_SetDlgData(this, IDC_EDIT_I_C, m_pData->m_Text_I_C);
	rg_SetDlgData(this, IDC_EDIT_N_D, m_pData->m_Text_N_D);
	rg_SetDlgData(this, IDC_EDIT_I_D, m_pData->m_Text_I_D);
	rg_SetDlgData(this, IDC_EDIT_I_E, m_pData->m_Text_I_E);
	rg_SetDlgData(this, IDC_EDIT_N_F, m_pData->m_Text_N_F);
	rg_SetDlgData(this, IDC_EDIT_I_F, m_pData->m_Text_I_F);
	rg_SetDlgData(this, IDC_EDIT_F_F, m_pData->m_Text_F_F);
	rg_SetDlgData(this, IDC_EDIT_S_F, m_pData->m_Text_S_F);

	SetColor(m_BtnLineColor, m_pData->m_LineColor);

	rg_SetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight);
	rg_SetDlgData(this, IDC_EDIT_LOWHEIGHT, m_pData->m_LowHeight);

	rg_SetButtonCheck(this, IDC_CHK_HEADLINE, m_pData->m_bHeadLine);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void RoomNameDlg::TypeChange(int type)
{
	GetDlgItem(IDC_EDIT_N_A)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_I_A)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_N_B)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_I_B)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_H_B)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_N_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_I_C)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_N_D)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_I_D)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_I_E)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_N_F)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_I_F)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_F_F)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_EDIT_S_F)->ShowWindow(SW_HIDE);

	if(type == 0)
	{
		GetDlgItem(IDC_EDIT_N_A)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_I_A)->ShowWindow(SW_SHOW);
	}
	else if(type == 1)
	{
		GetDlgItem(IDC_EDIT_N_B)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_I_B)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_H_B)->ShowWindow(SW_SHOW);
	}
	else if(type == 2)
	{
		GetDlgItem(IDC_EDIT_N_C)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_I_C)->ShowWindow(SW_SHOW);
	}
	else if(type == 3)
	{
		GetDlgItem(IDC_EDIT_N_D)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_I_D)->ShowWindow(SW_SHOW);
	}
	else if(type == 4)
	{
		GetDlgItem(IDC_EDIT_I_E)->ShowWindow(SW_SHOW);
	}
	else if(type == 5)
	{
		GetDlgItem(IDC_EDIT_N_F)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_I_F)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_F_F)->ShowWindow(SW_SHOW);
		GetDlgItem(IDC_EDIT_S_F)->ShowWindow(SW_SHOW);
	}	
}

void RoomNameDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}


void RoomNameDlg::OnBnClickedType1()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void RoomNameDlg::OnBnClickedType2()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void RoomNameDlg::OnBnClickedType3()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void RoomNameDlg::OnBnClickedType4()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void RoomNameDlg::OnBnClickedType5()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void RoomNameDlg::OnBnClickedType6()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void RoomNameDlg::OnBnClickedBtnColor1()
{
	if (!acedSetColorDialog(m_pData->m_LineColor, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnLineColor, m_pData->m_LineColor);	
}

void RoomNameDlg::OnDeltaposSpin(NMHDR *pNMHDR, LRESULT *pResult)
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

void RoomNameDlg::OnDeltaposSpin2(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	
	rg_GetDlgData(this, IDC_EDIT_LOWHEIGHT, m_pData->m_LowHeight);

    if(pNMUpDown->iDelta > 0) 
	{
	  m_pData->m_LowHeight -= 0.1;
	  if(m_pData->m_LowHeight < 0.1 ) m_pData->m_LowHeight = 0.1;;
	}
	else
	{	  
      m_pData->m_LowHeight += 0.1;
	  if(m_pData->m_LowHeight > 100.0 ) m_pData->m_LowHeight = 100.0;
    }

	rg_SetDlgData(this, IDC_EDIT_LOWHEIGHT, m_pData->m_LowHeight, 1);
	*pResult = 0;
}

void RoomNameDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_N_A, m_pData->m_Text_N_A);
	rg_GetDlgData(this, IDC_EDIT_I_A, m_pData->m_Text_I_A);
	rg_GetDlgData(this, IDC_EDIT_N_B, m_pData->m_Text_N_B);
	rg_GetDlgData(this, IDC_EDIT_I_B, m_pData->m_Text_I_B);
	rg_GetDlgData(this, IDC_EDIT_H_B, m_pData->m_Text_H_B);
	rg_GetDlgData(this, IDC_EDIT_N_C, m_pData->m_Text_N_C);
	rg_GetDlgData(this, IDC_EDIT_I_C, m_pData->m_Text_I_C);
	rg_GetDlgData(this, IDC_EDIT_N_D, m_pData->m_Text_N_D);
	rg_GetDlgData(this, IDC_EDIT_I_D, m_pData->m_Text_I_D);
	rg_GetDlgData(this, IDC_EDIT_I_E, m_pData->m_Text_I_E);
	rg_GetDlgData(this, IDC_EDIT_N_F, m_pData->m_Text_N_F);
	rg_GetDlgData(this, IDC_EDIT_I_F, m_pData->m_Text_I_F);
	rg_GetDlgData(this, IDC_EDIT_F_F, m_pData->m_Text_F_F);
	rg_GetDlgData(this, IDC_EDIT_S_F, m_pData->m_Text_S_F);

	rg_GetCombo(this, IDC_COMBO_LAYER, m_pData->m_Layer);
	rg_GetCombo(this, IDC_COMBO_TSTYLE, m_pData->m_TextStyle);

	rg_GetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight);
	rg_GetDlgData(this, IDC_EDIT_LOWHEIGHT, m_pData->m_LowHeight);
	
	m_pData->m_bHeadLine = FALSE;
	rg_GetButtonCheck(this, IDC_CHK_HEADLINE, &m_pData->m_bHeadLine);

	CDialog::OnOK();
}
