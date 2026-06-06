//-----------------------------------------------------------------------------
//----- CpUiTabConfig.cpp : implementation file
#include "StdAfx.h"
#include "resource.h"
#include "CpUiTabConfig.h"
//#include "CpAcVariable.h"		//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpCoVariable.h"
//#include "CpVersion.h"		//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CVar.h"
#include "dbsymtb.h"
#include "ImportFunc.h"
//#include "DirPickf.h"

//-----------------------------------------------------------------------------
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void initProfile();

const TCHAR CCpUiTabConfig::m_szINIFile[] = _T("CpSysVar.info");  

//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC (CCpUiTabConfig, CAcUiTabChildDialog)

BEGIN_MESSAGE_MAP(CCpUiTabConfig, CAcUiTabChildDialog)
	//{{AFX_MSG_MAP(CCpUiTabConfig)
	ON_BN_CLICKED(IDC_BUTTON_ADDSYSVAR, OnButtonAddsysvar)
	ON_BN_CLICKED(IDC_BUTTON_DELSYSVAR, OnButtonDelsysvar)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST_SYSVAR, OnEndlabeleditListSysvar)
	ON_BN_CLICKED(IDC_BUTTON_FORMEX, OnButtonFormex)
	ON_BN_CLICKED(IDC_BUTTON_LIBEX, OnButtonLibex)
	ON_BN_CLICKED(IDC_CHECK_ALWAYS, OnButtonCheckAlways)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

//-----------------------------------------------------------------------------
CCpUiTabConfig::CCpUiTabConfig (CWnd* pParent /*=NULL*/, HINSTANCE hInstance /*=NULL*/)
 : CAcUiTabChildDialog (pParent, hInstance)
{
	//{{AFX_DATA_INIT(CCpUiTabConfig)
	m_nStartMode = 0;
	m_strPaper = _T("");
	m_bMenuLoad = FALSE;
	m_dScale = 0.0;
	m_strLayerF = _T("");
	m_strLineTypeF = _T("");
	m_strTextStyleF = _T("");
	m_strDimStyleF = _T("");
	m_bWorkPanel = FALSE;
	m_nPrecision = 0;
	m_nUnits = 1;
	m_strLibPath = _T("");
	m_strHatchPatF = _T("");
	m_nFormOption = 2;
	m_bMDITab = FALSE;
	m_strMenuName = _T("");
	m_bFormLoad = FALSE;
	m_strFormName = _T("");
	//}}AFX_DATA_INIT
	m_strCurProfile = _T("");
	m_bShowAttDlg = TRUE;  //-- by iknow... 2003.09.03 --//
	m_bAlways = FALSE;	 //-- by ryu... 2008.03.18 --//
}

void CCpUiTabConfig::DoDataExchange (CDataExchange *pDX)
{
	CAcUiTabChildDialog::DoDataExchange (pDX) ;
	//{{AFX_DATA_MAP(CCpUiTabConfig)
	DDX_Control(pDX, IDC_LIST_SYSVAR, m_lcSysVar);
	DDX_CBIndex(pDX, IDC_COMBO_STARTMODE, m_nStartMode);
	DDX_CBString(pDX, IDC_COMBO_PAPER, m_strPaper);
	DDX_Check(pDX, IDC_CHECK_MENULOAD, m_bMenuLoad);
	DDX_Text(pDX, IDC_EDIT_SCALE, m_dScale);
	DDX_CBString(pDX, IDC_COMBO_LAYERF, m_strLayerF);
	DDX_CBString(pDX, IDC_COMBO_LINETYPEF, m_strLineTypeF);
	DDX_CBString(pDX, IDC_COMBO_TEXTSTYLEF, m_strTextStyleF);
	DDX_CBString(pDX, IDC_COMBO_DIMSTYLEF, m_strDimStyleF);
	DDX_Check(pDX, IDC_CHECK_WORKPANEL, m_bWorkPanel);
	DDX_CBIndex(pDX, IDC_COMBO_PRECISION, m_nPrecision);
	DDX_CBIndex(pDX, IDC_COMBO_UNITS, m_nUnits);
	DDX_Text(pDX, IDC_EDIT_LIBPATH, m_strLibPath);
	DDX_CBString(pDX, IDC_COMBO_HATCHPATF, m_strHatchPatF);
	DDX_CBIndex(pDX, IDC_COMBO_FORMOPTION, m_nFormOption);
	DDX_Check(pDX, IDC_CHECK_MDITAB, m_bMDITab);
	DDX_CBString(pDX, IDC_COMBO_MENUNAME, m_strMenuName);
	DDX_Check(pDX, IDC_CHECK_FORMLOAD, m_bFormLoad);
	DDX_Text(pDX, IDC_EDIT_FORMNAME, m_strFormName);
	DDX_Check(pDX, IDC_CHECK_SHOWATTDLG, m_bShowAttDlg);	//-- by iknow... 2003.09.03 --//
	DDX_Check(pDX, IDC_CHECK_ALWAYS, m_bAlways); //-- by ryu... 2008.03.18 --//
	//}}AFX_DATA_MAP
}

