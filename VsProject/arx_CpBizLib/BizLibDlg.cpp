// BizLibDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "BizLibDlg.h"
#include <io.h>
#include "DirPickf.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "AcadColor.h"
//#include "CpVersion.h"
//#include "CpCoVariable.h"


#include "DwgImage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CBizLibDlg dialog


CBizLibDlg::CBizLibDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBizLibDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CBizLibDlg)
	m_bDirect = FALSE;
	m_bIntoWall = FALSE;
	m_bRelPoint = FALSE;
	m_dAngle = 0.0;
	m_strRelPoint = _T("");
	m_dScaleX = 1.0;
	m_dScaleY = 1.0;
	m_strToName = _T("");
	m_bDetail = 0;
	//}}AFX_DATA_INIT
	m_strRootPath = _T("");
	m_strLastPath = _T("");
	m_nSelIndex = -1;
	m_strSelFileName = _T("");
	m_nColorIndex = 256; // 'by layer'

	// 레이어 추가..
	m_strLayer = _T("0");
	Check_Layer(_T("C11"), m_strLayer.GetBuffer(_MAX_PATH));
	m_strLayer.ReleaseBuffer();

	m_hBitmap = NULL;
}

CBizLibDlg::~CBizLibDlg()
{
 	if (m_hBitmap)
 		::DeleteObject(m_hBitmap);
}

void CBizLibDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CBizLibDlg)
	DDX_Control(pDX, IDC_TREE_DIR, m_tcExplorer);
	DDX_Control(pDX, IDC_STATIC_HPLINK, m_scHPLink);
	DDX_Control(pDX, IDC_LIST_XRECORD, m_lcXRecord);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Check(pDX, IDC_CHECK_DIRECT, m_bDirect);
	DDX_Check(pDX, IDC_CHECK_INTOWALL, m_bIntoWall);
	DDX_Check(pDX, IDC_CHECK_RELPOINT, m_bRelPoint);
	DDX_Text(pDX, IDC_EDIT_ANGLE, m_dAngle);
	DDX_Text(pDX, IDC_EDIT_RELPOINT, m_strRelPoint);
	DDX_Text(pDX, IDC_EDIT_SCALEX, m_dScaleX);
	DDX_Text(pDX, IDC_EDIT_SCALEY, m_dScaleY);
	DDX_Text(pDX, IDC_EDIT_TONAME, m_strToName);
	DDX_Radio(pDX, IDC_RADIO_LISTMODE1, m_bDetail);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CBizLibDlg, CDialog)
	//{{AFX_MSG_MAP(CBizLibDlg)
	ON_BN_CLICKED(IDC_BUTTON_COLOR, OnButtonColor)
	ON_BN_CLICKED(IDC_BUTTON_PATH, OnButtonPath)
	ON_BN_CLICKED(IDC_CHECK_INTOWALL, OnCheckIntowall)
	ON_CBN_SELCHANGE(IDC_COMBO_LAYER, OnSelchangeComboLayer)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE_DIR, OnSelchangedTreeDir)
	ON_BN_CLICKED(IDC_RADIO_LISTMODE1, OnRadioListmode)
	ON_BN_CLICKED(IDC_RADIO_LISTMODE2, OnRadioListmode)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CBizLibDlg message handlers

BOOL CBizLibDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

//	m_strRootPath = _T("C:\\CPR10\\LibNew\\BizLib\\");
	GetConfigData(); // initiate control value.



	m_tcExplorer.DisplayTree(m_strRootPath, TRUE);
	if (m_strLastPath.IsEmpty())
		m_tcExplorer.Expand(m_tcExplorer.GetRootItem(), TVE_EXPAND);
	else {
		m_tcExplorer.SetSelPath(m_strLastPath);
		m_tcExplorer.Expand(m_tcExplorer.GetSelectedItem(), TVE_EXPAND);
	}

	///////////Create Image List & Initialize List/////////////////////
	CRect rect;
	GetDlgItem(IDC_FRAME)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	
	m_ImgListCtrl.SetBkColor(RGB(255, 255, 255));
	m_ImgListCtrl.Create(WS_CHILD|WS_VISIBLE, rect, this);
	m_ImgListCtrl.ChangeSetting(2, 2);
