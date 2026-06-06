// BubbleDlg.cpp : implementation file
//
#include "stdafx.h"
#include "BubbleDlg.h"

/* - blocked by iknow
#include "stdafx.h"
#include "BubbleDlg.h"
#include "profilefunc.h"
#include "extDxfLib.h"
#include "getAppPath.h"
#include "CpVersion.h"
*/


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBubbleDlg dialog


CBubbleDlg::CBubbleDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBubbleDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBubbleDlg)
	m_symdia = 10.0;
	m_symlen = 10.0;
	m_symtxtheight = 3.0;
	m_poschk = FALSE;
	m_pos = 10.0;
	//}}AFX_DATA_INIT
	m_textstyle = _T("STANDARD");
}


void CBubbleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBubbleDlg)
	DDX_Control(pDX, IDC_TXT_COMBO, m_txtcombo);
	DDX_Text(pDX, IDC_SYM_DIA, m_symdia);
	DDX_Text(pDX, IDC_SYM_LEN, m_symlen);
	DDX_Text(pDX, IDC_SYM_TXTHEIGHT, m_symtxtheight);
	DDX_Check(pDX, IDC_POS_CHK, m_poschk);
	DDX_Text(pDX, IDC_POS_EDIT, m_pos);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBubbleDlg, CDialog)
	//{{AFX_MSG_MAP(CBubbleDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBubbleDlg message handlers

BOOL CBubbleDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.
	
	//m_preview.SetInfo(IDC_PREVIEW, this, IDB_BUBBLE, false);

	LoadProfile();
	UpdateData(FALSE);

	Init_Style();
	int index = m_txtcombo.FindString(-1, m_textstyle);
	if (index != CB_ERR) m_txtcombo.SetCurSel(index);
	else {
		if (m_txtcombo.GetCount()) m_txtcombo.SetCurSel(0);
		CString msg;
		msg.Format(_T("글자 유형(%s)이 없습니다."), m_textstyle);	
		AfxMessageBox(msg, MB_ICONINFORMATION);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CBubbleDlg::OnOK() 
{
	UpdateData(TRUE);
	int index = m_txtcombo.GetCurSel();
	if (index != CB_ERR) m_txtcombo.GetLBText(index, m_textstyle);

	SaveProfile();
	
	CDialog::OnOK();
}

void CBubbleDlg::Init_Style()
{
	struct resbuf *style, *tmp;

	style = ads_tblnext(_T("STYLE"), 1); //시작	
	while (style) {
		for (tmp = style; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp) {
			m_txtcombo.AddString(tmp->resval.rstring);
		}
		ads_relrb(style);
		style = ads_tblnext(_T("STYLE"), 0); //계속 찾기	
	}
	if (m_txtcombo.GetCount())
		m_txtcombo.SetCurSel(0);
}

void CBubbleDlg::SaveProfile()
{
//	DRS Setup 부분과 동일한 영역을 사용한다.
//	CString inifile = _GetINIDlgFile();
//	CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
//	modified by iknow
//	CString inifile = acpxDataLocation(8) + "\\" + _GetDlgInfoFile(); // modified by lado
//	char section[20] = "DRS SETUP DLG";	

	TCHAR section[]=_T("DRSMAINDLG"); // SYMDIA...공유. BUBPOS, BUBPOSCHK 두가지 추가로 사용.	
	TCHAR inifile[_MAX_PATH]=_T("\0");	
	_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	
	
	_SavePro(section, _T("SYMDIA"), m_symdia, inifile);	
	_SavePro(section, _T("SYMLEN"), m_symlen, inifile);	
	_SavePro(section, _T("SYMTXTHEIGHT"), m_symtxtheight, inifile);	
	_SavePro(section, _T("SYMTXTSTYLE"), m_textstyle, inifile);	
	//BUBBLE만의 변수
	_SavePro(section, _T("BUBPOS"), m_pos, inifile);	
	_SavePro(section, _T("BUBPOSCHK"), (bool)m_poschk, inifile);	// 2007.1 x64 Migration
}

void CBubbleDlg::LoadProfile()
{
//	CString inifile = _GetINIDlgFile();
//	CString inifile = getAppPath("DimDlg.irx") + _GetDlgInfoFile();
//	modified by iknow
//	CString inifile = acpxDataLocation(8) + "\\" + _GetDlgInfoFile(); // modified by lado
//	char section[20] = "DRS SETUP DLG";

	TCHAR section[]=_T("DRSMAINDLG"); // SYMDIA...공유. BUBPOS, BUBPOSCHK 두가지 추가로 사용.	
	TCHAR inifile[_MAX_PATH]=_T("\0");	
	_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

	_LoadPro(section, _T("SYMDIA"), m_symdia, m_symdia, inifile);	
	_LoadPro(section, _T("SYMLEN"), m_symlen, m_symlen, inifile);	
	_LoadPro(section, _T("SYMTXTHEIGHT"), m_symtxtheight, m_symtxtheight, inifile);	
	_LoadPro(section, _T("SYMTXTSTYLE"), m_textstyle, m_textstyle, inifile);		
	//BUBBLE만의 변수
	_LoadPro(section, _T("BUBPOS"), m_pos, m_pos, inifile);	
	_LoadPro(section, _T("BUBPOSCHK"), (bool&)m_poschk, m_poschk, inifile);	// 2007.1 x64 Migration
}