//-----------------------------------------------------------------------------
void CCpUiTabConfig::OnTabActivation (BOOL bActivate)
{
	//----- TODO: Add your code here
	if (bActivate) {
		CpAcVariable varCPROFILE(_T("CPROFILE"));  
		if (m_strCurProfile.CompareNoCase(varCPROFILE) != 0) Retrieve();
		UpdateData(FALSE);
	}
}

BOOL CCpUiTabConfig::OnTabChanging ()
{
	//----- TODO: Add your code here
	UpdateData(TRUE);

	return (TRUE) ;
}

void CCpUiTabConfig::OnInitDialogFinish()
{
	// initialize combobox control...
	InitComboMenu(IDC_COMBO_MENUNAME);
	InitCombo(IDC_COMBO_LAYERF, _T("LAH")); 
	InitCombo(IDC_COMBO_LINETYPEF, _T("LIN")); 
	InitCombo(IDC_COMBO_TEXTSTYLEF, _T("DWT")); 
	InitCombo(IDC_COMBO_DIMSTYLEF, _T("DWT")); 
	InitCombo(IDC_COMBO_HATCHPATF, _T("PAT")); 

	// initialize list control...
	m_lcSysVar.SetExtendedStyle(m_lcSysVar.GetExtendedStyle()
									| LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	while (m_lcSysVar.DeleteColumn(0));
	m_lcSysVar.InsertColumn(0, _T("변수명"), LVCFMT_CENTER, 120);
	m_lcSysVar.InsertColumn(1, _T("자료형"), LVCFMT_CENTER, 50);
	m_lcSysVar.InsertColumn(2, _T("변수값"), LVCFMT_CENTER, 100);

	Retrieve();
	GetListData();

	GetDlgItem(IDC_CHECK_MENULOAD)->EnableWindow(!m_bAlways);
	GetDlgItem(IDC_CHECK_MDITAB)->EnableWindow(!m_bAlways);
	GetDlgItem(IDC_CHECK_WORKPANEL)->EnableWindow(!m_bAlways);

	UpdateData(FALSE);
}

void CCpUiTabConfig::OnButtonFormex() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	TCHAR formpath[2048] = {0}; // 2007.1 x64 Migration
	TCHAR initpath[2048] = {0}; // 2007.1 x64 Migration

	if (!m_strFormName.IsEmpty()) { // 경로 추출
		TCHAR Drive[_MAX_DRIVE]; 
		TCHAR Path[_MAX_PATH]; 
		TCHAR Filename[_MAX_FNAME]; 
		TCHAR Ext[_MAX_EXT]; 
		_tsplitpath(m_strFormName, Drive, Path, Filename, Ext); 
		_stprintf(initpath, _T("%s%s"), Drive, Path); 
	}

//	int type = CallFormDefDlg(initpath, formpath);
//	if (type != 1) return;
	struct resbuf rb;
	if (ads_getfiled(_T("Form 도면 선택"), initpath, _T("dwg;dwt"), 18, &rb) != RTNORM) return; 
	_tcscpy(formpath, rb.resval.rstring); 
	free(rb.resval.rstring);

	m_strFormName = formpath; 	// x64...

	UpdateData(FALSE);
}