//	DWGSearch(m_strRootPath);

//	m_lcXRecord.GetClientRect(&rect);
//	m_lcXRecord.InsertColumn(0, "항목", LVCFMT_CENTER, 80);
//	m_lcXRecord.InsertColumn(1, "자료값", LVCFMT_CENTER, rect.Width()-80);

	m_cbLayer.Init(m_strLayer); // m_cbLayer.Init();

	SetColor();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CBizLibDlg::DWGSearch(LPCTSTR lpszPath)
{
	if (!lpszPath || ::lstrlen(lpszPath)<1) return;

	UpdateData(TRUE);

	CString directory = lpszPath;
	if (directory.Right(1) == _T("\\")) return;  

	if (_taccess(directory + _T("-t.dwg"), 0) == -1) return; 

	CString file;
	file = directory + _T(".bmp"); 
	if (_taccess(file, 0) != -1) { 
		CDwgImage DWG;
		CRect ImageRect(0, 0, 180, 180);
		if (m_hBitmap) {
 			::DeleteObject(m_hBitmap);
			m_hBitmap = NULL;
		}
		DWG.LoadDwgBitmap(file, m_hBitmap, ImageRect);
		((CStatic*)GetDlgItem(IDC_STATIC_PREVIEW))->SetBitmap(m_hBitmap);
	}

	TCHAR postfix[4][8] = {_T("-p.dwg"), _T("-t.dwg"), _T("-s.dwg"), _T("-f.dwg")}; 
	for (int i=0; i<4; i++) {
		file = directory;
		if (i!=1) file += m_bDetail ? _T("-d") : _T("-s"); 
		file += postfix[i];

		CString temp;
	//	int pos = file.ReverseFind('\\');
	//	if (pos == -1) temp = file;
	//	else temp = file.Mid(pos+1);
		switch (i) {
		case 0: temp = _T("평면도"); break; 
		case 1: temp = _T("상세도"); break; 
		case 2: temp = _T("정면도"); break; 
		case 3: temp = _T("측면도"); break; 
		}

		if (_taccess(file, 0) != -1) m_ImgListCtrl.Add(file, temp); 
		else m_ImgListCtrl.Add(_T("(none)"), temp); 
	}
}

BOOL CBizLibDlg::GetLinkAddr(LPCTSTR lpszPath)
{
	CString path = lpszPath;
	if (path.Right(1) == _T("\\")) path = path.Left(path.GetLength()-1); 

	//m_scHPLink.SetLinkText("");
	m_scHPLink.SetCaption(_T("")); 
	//m_scHPLink.SetLinkUrl("");
	m_scHPLink.SetHyperlink(_T("")); 

	CString temp = path + _T("\\LinkData.info"); 
	if (_taccess(temp, 0) == -1) { 
		int pos = path.ReverseFind(_T('\\')); 
		if (pos != -1)
			return GetLinkAddr(path.Left(pos));
		else return FALSE;
	}

	TCHAR buf[_MAX_PATH]; 
	::GetPrivateProfileString(_T("LinkData"), _T("Address"), _T("(none)"), buf, _MAX_PATH, temp); 
	if (_tcsicmp(buf, _T("(none)"))==0) return FALSE; 

	//m_scHPLink.SetLinkText(buf);
	m_scHPLink.SetCaption(buf);
	//m_scHPLink.SetLinkUrl(buf);
	m_scHPLink.SetHyperlink(buf);

	return TRUE;
}

