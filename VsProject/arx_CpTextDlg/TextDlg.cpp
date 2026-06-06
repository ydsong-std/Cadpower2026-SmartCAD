// TextDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TextDlg.h"
#include "math.h"
#include <AcExtensionModule.h>
#include "textdlgopt.h"
//#include "extDxfLib.h"
#include "textentmake.h"
#include "string.h"
#include "ctype.h"
#include "aced.h"
//#include "layer.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTextDlg dialog

#ifndef GMRADIAN
#define GMRADIAN 0.017453288888889
#endif

//수정시 고려사항....
//사용자의 혼란을 막기 위해서... 선택한 개체들의 위치에 대한 Sort 필요..
//그에 따른 정보 구성 및 정확한 수정이 요구...
void TabToSpace(TCHAR str[257])  
{
	int length = _tcslen(str);  
	int i, j;
	TCHAR tmp[257];  

	for (i=0; i<length; i++) {
		if (str[i] == _T('\t')) {  
			_tcscpy(tmp, &str[i+1]);  
			for (j=i; j<i+4; j++)
				str[j] = _T(' ');  
			_tcscpy(&str[j], tmp);  
			i = j-1;
			length = _tcslen(str);  
		}
	}
}

CTextDlg::CTextDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTextDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTextDlg)
	m_linespace = 0.0;
	m_angle = 0.0;
	m_height = 0.0;
	m_width = 0.0;
	m_winheight = 0.0;
	m_winwidth = 0.0;
	m_set_space = 0;
	m_anglechk = FALSE;
	m_colorchk = FALSE;
	m_heightchk = FALSE;
	m_layerchk = FALSE;
	m_stylechk = FALSE;
	m_verchk = FALSE;
	m_widthchk = FALSE;
	m_horchk = FALSE;
	m_vjustify = -1;
	m_hjustify = -1;
	//}}AFX_DATA_INIT
	m_color = -1;
	m_layer = _T("0");  
	m_style = _T("STANDARD");  
	m_option = 0;
}

CTextDlg::~CTextDlg()
{
}

void CTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTextDlg)
	DDX_Control(pDX, IDC_LAYER_COMBO, m_layercombo);
	DDX_Control(pDX, IDC_STYLE_COMBO, m_stylecombo);
	DDX_Text(pDX, IDC_SPACE_HT_E, m_linespace);
	DDX_Text(pDX, IDC_ANGLE_E, m_angle);
	DDX_Text(pDX, IDC_HEIGHT_E, m_height);
	DDX_Text(pDX, IDC_WIDTH_E, m_width);
	DDX_Text(pDX, IDC_SPACE_WIN_H_E, m_winheight);
	DDX_Text(pDX, IDC_SPACE_WIN_W_E, m_winwidth);
	DDX_Radio(pDX, IDC_SPACE_RADIO1, m_set_space);
	DDX_Check(pDX, IDC_ANGLE_CHECK, m_anglechk);
	DDX_Check(pDX, IDC_COLOR_CHECK, m_colorchk);
	DDX_Check(pDX, IDC_HEIGHT_CHECK, m_heightchk);
	DDX_Check(pDX, IDC_LAYER_CHECK, m_layerchk);
	DDX_Check(pDX, IDC_STYLE_CHECK, m_stylechk);
	DDX_Check(pDX, IDC_VER_ALIGN_CHECK, m_verchk);
	DDX_Check(pDX, IDC_WIDTH_CHECK, m_widthchk);
	DDX_Check(pDX, IDC_HOR_ALIGN_CHECK, m_horchk);
	DDX_Radio(pDX, IDC_VJUST_BTN1, m_vjustify);
	DDX_Radio(pDX, IDC_JUST_BTN1, m_hjustify);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTextDlg, CDialog)
	//{{AFX_MSG_MAP(CTextDlg)
	ON_BN_CLICKED(IDC_HT_PICK_B, OnHtPickB)
	ON_BN_CLICKED(IDC_WIN_PICK_B, OnWinPickB)
	ON_BN_CLICKED(IDC_SPACE_RADIO1, OnSpaceRadio1)
	ON_BN_CLICKED(IDC_SPACE_RADIO2, OnSpaceRadio2)
	ON_BN_CLICKED(IDC_COLOR_B, OnColorB)
	ON_NOTIFY(EN_SELCHANGE, IDC_RICHEDIT, OnSelchangeRichedit)
	ON_BN_CLICKED(IDC_FILE_OPEN, OnFileOpen)
	ON_BN_CLICKED(IDC_FILE_SAVE, OnFileSave)
	ON_CBN_SELCHANGE(IDC_LAYER_COMBO, OnSelchangeLayerCombo)
	ON_BN_CLICKED(IDC_ALL_OFF, OnAllOff)
	ON_BN_CLICKED(IDC_ALL_ON, OnAllOn)
	ON_BN_CLICKED(IDC_ANGLE_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_CLEAREDIT, OnClearedit)
	ON_EN_UPDATE(IDC_RICHEDIT, OnUpdateRichedit)
	ON_EN_CHANGE(IDC_RICHEDIT, OnChangeRichedit)
	ON_BN_CLICKED(IDC_COLOR_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_HEIGHT_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_HOR_ALIGN_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_LAYER_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_STYLE_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_VER_ALIGN_CHECK, OnButtonUpdate)
	ON_BN_CLICKED(IDC_WIDTH_CHECK, OnButtonUpdate)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTextDlg message handlers
