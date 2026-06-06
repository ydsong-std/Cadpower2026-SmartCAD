// DDStartDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "DDStartDlg.h"
//#include "DirPickf.h"
#include <direct.h>
#include "ImportFunc.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.13 --//	refactoring...

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDDStartDlg dialog


CDDStartDlg::CDDStartDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CDDStartDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDDStartDlg)
	m_bAlwaysMode = FALSE;
	m_bAutoSave = FALSE;
	m_bWorkPanel = FALSE;
	m_nUnits = 1;
	m_nPrecision = 0;
	m_strScale = _T("");
	m_strFileName = _T("");
	m_bForm = FALSE;
	m_strFormName = _T("");
	m_bMenuCheck = FALSE;
	m_strWorkPath = _T("");
	m_strPaperKinds = _T("");
	m_strLineType = _T("");
	m_strLayer = _T("");
	m_strTextStyle = _T("");
	m_strDimStyle = _T("");
	m_bMDITab = FALSE;
	//}}AFX_DATA_INIT

	m_hBmpLeft = NULL;
	m_hBmpTop = NULL;

	m_strImportedWorkPath = _T("");
	m_strImportedScale = _T("");
	m_bChangeWorkPath = FALSE;
	m_bFixedPath = FALSE;
}

CDDStartDlg::~CDDStartDlg()
{
	if (m_hBmpLeft) ::DeleteObject(m_hBmpLeft);
	if (m_hBmpTop) ::DeleteObject(m_hBmpTop);
}

void CDDStartDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDDStartDlg)
	DDX_Control(pDX, IDC_STATIC_BMPTOP, m_scBmpTop);
	DDX_Control(pDX, IDC_STATIC_BMPLEFT, m_scBmpLeft);
	DDX_Check(pDX, IDC_AUTOSAVE, m_bAutoSave);
	DDX_Check(pDX, IDC_CHECK_WORKPANEL2, m_bWorkPanel);
	DDX_CBIndex(pDX, IDC_COMBO_UNITS2, m_nUnits);
	DDX_CBIndex(pDX, IDC_COMBO_PRECISION2, m_nPrecision);
	DDX_Text(pDX, IDC_EDIT_SCALE2, m_strScale);
	DDX_Text(pDX, IDC_FILENAME, m_strFileName);
	DDX_Check(pDX, IDC_FORM, m_bForm);
	DDX_Text(pDX, IDC_FORM_NAME, m_strFormName);
	DDX_Check(pDX, IDC_MENUCHECK, m_bMenuCheck);
	DDX_Text(pDX, IDC_WORK_PATH, m_strWorkPath);
	DDX_CBString(pDX, IDC_PAPER_KINDS, m_strPaperKinds);
	DDX_CBString(pDX, IDC_COMBO_LINETYPE, m_strLineType);
	DDX_CBString(pDX, IDC_COMBO_LAYER, m_strLayer);
	DDX_CBString(pDX, IDC_COMBO_TEXTSTYLE, m_strTextStyle);
	DDX_CBString(pDX, IDC_COMBO_DIMSTYLE, m_strDimStyle);
	DDX_Check(pDX, IDC_CHECK_MDITAB2, m_bMDITab);
	DDX_Control(pDX, IDC_WORK_EXPLORER, m_bcWorkEx);
	DDX_Control(pDX, IDC_FORM_EXPLORER, m_bcFormEx);
	DDX_Control(pDX, IDC_AUTOSAVE, m_bcAutoSave);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDDStartDlg, CDialog)
	//{{AFX_MSG_MAP(CDDStartDlg)
	ON_BN_CLICKED(IDC_FORM_EXPLORER, OnFormExplorer)
	ON_BN_CLICKED(IDC_WORK_EXPLORER, OnWorkExplorer)
	ON_BN_CLICKED(IDC_FORM_MANAGER, OnFormManager)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDDStartDlg message handlers

BOOL CDDStartDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	// TODO: Add extra initialization here
	CheckLicenseByServer();	// by ydsong DDS 화면 뜰때 로그 심음.

	// Set BMP...
	InitBmp();