void CCpUiTabConfig::OnButtonLibex() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

//-- by iknow... 2006.6.21 --// 대화상자 수정..
	static TCHAR szResult[_MAX_PATH] = {0};	 // 반드시 정적 변수로 사용 할것(ac2007 부터 문제발생 )..
	if ( XBrowseForFolder(NULL, m_strLibPath, szResult, _MAX_PATH) ) 
	//if ( XBrowseForFolder(NULL, m_strLibPath, szResult, (DWORD)sizeof(szResult)) ) 
	{
		m_strLibPath = szResult;
		UpdateData(false);
	}	
	//CAcModuleResourceOverride lado;
	//CDirPick dir;
	//TCHAR path[_MAX_PATH]=_T("");
	//_stprintf(path, _T("%s"), m_strLibPath);
	//int status = dir.SelectDirectory(this->m_hWnd, _T("라이브러리 기본 경로"), (LPTSTR)path);
	//if (status == IDOK) {
	//	m_strLibPath.Format(_T("%s"), path);
	//	UpdateData(FALSE);
	//}
//
}

void CCpUiTabConfig::OnButtonCheckAlways()
{
	UpdateData(TRUE);
	
	GetDlgItem(IDC_CHECK_MENULOAD)->EnableWindow(!m_bAlways);
	GetDlgItem(IDC_CHECK_MDITAB)->EnableWindow(!m_bAlways);
	GetDlgItem(IDC_CHECK_WORKPANEL)->EnableWindow(!m_bAlways);
	
}

void CCpUiTabConfig::OnMainDialogOK()
{
	UpdateData(TRUE);

	// 여기에서 바꾼다고 바로 AutoCAD system variable에 적용시키지는 않는 것으로 한다.
	// 즉, 바꾼 내용의 적용은 다음 ddstart때 되는 것이다. 물론 registry엔 박힌다.
	Save();
	PutListData();
}

BOOL CCpUiTabConfig::InitCombo(int nCtrlID, CString strExts)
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
	}

	return TRUE;
}

BOOL CCpUiTabConfig::InitComboMenu(int nCtrlID)
{
	CComboBox* pCombo = NULL;
	pCombo = (CComboBox*)GetDlgItem(nCtrlID);
	if (!pCombo) 
		return FALSE;
	pCombo->ResetContent();

	CString strPath = acpxLocation(1, 1) + _T("\\*.mnu"); 
	CFileFind finder;
	BOOL bResult = finder.FindFile(strPath);
	while (bResult) 
	{
		bResult = finder.FindNextFile();
		CString mnufile = finder.GetFilePath();
		{
			FILE *fp = _tfopen(mnufile, _T("r")); 
			if (fp == NULL) continue;
			
			//-- by iknow... 2006.6.13 --// mnu 파일은 아스키 유지됨...
			char buf[256] = {0};	
			BOOL bHalf = FALSE;
			while (!feof(fp)) 
			{
				fgets(buf, 256, fp);
				if (strstr(buf, "***POP16")==buf) 
					bHalf = TRUE; 
				if (bHalf && strstr(buf, "**MENUMGR")==buf) 
				{ 
					pCombo->AddString(finder.GetFileTitle());
					break;
				}
			}
			fclose(fp);
		}
	}
	finder.Close();
	if (pCombo->GetCount() <= 0) 
	{
		pCombo->SetCurSel(-1);
		pCombo->EnableWindow(FALSE);
	}
	return TRUE;
}