void CTextDlg::OnOK() 
{
	UpdateData(true);
	_TDO.RemoveAllText();
	
	int count = m_richedit.GetLineCount();
	int i;

//-- by iknow... 2003.09.16 --//
//	한글자일 경우 문자가 깨지는 일이 발생하여 수정.
	int maxlen=1024;
	int length;
	TCHAR *text=NULL;  
	for (i=0; i<count; i++) {
		text = (TCHAR *)malloc(sizeof(TCHAR)*maxlen+1);  
		memset(text, _T('\0'), maxlen);  
		length = m_richedit.GetLine(i, text, maxlen);
		text[length] = _T('\0');  
		TabToSpace(text);
		if (_tcslen(text) > 0)	_TDO.AddText(text);   
		free(text);
	}

//	int length=0;
//	char *text=NULL;
//	for (i=0; i<count; i++) {
//		length = m_richedit.LineLength(m_richedit.LineIndex(i));
//		text = (char *)malloc(sizeof(char)*length+1);
//		memset(text, '\0', length);
//		m_richedit.GetLine(i, text, length);
//		text[length] = '\0';
//		TabToSpace(text);
//		if (strlen(text) > 0) _TDO.AddText(text);
//		free(text);
//	}
	m_stylecombo.GetLBText(m_stylecombo.GetCurSel(), m_style);
	m_layercombo.GetLBText(m_layercombo.GetCurSel(), m_layer);
	CDialog::OnOK();
}

void CTextDlg::OnCancel() 
{
	CDialog::OnCancel();
}

BOOL CTextDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	InitBmpBtn();
	
	m_richedit.SubclassDlgItem(IDC_RICHEDIT, this);
	m_richedit.Initialize((m_option == 1) ? 1 : 0);

	Init_Style();
	Init_Layer();
	Set_Color(); //m_color에 현재 스타일의 색상값을 초기화 한다.

	m_colorbtn.Attach(IDC_COLOR_B, this);
	m_colorbtn.SetBkColor(GetRGBColor(m_color));

	if (m_option) Init_RichEdit();
	if (m_option == 1) ((CButton *)GetDlgItem(IDC_MODIFY_CHECK))->SetCheck(0);
	DisplayLineCount();
	ModButtonStatus();//수정여부에 따른 기타 버튼 설정
	ButtonStatus(); //Button 상태 설정
	m_richedit.SetFocus();
	UpdateData(false);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTextDlg::InvalidateID(int nID)
{
	((CWnd *)GetDlgItem(nID))->Invalidate();
}

