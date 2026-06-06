//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
// 
//					2002/02/08  by iknow
//
//////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "aced.h"


#include "rxmfcapi.h"
#include "arx.h"
#include "Function.h"		// 계산기 모듈...
#include "CpCalcDlg.h"
#include "CPcalcMain.h"		// 메인함수 사용..
#include "Utility.h"



CCpCalcDlg* _dlg = NULL; // Dlg.h에서 extern으로 선언....

const TCHAR inifile[] = _T("CPCFG.info");		//-- by iknow... 2003.11.07 --//
const TCHAR section[] = _T("TextCalc");


/////////////////////////////////////////////////////////////////////////////
// CCpCalcDlg dialog


CCpCalcDlg::CCpCalcDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCpCalcDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCpCalcDlg)

	m_txtheight = 3.0;
	m_chk_comma = TRUE;
	m_chk_style = FALSE;
	m_edt_decimal = 2;
	m_formula = _T("");
	m_result = _T("");

	//}}AFX_DATA_INIT

}

void CCpCalcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCpCalcDlg)
//	DDX_Control(pDX, IDC_PLUS, m_plus);
	DDX_Control(pDX, IDC_CMB_TXTSTYLE, cmb_txtstyle);
	DDX_Control(pDX, IDC_SPIN_DECIMAL, m_spinCtrl);
	DDX_Text(pDX, IDC_EDT_DECIMAL, m_edt_decimal);
	DDV_MinMaxInt(pDX, m_edt_decimal, 0, 9);
	DDX_Text(pDX, IDC_EDT_TXTHEIGHT, m_txtheight);
	DDX_Check(pDX, IDC_CHK_COMMA, m_chk_comma);
	DDX_Check(pDX, IDC_CHK_STYLE, m_chk_style);
	DDX_Text(pDX, IDC_EDT_FORMULA, m_formula);
	DDX_Text(pDX, IDC_EDT_RESULT, m_result);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCpCalcDlg, CDialog)
	//{{AFX_MSG_MAP(CCpCalcDlg)
	ON_BN_CLICKED(IDC_PLUS, OnPlus)
	ON_BN_CLICKED(IDC_MINUS, OnMinus)
	ON_BN_CLICKED(IDC_TIME, OnTime)
	ON_BN_CLICKED(IDC_DIVIDE, OnDivide)	
	ON_BN_CLICKED(IDC_EQUAL, OnEqual)
	ON_BN_CLICKED(IDC_OPEN, OnOpen)
	ON_BN_CLICKED(IDC_CLOSE, OnClose)
	ON_BN_CLICKED(IDC_CLEAR, OnClear)
	ON_BN_CLICKED(IDOK, OnOk)
	ON_BN_CLICKED(IDC_SELECT, OnTextSelect)
	ON_BN_CLICKED(IDC_OUTPUT, OnTextOut)
	ON_BN_CLICKED(IDC_CHK_STYLE, OnChkStyle)
	ON_MESSAGE( WM_ACAD_KEEPFOCUS, onAcadKeepFocus )
	ON_BN_CLICKED(IDC_CHK_COMMA, OnChkComma)
	ON_EN_CHANGE(IDC_EDT_FORMULA, OnChangeEdtFormula)
	ON_CBN_SELCHANGE(IDC_CMB_TXTSTYLE, OnSelchangeCmbTxtstyle)
	ON_EN_CHANGE(IDC_EDT_TXTHEIGHT, OnChangeEdtTxtheight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DECIMAL, OnDeltaposSpinDecimal)
	ON_EN_KILLFOCUS(IDC_EDT_FORMULA, OnKillfocusEdtFormula)
	ON_EN_SETFOCUS(IDC_EDT_FORMULA, OnSetfocusEdtFormula)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCpCalcDlg message handlers


void CCpCalcDlg::PostNcDestroy( )
{
	delete this;
}

