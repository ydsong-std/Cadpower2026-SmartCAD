#include "stdafx.h"
#include "WindowSignDlg.h"
#include "AcadColor.h"
#include "TypeDlg.h"

IMPLEMENT_DYNAMIC(WindowSignDlg, CDialog)

WindowSignDlg::WindowSignDlg(WindowSignData* pData, CWnd* pParent /*=NULL*/)
	: CDialog(WindowSignDlg::IDD, pParent)
{
	m_pData = pData;
}

WindowSignDlg::~WindowSignDlg()
{
}

void WindowSignDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_TYPE_RADIO1, m_pData->m_iType);
	DDX_Control(pDX, IDC_BTN_COLOR1, m_BtnLineColor);
}

BEGIN_MESSAGE_MAP(WindowSignDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_COLOR1, OnBnClickedBtnColor1)
	ON_BN_CLICKED(IDC_TYPE_RADIO1, OnBnClickedTypeRadio1)
	ON_BN_CLICKED(IDC_TYPE_RADIO2, OnBnClickedTypeRadio2)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_TSIZE, OnDeltaposSpin)
END_MESSAGE_MAP()

BOOL WindowSignDlg::OnInitDialog()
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
	
	RgStringArray TxtNameList = rg_GetSymbolTableNameList(_T("TEXTSTYLE"));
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
	rg_SetDlgData(this, IDC_EDIT_SIGN, m_pData->m_TextS);
	rg_SetDlgData(this, IDC_EDIT_DIA, m_pData->m_Diameter);

	SetColor(m_BtnLineColor, m_pData->m_LineColor);

	rg_SetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void WindowSignDlg::TypeChange(int type)
{
	//GetDlgItem(IDC_EDIT_I)->EnableWindow(FALSE);

	if(type == 0)
	{
		TypeDlg::LoadBitmap(m_TypeImg, IDB_TYPE_WIN_A);
		//GetDlgItem(IDC_EDIT_I)->EnableWindow(TRUE);
	}
	else if(type == 1)
	{
		TypeDlg::LoadBitmap(m_TypeImg, IDB_TYPE_WIN_B);
	}

	((CStatic*)GetDlgItem(IDC_TYPE))->SetBitmap(m_TypeImg);
}

void WindowSignDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

void WindowSignDlg::OnBnClickedTypeRadio1()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void WindowSignDlg::OnBnClickedTypeRadio2()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void WindowSignDlg::OnBnClickedBtnColor1()
{
	if (!acedSetColorDialog(m_pData->m_LineColor, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnLineColor, m_pData->m_LineColor);	
}

void WindowSignDlg::OnDeltaposSpin(NMHDR *pNMHDR, LRESULT *pResult)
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

void WindowSignDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_I, m_pData->m_TextI);
	rg_GetDlgData(this, IDC_EDIT_SIGN, m_pData->m_TextS);
	
	rg_GetDlgData(this, IDC_EDIT_DIA, m_pData->m_Diameter);

	rg_GetCombo(this, IDC_COMBO_LAYER, m_pData->m_Layer);
	rg_GetCombo(this, IDC_COMBO_TSTYLE, m_pData->m_TextStyle);

	rg_GetDlgData(this, IDC_EDIT_THEIGHT, m_pData->m_TextHeight);

	CDialog::OnOK();
}