void CTextDlg::SetParaFormat(WORD para)
{
	/*CHARRANGE cr;
	PARAFORMAT pf;
	m_richedit.GetSel(cr); //선택된 영역을 가져온다.
	m_richedit.HideSelection(TRUE, FALSE); //선택을 보이지 않게...
	m_richedit.SetSel(0,-1); //해당 라인 전체를 선택

	m_richedit.GetParaFormat(pf);
	pf.dwMask = PFM_ALIGNMENT;
	pf.wAlignment = para;
	m_richedit.SetParaFormat(pf);

	m_richedit.SetSel(cr);
	m_richedit.HideSelection(FALSE, FALSE);
	m_richedit.SetFocus();*/
}

void CTextDlg::OnHtPickB() 
{
	UpdateData(true);
	CWnd *pWnd = GetParent();
	pWnd->EnableWindow(true);
	ShowWindow(SW_HIDE);
	/////////////////////////////////////////////////////////////////////////
	int status;
	ads_point p1, p2;
	ads_printf(_T("\n>> 줄간격 설정.."));  
	status = GetPoint(NULL, _T("\n시작점: "), p1);  

	if (status==RTNONE)	{
		p1[X] = p1[Y] = p1[Z] = 0.0;
		//ads_printf("<0, 0, 0>");
		status = RTNORM;
	}

	if (status!=RTNORM) {
		ads_printf(_T("\n입력 취소."));  
		pWnd->EnableWindow(false);
		ShowWindow(SW_SHOW);
		return;
	}
	//ads_printf("<%lf, %lf>", p1[X], p1[Y]);

	status = GetPoint(p1, _T("\n끝점: "), p2);  
	switch (status) {
	case RTNONE :
		ads_printf(_T("입력 취소."));  
		break;
	case RTNORM :
		//ads_printf("<%lf, %lf>\n", p2[X], p2[Y]);
		m_linespace = ads_distance(p1, p2);
		UpdateData(false);
		break;
	}
		
	///////////////////////////////////////////////////////////////////////////
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}

void CTextDlg::OnWinPickB() 
{
	UpdateData(true);
	CWnd *pWnd = GetParent();
	pWnd->EnableWindow(true);
	ShowWindow(SW_HIDE);
	/////////////////////////////////////////////////////////////////////////
	int status;
	ads_point p1, p2;
	status = GetPoint(NULL, _T("\n>> 영역 설정..\n영역 대각선 시작점: "), p1);  

	if (status==RTNONE)	{
		p1[X] = p1[Y] = p1[Z] = 0.0;
		//ads_printf("<0, 0, 0>");
		status = RTNORM;
	}

	if (status!=RTNORM) {
		ads_printf(_T("\n입력 취소."));  
		pWnd->EnableWindow(false);
		ShowWindow(SW_SHOW);
		return;
	}
	//ads_printf("<%lf, %lf>", p1[X], p1[Y]);

	status = GetCorner(p1, _T("\n영역 대각선 끝점: "), p2);  
	switch (status) {
	case RTNONE :
		ads_printf(_T("입력 취소."));  
		break;
	case RTNORM :
		//ads_printf("<%lf, %lf>\n", p2[X], p2[Y]);
		m_winwidth = ads_real(p2[X] - p1[X]);
		m_winwidth = fabs(m_winwidth);
		m_winheight = ads_real(p2[Y] - p1[Y]);
		m_winheight = fabs(m_winheight);
		UpdateData(false);
		break;
	}
		
	///////////////////////////////////////////////////////////////////////////
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}

void CTextDlg::OnSpaceRadio1() 
{
	m_set_space = 0;
	((CWnd *)GetDlgItem(IDC_HT_PICK_B))->EnableWindow(true);
	((CWnd *)GetDlgItem(IDC_WIN_PICK_B))->EnableWindow(false);
}

void CTextDlg::OnSpaceRadio2() 
{
	m_set_space = 1;
	((CWnd *)GetDlgItem(IDC_HT_PICK_B))->EnableWindow(false);
	((CWnd *)GetDlgItem(IDC_WIN_PICK_B))->EnableWindow(true);
}

