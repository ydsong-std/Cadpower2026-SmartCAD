// ApyDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ApyDlg.h"


// ApyDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(ApyDlg, CDialog)

ApyDlg::ApyDlg(CWnd* pParent /*=NULL*/)
	: CDialog(ApyDlg::IDD, pParent)
{

}

ApyDlg::~ApyDlg()
{
}

void ApyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_COLOR_TEXT, m_bcColor);
	DDX_Control(pDX, IDC_COMBO_LAYER_TEXT, m_cbLayer);
	DDX_Control(pDX, IDC_COMBO_STYTLE_TEXT, m_cbStyle);
}


BEGIN_MESSAGE_MAP(ApyDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_COLOR_TEXT, OnBnClickedBtnColorText)
	ON_CBN_SELCHANGE(IDC_COMBO_LAYER_TEXT, OnCbnSelchangeComboLayerText)
END_MESSAGE_MAP()


// ApyDlg 메시지 처리기입니다.


BOOL ApyDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// 대화상자 데이터 로딩..
	DlgData(TRUE);				   
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void ApyDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	// 대화상자 데이터 저장..
	DlgData(FALSE);	

	CDialog::OnOK();
}

void ApyDlg::DlgData(bool bLoad)
{			 
	if (m_pApyImp==NULL)	return;

	if (bLoad)
	{	   
		SetCheckData(this, IDC_CHECK_M2, m_pApyImp->m_bUseM2);
		SetCheckData(this, IDC_CHECK_PY, m_pApyImp->m_bUsePY);
		SetCheckData(this, IDC_CHECK_F2, m_pApyImp->m_bUseF2);
		SetCheckData(this, IDC_CHECK_M1, m_pApyImp->m_bUseM1);
		SetWndData(this, IDC_OUTPUT_M2_PRECISION, m_pApyImp->m_nPrecM2);
		SetWndData(this, IDC_OUTPUT_PY_PRECISION, m_pApyImp->m_nPrecPY);
		SetWndData(this, IDC_OUTPUT_F2_PRECISION, m_pApyImp->m_nPrecF2);
		SetWndData(this, IDC_OUTPUT_M1_PRECISION, m_pApyImp->m_nPrecM1);
		SetWndData(this, IDC_OUTPUT_M2, m_pApyImp->m_strTagM2);
		SetWndData(this, IDC_OUTPUT_PY, m_pApyImp->m_strTagPY);
		SetWndData(this, IDC_OUTPUT_F2, m_pApyImp->m_strTagF2);
		SetWndData(this, IDC_OUTPUT_M1, m_pApyImp->m_strTagM1);	
		

		CStringArray ArrLayer;
		cpdxSymbolTableRecordName<AcDbLayerTable>(ArrLayer);
		SetComboData(this, IDC_COMBO_LAYER_TEXT, ArrLayer);
		if(m_pApyImp->m_strLayer.GetLength())
			SetComboSel(this, IDC_COMBO_LAYER_TEXT, m_pApyImp->m_strLayer);
		
		SetColor(m_pApyImp->m_nColor);

		CStringArray ArrTextStyle;	
		cpdxSymbolTableRecordName<AcDbTextStyleTable>(ArrTextStyle);
		SetComboData(this, IDC_COMBO_STYTLE_TEXT, ArrTextStyle);
		if(m_pApyImp->m_strTxtStyle.GetLength())
			SetComboSel(this, IDC_COMBO_STYTLE_TEXT, m_pApyImp->m_strTxtStyle);

		SetWndData(this, IDC_EDIT_HEIGHT_TEXT, m_pApyImp->m_dTxtSize);		

		if (m_pApyImp->m_bFrontNum)	// 숫자 단위명 
		{
			((CButton*)GetDlgItem(IDC_RADIO1))->SetCheck(BST_CHECKED);
			((CButton*)GetDlgItem(IDC_RADIO2))->SetCheck(BST_UNCHECKED);
		}
		else
		{
			((CButton*)GetDlgItem(IDC_RADIO1))->SetCheck(BST_UNCHECKED);
			((CButton*)GetDlgItem(IDC_RADIO2))->SetCheck(BST_CHECKED);
		}
	}
	else
	{
		m_pApyImp->m_bUseM2 = GetCheckData(this, IDC_CHECK_M2);
		m_pApyImp->m_bUsePY = GetCheckData(this, IDC_CHECK_PY);
		m_pApyImp->m_bUseF2 = GetCheckData(this, IDC_CHECK_F2);
		m_pApyImp->m_bUseM1 = GetCheckData(this, IDC_CHECK_M1);
		GetWndData(this, IDC_OUTPUT_M2_PRECISION, m_pApyImp->m_nPrecM2);
		GetWndData(this, IDC_OUTPUT_PY_PRECISION, m_pApyImp->m_nPrecPY);
		GetWndData(this, IDC_OUTPUT_F2_PRECISION, m_pApyImp->m_nPrecF2);
		GetWndData(this, IDC_OUTPUT_M1_PRECISION, m_pApyImp->m_nPrecM1);
		GetWndData(this, IDC_OUTPUT_M2, m_pApyImp->m_strTagM2);
		GetWndData(this, IDC_OUTPUT_PY, m_pApyImp->m_strTagPY);
		GetWndData(this, IDC_OUTPUT_F2, m_pApyImp->m_strTagF2);
		GetWndData(this, IDC_OUTPUT_M1, m_pApyImp->m_strTagM1);			 

		m_pApyImp->m_strLayer = GetComboSel(this, IDC_COMBO_LAYER_TEXT);
		m_pApyImp->m_nColor = RgbAcad(m_bcColor.GetBkColor());
		m_pApyImp->m_strTxtStyle = GetComboSel(this, IDC_COMBO_STYTLE_TEXT);
		GetWndData(this, IDC_EDIT_HEIGHT_TEXT, m_pApyImp->m_dTxtSize);

		if (((CButton*)GetDlgItem(IDC_RADIO1))->GetCheck() == BST_CHECKED)	// 숫자 단위명 
			m_pApyImp->m_bFrontNum = TRUE;
		else if (((CButton*)GetDlgItem(IDC_RADIO2))->GetCheck() == BST_CHECKED)	// 단위명 숫자
			m_pApyImp->m_bFrontNum = FALSE;
	}
}

void ApyDlg::OnCbnSelchangeComboLayerText()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strLayer = GetComboSel(this, IDC_COMBO_LAYER_TEXT);

	int nLayerColor = getLayerColor(strLayer);
	m_bcColor.SetBkColor(AcadRgb(nLayerColor));
	m_bcColor.SetWindowText(_T("ByLayer"));
}

void ApyDlg::OnBnClickedBtnColorText() 
{
	// TODO: Add your control notification handler code here

	int nColor = RgbAcad(m_bcColor.GetBkColor());			   
	CString strLayer = AcadColorText(nColor, TRUE);
	int nLayerColor = getLayerColor(strLayer);

	if (!acedSetColorDialog(nColor, true, nColor)) return;
	SetColor(nColor);
}

void ApyDlg::SetColor(int nColor)
{
	CString strLayer = GetComboSel(this, IDC_COMBO_LAYER_TEXT);
	int nLayerColor = getLayerColor(strLayer);
	m_bcColor.SetWindowText(AcadColorText(nColor, TRUE));
	if (nColor == 256) 
		m_bcColor.SetBkColor(AcadRgb(nLayerColor));
	else 
		m_bcColor.SetBkColor(AcadRgb(nColor));
}