BOOL CCpCalcDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN) {
		if(GetKeyState(VK_SHIFT)<0) {	// VK_SHIFT 쓰려면 앞쪽으로 먼저 사용함.
			switch (pMsg->wParam) {
			case 0x39 :			simulateClick(IDC_OPEN);	return TRUE;
			case 0x30 :			simulateClick(IDC_CLOSE);	return TRUE;
			case 0x38 :			simulateClick(IDC_TIME);	return TRUE;
			case 0xbb :			simulateClick(IDC_PLUS);	return TRUE;
			case VK_DELETE :	simulateClick(IDC_CLEAR);	return TRUE;
			}
		}
		switch (pMsg->wParam) {
		case VK_SPACE :		OnOk();						return TRUE;
		case 0x52 :			simulateClick(IDC_OUTPUT);	return TRUE;
		case 0x53 :			simulateClick(IDC_SELECT);	return TRUE;
		case VK_ADD :		simulateClick(IDC_PLUS);	return TRUE;
		case 0xbd : // -
		case VK_SUBTRACT :	simulateClick(IDC_MINUS);	return TRUE;
		case 0x58 : // X
		case VK_MULTIPLY :	simulateClick(IDC_TIME);	return TRUE;
		case 0xbf : // /
		case VK_DIVIDE :	simulateClick(IDC_DIVIDE);	return TRUE;
		case 0xbb : // =
		case VK_RETURN :	simulateClick(IDC_EQUAL);	return TRUE;			
		}
	}
	if (pMsg->message == WM_KEYDOWN && !focusAtEdit()) {
		switch (pMsg->wParam) {
		case 0x30 :			
		case VK_NUMPAD0 :	sendChar(_T('0'));	return TRUE;
		case 0x31 :			
		case VK_NUMPAD1 :	sendChar(_T('1'));	return TRUE;
		case 0x32 :			
		case VK_NUMPAD2 :	sendChar(_T('2'));	return TRUE;
		case 0x33 :			
		case VK_NUMPAD3 :	sendChar(_T('3'));	return TRUE;
		case 0x34 :			
		case VK_NUMPAD4 :	sendChar(_T('4'));	return TRUE;
		case 0x35 :			
		case VK_NUMPAD5 :	sendChar(_T('5'));	return TRUE;
		case 0x36 :			
		case VK_NUMPAD6 :	sendChar(_T('6'));	return TRUE;
		case 0x37 :			
		case VK_NUMPAD7 :	sendChar(_T('7'));	return TRUE;
		case 0x38 :			
		case VK_NUMPAD8 :	sendChar(_T('8'));	return TRUE;
		case 0x39 :			
		case VK_NUMPAD9 :	sendChar(_T('9'));	return TRUE;
		case VK_BACK :		OnBack();		return TRUE;
		case VK_DECIMAL :	sendChar(_T('.'));	return TRUE;
		case VK_DELETE :	simulateClick(IDC_CLEAR);	return TRUE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CCpCalcDlg::simulateClick(UINT id)
{
	GetDlgItem(id)->SendMessage(WM_LBUTTONDOWN,0,0);
	Sleep(40);
	GetDlgItem(id)->SendMessage(WM_LBUTTONUP,0,0);
}


void CCpCalcDlg::sendChar(TCHAR ch)
{
	setFocusAtFormula();
	GetDlgItem(IDC_EDT_FORMULA)->SendMessage(WM_CHAR, ch,0L);
}


bool CCpCalcDlg::focusAtEdit()
{
    CWnd *pWnd = GetFocus();
    if (pWnd == NULL)
		return false;

	switch (pWnd->GetDlgCtrlID()) {
	case IDC_EDT_FORMULA :
	case IDC_EDT_DECIMAL :
	case IDC_EDT_TXTHEIGHT :
		return true;	
	default :
		return false;
	}
}

void CCpCalcDlg::setFocusAtFormula()
{
	CWnd *pWnd = GetFocus();
    if (pWnd == NULL)
		return;
	else if (pWnd->GetDlgCtrlID() != IDC_EDT_FORMULA)
		GetDlgItem(IDC_EDT_FORMULA)->SetFocus( );	// SendMessage(WM_SETFOCUS,0L,0L)는 잘안먹음.
}


BOOL CCpCalcDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	GetDlgItem(IDOK)->SetFocus( );

	m_spinCtrl.SetRange(0,9);

	LoadProfile();	
	LoadTxtStyle(m_txtstyle);

	GetDlgItem(IDC_CMB_TXTSTYLE)->EnableWindow(m_chk_style);  // 변수대로.대화상자셋.
	GetDlgItem(IDC_EDT_TXTHEIGHT)->EnableWindow(m_chk_style);

	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

//-- by iknow... 2003.11.07 --//
// 프로필을 이동하고 저장위치 이동.

void CCpCalcDlg::LoadProfile()	//-- by iknow... 2003.11.07 --//
{
	TCHAR fpath[256];
	_stprintf(fpath, _T("%s\\%s"), acpxDataLocation(8), inifile);

	_LoadPro(section, _T("COMMA"), (bool&)m_chk_comma, 1, fpath);  // 2007.1 x64 Migration
	_LoadPro(section, _T("DECIMAL"), m_edt_decimal, 2, fpath);
	_LoadPro(section, _T("STYLE"), (bool&)m_chk_style, 0, fpath);  // 2007.1 x64 Migration  
	_LoadPro(section, _T("TXTSTYLE"), m_txtstyle, _T("HGTXT"), fpath);
	_LoadPro(section, _T("TXTHEIGHT"), m_txtheight, 3.0, fpath);	
	UpdateData(FALSE);
}

void CCpCalcDlg::SaveProfile()
{
	UpdateData(TRUE);
	TCHAR fpath[256];
	_stprintf(fpath, _T("%s\\%s"), acpxDataLocation(8), inifile);

	_SavePro(section, _T("COMMA"), (bool)m_chk_comma, fpath);  // 2007.1 x64 Migration
	_SavePro(section, _T("DECIMAL"), m_edt_decimal, fpath);
	_SavePro(section, _T("STYLE"), (bool)m_chk_style, fpath);  // 2007.1 x64 Migration
	_SavePro(section, _T("TXTSTYLE"), m_txtstyle, fpath);
	_SavePro(section, _T("TXTHEIGHT"), m_txtheight, fpath);	
}


void CCpCalcDlg::OnChkComma() 
{
	// TODO: Add your control notification handler code here
	setDecimalVal();
	m_chk_comma = 1 - m_chk_comma;
	UpdateData(FALSE);

	if (m_chk_comma) {
		m_formula = CCpCalcMain::remComma2Num(m_formula);
		m_result = CCpCalcMain::remComma2Num(m_result);
		m_formula = CCpCalcMain::addComma2Num(m_formula);
		m_result = CCpCalcMain::addComma2Num(m_result);
	}
	else {
		m_formula = CCpCalcMain::remComma2Num(m_formula);
		m_result = CCpCalcMain::remComma2Num(m_result);
	}
	UpdateData(FALSE);
}

void CCpCalcDlg::OnChkStyle() 
{
	setDecimalVal();

	m_chk_style = 1 - m_chk_style;

	UpdateData(FALSE);

	GetDlgItem(IDC_CMB_TXTSTYLE)->EnableWindow(m_chk_style);
	GetDlgItem(IDC_EDT_TXTHEIGHT)->EnableWindow(m_chk_style);

	LoadTxtStyle(m_txtstyle);
	OnSelchangeCmbTxtstyle();
}


int CCpCalcDlg::LoadTxtStyle(CString& txtstyle)
{
	struct resbuf *style, *tmp;

	cmb_txtstyle.ResetContent();

	style =  ads_tblnext(_T("STYLE"), 1); //시작
	while (style) {
		for (tmp = style; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp) {
			cmb_txtstyle.AddString(tmp->resval.rstring);
		}
		ads_relrb(style);
		style = ads_tblnext(_T("STYLE"), 0); //계속 찾기
	}
	int count = cmb_txtstyle.GetCount();
	if (count) {
		int index = cmb_txtstyle.FindString(-1, txtstyle);
		if (index != CB_ERR)
			cmb_txtstyle.SetCurSel(index);
		else {
			cmb_txtstyle.SetCurSel(0);
			cmb_txtstyle.GetWindowText(txtstyle);
		}
	}
	return count;
}

bool CCpCalcDlg::addstring(CString& strItem)
{
	CString tmp = strItem;
//-- by iknow... 2004.03.09 --//
	//CCpCalcMain::remCharacter(tmp, OPEN);            // ryu code // ()를 적용하기 위해서 막음.
	//CCpCalcMain::remCharacter(tmp, CLOSE);           // ryu code // ()를 적용하기 위해서 막음.
	CCpCalcMain::remCharacter(tmp, UNKNOWN_C);		   //UNKNOWN
//	tmp = CCpCalcMain::remUnknownChar(tmp);					

	if (m_chk_comma) {
		tmp = CCpCalcMain::remComma2Num(tmp);
		tmp = CCpCalcMain::addComma2Num(tmp);
	}
	else
		tmp = CCpCalcMain::remComma2Num(tmp);
	m_formula += tmp;
	return true;
}


bool
CCpCalcDlg::stringHasChar(CString& string, TCHAR ch)
{
	UpdateData(FALSE);

	if(string.Find(ch) == -1)
		return false;
	else
		return true;
}

void
CCpCalcDlg::replaceString(CString& string, TCHAR c_old, TCHAR c_new)
{
	UpdateData(FALSE);

	while(stringHasChar(string, c_old))	{	
		int num = string.Find(c_old);
		string.SetAt(num, c_new);
	}
}

void CCpCalcDlg::setDecimalVal()
{
	CString tmp;
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDT_DECIMAL);
	pEdit -> GetWindowText(tmp);
	if (_ttoi(tmp) > 9)
		m_edt_decimal = 9;
	else if (_ttoi(tmp) < 0)
		m_edt_decimal = 0;
	else m_edt_decimal = _ttoi(tmp);
	UpdateData(FALSE);
}



void CCpCalcDlg::OnChangeEdtFormula() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);	
}

