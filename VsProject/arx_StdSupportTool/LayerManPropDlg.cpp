// LayerManPropDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "LayerManPropDlg.h"
#include "AcadColor.h"

// LayerManPropDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(LayerManPropDlg, CDialog)

LayerManPropDlg::LayerManPropDlg(CWnd* pParent /*=NULL*/)
	: CDialog(LayerManPropDlg::IDD, pParent)
{
	m_LayInfo = NULL;
	m_title = _T("표준 레이어 수정");

	m_iColor = 7;
}

LayerManPropDlg::~LayerManPropDlg()
{
}

void LayerManPropDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_GROUP1, m_ComGroup1);
	DDX_Control(pDX, IDC_COMBO_GROUP2, m_ComGroup2);
	DDX_Control(pDX, IDC_COMBO_GROUP3, m_ComGroup3);
	DDX_Control(pDX, IDC_BTN_COLOR, m_BtnColor);
	DDX_Control(pDX, IDC_COMBO_LINEWEIGHT, m_ComLineWeight);
	DDX_Control(pDX, IDOK, m_BtnOk);
	DDX_Control(pDX, IDCANCEL, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(LayerManPropDlg, CDialog)
	ON_CBN_SELCHANGE(IDC_COMBO_GROUP1, OnCbnSelchangeComboGroup1)
	ON_CBN_SELCHANGE(IDC_COMBO_GROUP2, OnCbnSelchangeComboGroup2)
	ON_BN_CLICKED(IDC_BTN_COLOR, OnBnClickedBtnColor)
END_MESSAGE_MAP()


// LayerManPropDlg 메시지 처리기입니다.

BOOL LayerManPropDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	SetWindowText(m_title);
	
	int index = 0;
	CString sTempGroup1 = _T("");
	POSITION pos = m_stdLayList.GetHeadPosition();
	while(pos){
		STDLAY* pLay = m_stdLayList.GetNext(pos);			
		if(index == 0 || sTempGroup1 != pLay->sGroup1){
			rg_SetCombo(this, IDC_COMBO_GROUP1, m_stdLayList.GetDefineGp(1, pLay->sGroup1));
			sTempGroup1 = pLay->sGroup1;
		}
		index++;
	}	
	rg_SetCombo(this, IDC_COMBO_GROUP1, m_stdLayList.GetDefineGp(1, m_LayInfo->sGroup1));

	OnCbnSelchangeComboGroup1();
	rg_SetCombo(this, IDC_COMBO_GROUP2, m_stdLayList.GetDefineGp(2, m_LayInfo->sGroup2));
	rg_SetCombo(this, IDC_COMBO_GROUP3, m_LayInfo->sGroup3);

	if(m_DlgMode != 2){
		m_ComGroup3.EnableWindow(false);
	}

	rg_SetCombo(this, IDC_COMBO_LEVEL, _T("1"));
	rg_SetCombo(this, IDC_COMBO_LEVEL, _T("2"));
	rg_SetCombo(this, IDC_COMBO_LEVEL, _T("3"));
	rg_SetCombo(this, IDC_COMBO_LEVEL, _T("4"));
	rg_SetCombo(this, IDC_COMBO_LEVEL, _T("5"));
	rg_SetCombo(this, IDC_COMBO_LEVEL, m_LayInfo->sLevel);

	RgStringArray slist;
	rg_strsplit(m_LayInfo->sLayer, slist, _T('-'), false);
	
	if(m_DlgMode != 2 && slist.Length() < 2)
		return FALSE;

	CString str;
	str = m_stdLayList.GetDefineSymbol(1, m_LayInfo->sGroup1);
	str += m_stdLayList.GetDefineSymbol(2, m_LayInfo->sGroup2);
	rg_SetDlgData(this, IDC_EDIT_LCODE1, str);

	if(slist.Length() >= 2){
		rg_SetDlgData(this, IDC_EDIT_LCODE2, slist[1]);
	}
	if(slist.Length() >= 3){
		rg_SetDlgData(this, IDC_EDIT_LCODE3, slist[2]);
	}
	if(slist.Length() >= 4){
		rg_SetDlgData(this, IDC_EDIT_LCODE4, slist[3]);
	}

	rg_SetDlgData(this, IDC_EDIT_LINETYPE, m_LayInfo->sLinetype);
	
	m_iColor = rg_atoi(m_LayInfo->sColor);
	SetColor(m_BtnColor, m_iColor);
	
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
	rg_SetCombo(this, IDC_COMBO_LINEWEIGHT, m_LayInfo->sLweight);

	rg_SetDlgData(this, IDC_EDIT_DOC, m_LayInfo->sDoc);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void LayerManPropDlg::SetColor(CAcadColorButton& rCButn, int nClr)
{
	rCButn.SetWindowText(AcadColorText(nClr, TRUE));

	if (nClr==256 || nClr==0)
		rCButn.SetBkColor(AcadRgb(7));
	else
		rCButn.SetBkColor(AcadRgb(nClr));
}

void LayerManPropDlg::OnCbnSelchangeComboGroup1()
{
	CString sGp1 = _T(""), sGp2 = _T("");
	rg_GetCombo(this, IDC_COMBO_GROUP1, sGp1);
	sGp1 = rg_strTrim(sGp1, 0, _T(':'), -1);
	rg_DeleteAllCombo(this, IDC_COMBO_GROUP2);

	int index = 0;
	CString sTempGroup2 = _T("");
	POSITION pos = m_stdLayList.GetHeadPosition();
	while(pos){
		STDLAY* pLay = m_stdLayList.GetNext(pos);			
		if(sGp1 == pLay->sGroup1 && sTempGroup2 != pLay->sGroup2){
			rg_SetCombo(this, IDC_COMBO_GROUP2, m_stdLayList.GetDefineGp(2,  pLay->sGroup2));
			sTempGroup2 = pLay->sGroup2;
		}
		index++;
	}	
	
	rg_SetCombo(this, IDC_COMBO_GROUP2, m_stdLayList.GetDefineGp(2, m_LayInfo->sGroup2));
	OnCbnSelchangeComboGroup2();
}

void LayerManPropDlg::OnCbnSelchangeComboGroup2()
{
	CString sGp2 = _T("");
	rg_GetCombo(this, IDC_COMBO_GROUP2, sGp2);
	sGp2 = rg_strTrim(sGp2, 0, _T(':'), -1);

	rg_DeleteAllCombo(this, IDC_COMBO_GROUP3);

	int index = 0;
	CString sTempGroup3 = _T("");
	POSITION pos = m_stdLayList.GetHeadPosition();
	while(pos){
		STDLAY* pLay = m_stdLayList.GetNext(pos);			
		if(sGp2 == pLay->sGroup2 && sTempGroup3 != pLay->sGroup3){
			rg_SetCombo(this, IDC_COMBO_GROUP3, pLay->sGroup3);
		}
		index++;
	}	
}

void LayerManPropDlg::OnBnClickedBtnColor()
{
	if (!acedSetColorDialog(m_iColor, Adesk::kFalse, 0))	
		return;

	SetColor(m_BtnColor, m_iColor);
}

void LayerManPropDlg::OnOK()
{
	int in = 0;
	CString sGp1 = _T(""), sGp2 = _T(""), sGp3 = _T(""), sLevel;
	CString sLW = _T(""), sDoc = _T("");
	CString sLay = _T(""), sCode1 = _T(""), sCode2 = _T(""), sCode3 = _T(""), sCode4 = _T("");

	rg_GetCombo(this, IDC_COMBO_GROUP1, sGp1);
	sGp1 = rg_strTrim(sGp1, 0, _T(':'), -1);
	rg_GetCombo(this, IDC_COMBO_GROUP2, sGp2);
	sGp2 = rg_strTrim(sGp2, 0, _T(':'), -1);
	rg_GetCombo(this, IDC_COMBO_GROUP3, sGp3);
	rg_GetCombo(this, IDC_COMBO_LEVEL, sLevel);
	rg_GetCombo(this, IDC_COMBO_LINEWEIGHT, sLW);
	rg_GetDlgData(this, IDC_EDIT_DOC, sDoc);
	
	rg_GetDlgData(this, IDC_EDIT_LCODE1, sCode1);
	rg_GetDlgData(this, IDC_EDIT_LCODE2, sCode2);
	rg_GetDlgData(this, IDC_EDIT_LCODE3, sCode3);
	rg_GetDlgData(this, IDC_EDIT_LCODE4, sCode4);

	//---> 첫번재 필드 검사
	if(sCode1.IsEmpty()){
		AfxMessageBox(_T("AB필드는 반드시 입력해야 합니다."));
		return;
	}
	if(sCode1.GetLength() != 2 || rg_isAlpha(sCode1[0]) == 0 ||
	   (rg_isAlpha(sCode1[1]) == 0 && rg_isDigit(sCode1[1]) == 0))
	{
		AfxMessageBox(_T("AB필드가 표준 포멧이 아닙니다."));
		return;
	}

	//---> 두번재 필드 검사
	if(sCode2.IsEmpty()){
		AfxMessageBox(_T("CCCC필드는 반드시 입력해야 합니다."));
		return;
	}
	if(sCode2.GetLength() > 4 || sCode2.GetLength() < 1)
	{
		AfxMessageBox(_T("CCCC필드가 표준 포멧이 아닙니다."));
		return;
	}
	for(in=0; in<sCode2.GetLength(); in++)
	{
		if(rg_isAlpha(sCode2[in]) == 0 && rg_isDigit(sCode2[in]) == 0){
			AfxMessageBox(_T("CCCC필드가 표준 포멧이 아닙니다."));
			return;
		}	
	}

	//---> 세번재 필드 검사
	if(sCode3.GetLength() > 4)
	{
		AfxMessageBox(_T("DDDD필드가 표준 포멧이 아닙니다."));
		return;
	}
	for(in=0; in<sCode3.GetLength(); in++)
	{
		if(rg_isAlpha(sCode3[in]) == 0 && rg_isDigit(sCode3[in]) == 0){
			AfxMessageBox(_T("DDDD필드가 표준 포멧이 아닙니다."));
			return;
		}	
	}

	if(sDoc.GetLength() > 50){
		AfxMessageBox(_T("설명은 50자 이내로 설정해주십시요."));
		return;
	}

	sLay = sCode1; 
	sLay += _T("-");
	sLay += sCode2;
	if(!sCode3.IsEmpty()){
		sLay += _T("-");
		sLay += sCode3;
	}
	if(!sCode4.IsEmpty()){
		sLay += _T("-");
		sLay += sCode4;
	}

	if(m_DlgMode == 1){
		if(m_stdLayList.HasData(sLay, m_LayInfo->sLayer)){
			AfxMessageBox(_T("입력한 레이어는 이미 표준 레이어에 등록되어 있습니다."));
			return;
		}
	}
	else
	{
		if(m_stdLayList.HasData(sLay, _T(""))){
			AfxMessageBox(_T("입력한 레이어는 이미 표준 레이어에 등록되어 있습니다."));
			return;
		}
	}

	m_LayInfo->Set(sLevel, sLay, m_LayInfo->sType, rg_itoa(m_iColor), m_LayInfo->sLinetype, sLW, sDoc, sGp1, sGp2, sGp3);

	CDialog::OnOK();
}