static BOOL ExtractData(LPCTSTR lpszSource, CString& name, CString& type, CString& value)
{
	if (!lpszSource) 
		return FALSE;

	LPTSTR lpszTemp = _tcsdup(lpszSource);
	LPTSTR pos = _tcstok(lpszTemp, _T("="));
	if (!pos) 
	{ 
		free(lpszTemp); 
		return FALSE; 
	}

	name = pos;
	pos = _tcstok(NULL, _T("="));
	if (!pos) 
	{ 
		free(lpszTemp);
		return FALSE; 
	}

	if (pos[0] == _T('\"')) 
	{
		type = _T("String");
		pos[_tcslen(pos)-1] = _T('\0');
		value = pos+1;
	}
	else if (pos[0] == _T('#')) 
	{
		type = _T("Real");
		value = pos+1;
	}
	else 
	{
		type = _T("Integer");
		value = pos;
	}

	free(lpszTemp);

	struct resbuf rb;
	if (ads_getvar(name, &rb) != RTNORM) return FALSE;

	if (rb.restype == RTSHORT && type == _T("Integer")) return TRUE;
	if (rb.restype == RTREAL && type == _T("Real")) return TRUE;
	if (rb.restype == RTSTR && type == _T("String")) return TRUE;

	return FALSE;
}

//-- by iknow... 2006.6.13 --// unicode 지원....
BOOL CCpUiTabConfig::GetListData()
{
	CString strINIFile = acpxDataLocation(8) + _T("\\") + m_szINIFile; 
	DWORD nSize = SHRT_MAX;	// SHRT_MAX	32767... win98 최대치..
	LPTSTR pBuf = new TCHAR[nSize];
	DWORD ret = ::GetPrivateProfileSection(_T("CP System Variable"), pBuf, nSize, strINIFile);
	if (ret==0)
	{
		if (pBuf)
			delete [] pBuf;
		return FALSE;
	}
	//LPTSTR pBuf = NULL;
	//while (1) 
	//{
	//	nSize += 16;
	//	pBuf = new char[nSize];
	//	ret = ::GetPrivateProfileSection(_T("CP System Variable"), pBuf, nSize, strINIFile);
	//	if (ret == 0)
	//		break;
	//	if (nSize == ret + 2)
	//		delete [] pBuf;
	//	else
	//		break;
	//}
//
	int i=0;
	LPTSTR pTemp = pBuf;
	while (pTemp[0])
	{
		CString name, type, value;
		if (ExtractData(pTemp, name, type, value)) 
		{
			int nIndex = m_lcSysVar.InsertItem(i, name);
			m_lcSysVar.SetItemText(nIndex, 1, type);
			m_lcSysVar.SetItemText(nIndex, 2, value);
			i++;
		}
		pTemp += _tcslen(pTemp) + 1; //-- by iknow... 2006.6.13 --// 글자수 기준이라... sizeof(char)
	}
	if (pBuf) 
		delete [] pBuf;
	return TRUE;
}


BOOL CCpUiTabConfig::PutListData()
{
	int nCount = m_lcSysVar.GetItemCount();
	if (nCount < 1) return FALSE;

	CString strINIFile = acpxDataLocation(8) + _T("\\") + m_szINIFile; 

	POSITION pos = m_lstDelItem.GetHeadPosition();
	while (pos) 
	{
		CString name = m_lstDelItem.GetNext(pos);
		::WritePrivateProfileString(_T("CP System Variable"), name, NULL, strINIFile); 
	}
	for (int i=0; i<nCount; i++) 
	{
		CString name = m_lcSysVar.GetItemText(i, 0);
		CString type = m_lcSysVar.GetItemText(i, 1);
		CString value = m_lcSysVar.GetItemText(i, 2);

		struct resbuf rb;
		if (ads_getvar(name, &rb) != RTNORM) 
			continue;

		TCHAR buf[64]; 
		if (type == _T("Integer") && rb.restype == RTSHORT) 
			_tcscpy(buf, value); 
		else if (type == _T("Real") && rb.restype == RTREAL) 
			_stprintf(buf, _T("#%s"), value); 
		else if (type == _T("String") && rb.restype == RTSTR) 
			_stprintf(buf, _T("\"%s\""), value); 
		else 
			continue;

		::WritePrivateProfileString(_T("CP System Variable"), name, buf, strINIFile); 
	}

	return TRUE;
}