void CCpCalcDlg::OnSelchangeCmbTxtstyle() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	cmb_txtstyle.GetLBText(cmb_txtstyle.GetCurSel(), m_txtstyle);
	UpdateData(FALSE);
}

void CCpCalcDlg::OnChangeEdtTxtheight() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
}



void CCpCalcDlg::OnDeltaposSpinDecimal(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	// TODO: Add your control notification handler code here

//	UpdateData(TRUE);

	setDecimalVal();

	*pResult = 0;
}


void CCpCalcDlg::OnKillfocusEdtFormula() 
{
	saveCaretPos();
}

void CCpCalcDlg::OnSetfocusEdtFormula() 
{
	restoreCaretPos();
}

void CCpCalcDlg::saveCaretPos()
{
	CEdit* pEdit = (CEdit*)(GetDlgItem(IDC_EDT_FORMULA));
	point = pEdit -> GetCaretPos();
}

void CCpCalcDlg::restoreCaretPos()
{
	CEdit* pEdit = (CEdit*)(GetDlgItem(IDC_EDT_FORMULA));
	pEdit -> SetCaretPos(point);
}



void CCpCalcDlg::OnTextSelect() 
{
	// TODO: Add your control notification handler code here
	setDecimalVal();
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);  // 캐드로 포커스 주기.
	icedPostCommand(_T("_TextSel"));

	SendMessage(WM_CHAR, VK_END, 0L);

}