void CTextDlg::Init_Style()
{
	struct resbuf *style, *tmp;

	style = ads_tblnext(_T("STYLE"), 1); //시작  
	while (style) {
		for (tmp = style; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp) {
			m_stylecombo.AddString(tmp->resval.rstring);
		}
		ads_relrb(style);
		style = ads_tblnext(_T("STYLE"), 0); //계속 찾기  
	}
	int index = m_stylecombo.FindString(-1, m_style);
	if (index != CB_ERR) m_stylecombo.SetCurSel(index);
	else if (m_stylecombo.GetCount())
		m_stylecombo.SetCurSel(0);
}

void CTextDlg::Init_Layer()
{
	struct resbuf *layer, *tmp;

	layer = ads_tblnext(_T("LAYER"), 1); //시작  
	while (layer) {
		for (tmp = layer; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp) {
			m_layercombo.AddString(tmp->resval.rstring);
		}
		ads_relrb(layer);
		layer = ads_tblnext(_T("LAYER"), 0); //계속 찾기  
	}
	int index = m_layercombo.FindString(-1, m_layer);
	if (index != CB_ERR) m_layercombo.SetCurSel(index);
	else if (m_layercombo.GetCount())
		m_layercombo.SetCurSel(0);
}

void CTextDlg::Set_Color()
{
	if (m_color != -1) return;
	CString str;
	if (!m_layercombo.GetCount()) return;
	m_layercombo.GetLBText(m_layercombo.GetCurSel(), str);

	struct resbuf *layer, *tmp;

	layer = ads_tblnext(_T("LAYER"), 1); //시작   
	while (layer) {
		for (tmp = layer; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp && !str.Compare(tmp->resval.rstring)) { //이름이 일치하면...
			for (tmp = layer; tmp != NULL; tmp = tmp->rbnext) {
				if (tmp->restype == 62) { //color
					m_color = tmp->resval.rint;
					break; 
				}
			}
		}
		ads_relrb(layer);
		layer = ads_tblnext(_T("LAYER"), 0); //계속 찾기  
	}
}

void CTextDlg::OnColorB() 
{
	COLORREF color;
	int nColor = m_color;
	CString layer;
	int index = m_layercombo.GetCurSel();
	Adesk::Boolean State;
	layer.Empty();
	if (index == CB_ERR) 
		State = Adesk::kFalse;
	else {
		State = Adesk::kTrue;
		m_layercombo.GetLBText(index, layer);
	}
	if (acedSetColorDialog(nColor, State, 
		getLayerColor(layer.GetBuffer(layer.GetLength()))) == Adesk::kTrue) {
		color = GetRGBColor(nColor);
		m_colorbtn.SetBkColor(color);
		m_color = nColor;
	}

	m_richedit.SetFocus();
}

void CTextDlg::SetOption(int option)
{
	m_option = option;
}

void CTextDlg::Init_RichEdit()
{
	/*ads_name ename;
	struct resbuf *rb, *ls;
	CString str;
	BOOL MTEXT;
	long count, index, length;
	if (ads_sslength(_TDO.m_ssname, &count)!=RTNORM) 
		return;
	for (int i=0; i<count; i++) {
		ads_ssname(_TDO.m_ssname, i, ename);

		rb = ads_entget(ename);
		str.Empty();
		MTEXT = FALSE;
		if (rb) {
			ls = dxf(rb, 0);
			if (!strcmp(ls->resval.rstring, "MTEXT")) MTEXT = TRUE;
			ls = dxf(rb, 1);
			if (ls) str.Format("%s", ls->resval.rstring);
			//MTEXT상에서 New Line코드로써 '\\P'코드가 들어가 있음.
			if (MTEXT) { // '\\P' Code 없애기...
				CString tmp1, tmp2;
				do {
					length = str.GetLength();
					tmp1.Empty();
					tmp2.Empty();
					index = str.Find(_T("\\P"));
					if (index != -1) {
						if (index+2 < length) {
							tmp1 = str.Left(index);
							tmp2 = str.Right(length-index-2);
							if (!tmp1.IsEmpty())
								str = tmp1 + " " + tmp2 + "\0";	
							else str = tmp2 + "\0";
						} else {
							tmp1 = str.Left(index);
							tmp1 += "\0";
							str = tmp1;
						}
					}
				} while (index != -1);
			}
		}
		//RichEdit에 등록..
		if (!str.IsEmpty()) 
			m_richedit.AddLine(str);
		/////////////////////////////

		ads_relrb(rb);
	}*/
	CTextInfo *TI=NULL;
	POSITION pos;
	long count;

	pos = _TDO.m_TextList.GetHeadPosition();
	count = 0;
	while (pos) {
		TI = (CTextInfo *)_TDO.m_TextList.GetNext(pos);
		m_richedit.AddLine(TI->text);
		count++;
	}
	m_richedit.SetMaxLine(count);
}

