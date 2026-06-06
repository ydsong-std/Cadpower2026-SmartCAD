// UnStdLayerPropDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "UnStdLayerPropDlg.h"
#include "Std_LayerDB.h"
#include "LineTypeDlg.h"

#include "AcadColor.h"
#include "ColorDlg.h"

// UnStdLayerPropDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(UnStdLayerPropDlg, CDialog)

UnStdLayerPropDlg::UnStdLayerPropDlg(CWnd* pParent /*=NULL*/)
	: CDialog(UnStdLayerPropDlg::IDD, pParent)
{

}

UnStdLayerPropDlg::~UnStdLayerPropDlg()
{
}

void UnStdLayerPropDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_COLOR, m_BtnColor);
	DDX_Control(pDX, IDC_BTN_LINETYPE, m_BtnLinetype);
}


BEGIN_MESSAGE_MAP(UnStdLayerPropDlg, CDialog)
	ON_BN_CLICKED(IDC_BTN_COLOR, OnBnClickedBtnColor)
	ON_BN_CLICKED(IDC_BTN_LINETYPE, OnBnClickedBtnLinetype)
END_MESSAGE_MAP()


// UnStdLayerPropDlg 메시지 처리기입니다.

BOOL UnStdLayerPropDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	if(m_mode == 1)
		SetWindowText(_T("비표준 레이어 수정"));
	else if(m_mode == 2)
		SetWindowText(_T("비표준 레이어 추가"));

	if (m_post.x && m_post.y)
		SetWindowPos(NULL, m_post.x, m_post.y, 0,0, SWP_NOZORDER | SWP_NOSIZE);

	COLORREF bkColor = GetSysColor(COLOR_BTNFACE);
	m_BtnLinetype.SetBitmapMode(IDB_BITMAP_OPEN, 0, RGB(255,255,255), bkColor, 0); 
	m_BtnLinetype.SetFlat(true);
	
	rg_SetDlgData(this, IDC_EDIT_NAME, m_sName);
	SetColor(m_BtnColor, rg_atoi(m_sColor));

	RgStringArray sLWList;
	sLWList.Append(_T("Default"));
	sLWList.Append(_T("0.00"));
	sLWList.Append(_T("0.05"));
	sLWList.Append(_T("0.09"));
	sLWList.Append(_T("0.13"));
	sLWList.Append(_T("0.15"));
	sLWList.Append(_T("0.18"));
	sLWList.Append(_T("0.20"));
	sLWList.Append(_T("0.25"));
	sLWList.Append(_T("0.30"));
	sLWList.Append(_T("0.35"));
	sLWList.Append(_T("0.40"));
	sLWList.Append(_T("0.50"));
	sLWList.Append(_T("0.53"));
	sLWList.Append(_T("0.60"));
	sLWList.Append(_T("0.70"));
	sLWList.Append(_T("0.80"));
	sLWList.Append(_T("0.90"));
	sLWList.Append(_T("1.00"));
	sLWList.Append(_T("1.06"));
	sLWList.Append(_T("1.20"));
	sLWList.Append(_T("1.40"));
	sLWList.Append(_T("1.58"));
	sLWList.Append(_T("2.00"));
	sLWList.Append(_T("2.11"));
	rg_SetComboList(this, IDC_COMBO_LINEWEIGHT, &sLWList);
	rg_SetCombo(this, IDC_COMBO_LINEWEIGHT, m_sLineWeight);

	rg_SetButtonCheck(this, IDC_CHK_ON, (m_sOn == STR_LAY_ON) ? TRUE : FALSE);
	rg_SetButtonCheck(this, IDC_CHK_FREEZE, (m_sFreeze == STR_LAY_FRE) ? TRUE : FALSE);
	rg_SetButtonCheck(this, IDC_CHK_LOCK, (m_sLock == STR_LAY_LOCK) ? TRUE : FALSE);
	
	rg_SetDlgData(this, IDC_EDIT_LINETYPE, m_sLinetype);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void UnStdLayerPropDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

void UnStdLayerPropDlg::OnBnClickedBtnColor()
{
	int color = rg_atoi(m_sColor);
	if (!acedSetColorDialog(color, Adesk::kFalse, 0))	
		return;
	SetColor(m_BtnColor, color);
	m_sColor = rg_itoa(color);
}

void UnStdLayerPropDlg::OnBnClickedBtnLinetype()
{
	CRect rect;
	GetWindowRect(rect);
					
	LineTypeDlg dlg;
	dlg.m_post = CPoint(rect.left, rect.top);
	dlg.m_sPreType = m_sLinetype;
	if(dlg.DoModal() == IDOK)
	{
		AcDbObjectId linetypeId;
		if(dlg.m_ltypePathList.Length() > 0){
			linetypeId = rg_LoadLineType(dlg.m_sNewType.GetBuffer(dlg.m_sNewType.GetLength()-1), dlg.m_ltypePathList);
		}
		rg_SetDlgData(this, IDC_EDIT_LINETYPE, dlg.m_sNewType);
	}
}

void UnStdLayerPropDlg::OnOK()
{
	BOOL chk_ON = FALSE;
	BOOL chk_FREEZE = FALSE;
	BOOL chk_LOCK = FALSE;

	rg_GetDlgData(this, IDC_EDIT_NAME, m_sName);
	
	rg_GetCombo(this, IDC_COMBO_LINEWEIGHT, m_sLineWeight);

	rg_GetButtonCheck(this, IDC_CHK_ON, &chk_ON);
	rg_GetButtonCheck(this, IDC_CHK_FREEZE, &chk_FREEZE);
	rg_GetButtonCheck(this, IDC_CHK_LOCK, &chk_LOCK);
	m_sOn = (chk_ON == TRUE) ? STR_LAY_ON : STR_LAY_OFF;
	m_sFreeze = (chk_FREEZE == TRUE) ? STR_LAY_FRE : STR_LAY_NFRE;
	m_sLock = (chk_LOCK == TRUE) ? STR_LAY_LOCK : STR_LAY_NLOCK;

	rg_GetDlgData(this, IDC_EDIT_LINETYPE, m_sLinetype);

	CDialog::OnOK();
}