void CBizLibDlg::OnSelchangedTreeDir(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	HTREEITEM hItem = pNMTreeView->itemNew.hItem;
	CString temp = m_tcExplorer.GetFullPath(hItem);

	GetLinkAddr(temp);

	if (m_hBitmap) {
 		::DeleteObject(m_hBitmap);
		m_hBitmap = NULL;
	}
	//((CStatic*)GetDlgItem(IDC_STATIC_PREVIEW))->SetBitmap(NULL);
	HBITMAP hBmp = ::LoadBitmap(_hdllInstance, MAKEINTRESOURCE(IDB_BITMAP1));
	((CStatic*)GetDlgItem(IDC_STATIC_PREVIEW))->SetBitmap(hBmp);
 	::DeleteObject(hBmp);

	m_ImgListCtrl.RemoveAll();
	DWGSearch(temp);
	m_ImgListCtrl.Draw();
	m_ImgListCtrl.Update();

	m_ImgListCtrl.Select(0);

	*pResult = 0;
}

void CBizLibDlg::OnButtonPath() 
{
//-- by iknow... 2006.6.21 --// 대화상자 수정..
	static TCHAR szResult[_MAX_PATH] = {0};	 // 반드시 정적 변수로 사용 할것(ac2007 부터 문제발생 )..
	if ( XBrowseForFolder(NULL, m_strRootPath, szResult, (DWORD)sizeof(szResult)) ) 
	{
		m_strRootPath = szResult;
		m_tcExplorer.DisplayTree(m_strRootPath, TRUE);
		m_tcExplorer.Expand(m_tcExplorer.GetRootItem(), TVE_EXPAND);
	}
	//CDirPick dir;
	//TCHAR path[_MAX_PATH]=_T("");
	//_stprintf(path, _T("%s"), m_strRootPath);
	//int status = dir.SelectDirectory(this->m_hWnd, _T("작업 경로"), (LPTSTR)path);
	//if (status == IDOK) {
	//	m_strRootPath.Format(_T("%s"), path);
	//	m_tcExplorer.DisplayTree(m_strRootPath, TRUE);
	//	m_tcExplorer.Expand(m_tcExplorer.GetRootItem(), TVE_EXPAND);
	//}
//
}

void CBizLibDlg::OnRadioListmode() 
{
	UpdateData(TRUE);

	CString temp = m_tcExplorer.GetFullPath(m_tcExplorer.GetSelectedItem());

	m_ImgListCtrl.RemoveAll();
	DWGSearch(temp);
	m_ImgListCtrl.Draw();
	m_ImgListCtrl.Update();

	m_ImgListCtrl.Select(0);
}

void CBizLibDlg::OnSelchangeComboLayer() 
{
	UpdateData(TRUE);

	int nColorLayer = m_cbLayer.GetSelLayerColor();
	m_bcColor.SetBkColor(AcadRgb(nColorLayer));
	m_bcColor.SetWindowText(_T("ByLayer"));
	m_nColorIndex = 256;

	UpdateData(FALSE);
}

void CBizLibDlg::SetColor()
{
	int nColorLayer = m_cbLayer.GetSelLayerColor();
	m_bcColor.SetWindowText(AcadColorText(m_nColorIndex, TRUE));
	if (m_nColorIndex == 256) m_bcColor.SetBkColor(AcadRgb(nColorLayer));
	else m_bcColor.SetBkColor(AcadRgb(m_nColorIndex));
}

void CBizLibDlg::OnButtonColor() 
{
	UpdateData(TRUE);
	int nColorLayer = m_cbLayer.GetSelLayerColor();

	int color = m_nColorIndex;
	if (!acedSetColorDialog(color, true, nColorLayer)) return;
//	if (!ColorSelect((UINT&)color, TRUE, nColorLayer, byBlock)) return;
	m_nColorIndex = color;

	SetColor();

	UpdateData(FALSE);
}