//	LoadProfile();
	if (!m_strImportedWorkPath.IsEmpty()) m_strWorkPath = m_strImportedWorkPath;
	if (!m_strImportedScale.IsEmpty()) m_strScale = m_strImportedScale;

	if (!m_strWorkPath.IsEmpty()) {
		if (_tchdir(m_strWorkPath)) {  
			CString msg;
			msg.Format(_T("작업 경로 위치가 존재하지 않습니다.\n%s"), m_strWorkPath);  
			AfxMessageBox(msg, MB_ICONSTOP);
			m_strWorkPath.Empty();
		}
	}

	InitCombo(IDC_COMBO_LAYER, _T("LAH"));  
	InitCombo(IDC_COMBO_LINETYPE, _T("LIN"));  
	InitCombo(IDC_COMBO_TEXTSTYLE, _T("DWT"));  
	InitCombo(IDC_COMBO_DIMSTYLE, _T("DWT"));  

	if (m_bFixedPath) {
		GetDlgItem(IDC_FILENAME)->EnableWindow(FALSE);
		GetDlgItem(IDC_AUTOSAVE)->EnableWindow(FALSE);
		GetDlgItem(IDC_WORK_PATH)->EnableWindow(FALSE);
		GetDlgItem(IDC_WORK_EXPLORER)->EnableWindow(FALSE);
	}

	if(m_bAlwaysMode)
	{
		GetDlgItem(IDC_MENUCHECK)->EnableWindow(!m_bAlwaysMode);
		GetDlgItem(IDC_CHECK_MDITAB2)->EnableWindow(!m_bAlwaysMode);
		GetDlgItem(IDC_CHECK_WORKPANEL2)->EnableWindow(!m_bAlwaysMode);
	}

	UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CDDStartDlg::InitBmp()
{
	m_bcWorkEx.SetBitmaps(IDB_EXPLORER, RGB(255,0,0));
	m_bcWorkEx.SetTooltipText(_T("작업 경로 지정"));
	m_bcFormEx.SetBitmaps(IDB_EXPLORER, RGB(255,0,0));
	m_bcFormEx.SetTooltipText(_T("자동으로 올릴 도면 폼 지정"));
	m_bcAutoSave.SetBitmaps(IDB_AUTOSAVE, RGB(255,0,0));
	m_bcAutoSave.SetTooltipText(_T("작업 파일 존재시 묻지 말고 덮어씀"));

	CString strPath = acpxLocation(2) + _T("\\CpResource.dll");
	

	HMODULE hModule = ::LoadLibrary(strPath);
	if (!hModule) return FALSE;
	m_hBmpLeft = (HBITMAP)::LoadImage(hModule, _T("DDSTARTL"), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);  
	m_hBmpTop = (HBITMAP)::LoadImage(hModule, _T("CPLOGO"), IMAGE_BITMAP, 0, 0, LR_LOADMAP3DCOLORS);  
	((CStatic*)GetDlgItem(IDC_STATIC_BMPTOP))->SetBitmap(m_hBmpTop);
	((CStatic*)GetDlgItem(IDC_STATIC_BMPLEFT))->SetBitmap(m_hBmpLeft);
	::FreeLibrary(hModule);

	return TRUE;
}

