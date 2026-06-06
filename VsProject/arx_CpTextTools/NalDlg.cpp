// NalDlg.cpp : implementation file
//

#include "stdafx.h"
#include "NalDlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profilefunc.h"
//#include "adsdlg.h"
//#include "common.h"
//#include "CpVersion.h" // added by lado
//#include "layer.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNalDlg dialog


CNalDlg::CNalDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNalDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNalDlg)
	m_angle = 0.0;
	m_drawmethod = 0;
	m_end = _T("10");
	m_start = _T("1");
	m_textheight = 3.0;
	m_gab = 300.0;
	m_inc = 0;
	//}}AFX_DATA_INIT
	m_drawtype = 0;
	//m_textlayer = _getLayerName("C17");
	Check_Layer(_T("C17"), m_textlayer.GetBuffer(16)); // modified by lado 
	m_textlayer.ReleaseBuffer(); // modified by lado
	m_digitStart = _T("1");
	m_digitEnd = _T("10");
	m_alphaStart = _T("A");
	m_alphaEnd = _T("Z");

}


void CNalDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNalDlg)
	DDX_Control(pDX, IDC_LAYER_COMBO, m_layercombo);
	DDX_Text(pDX, IDC_ANGLE, m_angle);
	DDX_Radio(pDX, IDC_DRAW1, m_drawmethod);
	DDX_Text(pDX, IDC_END, m_end);
	DDX_Text(pDX, IDC_START, m_start);
	DDX_Text(pDX, IDC_TEXTHEIGHT, m_textheight);
	DDX_Text(pDX, IDC_GAB, m_gab);
	DDX_Text(pDX, IDC_INC, m_inc);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNalDlg, CDialog)
	//{{AFX_MSG_MAP(CNalDlg)
	ON_BN_CLICKED(IDC_PREVIEW, OnPreview)
	ON_BN_CLICKED(IDC_DRAW1, OnDrawChange)
	ON_BN_CLICKED(IDC_DRAW2, OnDrawChange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNalDlg message handlers

BOOL CNalDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	LoadProfile();
	UpdateData(false);
	
	m_preview.Attach(IDC_PREVIEW, this);
	if (m_drawtype == 0) {
		m_preview.LoadBitmap(IDB_NUMBER, false);
	} else {
		m_preview.LoadBitmap(IDB_ALPHA, false);
	}

	m_layercombo.Initialize(m_textlayer);
	int index = m_layercombo.FindString(-1, _T("DEFPOINTS"));
	if (index != CB_ERR) m_layercombo.DeleteString(index);

	SetBtnStatus();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNalDlg::OnOK() 
{
	UpdateData(true);
	if (m_inc <= 0) {
		AfxMessageBox(_T("증가치가 1이상이어야 합니다."), MB_ICONWARNING); 
		return;
	}
	int index = m_layercombo.GetCurSel();
	if (index != CB_ERR) {
		m_layercombo.GetLBText(index, m_textlayer);
	} else m_textlayer.Empty();

	if (m_drawtype) { //alphabet type
		if (m_start.GetLength() >= 2) {
			AfxMessageBox(_T("영문 시작값은 'a'-'z' 혹은 'A'-'Z' 이어야 합니다."), MB_ICONSTOP); 
			ErrorStart();
			return;
		}
		if (m_end.GetLength() >= 2) {
			AfxMessageBox(_T("영문 끝값은 'a'-'z' 혹은 'A'-'Z' 이어야 합니다."), MB_ICONSTOP);  
			ErrorEnd();
			return;
		}
		if (!_istalpha(*m_start.GetBuffer(0))) {  
			AfxMessageBox(_T("영문을 기입해 주십시요."), MB_ICONSTOP);  
			ErrorStart();
			return;
		}
		if (!_istalpha(*m_end.GetBuffer(0))) {  
			AfxMessageBox(_T("영문을 기입해 주십시요."), MB_ICONSTOP);  
			ErrorEnd();
			return;
		}
		if (m_start.Left(1) > m_end.Left(1)) {
			AfxMessageBox(_T("시작값이 끝값보다 작아야 합니다."), MB_ICONSTOP);  
			ErrorStart();
			return;
		}
	} else {
		int len = m_start.GetLength();

		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (i=0; i<len; i++) 
		{
			if (*(m_start.GetBuffer(0)+i) < _T('0') || *(m_start.GetBuffer(0)+i) > _T('9')) {	
				AfxMessageBox(_T("숫자를 입력해 주십시요."), MB_ICONSTOP);	
				ErrorStart();
				return;
			}
		}
		len = m_end.GetLength();
		for (i=0; i<len; i++) {
			if (*(m_end.GetBuffer(0)+i) < _T('0') || *(m_end.GetBuffer(0)+i) > _T('9')) {  
				AfxMessageBox(_T("숫자를 입력해 주십시요."), MB_ICONSTOP);  
				ErrorEnd();	 
				return;
			}
		}
		int start, end;
		start = _ttoi(m_start);  
		end = _ttoi(m_end);  
		if (start > end) {
			AfxMessageBox(_T("시작값이 끝값보다 작아야 합니다."), MB_ICONSTOP);  
			return;
		}
	}

	SaveProfile();

	CDialog::OnOK();
}

void CNalDlg::OnPreview() 
{
	m_drawtype = !m_drawtype;
	SetPreviewBmp();
}

void CNalDlg::SetPreviewBmp()
{
	UpdateData(true);
	if (m_drawtype == 0) {
		//Save
		m_alphaStart = m_start;
		m_alphaEnd = m_end;
		//
		m_start = m_digitStart;
		m_end = m_digitEnd;
		m_preview.LoadBitmap(IDB_NUMBER, false);
	} else {
		//Save
		m_digitStart = m_start;
		m_digitEnd = m_end;
		//
		m_start = m_alphaStart;
		m_end = m_alphaEnd;
		m_preview.LoadBitmap(IDB_ALPHA, false);
	}
	UpdateData(false);
}

void CNalDlg::SaveProfile()
{
//	CString inifile = _GetINIDlgFile();
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado     
	TCHAR section[50] = _T("Number & Alphabet DIALOG");  

	_SavePro(section, _T("ANGLE"), m_angle, inifile);  
	_SavePro(section, _T("DRAWMETHOD"), m_drawmethod, inifile); 
	_SavePro(section, _T("DRAWTYPE"), m_drawtype, inifile);  
	_SavePro(section, _T("GAB"), m_gab, inifile); 
	_SavePro(section, _T("START"), m_start, inifile); 
	_SavePro(section, _T("END"), m_end, inifile); 
	_SavePro(section, _T("DIGITSTART"), m_digitStart, inifile); 
	_SavePro(section, _T("DIGITEND"), m_digitEnd, inifile); 
	_SavePro(section, _T("ALPHASTART"), m_alphaStart, inifile); 
	_SavePro(section, _T("ALPHAEND"), m_alphaEnd, inifile); 
	_SavePro(section, _T("INC"), m_inc, inifile); 
	_SavePro(section, _T("TEXTHEIGHT"), m_textheight, inifile); 
	_SavePro(section, _T("TEXTLAYER"), m_textlayer, inifile); 
}

void CNalDlg::LoadProfile()
{
//	CString inifile = _GetINIDlgFile();
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado    
	TCHAR section[50] = _T("Number & Alphabet DIALOG");  

	_LoadPro(section, _T("ANGLE"), m_angle, m_angle, inifile);  
	_LoadPro(section, _T("DRAWMETHOD"), m_drawmethod, m_drawmethod, inifile);  
	_LoadPro(section, _T("DRAWTYPE"), m_drawtype, m_drawtype, inifile);  
	_LoadPro(section, _T("GAB"), m_gab, m_gab, inifile);  
	_LoadPro(section, _T("START"), m_start, m_start, inifile);  
	_LoadPro(section, _T("END"), m_end, m_end, inifile);  
	_LoadPro(section, _T("DIGITSTART"), m_digitStart, m_digitStart, inifile);  
	_LoadPro(section, _T("DIGITEND"), m_digitEnd, m_digitEnd, inifile);  
	_LoadPro(section, _T("ALPHASTART"), m_alphaStart, m_alphaStart, inifile);  
	_LoadPro(section, _T("ALPHAEND"), m_alphaEnd, m_alphaEnd, inifile);  
	_LoadPro(section, _T("INC"), m_inc, m_inc, inifile);  
	_LoadPro(section, _T("TEXTHEIGHT"), m_textheight, m_textheight, inifile);  
	_LoadPro(section, _T("TEXTLAYER"), m_textlayer, m_textlayer, inifile);  
}

void CNalDlg::ErrorStart()
{
	((CEdit *)GetDlgItem(IDC_START))->SetSel(0, -1);
	((CEdit *)GetDlgItem(IDC_START))->SetFocus();
}

void CNalDlg::ErrorEnd()
{
	((CEdit *)GetDlgItem(IDC_END))->SetSel(0, -1);
	((CEdit *)GetDlgItem(IDC_END))->SetFocus();
}

void CNalDlg::OnDrawChange() 
{
	UpdateData(true);
	SetBtnStatus();
}

void CNalDlg::SetBtnStatus()
{
	BOOL status = m_drawmethod == 0 ? FALSE : TRUE;
	GetDlgItem(IDC_GAB)->EnableWindow(status);
	GetDlgItem(IDC_ANGLE)->EnableWindow(status);
}
