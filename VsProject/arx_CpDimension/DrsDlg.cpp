// DrsDlg.cpp : implementation file
//
#include "stdafx.h"
#include "adsdlg.h"
#include "aced.h"
#include "DrsDlg.h"
#include "resource.h"

/*	- blocked by iknow
#include "extDxfLib.h"
#include "acadColorTextMake.h"
#include "layer.h"	
#include "cp8layer.h"
#include "CpVersion.h"
#include "profilefunc.h"
#include "DimColorSetDlg.h"
#include "DrsSetupDlg.h"
#include "DrsLayerDlg.h"
#include "DimSetDlg.h"
#include "getAppPath.h"
#include "resource.h"
*/



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDrsDlg dialog


CDrsDlg::CDrsDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDrsDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDrsDlg)
	m_btmang = 0.0;
	m_btmstr = _T("1300*2,3600,2300,2000,900");
	m_btmsymchk = TRUE;
	m_btmchk = TRUE;
	m_dimdrawchk = TRUE;
	m_ltang = 0.0;
	m_btmsum = 0.0;
	m_ltchk = TRUE;
	m_ltstr = _T("1500,300,2000,1000,1500,2700,1200,700");
	m_ltsum = 90.0;
	m_ltsymchk = TRUE;
	m_rtang = 0.0;
	m_rtchk = TRUE;
	m_rtstr = _T("1500,3300,2050,350,3000,700");
	m_rtsum = 0.0;
	m_rtsymchk = TRUE;
	m_topang = 0.0;
	m_topchk = TRUE;
	m_topstr = _T("1300*2,700,1700,2400,4000");
	m_topsum = 0.0;
	m_topsymchk = TRUE;
//	m_arrowtype = 1;
	m_censtr = _T("");
	m_txtstr = _T("");
	m_symstr = _T("");
	m_symdia = 0.0;
	m_symlen = 0.0;
	m_symtxtheight = 0.0;
	m_assist = 0.0;
	m_cenext = 0.0;
	m_gab = 0.0;
	//}}AFX_DATA_INIT
	m_type = TRUE;
	m_topindex = 0;
	m_btmindex = 2;
	m_ltindex = 4;
	m_rtindex = 6;

//	LayerPart Init.
	m_symstr = _T("");
	m_txtstr = _T("");
	m_censtr = _T("");

//	m_cenlayer = _getLayerName("C01");
//	m_txtlayer = _getLayerName("C22");
//	m_symlayer = _getLayerName("C21");
	TCHAR strbuf[50];	
	Check_Layer(_T("C01"), strbuf);	
	m_cenlayer = strbuf;
	Check_Layer(_T("C17"), strbuf); //-- by iknow... 2003.06.10 --// Check_Layer("C22", strbuf);	
	m_txtlayer = strbuf;
	Check_Layer(_T("C27"), strbuf);	//-- by iknow... 2003.06.10 --// Check_Layer("C21", strbuf);	
	m_symlayer = strbuf;

	m_cencolor = 256;
	m_txtcolor = 256;
	m_symcolor = 256;
//	SetupDlgPart Init.
	m_cenext = 20;
	m_assist = 20;
//	m_commachk = TRUE;
	m_gab = 8;
	m_symdia = 10;
	m_symlen = 3;
	m_symtxtheight = 3;
	m_txtstyle = _T("Standard");
	m_dimstyle = _T("ISO-25");	//added by iknow
}


void CDrsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDrsDlg)
	DDX_Control(pDX, IDC_DIMSTY_COMBO, m_dimstycombo);
	DDX_Control(pDX, IDC_TXTSTY_COMBO, m_txstycombo);
	DDX_Control(pDX, IDC_TOP_EDIT, m_topeditctrl);
	DDX_Control(pDX, IDC_RT_EDIT, m_rteditctrl);
	DDX_Control(pDX, IDC_LT_EDIT, m_lteditctrl);
	DDX_Control(pDX, IDC_BTM_EDIT, m_btmeditctrl);
	DDX_Control(pDX, IDC_TOP_SYM_COMBO, m_topcombo);
	DDX_Control(pDX, IDC_RT_SYM_COMBO, m_rtcombo);
	DDX_Control(pDX, IDC_LT_SYM_COMBO, m_ltcombo);
	DDX_Control(pDX, IDC_BTM_SYM_COMBO, m_btmcombo);
	DDX_Text(pDX, IDC_BTM_ANG_EDIT, m_btmang);
	DDX_Text(pDX, IDC_BTM_EDIT, m_btmstr);
	DDX_Check(pDX, IDC_BTM_SYM_CHK, m_btmsymchk);
	DDX_Check(pDX, IDC_BTM_CHK, m_btmchk);
	DDX_Check(pDX, IDC_DIMDRAW_CHK, m_dimdrawchk);
	DDX_Text(pDX, IDC_LT_ANG_EDIT, m_ltang);
	DDX_Text(pDX, IDC_BTM_SUM_EDIT, m_btmsum);
	DDX_Check(pDX, IDC_LT_CHK, m_ltchk);	
	DDX_Text(pDX, IDC_LT_EDIT, m_ltstr);
	DDX_Text(pDX, IDC_LT_SUM_EDIT, m_ltsum);
	DDX_Check(pDX, IDC_LT_SYM_CHK, m_ltsymchk);
	DDX_Text(pDX, IDC_RT_ANG_EDIT, m_rtang);
	DDX_Check(pDX, IDC_RT_CHK, m_rtchk);
	DDX_Text(pDX, IDC_RT_EDIT, m_rtstr);
	DDX_Text(pDX, IDC_RT_SUM_EDIT, m_rtsum);
	DDX_Check(pDX, IDC_RT_SYM_CHK, m_rtsymchk);
	DDX_Text(pDX, IDC_TOP_ANG_EDIT, m_topang);
	DDX_Check(pDX, IDC_TOP_CHK, m_topchk);
	DDX_Text(pDX, IDC_TOP_EDIT, m_topstr);
	DDX_Text(pDX, IDC_TOP_SUM_EDIT, m_topsum);
	DDX_Check(pDX, IDC_TOP_SYM_CHK, m_topsymchk);
	DDX_Control(pDX, IDC_SYMCOMBO, m_symcombo);
	DDX_Control(pDX, IDC_TXTCOMBO, m_txtcombo);
	DDX_Control(pDX, IDC_CENCOMBO, m_cencombo);
	DDX_Text(pDX, IDC_CEN_STATIC, m_censtr);
	DDX_Text(pDX, IDC_TXT_STATIC, m_txtstr);
	DDX_Text(pDX, IDC_SYM_STATIC, m_symstr);
	DDX_Text(pDX, IDC_SYMDIA, m_symdia);
	DDX_Text(pDX, IDC_SYMLEN, m_symlen);
	DDX_Text(pDX, IDC_SYMTXTHEIGHT, m_symtxtheight);
	DDX_Text(pDX, IDC_ASSIST, m_assist);
	DDX_Text(pDX, IDC_CENEXT, m_cenext);
	DDX_Text(pDX, IDC_GAB, m_gab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDrsDlg, CDialog)
	//{{AFX_MSG_MAP(CDrsDlg)
	ON_BN_CLICKED(IDC_PREVIEW, OnPreview)
	ON_EN_KILLFOCUS(IDC_BTM_EDIT, OnKillfocusEdit)
	ON_BN_CLICKED(IDC_LT_CHK, OnLtChk)
	ON_BN_CLICKED(IDC_LT_SYM_CHK, OnChk)
	ON_BN_CLICKED(IDC_RT_CHK, OnRtChk)
	ON_BN_CLICKED(IDC_BTM_CHK, OnBtmChk)
	ON_BN_CLICKED(IDC_TOP_CHK, OnTopChk)
	ON_BN_CLICKED(IDC_CEN_COLOR, OnCenColor)
	ON_BN_CLICKED(IDC_TXT_COLOR, OnTxtColor)
	ON_BN_CLICKED(IDC_SYM_COLOR, OnSymColor)
	ON_CBN_SELCHANGE(IDC_CENCOMBO, OnSelchangeCencombo)
	ON_CBN_SELCHANGE(IDC_TXTCOMBO, OnSelchangeTxtcombo)
	ON_EN_KILLFOCUS(IDC_LT_EDIT, OnKillfocusEdit)
	ON_EN_KILLFOCUS(IDC_RT_EDIT, OnKillfocusEdit)
	ON_EN_KILLFOCUS(IDC_TOP_EDIT, OnKillfocusEdit)
	ON_BN_CLICKED(IDC_RT_SYM_CHK, OnChk)
	ON_BN_CLICKED(IDC_BTM_SYM_CHK, OnChk)
	ON_BN_CLICKED(IDC_DIMDRAW_CHK, OnChk)
	ON_BN_CLICKED(IDC_TOP_SYM_CHK, OnChk)
	ON_CBN_SELCHANGE(IDC_SYMCOMBO, OnSelchangeSymcombo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDrsDlg message handlers

BOOL CDrsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();	

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	LoadProfile();
	UpdateData(FALSE);

//	Main Init.
	m_preview.Attach(IDC_PREVIEW, this);
	m_preview.SetToolTip(_T("........"));	
	if (m_topindex >= 0) m_topcombo.SetCurSel(m_topindex);
	if (m_ltindex >= 0) m_ltcombo.SetCurSel(m_ltindex);
	if (m_rtindex >= 0) m_rtcombo.SetCurSel(m_rtindex);
	if (m_btmindex >= 0) m_btmcombo.SetCurSel(m_btmindex);
	SetPreview();
	SetBtnStatus(); //버튼의 상태를 초기화 한다.
//	Sum();			
	OnKillfocusEdit();	// modified by iknow

//	SetupDlgPart Init.
	loadSymTblRec2Combo(m_txstycombo, _T("STYLE"));	
	setSelectCombo(m_txstycombo, m_txtstyle);
	loadSymTblRec2Combo(m_dimstycombo, _T("DIMSTYLE"));	
	setSelectCombo(m_dimstycombo, m_dimstyle);

//	LayerPart Init.
	m_cencolorbtn.Attach(IDC_CEN_COLOR, this);
	m_symcolorbtn.Attach(IDC_SYM_COLOR, this);
	m_txtcolorbtn.Attach(IDC_TXT_COLOR, this);
	m_cencombo.Initialize(m_cenlayer);
	int index = m_cencombo.FindString(-1, _T("DEFPOINTS"));	
	if (index != CB_ERR)
		m_cencombo.DeleteString(index);
	m_txtcombo.Initialize(m_txtlayer);
	index = m_txtcombo.FindString(-1, _T("DEFPOINTS"));	
	if (index != CB_ERR)
		m_txtcombo.DeleteString(index);
	m_symcombo.Initialize(m_symlayer);
	index = m_symcombo.FindString(-1, _T("DEFPOINTS"));	
	if (index != CB_ERR)
		m_symcombo.DeleteString(index);
	SetColorBtn();

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDrsDlg::OnOK() 
{
	UpdateData(TRUE);

//	LayerPart
	GetLayers();
	addLayer(m_cenlayer, m_cencombo.GetLayerLineType(), m_cencombo.GetLayerNameColor(m_cenlayer));
	addLayer(m_txtlayer, m_txtcombo.GetLayerLineType(), m_txtcombo.GetLayerNameColor(m_txtlayer));
	addLayer(m_symlayer, m_symcombo.GetLayerLineType(), m_symcombo.GetLayerNameColor(m_symlayer));

//	SetupDlgPart
	int index = m_txstycombo.GetCurSel();
	if (index != CB_ERR)
		m_txstycombo.GetLBText(index, m_txtstyle);
	index = m_dimstycombo.GetCurSel();		//added by iknow
	if (index != CB_ERR) m_dimstycombo.GetLBText(index, m_dimstyle);


//	DRS Main
	m_topindex = m_topcombo.GetCurSel();
	m_btmindex = m_btmcombo.GetCurSel();
	m_ltindex = m_ltcombo.GetCurSel();
	m_rtindex = m_rtcombo.GetCurSel();
	
	CWnd *pWnd = GetFocus();
	if (pWnd != GetDlgItem(IDOK)) {
		int index = Sum();
		switch (index) {
		case _TOP : ErrMsg();
					m_topeditctrl.SetFocus();
					m_topeditctrl.SetSel(0, -1);
					break;
		case _LEFT : ErrMsg();
					m_lteditctrl.SetFocus();
					m_lteditctrl.SetSel(0, -1);
					break;
		case _RIGHT : ErrMsg();
					m_rteditctrl.SetFocus();
					m_rteditctrl.SetSel(0, -1);
					break;
		case _BTM : ErrMsg();
					m_btmeditctrl.SetFocus();
					m_btmeditctrl.SetSel(0, -1);
					break;
		}
		UpdateData(FALSE);
	} else {
		SaveProfile();
		CDialog::OnOK();
	}
}



void CDrsDlg::SetPreview()
{
	if (m_type) { //OFFICE
		m_preview.LoadBitmap(IDB_OFFICE, false);
		m_preview.UpdateToolTip(_T("사무실형"));	
	} else { //HOUSE
		m_preview.LoadBitmap(IDB_HOUSE, false);
		m_preview.UpdateToolTip(_T("주택형"));	
	}
}

void CDrsDlg::OnChk() 
{
	UpdateData(TRUE);
	SetBtnStatus();
}

void CDrsDlg::OnPreview() 
{
	m_type = !m_type;
	SetPreview();	
}

BOOL CDrsDlg::StrFilter(CString _STR, double &data, CList<_NumBuf*, _NumBuf*> &DL)
{
//	char *str = _STR.GetBuffer(_STR.GetLength());
//	char* word=="\0";
	TCHAR *ptr, *str; 	//modified by iknow	
	ptr = str = _tcsdup(_STR);	
	TCHAR word[16]=_T("\0");	

	int index;
	_NumBuf *NB = NULL;
	double bufdata;
	bool mul;

	DL.RemoveAll();
	//숫자 및 수식 추출 작업
	index = 0;
	while (*str) {
		if (*str >= _T('0') && *str <= _T('9')) {	
			*(word+index) = *str;
			index++;
		} else {
			*(word+index) = _T('\0');	
			index = 0;
			if (*word) {
				NB = new(_NumBuf);
				NB->type = 0;
				NB->data = _tstof(word);
				DL.AddHead(NB);
			}
			if (*str == _T('*')) {	
				NB = new(_NumBuf);
				NB->type = 1;
				DL.AddHead(NB);
			}
		}
		str++;
	}
	*(word+index) = _T('\0');	
	if (*word) { //Last Data
		NB = new(_NumBuf);
		NB->type = 0;
		NB->data = _tstof(word);
		DL.AddHead(NB);
	}
	free(ptr);	// 메모리 해제..

	//합산 작업
	data = 0;
	if (!DL.GetCount()) return true;
	POSITION pos=DL.GetHeadPosition();
	mul = false;
	bufdata = -1;
	while (pos) {
		NB = (_NumBuf *)DL.GetNext(pos);
		if (NB->type == 1) {
			if (mul) 
				return false; //연산자 중복
			mul = true; //연산자 등장
			if (bufdata == -1) 
				return false; //앞에 숫자 없음. 수식 오류
		} else if (bufdata != -1) {
			if (mul) {
				data += bufdata*NB->data;
				bufdata = -1;
				mul = false;
			} else {
				data += bufdata;
				bufdata = NB->data;
			}
		} else bufdata = NB->data;
	}
	if (bufdata != -1) {
		if (mul) return false; //수식이 끝나지 않았음.
		data += bufdata;
	}
	return true;
}

void CDrsDlg::OnKillfocusEdit() 
{
	UpdateData(TRUE);
	Sum();
	UpdateData(FALSE);
}

void CDrsDlg::SetBtnStatus()
{	
	GetDlgItem(IDC_TOP_EDIT)->EnableWindow(m_topchk);
	GetDlgItem(IDC_TOP_SYM_CHK)->EnableWindow(m_topchk & m_dimdrawchk);
	GetDlgItem(IDC_TOP_SYM_COMBO)->EnableWindow(m_topchk & m_dimdrawchk & m_topsymchk);
	GetDlgItem(IDC_TOP_ANG_EDIT)->EnableWindow(m_topchk & m_dimdrawchk & m_topsymchk);

	GetDlgItem(IDC_BTM_EDIT)->EnableWindow(m_btmchk);
	GetDlgItem(IDC_BTM_SYM_CHK)->EnableWindow(m_btmchk & m_dimdrawchk);
	GetDlgItem(IDC_BTM_SYM_COMBO)->EnableWindow(m_btmchk & m_dimdrawchk & m_btmsymchk);
	GetDlgItem(IDC_BTM_ANG_EDIT)->EnableWindow(m_btmchk & m_dimdrawchk & m_btmsymchk);

	GetDlgItem(IDC_LT_EDIT)->EnableWindow(m_ltchk);
	GetDlgItem(IDC_LT_SYM_CHK)->EnableWindow(m_ltchk & m_dimdrawchk);
	GetDlgItem(IDC_LT_SYM_COMBO)->EnableWindow(m_ltchk & m_dimdrawchk & m_ltsymchk);
	GetDlgItem(IDC_LT_ANG_EDIT)->EnableWindow(m_ltchk & m_dimdrawchk & m_ltsymchk);

	GetDlgItem(IDC_RT_EDIT)->EnableWindow(m_rtchk);
	GetDlgItem(IDC_RT_SYM_CHK)->EnableWindow(m_rtchk & m_dimdrawchk);
	GetDlgItem(IDC_RT_SYM_COMBO)->EnableWindow(m_rtchk & m_dimdrawchk & m_rtsymchk);
	GetDlgItem(IDC_RT_ANG_EDIT)->EnableWindow(m_rtchk & m_dimdrawchk & m_rtsymchk);
}

void CDrsDlg::OnLtChk() 
{
	UpdateData(TRUE);
	if (!m_ltchk && !m_rtchk) {
		m_rtchk = TRUE;
		UpdateData(FALSE);
	}
	SetBtnStatus();
}

void CDrsDlg::OnRtChk() 
{
	UpdateData(TRUE);
	if (!m_ltchk && !m_rtchk) {
		m_ltchk = TRUE;
		UpdateData(FALSE);
	}
	SetBtnStatus();
}

void CDrsDlg::OnBtmChk() 
{
	UpdateData(TRUE);
	if (!m_btmchk && !m_topchk) {
		m_topchk = TRUE;
		UpdateData(FALSE);
	}
	SetBtnStatus();
}

void CDrsDlg::OnTopChk() 
{
	UpdateData(TRUE);
	if (!m_btmchk && !m_topchk) {
		m_btmchk = TRUE;
		UpdateData(FALSE);
	}
	SetBtnStatus();
}

int CDrsDlg::Sum()
{
	int index = _NONE;
	BOOL status = StrFilter(m_topstr, m_topsum, m_top_list);
	if (!status) {
		m_topsum = -1;
		index = _TOP;
	}
	status = StrFilter(m_ltstr, m_ltsum, m_lt_list);
	if (!status) {
		m_ltsum = -1;
		index = _LEFT;
	}
	status = StrFilter(m_rtstr, m_rtsum, m_rt_list);
	if (!status) {
		m_rtsum = -1;
		index = _RIGHT;
	}
	status = StrFilter(m_btmstr, m_btmsum, m_btm_list);
	if (!status) {
		m_btmsum = -1;
		index = _BTM;
	}
	return index;
}

void CDrsDlg::ErrMsg()
{
	MessageBox(_T("입력값이 잘못되었습니다.\nex1) 500*2,300,400\nex2) 300*2 3000 1200*3\n")
		, _T("수식오류")
		, MB_ICONSTOP);
}

void CDrsDlg::SaveProfile()// block test iknow
{
	//modified by iknow
	//CString inifile = _GetINIDlgFile();
	//CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
	CString fileName = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");	
	CString section = _T("DRSMAINDLG");	
	_SavePro(section, _T("TYPE"), m_type, fileName);		
	_SavePro(section, _T("TOPSTR"), m_topstr, fileName);	
	_SavePro(section, _T("BTMSTR"), m_btmstr, fileName);	
	_SavePro(section, _T("LTSTR"), m_ltstr, fileName);	
	_SavePro(section, _T("RTSTR"), m_rtstr, fileName);	
	_SavePro(section, _T("TOPINDEX"), m_topindex, fileName);	
	_SavePro(section, _T("BTMINDEX"), m_btmindex, fileName);	
	_SavePro(section, _T("LTINDEX"), m_ltindex, fileName); 
	_SavePro(section, _T("RTINDEX"), m_rtindex, fileName);	
	_SavePro(section, _T("TOPANG"), m_topang, fileName);	
	_SavePro(section, _T("BTMANG"), m_btmang, fileName);	
	_SavePro(section, _T("LTANG"), m_ltang, fileName);	
	_SavePro(section, _T("RTANG"), m_rtang, fileName);	
	_SavePro(section, _T("DIMDRAWCHK"), (bool)m_dimdrawchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("TOPCHK"), (bool)m_topchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("BTMCHK"), (bool)m_btmchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("LTCHK"), (bool)m_ltchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("RTCHK"), (bool)m_rtchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("TOPSYMCHK"), (bool)m_topsymchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("BTMSYMCHK"), (bool)m_btmsymchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("LTSYMCHK"), (bool)m_ltsymchk, fileName);	// 2007.1 x64 Migration
	_SavePro(section, _T("RTSYMCHK"), (bool)m_rtsymchk, fileName);	// 2007.1 x64 Migration
//	SetupDlgPart
	_SavePro(section, _T("SYMDIA"), m_symdia, fileName);	
	_SavePro(section, _T("SYMLEN"), m_symlen, fileName);	
	_SavePro(section, _T("SYMTXTHEIGHT"), m_symtxtheight, fileName);	
	_SavePro(section, _T("SYMTXTSTYLE"), m_txtstyle, fileName);	
	_SavePro(section, _T("DIMSTYLE"), m_dimstyle, fileName);	//added by iknow..	
	_SavePro(section, _T("CENEXT"), m_cenext, fileName);	
	_SavePro(section, _T("ASSIST"), m_assist, fileName);	
	_SavePro(section, _T("GAB"), m_gab, fileName);	
//	LayerPart
	_SavePro(section, _T("CENLAYER"), m_cenlayer, fileName);	
	_SavePro(section, _T("TXTLAYER"), m_txtlayer, fileName);	
	_SavePro(section, _T("SYMLAYER"), m_symlayer, fileName);	
	_SavePro(section, _T("CENCOLOR"), m_cencolor, fileName);	
	_SavePro(section, _T("TXTCOLOR"), m_txtcolor, fileName);	
	_SavePro(section, _T("SYMCOLOR"), m_symcolor, fileName);	
}

void CDrsDlg::LoadProfile()// block test iknow
{
	//modified by iknow
	//CString inifile = _GetINIDlgFile();
	//CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
	CString fileName = acpxDataLocation(8) + _T("\\") + _T("CPCFG.info");	
	CString section = _T("DRSMAINDLG");	
	_LoadPro(section, _T("TYPE"), m_type, m_type, fileName);		
//-- by iknow... 2004.04.26 --// 문자내용이 길때 에러 발생
	TCHAR buf[256];	
	memset(buf, 0, 256);
	_LoadPro(section, _T("TOPSTR"), buf, buf, fileName);	
	m_topstr = buf;
	memset(buf, 0, 256);
	_LoadPro(section, _T("BTMSTR"), buf, buf, fileName);	
	m_btmstr = buf;
	memset(buf, 0, 256);
	_LoadPro(section, _T("LTSTR"), buf, buf, fileName);	
	m_ltstr = buf;
	memset(buf, 0, 256);
	_LoadPro(section, _T("RTSTR"), buf, buf, fileName);	
	m_rtstr = buf;
	//_LoadPro(section, "TOPSTR", m_topstr, m_topstr, fileName);
	//_LoadPro(section, "BTMSTR", m_btmstr, m_btmstr, fileName);
	//_LoadPro(section, "LTSTR", m_ltstr, m_ltstr, fileName);
	//_LoadPro(section, "RTSTR", m_rtstr, m_rtstr, fileName);
	_LoadPro(section, _T("TOPINDEX"), m_topindex, m_topindex, fileName);	
	_LoadPro(section, _T("BTMINDEX"), m_btmindex, m_btmindex, fileName);	
	_LoadPro(section, _T("LTINDEX"), m_ltindex, m_ltindex, fileName);	
	_LoadPro(section, _T("RTINDEX"), m_rtindex, m_rtindex, fileName);	
	_LoadPro(section, _T("TOPANG"), m_topang, m_topang, fileName);	
	_LoadPro(section, _T("BTMANG"), m_btmang, m_btmang, fileName);	
	_LoadPro(section, _T("LTANG"), m_ltang, m_ltang, fileName);	
	_LoadPro(section, _T("RTANG"), m_rtang, m_rtang, fileName);	
	_LoadPro(section, _T("DIMDRAWCHK"), (bool&)m_dimdrawchk, (bool)m_dimdrawchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("TOPCHK"), (bool&)m_topchk, (bool)m_topchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("BTMCHK"), (bool&)m_btmchk, (bool)m_btmchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("LTCHK"), (bool&)m_ltchk, (bool)m_ltchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("RTCHK"), (bool&)m_rtchk, (bool)m_rtchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("TOPSYMCHK"), (bool&)m_topsymchk, (bool)m_topsymchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("BTMSYMCHK"), (bool&)m_btmsymchk, (bool)m_btmsymchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("LTSYMCHK"), (bool&)m_ltsymchk, (bool)m_ltsymchk, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("RTSYMCHK"), (bool&)m_rtsymchk, (bool)m_rtsymchk, fileName);	// 2007.1 x64 Migration
//	SetupDlgPart
	_LoadPro(section, _T("SYMDIA"), m_symdia, m_symdia, fileName);	
	_LoadPro(section, _T("SYMLEN"), m_symlen, m_symlen, fileName);	
	_LoadPro(section, _T("SYMTXTHEIGHT"), m_symtxtheight, m_symtxtheight, fileName);	
	_LoadPro(section, _T("SYMTXTSTYLE"), m_txtstyle, m_txtstyle, fileName);	
	_LoadPro(section, _T("DIMSTYLE"), m_dimstyle, m_dimstyle, fileName);	//added by iknow..	
	_LoadPro(section, _T("CENEXT"), m_cenext, m_cenext, fileName);	
	_LoadPro(section, _T("ASSIST"), m_assist, m_assist, fileName);	
	_LoadPro(section, _T("GAB"), m_gab, m_gab, fileName);	
//	LayerPart
	_LoadPro(section, _T("CENLAYER"), m_cenlayer, m_cenlayer, fileName);	
	_LoadPro(section, _T("TXTLAYER"), m_txtlayer, m_txtlayer, fileName);	
	_LoadPro(section, _T("SYMLAYER"), m_symlayer, m_symlayer, fileName);	
	_LoadPro(section, _T("CENCOLOR"), m_cencolor, m_cencolor, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("TXTCOLOR"), m_txtcolor, m_txtcolor, fileName);	// 2007.1 x64 Migration
	_LoadPro(section, _T("SYMCOLOR"), m_symcolor, m_symcolor, fileName);	// 2007.1 x64 Migration
}

void CDrsDlg::GetLayers()
{
	int index;
	index = m_cencombo.GetCurSel();
	if (index != CB_ERR) m_cencombo.GetLBText(index, m_cenlayer);
	else m_cenlayer.Format(_T("0"));	
	
	index = m_txtcombo.GetCurSel();
	if (index != CB_ERR) m_txtcombo.GetLBText(index, m_txtlayer);

	index = m_symcombo.GetCurSel();
	if (index != CB_ERR) m_symcombo.GetLBText(index, m_symlayer);
}

void CDrsDlg::SetColorBtn()		//-- by iknow... 2003.07.08 --//
{
	GetLayers();

	COLORREF color;
	color = GetRGBColor(m_cencolor, m_cenlayer);
	m_cencolorbtn.SetBkColor(color);
	color = GetRGBColor(m_txtcolor, m_txtlayer);
	m_txtcolorbtn.SetBkColor(color);
	color = GetRGBColor(m_symcolor, m_symlayer);
	m_symcolorbtn.SetBkColor(color);

	PrintColorText();
}

COLORREF CDrsDlg::GetRGBColor(int acadcolor, CString LAYER)
{
	COLORREF color;
	int layercolor = getLayerColor(LAYER.GetBuffer(LAYER.GetLength()));

	if (acadcolor == 0 || acadcolor == 256)  {	//BYBLOCK or BYLAYER
		color = AcadRgb(layercolor);			//layer color로 구하기....
		if (layercolor==-1)						//-- by iknow... 2003.07.08 --//
			color = AcadRgb(m_cencombo.GetLayerNameColor(LAYER));
	} else {
		color = AcadRgb(acadcolor);
	}
	return color;
}

void CDrsDlg::PrintColorText()
{
	UpdateData(TRUE);
	m_censtr = AcadColorText(m_cencolor, TRUE);
	m_txtstr = AcadColorText(m_txtcolor, TRUE);
	m_symstr = AcadColorText(m_symcolor, TRUE);
	UpdateData(FALSE);
}

void CDrsDlg::OnCenColor() 
{
	// TODO: Add your control notification handler code here
	GetLayers();
	int nColor = m_cencolor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		getLayerColor(m_cenlayer.GetBuffer(m_cenlayer.GetLength()))) == Adesk::kTrue) {
		m_cencolor = nColor;
	}
	SetColorBtn();	
}

void CDrsDlg::OnTxtColor() 
{
	// TODO: Add your control notification handler code here
	GetLayers();
	int nColor = m_txtcolor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		getLayerColor(m_txtlayer.GetBuffer(m_txtlayer.GetLength()))) == Adesk::kTrue) {
		m_txtcolor = nColor;
	}
	SetColorBtn();	
}

void CDrsDlg::OnSymColor() 
{
	// TODO: Add your control notification handler code here
	GetLayers();
	int nColor = m_symcolor;
	if (acedSetColorDialog(nColor, Adesk::kTrue, 
		getLayerColor(m_symlayer.GetBuffer(m_symlayer.GetLength()))) == Adesk::kTrue) {
		m_symcolor = nColor;
	}
	SetColorBtn();	
}

void CDrsDlg::OnSelchangeCencombo() 
{
	// TODO: Add your control notification handler code here
	m_cencolor = 256;
	SetColorBtn();	
}

void CDrsDlg::OnSelchangeTxtcombo() 
{
	// TODO: Add your control notification handler code here
	m_txtcolor = 256;
	SetColorBtn();
}

void CDrsDlg::OnSelchangeSymcombo() 
{
	// TODO: Add your control notification handler code here
	m_symcolor = 256;
	SetColorBtn();
}

