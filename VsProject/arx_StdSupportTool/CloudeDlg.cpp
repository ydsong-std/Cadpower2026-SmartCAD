// loudeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CloudeDlg.h"
#include "TypeDlg.h"
#include "AcadColor.h"

// CloudeDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CloudeDlg, CDialog)

CloudeDlg::CloudeDlg(CloudeData* cData, CWnd* pParent /*=NULL*/)
	: CDialog(CloudeDlg::IDD, pParent)
{
	m_pData = cData;
}

CloudeDlg::~CloudeDlg()
{
}

void CloudeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_TYPE1, m_pData->m_iType);
	DDX_Control(pDX, IDC_BTN_COLOR1, m_BtnColor);
	DDX_Control(pDX, IDC_SP_TSIZE, m_SpinCtrl);
}


BEGIN_MESSAGE_MAP(CloudeDlg, CDialog)
	ON_BN_CLICKED(IDC_TYPE1, &CloudeDlg::OnBnClickedType1)
	ON_BN_CLICKED(IDC_TYPE2, &CloudeDlg::OnBnClickedType2)
	ON_BN_CLICKED(IDC_BTN_COLOR1, &CloudeDlg::OnBnClickedBtnColor1)
	ON_BN_CLICKED(IDC_CHK_NUM, &CloudeDlg::OnBnClickedChkNum)
	ON_BN_CLICKED(IDC_CHK_HOLD, &CloudeDlg::OnBnClickedChkHold)
END_MESSAGE_MAP()


// CloudeDlg 메시지 처리기입니다.
BOOL CloudeDlg::OnInitDialog()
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

	rg_SetDlgData(this, IDC_EDIT_DIR, m_pData->m_ArcDir);
	rg_SetButtonCheck(this, IDC_CHK_NUM, m_pData->m_bChkNum);
	rg_SetDlgData(this, IDC_EDIT_NUM, m_pData->m_Num);
	rg_SetButtonCheck(this, IDC_CHK_HOLD, m_pData->m_bHold);
	rg_SetDlgData(this, IDC_EDIT_HOLDSIZE, m_pData->m_HoldTextSize);
	
	SetColor(m_BtnColor, m_pData->m_Color);

	GetDlgItem(IDC_EDIT_NUM)->EnableWindow(m_pData->m_bChkNum);
	GetDlgItem(IDC_EDIT_HOLDSIZE)->EnableWindow(m_pData->m_bHold);
	GetDlgItem(IDC_SP_TSIZE)->EnableWindow(m_pData->m_bHold);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CloudeDlg::TypeChange(int type)
{
	m_TypeImg.DeleteObject();

	if(m_pData->m_iType==0) // A Type
	{
		TypeDlg::LoadBitmap(m_TypeImg, IDB_TYPE_CLU_B);
	}
	else if(m_pData->m_iType==1) // B Type
	{
		TypeDlg::LoadBitmap(m_TypeImg, IDB_TYPE_CLU_A);
	}

	((CStatic*)GetDlgItem(IDC_STC_IMG))->SetBitmap(m_TypeImg);
}

void CloudeDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

void CloudeDlg::OnOK()
{
	rg_GetDlgData(this, IDC_EDIT_DIR, m_pData->m_ArcDir);
	rg_GetDlgData(this, IDC_EDIT_NUM, m_pData->m_Num);
	rg_GetDlgData(this, IDC_EDIT_HOLDSIZE, m_pData->m_HoldTextSize);

	rg_GetCombo(this, IDC_COMBO_LAYER, m_pData->m_Layer);
	rg_GetCombo(this, IDC_COMBO_TSTYLE, m_pData->m_TextStyle);

	CDialog::OnOK();
}
void CloudeDlg::OnBnClickedType1()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void CloudeDlg::OnBnClickedType2()
{
	UpdateData(true);
	TypeChange(m_pData->m_iType);
}

void CloudeDlg::OnBnClickedBtnColor1()
{
	if (!acedSetColorDialog(m_pData->m_Color, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnColor, m_pData->m_Color);	
}

void CloudeDlg::OnBnClickedChkNum()
{
	m_pData->m_bChkNum = FALSE;
	rg_GetButtonCheck(this, IDC_CHK_NUM, &m_pData->m_bChkNum);
	
	GetDlgItem(IDC_EDIT_NUM)->EnableWindow(m_pData->m_bChkNum);
}

void CloudeDlg::OnBnClickedChkHold()
{
	m_pData->m_bHold = FALSE;
	rg_GetButtonCheck(this, IDC_CHK_HOLD, &m_pData->m_bHold);

	GetDlgItem(IDC_EDIT_HOLDSIZE)->EnableWindow(m_pData->m_bHold);
	GetDlgItem(IDC_SP_TSIZE)->EnableWindow(m_pData->m_bHold);
}