void CTextDlg::OnSelchangeRichedit(NMHDR* pNMHDR, LRESULT* pResult) 
{
	SELCHANGE *pSelChange = reinterpret_cast<SELCHANGE *>(pNMHDR);
	// TODO: The control will not send this notification unless you override the
	// CDialog::OnInitDialog() function to send the EM_SETEVENTMASK message
	// to the control with the ENM_SELCHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	DisplayLineCount();
	*pResult = 0;
}

void CTextDlg::OnUpdateRichedit() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_UPDATE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	DisplayLineCount();	
}

void CTextDlg::OnChangeRichedit() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function to send the EM_SETEVENTMASK message to the control
	// with the ENM_CHANGE flag ORed into the lParam mask.
	
	// TODO: Add your control notification handler code here
	DisplayLineCount();	
}

void CTextDlg::DisplayLineCount()
{
	CWnd *pWnd = (CWnd *)GetDlgItem(IDC_RICHEDIT_LINE_STATE);
	CString str;

	long nLine = m_richedit.LineFromChar(-1); //현재 라인 받기
	str.Format(_T(" Ln %5ld/%-5ld"), nLine+1, m_richedit.GetLineCount());  
	pWnd->SetWindowText(str); 
}

void CTextDlg::OnFileOpen() 
{
	CFileDialog FD(TRUE, _T("TXT"), _T("*.TXT"),   
		OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_HIDEREADONLY,
		_T("텍스트 문서 (*.TXT)|*.txt|모든 화일 (*.*)|*.*||"), NULL);  
	TCHAR path[MAX_PATH];  
	long count;
	GetCurrentDirectory(MAX_PATH, path);
	FD.m_ofn.lpstrInitialDir = path;
	//FD.m_ofn.lpstrTitle = _T("");
	if (FD.DoModal() == IDOK) {
		CString filename, ext;
		filename = FD.GetFileTitle();
		if (filename.IsEmpty()) {
			AfxMessageBox(_T("화일 이름이 명시되지 않았습니다."), MB_ICONSTOP);  
			return;
		}
		ext = FD.GetFileExt();
		filename = FD.GetPathName();
		if (ext.IsEmpty()) filename += _T(".txt");  
		m_richedit.SetSel(0, -1);
		m_richedit.Clear();
		m_richedit.EmptyUndoBuffer();
		AfxGetApp()->DoWaitCursor(1);
		m_richedit.FileOpen(filename);
		if (m_option == 1) {
			count = m_richedit.GetMaxLine();
			if (count < m_richedit.GetLineCount()) {
				m_richedit.SetSel(m_richedit.LineIndex(count)-2, -1);
				m_richedit.Clear();
			}
		}
		m_richedit.SetSel(0, 0);
	}		
	m_richedit.SetFocus();
}