/*
BOOL CCpUiTabConfig::Retrieve()
{
	CpAcVariable varCPROFILE("CPROFILE");
	m_strCurProfile = (const char*)varCPROFILE;
	initProfile();

	CString oldPath = CpCoVariable::GetRegPath();
	CpCoVariable::SetRegPath(oldPath + "\\StartUp");

	CpCoVariable varStartMode("StartMode"); // 0:NONE, 1:CLASSIC, 2:PM
	if (varStartMode.Type() == CpCoVariable::VTNONE) {
		CpCoVariable::SetRegPath(oldPath);
		return FALSE;
	}
	m_nStartMode = (int)varStartMode;
	CpCoVariable varMenuLoad("MenuLoad");
	m_bMenuLoad = (int)varMenuLoad;
	CpCoVariable varPaperSize("PaperSize");
	m_strPaper = (const char*)varPaperSize;
	CpCoVariable varScale("Scale");
	m_dScale = (double)varScale;
	CpCoVariable varUnits("Units");
	m_nUnits = (int)varUnits - 1;
	CpCoVariable varPrecision("Precision");
	m_nPrecision = (int)varPrecision;
	CpCoVariable varLayerFile("LayerFile");
	m_strLayerF = (const char*)varLayerFile;
	CpCoVariable varLineTypeFile("LineTypeFile");
	m_strLineTypeF = (const char*)varLineTypeFile;
	CpCoVariable varTextStyleFile("TextStyleFile");
	m_strTextStyleF = (const char*)varTextStyleFile;
	CpCoVariable varDimStyleFile("DimStyleFile");
	m_strDimStyleF = (const char*)varDimStyleFile;
	CpCoVariable varHatchPatternFile("HatchPatternFile");
	m_strHatchPatF = (const char*)varHatchPatternFile;

	CpCoVariable::SetRegPath(oldPath + "\\Block&Library");

	CpCoVariable varLibPath("LibPath");
	m_strLibPath = (const char*)varLibPath;

	CpCoVariable::SetRegPath(oldPath);
	return TRUE;
}
*/
BOOL CCpUiTabConfig::Retrieve()
{
	CpAcVariable varCPROFILE(_T("CPROFILE")); 
	m_strCurProfile = (const TCHAR*)varCPROFILE; 
	initProfile();

	CpCoVariable varStartMode(_T("Settings\\StartMode"), false); // 0:NONE, 1:CLASSIC, 2:PM, 3:BOTH       
	if (varStartMode.Type()) m_nStartMode = (int)varStartMode;

//-- by ryu... 2008.03.18 --//
	CpCoVariable varAlways(_T("StartUp\\AlwaysMode"));        
	if (varAlways.Type()) m_bAlways = (int)varAlways;

	CpCoVariable varMenuLoad(_T("StartUp\\MenuLoad")); 
	if (varMenuLoad.Type()) m_bMenuLoad = (int)varMenuLoad;
	CpCoVariable varMDITab(_T("StartUp\\MDITab")); 
	if (varMDITab.Type()) m_bMDITab = (int)varMDITab;
	CpCoVariable varWorkPanel(_T("StartUp\\WorkPanel")); 
	if (varWorkPanel.Type()) m_bWorkPanel = (int)varWorkPanel;
	CpCoVariable varPaperSize(_T("StartUp\\PaperSize")); 
	if (varPaperSize.Type()) m_strPaper = (const TCHAR*)varPaperSize; 
	CpCoVariable varScale(_T("StartUp\\Scale")); 
	if (varScale.Type()) m_dScale = (double)varScale;
	CpCoVariable varUnits(_T("StartUp\\Units")); 
	if (varUnits.Type()) m_nUnits = (int)varUnits - 1;
	CpCoVariable varPrecision(_T("StartUp\\Precision")); 
	if (varPrecision.Type()) m_nPrecision = (int)varPrecision;
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile")); 
	if (varLayerFile.Type()) m_strLayerF = (const TCHAR*)varLayerFile; 
	CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile")); 
	if (varLineTypeFile.Type()) m_strLineTypeF = (const TCHAR*)varLineTypeFile; 
	CpCoVariable varTextStyleFile(_T("StartUp\\TextStyleFile")); 
	if (varTextStyleFile.Type()) m_strTextStyleF = (const TCHAR*)varTextStyleFile; 
	CpCoVariable varDimStyleFile(_T("StartUp\\DimStyleFile")); 
	if (varDimStyleFile.Type()) m_strDimStyleF = (const TCHAR*)varDimStyleFile; 
//	CpCoVariable varHatchPatternFile("StartUp\\HatchPatternFile");
//	if (varHatchPatternFile.Type()) m_strHatchPatF = (const char*)varHatchPatternFile;

	CpCoVariable varMenuFile(_T("StartUp\\MenuFile")); 
	if (varMenuFile.Type()) m_strMenuName = varMenuFile;

	CpCoVariable varFormLoad(_T("StartUp\\FormLoad")); 
	if (varFormLoad.Type()) m_bFormLoad = (int)varFormLoad;
	CpCoVariable varFormName(_T("StartUp\\FormName")); 
	if (varFormName.Type()) m_strFormName = (const TCHAR*)varFormName; 

	CpCoVariable varLibPath(_T("Block&Library\\LibPath")); 
	if (varLibPath.Type()) m_strLibPath = (const TCHAR*)varLibPath; 
	CpCoVariable varFormOption(_T("Block&Library\\FormOption")); // 0:NONE, 1:ALL, 2:SELECT       
	if (varFormOption.Type()) m_nFormOption = (int)varFormOption;
//-- by iknow... 2003.09.03 --//
	CpCoVariable varShowAttDlg(_T("Block&Library\\ShowAttDlg")); 
	if (varShowAttDlg.Type()) m_bShowAttDlg = (int)varShowAttDlg;
//	CpCoVariable varLibMgrTitleMode("Block&Library\\LibMgrTitleMode"); // 0:FileName, 1:Detail
//	if (varFormOption.Type()) m_nTitleMode = (int)varLibMgrTitleMode;
/*
	CpCoVariable varFilletRad("SystemVariable\\FilletRad");
	if (varFilletRad.Type()) m_dFilletRad = (double)varFilletRad;
	CpCoVariable varMButtonPan("SystemVariable\\MButtonPan");
	if (varMButtonPan.Type()) m_bMButtonPan = (int)varMButtonPan;
	CpCoVariable varFillMode("SystemVariable\\FillMode");
	if (varFillMode.Type()) m_bFillMode = (int)varFillMode;
	CpCoVariable varTextFill("SystemVariable\\TextFill");
	if (varTextFill.Type()) m_bTextFill = (int)varTextFill;
*/
	return TRUE;
}
/*
BOOL CCpUiTabConfig::Save()
{
	CpAcVariable varCPROFILE("CPROFILE");

	if (!CpCoVariable::GenRegPath((const char*)varCPROFILE)) return FALSE;

	CString oldPath = CpCoVariable::GetRegPath();
	CpCoVariable::SetRegPath(oldPath + "\\StartUp");

	CpCoVariable varStartMode("StartMode"); // 0:NONE, 1:CLASSIC, 2:PM
	varStartMode = m_nStartMode;
	CpCoVariable varMenuLoad("MenuLoad");
	varMenuLoad = (int)m_bMenuLoad;
	CpCoVariable varPaperSize("PaperSize");
	varPaperSize = m_strPaper;
	CpCoVariable varScale("Scale");
	varScale = m_dScale;
	CpCoVariable varUnits("Units");
	varUnits = m_nUnits + 1;
	CpCoVariable varPrecision("Precision");
	varPrecision = m_nPrecision;
	CpCoVariable varLayerFile("LayerFile");
	varLayerFile = m_strLayerF;
	CpCoVariable varLineTypeFile("LineTypeFile");
	varLineTypeFile = m_strLineTypeF;
	CpCoVariable varTextStyleFile("TextStyleFile");
	varTextStyleFile = m_strTextStyleF;
	CpCoVariable varDimStyleFile("DimStyleFile");
	varDimStyleFile = m_strDimStyleF;
	CpCoVariable varHatchPatternFile("HatchPatternFile");
	varHatchPatternFile = m_strHatchPatF;

	CpCoVariable::SetRegPath(oldPath + "\\Block&Library");

	CpCoVariable varLibPath("LibPath");
	varLibPath = m_strLibPath;

	CpCoVariable::SetRegPath(oldPath);
	return TRUE;
}
*/
BOOL CCpUiTabConfig::Save()
{
	if (m_strLayerF.IsEmpty()) m_strLayerF = _T("(none)"); 
	if (m_strLineTypeF.IsEmpty()) m_strLayerF = _T("(none)"); 
	if (m_strTextStyleF.IsEmpty()) m_strLayerF = _T("(none)"); 
	if (m_strDimStyleF.IsEmpty()) m_strLayerF = _T("(none)"); 

	CpCoVariable varStartMode(_T("Settings\\StartMode"), false); // 0:NONE, 1:CLASSIC, 2:PM, 3:BOTH     
	varStartMode = m_nStartMode;
	
	//-- by ryu... 2008.03.18 --//
	CpCoVariable varAlways(_T("StartUp\\AlwaysMode"));        
	varAlways = (int)m_bAlways;

	CpCoVariable varMenuLoad(_T("StartUp\\MenuLoad")); 
	varMenuLoad = (int)m_bMenuLoad;
	CpCoVariable varMDITab(_T("StartUp\\MDITab")); 
	varMDITab = (int)m_bMDITab;
	CpCoVariable varWorkPanel(_T("StartUp\\WorkPanel")); 
	varWorkPanel = (int)m_bWorkPanel;
	CpCoVariable varPaperSize(_T("StartUp\\PaperSize")); 
	varPaperSize = m_strPaper;
	CpCoVariable varScale(_T("StartUp\\Scale")); 
	varScale = m_dScale;
	CpCoVariable varUnits(_T("StartUp\\Units")); 
	varUnits = m_nUnits + 1;
	CpCoVariable varPrecision(_T("StartUp\\Precision")); 
	varPrecision = m_nPrecision;
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile")); 
	varLayerFile = m_strLayerF;
	CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile")); 
	varLineTypeFile = m_strLineTypeF;
	CpCoVariable varTextStyleFile(_T("StartUp\\TextStyleFile")); 
	varTextStyleFile = m_strTextStyleF;
	CpCoVariable varDimStyleFile(_T("StartUp\\DimStyleFile")); 
	varDimStyleFile = m_strDimStyleF;
//	CpCoVariable varHatchPatternFile("StartUp\\HatchPatternFile");
//	varHatchPatternFile = m_strHatchPatF;

//-- by iknow... 2004.07.22 --//	사용안함.
//	CpCoVariable varMenuFile("StartUp\\MenuFile");
//	if (varMenuFile.Type() && m_strMenuName.CompareNoCase(varMenuFile)) {
//		CpCoVariable varOldMenuFile("StartUp\\OldMenuFile");
//		varOldMenuFile = (const char*)varMenuFile;
//		varMenuFile = m_strMenuName;
//	}

	CpCoVariable varFormLoad(_T("StartUp\\FormLoad")); 
	varFormLoad = (int)m_bFormLoad;
	CpCoVariable varFormName(_T("StartUp\\FormName")); 
	varFormName = m_strFormName;

	CpCoVariable varLibPath(_T("Block&Library\\LibPath")); 
	varLibPath = m_strLibPath;
	CpCoVariable varFormOption(_T("Block&Library\\FormOption")); // 0:NONE, 1:ALL, 2:SELECT                
	varFormOption = m_nFormOption;
//-- by iknow... 2003.09.03 --//
	CpCoVariable varShowAttDlg(_T("Block&Library\\ShowAttDlg")); 
	varShowAttDlg = m_bShowAttDlg;
//	CpCoVariable varLibMgrTitleMode("Block&Library\\LibMgrTitleMode"); // 0:FileName, 1:Detail
//	varLibMgrTitleMode = m_nTitleMode;
/*
	CpCoVariable varFilletRad("SystemVariable\\FilletRad");
	varFilletRad = m_dFilletRad;
	VarSetReal("FILLETRAD", m_dFilletRad);
	CpCoVariable varMButtonPan("SystemVariable\\MButtonPan");
	varMButtonPan = (int)m_bMButtonPan;
	VarSetShort("MBUTTONPAN", (short)m_bMButtonPan);
	CpCoVariable varFillMode("SystemVariable\\FillMode");
	varFillMode = (int)m_bFillMode;
	VarSetShort("FILLMODE", (short)m_bFillMode);
	CpCoVariable varTextFill("SystemVariable\\TextFill");
	varTextFill = (int)m_bTextFill;
	VarSetShort("TEXTFILL", (short)m_bTextFill);
*/
	return TRUE;
}
//-----------------------------------------------------------------------------