void CBizLibDlg::OnCheckIntowall() 
{
	UpdateData(TRUE);

	if (m_bIntoWall) {
		GetDlgItem(IDC_CHECK_DIRECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(FALSE);

		GetDlgItem(IDC_CHECK_RELPOINT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_CHECK_DIRECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(TRUE);

		GetDlgItem(IDC_CHECK_RELPOINT)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(TRUE);
	}
}

CString CBizLibDlg::GetTitleName(CString filename)
{
	TCHAR Drive[_MAX_DRIVE]; 
	TCHAR Path[_MAX_PATH]; 
	TCHAR Filename[_MAX_FNAME]; 
	TCHAR Ext[_MAX_EXT]; 
	_tsplitpath(filename, Drive, Path, Filename, Ext); 
	return Filename;
}

BOOL CBizLibDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	NMHDR *pHDR = (NMHDR *)lParam;

	BOOL status = CDialog::OnNotify(wParam, lParam, pResult);

	if (pHDR) {
		if (pHDR->hwndFrom == m_ImgListCtrl.m_hWnd && //if notify from image list ctrl
			pHDR->code == NM_CLICK) {
			m_nSelIndex = pHDR->idFrom;
			m_strSelFileName = m_ImgListCtrl.GetFileName(pHDR->idFrom);

			UpdateData(TRUE);
			if (!m_strSelFileName.IsEmpty()) {
			//	if (LoadFileInfo(m_strSelFileName))
			//		GetDlgItem(IDC_STATIC_NOREG)->ShowWindow(SW_HIDE);
			//	else GetDlgItem(IDC_STATIC_NOREG)->ShowWindow(SW_SHOW);

				/*{
					char drive[_MAX_DRIVE], dir[_MAX_DIR];
					char title[_MAX_FNAME], ext[_MAX_EXT];
					_splitpath(m_strSelFileName, drive, dir, title, ext);

					if (m_dataNaming.CheckOpening(title)) {
					//	m_bIntoWall = TRUE;
						GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(TRUE);
					} else {
					//	m_bIntoWall = FALSE;
						GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(FALSE);
					}
				}*/

				m_strToName = GetTitleName(m_strSelFileName);

				if (m_strSelFileName.Right(4).CompareNoCase(_T(".bmp"))==0) 
					m_strToName += _T("-t"); 
			}
			UpdateData(FALSE);
		}

		else if (pHDR->hwndFrom == m_ImgListCtrl.m_hWnd &&
			pHDR->code == NM_DBLCLK) {
			m_nSelIndex = pHDR->idFrom;
			m_strSelFileName = m_ImgListCtrl.GetFileName(pHDR->idFrom);
			m_strToName = GetTitleName(m_strSelFileName);
			if (m_strSelFileName.Right(4).CompareNoCase(_T(".bmp"))==0) 
				m_strToName += _T("-t"); 

		//	AfxMessageBox("double click..");
			OnOK();
		}
	}

	return status;
//	return CDialog::OnNotify(wParam, lParam, pResult);
}

BOOL CBizLibDlg::LoadFileInfo(CString FileName)
{
	return FALSE; // 일단은...
}

void CBizLibDlg::OnOK() 
{
	UpdateData(TRUE);

	if (m_strSelFileName.IsEmpty()) {
		AfxMessageBox(_T("심볼을 선택하시기 바랍니다."), MB_ICONSTOP); 
		return;
	}
	if (m_strSelFileName.CompareNoCase(_T("(none)"))==0) { 
		AfxMessageBox(_T("유효하지 않은 심볼입니다."), MB_ICONSTOP); 
		return;
	}
	if (m_strToName.IsEmpty()) {
		AfxMessageBox(_T("삽입후 블록명을 명기하여 주십시요."), MB_ICONSTOP); 
		return;
	}

	if (m_strSelFileName.Right(4).CompareNoCase(_T(".bmp"))==0) { 
		m_strSelFileName = m_strSelFileName.Left(m_strSelFileName.GetLength()-4);
		m_strSelFileName += _T("-t.dwg"); 
	}

	m_strLayer = m_cbLayer.GetName();

	SetConfigData(); // save control value.

	// 벽내 삽입이 선택되었을 경우...
	if (m_bIntoWall) { // "Opening"이 "Width"보다 우선해서 선택된다.
	/*	char drive[_MAX_DRIVE], dir[_MAX_DIR];
		char title[_MAX_FNAME], ext[_MAX_EXT];
		_splitpath(m_strSelFileName, drive, dir, title, ext);
		if (!m_dataNaming.CheckOpening(title)) {
			m_bIntoWall = FALSE;
			UpdateData(FALSE);
		}*/

		PutWallOpenData();
	}

	CDialog::OnOK();
}

BOOL CBizLibDlg::PutWallOpenData()
{
	return TRUE;
}

BOOL CBizLibDlg::GetConfigData()
{
	CpCoVariable varRootPath(_T("CpBizLib\\RootPath"), false); 
	if (varRootPath.Type() && _tcslen(varRootPath) > 0) 
		m_strRootPath = varRootPath;
	else m_strRootPath = acpxLocation() + _T("\\LibNew\\BizLib"); 

	CpCoVariable varLastPath(_T("CpBizLib\\LastPath"), false); 
	if (varLastPath.Type()) m_strLastPath = varLastPath;
	CpCoVariable varIntoWall(_T("CpBizLib\\CheckIntoWall"), false); 
	if (varIntoWall.Type()) m_bIntoWall = (int)varIntoWall;
	CpCoVariable varDirect(_T("CpBizLib\\CheckDirect"), false); 
	if (varDirect.Type()) m_bDirect = (int)varDirect;
	CpCoVariable varAngle(_T("CpBizLib\\Angle"), false); 
	if (varAngle.Type()) m_dAngle = (double)varAngle;
	CpCoVariable varRelPoint(_T("CpBizLib\\RelPoint"), false); 
	if (varRelPoint.Type() && _tcslen(varRelPoint) > 0) {  
		m_bRelPoint = TRUE; 
		m_strRelPoint = (const TCHAR*)varRelPoint; 
	}
//-- by iknow... 2007.5.4 --// 레이어 및 색상도 저장..
	CpCoVariable varLayer(_T("CpBizLib\\Layer"), false); 
	if (varLayer.Type()) m_strLayer = varLayer;
	CpCoVariable varColor(_T("CpBizLib\\Color"), false); 
	if (varColor.Type()) m_nColorIndex = (int)varColor;	
//
	CpCoVariable varListMode(_T("CpBizLib\\ListMode"), false); 
	if (varListMode.Type()) m_bDetail = (int)varListMode;

	UpdateData(FALSE);
	return TRUE;
}

BOOL CBizLibDlg::SetConfigData()
{
	UpdateData(TRUE);

	CpCoVariable varRootPath(_T("CpBizLib\\RootPath"), false); 
	varRootPath = (LPCTSTR)m_strRootPath;

//-- by iknow... 2003.09.01 --//  경로 저장 - 선택된 폴더에서 ,파일까지로 확장.
	CpCoVariable varLastPath(_T("CpBizLib\\LastPath"), false);  
	varLastPath = m_tcExplorer.GetFullPath(m_tcExplorer.GetSelectedItem());
//	int nPos = m_strSelFileName.ReverseFind('\\');
//	if (nPos != -1) {
//		CpCoVariable varLastPath("CpBizLib\\LastPath", false);
//		varLastPath = m_strSelFileName.Left(nPos);
//	}

	CpCoVariable varIntoWall(_T("CpBizLib\\CheckIntoWall"), false); 
	varIntoWall = (int)m_bIntoWall; 
	CpCoVariable varDirect(_T("CpBizLib\\CheckDirect"), false); 
	varDirect = (int)m_bDirect;
	CpCoVariable varAngle(_T("CpBizLib\\Angle"), false); 
	varAngle = m_dAngle;
	CpCoVariable varRelPoint(_T("CpBizLib\\RelPoint"), false); 
	if (m_bRelPoint) varRelPoint = (LPCTSTR)m_strRelPoint;
	else varRelPoint = _T(""); 
//-- by iknow... 2007.5.4 --// 레이어 및 색상도 저장..
	CpCoVariable varLayer(_T("CpBizLib\\Layer"), false);
	varLayer = m_strLayer;
	CpCoVariable varColor(_T("CpBizLib\\Color"), false); 
	varColor = m_nColorIndex;	
//
	CpCoVariable varListMode(_T("CpBizLib\\ListMode"), false); 
	varListMode = (int)m_bDetail;

	return TRUE;
}