void CTextDlg::OnFileSave() 
{
	CFileDialog FD(FALSE, _T("TXT"), _T("*.TXT"),  
		OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_HIDEREADONLY,
		_T("텍스트 문서 (*.TXT)|*.txt|모든 화일 (*.*)|*.*||"), NULL);  
	TCHAR path[MAX_PATH];  
	GetCurrentDirectory(MAX_PATH, path);
	FD.m_ofn.lpstrInitialDir = path;
	FD.m_ofn.lpstrTitle = _T("저장");
	if (FD.DoModal() == IDOK) {
		CString filename, ext;
		filename = FD.GetFileTitle();
		if (filename.IsEmpty()) {
			AfxMessageBox(_T("화일 이름이 명시되지 않았습니다."), MB_ICONSTOP);  
			return;
		}
		ext = FD.GetFileExt();
		filename = FD.GetPathName();
		if (ext.IsEmpty()) filename += _T(".txt");
		AfxGetApp()->DoWaitCursor(1);
		if (m_richedit.FileSave(filename))
			AfxMessageBox(filename+_T("\n\n화일이 저장 되었습니다."), MB_ICONINFORMATION);  
	}		
	m_richedit.SetFocus();
}

void CTextDlg::PaintBtnColor()
{
	m_colorbtn.SetBkColor(GetRGBColor(m_color));
}

void CTextDlg::OnSelchangeLayerCombo() 
{
	Set_Color();
	PaintBtnColor();
}

COLORREF CTextDlg::GetRGBColor(int nColor)
{
	COLORREF color;
	CString layer;
	int index = m_layercombo.GetCurSel();
	layer.Empty();
	if (index != CB_ERR)
		m_layercombo.GetLBText(index, layer);
	int layercolor;
	if (layer.IsEmpty()) layercolor = 1;
	else layercolor = getLayerColor(layer.GetBuffer(layer.GetLength()));

	if (nColor == 0 || nColor == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layercolor); //layer color로 구하기....
	else color = AcadRgb(nColor);
	return color;
}

void CTextDlg::OnAllOff() 
{
	UpdateData(true);
	m_stylechk = FALSE;
	m_layerchk = FALSE;
	m_colorchk = FALSE;
	m_heightchk = FALSE;
	m_widthchk = FALSE;
	m_anglechk = FALSE;
	m_horchk = FALSE;
	m_verchk = FALSE;
	ButtonStatus();
	UpdateData(false);
	m_richedit.SetFocus();
}

void CTextDlg::OnAllOn() 
{
	UpdateData(true);
	m_stylechk = TRUE;
	m_layerchk = TRUE;
	m_colorchk = TRUE;
	m_heightchk = TRUE;
	m_widthchk = TRUE;
	m_anglechk = TRUE;
	m_horchk = TRUE;
	m_verchk = TRUE;
	ButtonStatus();
	UpdateData(false);
	m_richedit.SetFocus();
}

void CTextDlg::ButtonStatus()
{
	UINT nHID[3] = {
		IDC_JUST_BTN1, IDC_JUST_BTN2, IDC_JUST_BTN3
	};
	UINT nVID[3] = {
		IDC_VJUST_BTN1, IDC_VJUST_BTN2, IDC_VJUST_BTN3
	};
	if (m_option != 1) return;
	GetDlgItem(IDC_STYLE_COMBO)->EnableWindow(m_stylechk);
	GetDlgItem(IDC_LAYER_COMBO)->EnableWindow(m_layerchk);
	GetDlgItem(IDC_COLOR_B)->EnableWindow(m_colorchk);
	GetDlgItem(IDC_HEIGHT_E)->EnableWindow(m_heightchk);
	GetDlgItem(IDC_WIDTH_E)->EnableWindow(m_widthchk);
	GetDlgItem(IDC_ANGLE_E)->EnableWindow(m_anglechk);

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<3; i++) 
		GetDlgItem(nHID[i])->EnableWindow(m_horchk);
	for (i=0; i<3; i++) 
		GetDlgItem(nVID[i])->EnableWindow(m_verchk);
}