void CCpUiTabConfig::OnButtonAddsysvar() 
{
	// TODO: Add your control notification handler code here
	int nCount = m_lcSysVar.GetItemCount();
	m_lcSysVar.InsertItem(nCount, NULL);

	m_lcSysVar.SelectItem(nCount);
	m_lcSysVar.ShowInPlaceEdit(nCount, 0);
}

void CCpUiTabConfig::OnButtonDelsysvar() 
{
	// TODO: Add your control notification handler code here
	int nIndex = m_lcSysVar.GetNextItem(-1, LVNI_SELECTED);
	if (nIndex == -1) return;
	int nCount = m_lcSysVar.GetItemCount();

	m_lstDelItem.AddTail(m_lcSysVar.GetItemText(nIndex, 0));

	m_lcSysVar.DeleteItem(nIndex);
	if (nIndex == nCount-1) nIndex--;

	m_lcSysVar.SelectItem(nIndex);
	m_lcSysVar.SetFocus();
}

void CCpUiTabConfig::OnEndlabeleditListSysvar(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	// TODO: Add your control notification handler code here
	LV_ITEM item = pDispInfo->item;

	if (item.pszText != NULL) {
		if (item.iSubItem == 0) CharUpper(item.pszText);
		m_lcSysVar.SetItemText(item.iItem, item.iSubItem, item.pszText);
	}

	if (item.iSubItem == 0) {
		struct resbuf rb;
		if (ads_getvar(item.pszText, &rb) != RTNORM) { *pResult = 0; return; }

		TCHAR buf[64]; 
		switch (rb.restype) {
		case RTSHORT:
			m_lcSysVar.SetItemText(item.iItem, 1, _T("Integer")); 
			_stprintf(buf, _T("%d"), rb.resval.rint); 
			m_lcSysVar.SetItemText(item.iItem, 2, buf);
			break;
		case RTREAL:
			m_lcSysVar.SetItemText(item.iItem, 1, _T("Real")); 
			_stprintf(buf, _T("%.2f"), rb.resval.rreal);
			m_lcSysVar.SetItemText(item.iItem, 2, buf);
			break;
		case RTSTR:
			m_lcSysVar.SetItemText(item.iItem, 1, _T("String")); 
			m_lcSysVar.SetItemText(item.iItem, 2, rb.resval.rstring);
			free(rb.resval.rstring);
			break;
		default:
			*pResult = 0;
			return;
		}

		POSITION pos = m_lstDelItem.Find(item.pszText);
		if (pos) m_lstDelItem.RemoveAt(pos);
	}
	
	*pResult = 0;
}