BOOL CDDStartDlg::InitCombo(int nCtrlID, CString strExts)
{
	CComboBox* pCombo = NULL;
	pCombo = (CComboBox*)GetDlgItem(nCtrlID);
	if (!pCombo) return FALSE;
	pCombo->ResetContent();

	CString strTemp(strExts), strExt;
	int nIndex = -1;

//	pCombo->AddString("(none)");
	do {
		nIndex = strTemp.Find(_T(';'));  
		if (nIndex < 0) strExt = strTemp;
		else {
			strExt = strTemp.Left(nIndex);
			strTemp = strTemp.Mid(nIndex+1);
		}
//-- by iknow... 2007.4.23 --// 위치 구분으로 인해 수정..
		CString strPath(_T(""));
		if (strExt==_T("LAH"))
			strPath = acpxDataLocation(8) + _T("\\*.") + strExt;
		else if (strExt==_T("LIN"))
			strPath = acpxLocation() + _T("\\*.") + strExt;
		else
			strPath = acpxDataLocation(4) + _T("\\*.") + strExt;
		//CString strPath = acpxDataLocation(strExt==_T("LAH") ? 8 : 4) + _T("\\*.") + strExt;  
		CFileFind finder;
		BOOL bResult = finder.FindFile(strPath);
		while (bResult) {
			bResult = finder.FindNextFile();

		//	CString debug = finder.GetFileTitle();
			int ret = pCombo->AddString(finder.GetFileTitle());
		}
		finder.Close();
	} while (nIndex >= 0);

	//if (pCombo->GetCount() == 1) {
	if (pCombo->GetCount() <= 0) {
		//pCombo->SetCurSel(0);
		pCombo->SetCurSel(-1);
		pCombo->EnableWindow(FALSE);
	}else{
		pCombo->SetCurSel(0);
	}

	return TRUE;
}

void CDDStartDlg::OnFormExplorer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);

	TCHAR formpath[2048] = {0};  // 2007.1 x64 Migration
	TCHAR initpath[2048] = {0};  // 2007.1 x64 Migration

	if (!m_strFormName.IsEmpty()) { // 경로 추출
		TCHAR Drive[_MAX_DRIVE];  
		TCHAR Path[_MAX_PATH];  
		TCHAR Filename[_MAX_FNAME];  
		TCHAR Ext[_MAX_EXT];  
		_tsplitpath(m_strFormName, Drive, Path, Filename, Ext);  
		_stprintf(initpath, _T("%s%s"), Drive, Path);  
	}

	TCHAR szFilter[] = _T("AutoCad DWG File(.DWG)|*.DWG|AutoCad DWT File(.DWF)|*.DWT||");
	CFileDialog dlg(true, NULL, NULL, OFN_HIDEREADONLY|OFN_FILEMUSTEXIST, szFilter);
	dlg.m_ofn.lpstrInitialDir = initpath;

	if(IDOK == dlg.DoModal())
	{
		m_strFormName = dlg.GetPathName();
	}

	//최초 Form load시 무거운 도면이 선택되면 다운됨
	//struct resbuf rb;
	//if (ads_getfiled(_T("Form 도면 선택"), initpath, _T("dwg;dwt"), 18, &rb) != RTNORM) return;  

	//_tcscpy(formpath, rb.resval.rstring);  
	//free(rb.resval.rstring);

	//m_strFormName = formpath;  	// x64...

	UpdateData(false);
}

void CDDStartDlg::OnWorkExplorer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);

//-- by iknow... 2006.6.21 --// 대화상자 수정..
	static TCHAR szResult[_MAX_PATH] = {0};	 // 반드시 정적 변수로 사용 할것(ac2007 부터 문제발생 )..
	if ( XBrowseForFolder(NULL, m_strWorkPath, szResult, _MAX_PATH ) )
	//if ( XBrowseForFolder(NULL, m_strWorkPath, szResult, (DWORD)sizeof(szResult)) ) 
	{
		m_strWorkPath = szResult;
		UpdateData(false);
	}
	//CDirPick dir;
	//TCHAR path[_MAX_PATH]=_T("");
	//_stprintf(path, _T("%s"), m_strWorkPath);
	//int status = dir.SelectDirectory(this->m_hWnd, _T("작업 경로"), (LPTSTR)path);
	//if (status == IDOK) {
	//	if (m_strWorkPath.CompareNoCase(path) == 0) {
	//		m_strImportedWorkPath.Empty();
	//		m_bChangeWorkPath = TRUE;
	//	}
	//	m_strWorkPath.Format(_T("%s"), path);
	//	UpdateData(false);
	//}
//

}

void CDDStartDlg::OnFormManager() 
{
	// TODO: Add your control notification handler code here
//	m_Order = ID_FORM_MANAGER;
//	OnOK();
	EndDialog(IDOK+10);
}

void CDDStartDlg::OnOK() 
{
	// TODO: Add extra validation here
//	SaveProfile();

	CDialog::OnOK();
}