void CTextDlg::ModButtonStatus()
{
	if (m_option != 1) {
		GetDlgItem(IDC_ALL_ON)->EnableWindow(false);
		GetDlgItem(IDC_ALL_OFF)->EnableWindow(false);
		GetDlgItem(IDC_HT_PICK_B)->EnableWindow(!m_set_space);
		GetDlgItem(IDC_WIN_PICK_B)->EnableWindow((m_set_space==1)?true:false);
		if (m_option == 2) {
			GetDlgItem(IDC_WIN_PICK_B)->EnableWindow(true);
			GetDlgItem(IDC_HT_PICK_B)->EnableWindow(true);
			GetDlgItem(IDC_SPACE_RADIO2)->EnableWindow(true);
			//m_set_space = 0;
		}
		int nID[8] = {
			IDC_STYLE_CHECK, IDC_LAYER_CHECK, IDC_COLOR_CHECK,
			IDC_WIDTH_CHECK, IDC_HEIGHT_CHECK, IDC_ANGLE_CHECK,
			IDC_HOR_ALIGN_CHECK, IDC_VER_ALIGN_CHECK
		};
		for (int i=0; i<8; i++) 
			//GetDlgItem(nID[i])->EnableWindow(false); // 왜 막아놨을까...?
			GetDlgItem(nID[i])->EnableWindow(true); // modified by lado
	} 
	if (m_option == 1) { //다중 수정
		GetDlgItem(IDC_HT_PICK_B)->EnableWindow(false);
		GetDlgItem(IDC_WIN_PICK_B)->EnableWindow(false);
		GetDlgItem(IDC_SPACE_RADIO1)->EnableWindow(false);
		GetDlgItem(IDC_SPACE_RADIO2)->EnableWindow(false);
	}
	//다음 버튼의 기능을 막음
	GetDlgItem(IDC_VER_ALIGN_CHECK)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_VJUST_BTN1)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_VJUST_BTN2)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_VJUST_BTN3)->ShowWindow(SW_HIDE);
}

void CTextDlg::OnButtonUpdate() 
{
	UpdateData(true);
	ButtonStatus();
}

void CTextDlg::InitBmpBtn()
{
	TCHAR msg[6][12] = { _T("좌측 정렬\0"), _T("중앙 정렬\0"), _T("우측 정렬\0"),  
			_T("아래 정렬\0"), _T("중간 정렬\0"), _T("위 정렬\0")};  
	int nID[6] = { IDC_JUST_BTN1, IDC_JUST_BTN2, IDC_JUST_BTN3, 
		IDC_VJUST_BTN1, IDC_VJUST_BTN2, IDC_VJUST_BTN3 };
	int rID[6] = { IDB_JUST_LEFT, IDB_JUST_CENTER, IDB_JUST_RIGHT,
		IDB_VJUST_BOTTOM, IDB_VJUST_MIDDLE, IDB_VJUST_TOP};

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<6; i++) 
	{
		m_JUSTBTN[i].SetInfo(nID[i], this, rID[i], false);
		m_JUSTBTN[i].SetToolTip(msg[i]);
	}
	int nIID[2] = { IDC_HT_PICK_B, IDC_WIN_PICK_B };
	TCHAR imsg[2][50] = { _T("줄간격을 CAD상에서 지정\0"), _T("CAD상에서 영역 지정후 자동 줄간격\0") };  
	for (i=0; i<2; i++) {
		m_INFOBTN[i].Attach(nIID[i], this);
		m_INFOBTN[i].SetToolTip(imsg[i]);
	}
	int nEID[5] = { IDC_ALL_ON, IDC_ALL_OFF, IDC_FILE_OPEN, IDC_FILE_SAVE, IDC_CLEAREDIT };
	int nERID[5] = { IDB_ALLON, IDB_ALLOFF, IDB_OPEN, IDB_SAVE, IDB_CLEAR };
	TCHAR emsg[5][50] = { _T("모두 적용\0"), _T("기본값 유지\0"), _T("읽어들이기\0"),  
						_T("저장하기\0"), _T("글 모두 삭제\0")};  
	for (i=0; i<5; i++) {
		m_ETCBTN[i].SetInfo(nEID[i], this, nERID[i], false);
		m_ETCBTN[i].SetToolTip(emsg[i]);
	}
}

void CTextDlg::OnClearedit() 
{
	m_richedit.SetSel(0, -1);
	m_richedit.Clear();
	m_richedit.SetFocus();
}