void CCpCalcDlg::OnTextOut()
{
	// TODO: Add your control notification handler code here
	setDecimalVal();
	if (!calcFormula())	// 출력전 계산을 기본으로 수행
		return;

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("_TextOut"));
}


void CCpCalcDlg::OnOk() 
{
	// TODO: Add your control notification handler code here
	setDecimalVal();
	SaveProfile();
	icedPostCommand(_T("_TextCalc"));
}

void CCpCalcDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	setDecimalVal();
	SaveProfile();
	icedPostCommand(_T("_TextCalc"));
}


// 사칙연산... 캐럿의 위치가 중요.. 캐럿의 위치가 변하지 않도록.
// 캐럿의 위치를 찾아서.


void CCpCalcDlg::replaceOrSend(TCHAR ch)
{
	if (stringHasChar(m_formula, _T('?'))) {
		replaceString(m_formula, _T('?'), ch);
		caretMove2End();
	}
	else 
		GetDlgItem(IDC_EDT_FORMULA)->SendMessage(WM_CHAR, ch,0L);	
}


void CCpCalcDlg::caretMove2End()
{
	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDT_FORMULA);
	int ln = _dlg->m_formula.GetLength();
	pEdit->SetSel(ln,ln);
	UpdateData(FALSE);
}

void CCpCalcDlg::OnPlus() 
{
	UpdateData(TRUE);
	setFocusAtFormula();
	replaceOrSend(_T('+'));
}


void CCpCalcDlg::OnMinus() 
{
	UpdateData(TRUE);
	setFocusAtFormula();
	replaceOrSend(_T('-'));
}

void CCpCalcDlg::OnTime() 
{
	UpdateData(TRUE);
	setFocusAtFormula();
	replaceOrSend(_T('x'));
}

void CCpCalcDlg::OnDivide() 
{
	UpdateData(TRUE);
	setFocusAtFormula();
	replaceOrSend(_T('/'));
}


void CCpCalcDlg::OnOpen()
{
	setFocusAtFormula();
	GetDlgItem(IDC_EDT_FORMULA)->SendMessage(WM_CHAR, _T('('),0L);
}

void CCpCalcDlg::OnClose() 
{
	setFocusAtFormula();
	GetDlgItem(IDC_EDT_FORMULA)->SendMessage(WM_CHAR, _T(')'),0L);	
}

void CCpCalcDlg::OnClear()
{
	setFocusAtFormula();

	m_formula = _T("");
	m_result = _T("");

	UpdateData(FALSE);
}


void CCpCalcDlg::OnBack() // 백스페이스시.. 한자 줄여서 넣기..
{
	setFocusAtFormula();
	
	UpdateData(TRUE);
	if (!m_formula.IsEmpty()) {	
		m_formula = m_formula.Left((m_formula.GetLength()) - 1);
		UpdateData(FALSE);
	}
	caretMove2End();
}

void CCpCalcDlg::OnEqual()
{
	if (!calcFormula())
		return;

	CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDT_RESULT);
	pEdit->SetFocus();
	pEdit->SetSel(0,-1);
}


BOOL CCpCalcDlg::calcFormula()
{
	UpdateData(TRUE);
	setFocusAtFormula();

	if (m_formula.IsEmpty()) {
		AfxMessageBox(_T("계산할 수식을 입력하세요!     "));
		GetDlgItem(IDC_EQUAL)->SetFocus(); // 캐럿 이동오류 방지
		return FALSE;
	}

	if (m_formula.FindOneOf(_T("=")) != -1) {
		AfxMessageBox(_T("수식이 바르지 않습니다!     "));
		GetDlgItem(IDC_EQUAL)->SetFocus();	// 캐럿 이동오류 방지
		return FALSE;
	}
//-- by iknow... 2004.03.09 --//
	CCpCalcMain::remCharacter(m_formula, UNKNOWN_C);
//	m_formula = CCpCalcMain::remUnknownChar(m_formula);

	UpdateData(FALSE);

	CFunction calc;

//-- by iknow... 2007.5.9 --//  수식이 길어질 경우 다운되는 현상...
	if (m_formula.GetLength() > 1024)	
	{
		AfxMessageBox(_T("수식이 너무 깁니다!     "));
		GetDlgItem(IDC_EQUAL)->SetFocus();	// 캐럿 이동오류 방지
		return FALSE;
	}
	double result = calc.Run(m_formula.GetBuffer(0));
	result = CheckDoubleError(result,m_edt_decimal);

	m_formula.ReleaseBuffer();
	//TCHAR szbuf[256]=_T("\0");
	//_tcscpy(szbuf, m_formula);
	//double result = calc.Run(szbuf);
	if (result == NULL) {					//-- by iknow... 2003.06.23 --//
		setFocusAtFormula();
		return FALSE;
	}
	setDecimalVal();
	CString ci, tmp;
	tmp.Format(_T("0.%d"), m_edt_decimal);
	ci = _T('%') + tmp + _T('f');
	m_result.Format(ci, result);

	if (m_chk_comma)
		m_result = CCpCalcMain::addComma2Num(m_result);

	UpdateData(FALSE);
	return TRUE;
}
