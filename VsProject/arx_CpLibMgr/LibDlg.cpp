// LibDlg.cpp : implementation file
//

#include "StdAfx.h"
#include "resource.h"
#include "WallOpenData.h"
#include "LibDlg.h"
//#include "AcadColor.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "CpCoVariable.h"
//#include "adsdlg.h"
//#include "Common.h"


//#include "SelectColorDlg.h"
#include "ImportFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CList<LAYERLIST*, LAYERLIST*> g_LayerList;

static TCHAR szFormFolder[32] = {0};

/////////////////////////////////////////////////////////////////////////////
// CLibDlg dialog

static CString DWORD2Str(DWORD data)
{
	CString strRet;

	if (data == 0l) strRet.Empty();
	else if (LOWORD(data) == 0)
		strRet.Format(_T("%c"), HIWORD(data));	
	else strRet.Format(_T("%c%c"), HIWORD(data), LOWORD(data));	

	return strRet;
}

static DWORD Str2DWORD(LPCTSTR str)
{
	DWORD data;

	if (::lstrlen(str) < 1)
		data = 0l;
	else if (::lstrlen(str) == 1)
		data = MAKELONG(0l, (WORD)str[0]);
	else
		data = MAKELONG((WORD)str[1], (WORD)str[0]);

	return data;
}

CLibDlg::CLibDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLibDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLibDlg)
	m_bSpec = FALSE;
	m_bDirect = FALSE;
	m_bIntoWall = FALSE;
	m_nView = 0;
	m_nDetail = -1;
	m_strLayer = _T("0");
	m_dAngle = 0.0;
	m_dSpecX = 1000;
	m_dSpecY = 1000;
	m_dScaleX = 1.0;
	m_dScaleY = 1.0;
	m_strToName = _T("");
	m_bRelPoint = FALSE;
	m_nTitleMode = 1; // 도면 title에 상세정보를 나타낸다. 대신 무지 느려진다.
	m_strRelPoint = _T("");
	m_nListMode = 0;
	//}}AFX_DATA_INIT
	m_bFormDlg = FALSE;
	m_strWorkPath = _T("");
	m_nSelIndex = -1;
	m_strSelFileName = _T("");
	m_nColorIndex = 256; // 'by layer'
	m_strINIPath = _T("");
	m_strCode = _T("");

	m_OrgSizeX = 0;
}


void CLibDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLibDlg)
	DDX_Control(pDX, IDC_TREE_DIR, m_tcDirectory);
	DDX_Control(pDX, IDC_LIST_XRECORD, m_lcXRecord);
	DDX_Control(pDX, IDC_LIST_BLOCK, m_lcBlock);
	DDX_Control(pDX, IDC_COMBO_LAYER, m_cbLayer);
	DDX_Control(pDX, IDC_BUTTON_COLOR, m_bcColor);
	DDX_Check(pDX, IDC_CHECK_SPEC, m_bSpec);
	DDX_Check(pDX, IDC_CHECK_DIRECT, m_bDirect);
	DDX_Check(pDX, IDC_CHECK_INTOWALL, m_bIntoWall);
	DDX_CBIndex(pDX, IDC_COMBO_VIEW, m_nView);
	DDX_CBIndex(pDX, IDC_COMBO_DETAIL, m_nDetail);
	DDX_CBString(pDX, IDC_COMBO_LAYER, m_strLayer);
	DDX_Text(pDX, IDC_EDIT_ANGLE, m_dAngle);
	DDX_Text(pDX, IDC_EDIT_SPECX, m_dSpecX);
	DDX_Text(pDX, IDC_EDIT_SPECY, m_dSpecY);
	DDX_Text(pDX, IDC_EDIT_SCALEX, m_dScaleX);
	DDX_Text(pDX, IDC_EDIT_SCALEY, m_dScaleY);
	DDX_Text(pDX, IDC_EDIT_TONAME, m_strToName);
	DDX_Check(pDX, IDC_CHECK_RELPOINT, m_bRelPoint);
	DDX_CBIndex(pDX, IDC_COMBO_TITLEMODE, m_nTitleMode);
	DDX_Text(pDX, IDC_EDIT_RELPOINT, m_strRelPoint);
	DDX_Radio(pDX, IDC_RADIO_LISTMODE1, m_nListMode);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLibDlg, CDialog)
	//{{AFX_MSG_MAP(CLibDlg)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE_DIR, OnSelchangedTreeDir)
	ON_CBN_SELCHANGE(IDC_COMBO_VIEW, OnSelchangeComboView)
	ON_CBN_SELCHANGE(IDC_COMBO_DETAIL, OnSelchangeComboDetail)
	ON_CBN_SELCHANGE(IDC_COMBO_LAYER, OnSelchangeComboLayer)
	ON_BN_CLICKED(IDC_BUTTON_COLOR, OnButtonColor)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_BLOCK, OnItemchangedListBlock)
	ON_BN_CLICKED(IDC_CHECK_INTOWALL, OnCheckIntowall)
	ON_CBN_SELCHANGE(IDC_COMBO_TITLEMODE, OnSelchangeComboTitlemode)
	ON_BN_CLICKED(IDC_RADIO_LISTMODE1, OnRadioListmode)
	ON_BN_CLICKED(IDC_RADIO_LISTMODE2, OnRadioListmode)
	ON_BN_CLICKED(IDC_RADIO_LISTMODE3, OnRadioListmode)
	ON_BN_CLICKED(IDC_CHECK_SPEC, OnCheckSpec)
	ON_BN_CLICKED(IDC_CHECK_DIRECT, OnCheckDirect)
	ON_BN_CLICKED(IDC_CHECK_RELPOINT, OnCheckRelpoint)
	//}}AFX_MSG_MAP
//	ON_MESSAGE(WM_TREE_SELCHANGED, OnTreeSelChanged)
ON_BN_CLICKED(IDC_CHECK_RATIO_BATCH, &CLibDlg::OnBnClickedCheckRatioBatch)
ON_BN_CLICKED(IDC_CHECK_SCALE_BATCH, &CLibDlg::OnBnClickedCheckScaleBatch)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLibDlg message handlers

BOOL CLibDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.


	CWaitCursor wait;
	// TODO: Add extra initialization here
	m_dataNaming.SetINIFile(m_strINIPath);
	m_dataNaming.ReadData();
	CString formfolder;
	m_dataNaming.m_mapClass2.Lookup(_T("dr/fm"), formfolder);	
	_tcscpy(szFormFolder, formfolder);	

	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LAYERLIST *LL = g_LayerList.GetNext(POS);
		m_cbLayer.AddString(LL->Name);
	}

	InitView();
	InitDetail();

	int index = m_cbLayer.FindString(-1, m_strLayer);
	if (index == CB_ERR && m_cbLayer.GetCount()) m_cbLayer.SetCurSel(0);
	else m_cbLayer.SetCurSel(index);

	SetColor();

	m_bScaleBatch = FALSE;
	m_bRatioBatch = FALSE;

	GetConfigData(); // initiate control value.

	if(m_bScaleBatch)
		((CButton*)GetDlgItem(IDC_CHECK_SCALE_BATCH))->SetCheck(BST_CHECKED);
	if (m_bRatioBatch)
		((CButton*)GetDlgItem(IDC_CHECK_RATIO_BATCH))->SetCheck(BST_CHECKED);

	///////////Create Image List & Initialize List/////////////////////
	CRect rect;
	GetDlgItem(IDC_FRAME)->GetWindowRect(&rect);
	ScreenToClient(&rect);
	
	m_ImgListCtrl.SetBkColor(RGB(255, 255, 255));
	m_ImgListCtrl.Create(WS_CHILD|WS_VISIBLE, rect, this);

	{
		int nHCount, nVCount;
		switch (m_nListMode) {
		case 0:
			nHCount = 2; nVCount = 2; break;
		case 1:
			nHCount = 3; nVCount = 3; break;
		case 2:
			nHCount = 4; nVCount = 4; break;
		default:
			nHCount = 2; nVCount = 2;
		}
		m_ImgListCtrl.ChangeSetting(nHCount, nVCount);
	}

//-- by iknow... 2003.09.01 --//
//	DWGSearch();

//	m_ImgListCtrl.Select(m_strSelFileName);

	m_lcXRecord.GetClientRect(&rect);
	m_lcXRecord.InsertColumn(0, _T("항목"), LVCFMT_CENTER, 80);	
	m_lcXRecord.InsertColumn(1, _T("자료값"), LVCFMT_CENTER, rect.Width()-80);	

	///////////////////////////////////////////////////////////////////

//	m_strWorkPath = "C:\\CPR10\\Libr\\DOOR\\";

	m_ecPath.SetInfo(IDC_BUTTON_PATH, this, TRUE);
	m_ecPath.SetBkColor(::GetSysColor(COLOR_WINDOW));
	m_ecPath.SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));
	//m_tcDirectory.DisplayTree(NULL);
	//m_tcDirectory.SetSelPath(m_strWorkPath);

//-- by iknow... 2003.09.01 --//
	if(m_bLibMode) {
		TCHAR* libpath = NULL;	

		CpCoVariable varLibPath(_T("Block&Library\\LibPath"));	
		if (varLibPath.Type()) libpath = _tcsdup(varLibPath);	

		CShellPidl pidl(libpath);
		free(libpath);

		m_tcDirectory.AddRootFolderContent(pidl);
		m_tcDirectory.SetSelPartPath(m_dataNaming.TranslateCode(m_strCode));
	} else {
		m_tcDirectory.AddRootFolderContent(NULL);
		m_tcDirectory.SetSelPath(m_strWorkPath);
	}

	GetDlgItem(IDC_STATIC_NOREG)->ShowWindow(SW_HIDE);

	//CString strType = m_strWorkPath.Right(4);
	//if (strType.CompareNoCase("FORM")==0) {
	if (m_strWorkPath.Find(szFormFolder)>=0) {
		m_nView = 0; m_nDetail = -1;
		GetDlgItem(IDC_COMBO_VIEW)->EnableWindow(FALSE);
		GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(FALSE);
	//	m_bFormDlg = TRUE;
	}
/*	if (strType.CompareNoCase("WIND")==0
		|| strType.CompareNoCase("CORE")==0
		|| strType.CompareNoCase("DOOR")==0) {
	//	m_bIntoWall = TRUE;
		GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(TRUE);
	} else {
	//	m_bIntoWall = FALSE;
		GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(FALSE);
	}*/

	if (m_bFormDlg) {
		SetWindowText(_T("DwgForm Manager"));	
		m_ecPath.EnableWindow(FALSE);
		m_tcDirectory.EnableWindow(FALSE);
	}

	if (m_nView == 0) GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(FALSE);
	else GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(TRUE);

	UpdateData(FALSE);

	OnCheckIntowall();

	OnCheckSpec();
	OnCheckDirect();
	OnCheckRelpoint();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CLibDlg::InitView()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_VIEW);

	pCombo->AddString(_T("*모두보기*"));	

	POSITION pos = m_dataNaming.m_mapView.GetStartPosition();
	while (pos) {
		CString key, value;
		m_dataNaming.m_mapView.GetNextAssoc(pos, key, value);

		DWORD data = Str2DWORD(key);

		int nIndex = pCombo->AddString(value);
		pCombo->SetItemData(nIndex, (DWORD_PTR)data);	//-- by iknow... 2007.5.2 --// x64 Migration
	}
}

void CLibDlg::InitDetail()
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_DETAIL);
	POSITION pos = m_dataNaming.m_mapDetail.GetStartPosition();
	while (pos) {
		CString key, value;
		m_dataNaming.m_mapDetail.GetNextAssoc(pos, key, value);

		DWORD data = Str2DWORD(key);

		int nIndex = pCombo->AddString(value);
		pCombo->SetItemData(nIndex, (DWORD_PTR)data);	//-- by iknow... 2007.5.2 --// x64 Migration
	}
}

void CLibDlg::DWGSearch()
{
	UpdateData(TRUE);

	CString directory = m_strWorkPath;
	if (directory.IsEmpty()) return;
	if (directory.Right(1) != _T("\\")) directory += _T("\\");	
/*
	// old(before R10) style...
	CString prefix;
	switch (m_nView) {
	case 0: prefix = m_nDetail ? "2P-" : "1P-"; break;
	case 1: prefix = m_nDetail ? "2E-" : "1E-"; break;
	case 2: prefix = "3D-"; break;
	default : prefix.Empty();
	}
	directory += prefix + "*.dwg";
*//*
	// new(after R10) style...
	CString postfix;
	switch (m_nDetail) {
	case 0: postfix += _T("-S");	
	case 1: postfix += _T("-D");	
	default: postfix += _T("-T");	
	}
	switch (m_nView) {
	case 0: postfix += _T("-P");	
	case 1: postfix += _T("-E");	
	case 2: postfix += _T("-3");	
	default: postfix.Empty();
	}
	directory += _T("*") + postfix + _T(".dwg");	
*/
	if (m_nView == 0) directory += _T("*.dwg");	
	else {
		CString view, detail;
		CComboBox* pCombo1 = (CComboBox*)GetDlgItem(IDC_COMBO_VIEW);
		CComboBox* pCombo2 = (CComboBox*)GetDlgItem(IDC_COMBO_DETAIL);

		view = m_nView==-1 ? _T("*") : DWORD2Str(pCombo1->GetItemData(m_nView));	
		detail = m_nDetail==-1 ? _T("*") : DWORD2Str(pCombo2->GetItemData(m_nDetail));	

		directory += m_dataNaming.GetSearchName(view, detail, NULL, NULL, NULL);
		directory += _T(".dwg");	
	}

	CFileFind fd; //CFileFind 객체선언..
	CStringList DWGList;
	BOOL CheckPtr = fd.FindFile(directory);
	while (CheckPtr) {
		CheckPtr = fd.FindNextFile();
		DWGList.AddTail(fd.GetFilePath()); // 특정 directory에 있는 dwg파일 입력.
	}
//	ListSort(DWGList); //이름순으로 정렬한다.
	////////////////////////////////Image 처리/////////////////////////////////////
	POSITION POS = DWGList.GetHeadPosition();
	while (POS) {
		CString filename = DWGList.GetNext(POS);
		
		m_ImgListCtrl.Add(filename, GenName(filename));
	}
	m_ImgListCtrl.Sort();
	///////////////////////////////////////////////////////////////////////////////
}

BOOL CLibDlg::ParceTrailingZero(CString& strNumber)
{
	if (strNumber.Find(_T('.')) < 0) return TRUE;	
	CString buf = strNumber;

	while (buf[buf.GetLength()-1] == _T('0'))	
		buf = buf.Left(buf.GetLength()-1);
	if (buf[buf.GetLength()-1] == _T('.'))	
		buf = buf.Left(buf.GetLength()-1);

	strNumber = buf;
	return TRUE;
}

CString CLibDlg::GetTitleName(CString filename)
{
	TCHAR Drive[_MAX_DRIVE];	
	TCHAR Path[_MAX_PATH];	
	TCHAR Filename[_MAX_FNAME];	
	TCHAR Ext[_MAX_EXT];	
	_tsplitpath(filename, Drive, Path, Filename, Ext);	
	return Filename;
}

CString CLibDlg::GenName(CString FileName)
{
	CString tmp = GetTitleName(FileName);
	if (tmp.GetLength() < 3) return tmp;
	if (tmp.GetAt(2) != _T('-')) return tmp;	

//	tmp = tmp.Mid(2); // 이걸 하는 게 좋을까, 마는 게 좋을까?
	if (!m_nTitleMode) return tmp;

	TCHAR buf[8193] = {0};
	if (!GetBlockXRecord(FileName, buf)) return tmp;
	if (_tcslen(buf) < 1) return tmp;	

	CString class2(_T("")), width(_T("")), height(_T("")), diameter(_T(""));	
	TCHAR *token = _tcstok(buf, _T(";"));	
	while (token) {
		CString temp = token;

		if (temp.Find(_T("Class2"))==0) {	
			class2 = temp.Mid(temp.Find(_T("@"))+1);	
		} else if (temp.Find(_T("Width"))==0) {	
			width = temp.Mid(temp.Find(_T("@"))+1);	
			ParceTrailingZero(width);
		} else if (temp.Find(_T("Height"))==0) {	
			height = temp.Mid(temp.Find(_T("@"))+1);	
			ParceTrailingZero(height);
		} else if (temp.Find(_T("Diameter"))==0) {	
			diameter = temp.Mid(temp.Find(_T("@"))+1);	
			ParceTrailingZero(diameter);
		}

		token = _tcstok(NULL, _T(";"));	
	}

	CString result(_T(""));	
	if (!m_bFormDlg && !class2.IsEmpty()) result = class2;
	else result = tmp;

	result += _T(" -");	
	if (!width.IsEmpty()) result += _T(" W:") + width;	
	if (!height.IsEmpty()) result += _T(" H:") + height;	
	if (!diameter.IsEmpty()) result += _T(" Dia:") + diameter;	

	return result;
}
/*
LRESULT CLibDlg::OnTreeSelChanged(WPARAM wParam, LPARAM lParam)
{
	_SELPATH *sp = (_SELPATH *)wParam;

	if (sp->verify == 999) {
		m_ecPath.SetText(sp->path);
		m_strWorkPath = sp->path;

		m_ImgListCtrl.RemoveAll();
		DWGSearch();
	//	m_ImgListCtrl.Invalidate();
		m_ImgListCtrl.Draw();
		m_ImgListCtrl.Update();
	}

	return 0;
}
*/
void CLibDlg::OnSelchangedTreeDir(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	HTREEITEM hItem = pNMTreeView->itemNew.hItem;
	//CString temp = m_tcDirectory.GetFullPath(hItem);
	CString temp = m_tcDirectory.GetItemIDList(hItem).GetPath();
	//CString strType = temp.Right(4);

	static int nOldView, nOldDetail;
	UpdateData(TRUE);
	//if (strType.CompareNoCase("FORM")==0) {
	if (temp.Find(szFormFolder)>=0) {
		nOldView = m_nView; nOldDetail = m_nDetail;
		m_nView = 0; m_nDetail = -1;
		GetDlgItem(IDC_COMBO_VIEW)->EnableWindow(FALSE);
		GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(FALSE);
	//	m_bFormDlg = TRUE;
	} else {
		if (m_nDetail == -1) {
			m_nView = nOldView; m_nDetail = nOldDetail;
		}
		GetDlgItem(IDC_COMBO_VIEW)->EnableWindow(TRUE);
		GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(TRUE);
	//	m_bFormDlg = FALSE;
	}
/*	if (strType.CompareNoCase("WIND")==0
		|| strType.CompareNoCase("CORE")==0
		|| strType.CompareNoCase("DOOR")==0) {
	//	m_bIntoWall = TRUE;
		GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(TRUE);
	} else {
	//	m_bIntoWall = FALSE;
		GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(FALSE);
	}*/

	UpdateData(FALSE);

	OnCheckIntowall();

	m_ecPath.SetText(temp);
	m_strWorkPath = temp;

	m_ImgListCtrl.RemoveAll();
	DWGSearch();

//-- by iknow... 2003.09.02 --// 사용자의 리스트 갱신 시간단축 요구로 PostMessage 로 전환해봄.
	m_ImgListCtrl.PostMessage(WM_UPDATELIST_MSG);
//	m_ImgListCtrl.Draw();
//	m_ImgListCtrl.Update();
//	m_ImgListCtrl.Select(0);

	m_lcBlock.DeleteAllItems();

	*pResult = 0;
}

void CLibDlg::OnSelchangeComboView() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_nView == 0) GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(FALSE);
	else GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(TRUE);

	m_ImgListCtrl.RemoveAll();
	DWGSearch();
//	m_ImgListCtrl.Invalidate();
	m_ImgListCtrl.Draw();
	m_ImgListCtrl.Update();

	m_ImgListCtrl.Select(0);

	UpdateData(FALSE);
}

void CLibDlg::OnSelchangeComboDetail() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_ImgListCtrl.RemoveAll();
	DWGSearch();
//	m_ImgListCtrl.Invalidate();
	m_ImgListCtrl.Draw();
	m_ImgListCtrl.Update();

	m_ImgListCtrl.Select(0);

	UpdateData(FALSE);
}

void CLibDlg::OnSelchangeComboTitlemode() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nOldSel = m_ImgListCtrl.GetSelIndex();

	m_ImgListCtrl.RemoveAll();
	DWGSearch();
//	m_ImgListCtrl.Invalidate();
	m_ImgListCtrl.Draw();
	m_ImgListCtrl.Update();

	m_ImgListCtrl.Select(nOldSel);

	UpdateData(FALSE);
}

void CLibDlg::OnRadioListmode() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nOldSel = m_ImgListCtrl.GetSelIndex();

	int nHCount, nVCount;
	switch (m_nListMode) {
	case 0:
		nHCount = 2; nVCount = 2; break;
	case 1:
		nHCount = 3; nVCount = 3; break;
	case 2:
		nHCount = 4; nVCount = 4; break;
	default:
		nHCount = 2; nVCount = 2;
	}

	// A, B중 빠른 걸로 선택하도록...
	// A
	//m_ImgListCtrl.RemoveAll();
	//m_ImgListCtrl.ChangeSetting(nHCount, nVCount);
	//DWGSearch();
	// B
	m_ImgListCtrl.ChangeSetting(nHCount, nVCount);
	m_ImgListCtrl.SetScrollBarInfo();
	m_ImgListCtrl.m_startIndex = 0;

//	m_ImgListCtrl.Invalidate();
	m_ImgListCtrl.Draw();
	m_ImgListCtrl.Update();

	m_ImgListCtrl.Select(nOldSel);
	//m_ImgListCtrl.Select(0);

	UpdateData(FALSE);
}

void CLibDlg::OnSelchangeComboLayer() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int byLayer, byBlock;
	GetLayerColor(byLayer, byBlock);
	m_bcColor.SetBkColor(AcadRgb(byLayer));
	m_bcColor.SetWindowText(_T("ByLayer"));
	m_nColorIndex = 256;

	UpdateData(FALSE);
}

BOOL CLibDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	// TODO: Add your specialized code here and/or call the base class
	NMHDR *pHDR = (NMHDR *)lParam;

	BOOL status = CDialog::OnNotify(wParam, lParam, pResult);

	if (pHDR) {
		if (pHDR->hwndFrom == m_ImgListCtrl.m_hWnd && //if notify from image list ctrl
			pHDR->code == NM_CLICK) {
			m_nSelIndex = pHDR->idFrom;
			m_strSelFileName = m_ImgListCtrl.GetFileName(pHDR->idFrom);

			UpdateData(TRUE);
			if (!m_strSelFileName.IsEmpty()) {
				if (LoadFileInfo(m_strSelFileName))
					GetDlgItem(IDC_STATIC_NOREG)->ShowWindow(SW_HIDE);
				else GetDlgItem(IDC_STATIC_NOREG)->ShowWindow(SW_SHOW);

				// show blocks...
				//AcDbDatabase DB(false); // for R14
				AcDbDatabase DB(false, true); // for R15
				if (DB.readDwgFile(m_strSelFileName) == Acad::eOk)
					m_lcBlock.Init(&DB);

				{
					TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
					TCHAR title[_MAX_FNAME], ext[_MAX_EXT];	
					_tsplitpath(m_strSelFileName, drive, dir, title, ext);	

					if (m_dataNaming.CheckOpening(title)) {
					//	m_bIntoWall = TRUE;
						GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(TRUE);
					} else {
					//	m_bIntoWall = FALSE;
						GetDlgItem(IDC_CHECK_INTOWALL)->EnableWindow(FALSE);
					}

					CString code = m_dataNaming.GetLayerCode(title);
					if (code.GetLength()>0) {
						TCHAR buf[40] = {0};
						Check_Layer(m_dataNaming.GetLayerCode(title), buf);
						int index = m_cbLayer.FindString(-1, buf);
						if (index != CB_ERR) m_strLayer = buf;
					} else m_strLayer = _T("0");	

					SetColor();
				}

				m_strToName = GetTitleName(m_strSelFileName);
			}
			UpdateData(FALSE);
			OnCheckIntowall();
		}

		else if (pHDR->hwndFrom == m_ImgListCtrl.m_hWnd &&
			pHDR->code == NM_DBLCLK) {
			m_nSelIndex = pHDR->idFrom;
			m_strSelFileName = m_ImgListCtrl.GetFileName(pHDR->idFrom);
			m_strToName = GetTitleName(m_strSelFileName);

		//	AfxMessageBox("double click..");
			OnOK();
		}
	}

	return status;
//	return CDialog::OnNotify(wParam, lParam, pResult);
}

void CLibDlg::OnItemchangedListBlock(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	if (pNMListView->uChanged != LVIF_STATE) {
		*pResult = 0;
		return;
	}

	UINT uOld = pNMListView->uOldState;
	UINT uNew = pNMListView->uNewState;
	if (!((uNew^uOld)&LVIS_SELECTED)) {
		*pResult = 0;
		return;
	}

	UpdateData(TRUE);
	int nIndex = m_lcBlock.GetNextItem(-1, LVNI_SELECTED);
	if (nIndex >= 0) {
		m_strSelBlockName = m_lcBlock.GetBlockName(nIndex);
		//m_strToName = m_strSelBlockName + "@" + GetTitleName(m_strSelFileName);
		m_strToName = m_strSelBlockName;
	} else {
		m_strSelBlockName.Empty();
		m_strToName = GetTitleName(m_strSelFileName);
	}
	UpdateData(FALSE);

	*pResult = 0;
}

void CLibDlg::OnButtonColor() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int byLayer, byBlock;
	GetLayerColor(byLayer, byBlock);
/*
	CSelectColorDlg SCD(m_nColorIndex, TRUE, byLayer, byBlock);

	if (SCD.DoModal()!=IDOK) return;

//	m_bcColor.SetBkColor(SCD.GetColor());
	m_nColorIndex = SCD.GetColorIndex();
*/
	int color = m_nColorIndex;
	if (!acedSetColorDialog(color, true, byLayer)) return;
//	if (!ColorSelect((UINT&)color, TRUE, byLayer, byBlock)) return;
	m_nColorIndex = color;

	SetColor();

	UpdateData(FALSE);
}

void CLibDlg::OnCheckIntowall() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	//if (!GetDlgItem(IDC_CHECK_INTOWALL)->IsWindowEnabled()) {
	//	GetDlgItem(IDC_CHECK_DIRECT)->EnableWindow(TRUE);
	//	if(m_bDirect)
	//		GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(TRUE);

	//	GetDlgItem(IDC_CHECK_RELPOINT)->EnableWindow(TRUE);
	//	if(m_bRelPoint)
	//		GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(TRUE);

	//	return;
	//}

	if (m_bIntoWall) {
		GetDlgItem(IDC_CHECK_DIRECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(FALSE);

		GetDlgItem(IDC_CHECK_RELPOINT)->EnableWindow(FALSE);
		GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(FALSE);
	} else {
		GetDlgItem(IDC_CHECK_DIRECT)->EnableWindow(TRUE);
		if(m_bDirect)
			GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(TRUE);

		GetDlgItem(IDC_CHECK_RELPOINT)->EnableWindow(TRUE);
		if(m_bRelPoint)
			GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(TRUE);
	}
}

void CLibDlg::OnCheckSpec()
{
	UpdateData(TRUE);
	
	GetDlgItem(IDC_EDIT_SPECX)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_SPECY)->EnableWindow(FALSE);
	if(m_bSpec)
	{
		GetDlgItem(IDC_EDIT_SPECX)->EnableWindow(TRUE);
		GetDlgItem(IDC_EDIT_SPECY)->EnableWindow(TRUE);
	}
}

void CLibDlg::OnCheckDirect()
{
	UpdateData(TRUE);

	GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(FALSE);
	if(m_bDirect)
	{
		GetDlgItem(IDC_EDIT_ANGLE)->EnableWindow(TRUE);
	}
}

void CLibDlg::OnCheckRelpoint()
{
	UpdateData(TRUE);

	GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(FALSE);
	if(m_bRelPoint)
	{
		GetDlgItem(IDC_EDIT_RELPOINT)->EnableWindow(TRUE);
	}
}

void CLibDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);

	if (m_strSelFileName.IsEmpty()) {
		AfxMessageBox(_T("심볼을 선택하시기 바랍니다."), MB_ICONSTOP);	
		return;
	}
	if (m_strToName.IsEmpty()) {
		AfxMessageBox(_T("삽입후 블록명을 명기하여 주십시요."), MB_ICONSTOP);	
		return;
	}

	// 내부 block이 선택되었을 경우...
//	m_strSelBlockName.Empty();
//	int nIndex = m_lcBlock.GetNextItem(-1, LVNI_SELECTED);
//	while (nIndex >= 0) {
//		m_strSelBlockName = m_lcBlock.GetBlockName(nIndex);
//		nIndex = m_lcBlock.GetNextItem(nIndex, LVNI_SELECTED);
//	}
	
	SetConfigData(); // save control value.

	// 벽내 삽입이 선택되었을 경우...
	if (m_bIntoWall) { // "Opening"이 "Width"보다 우선해서 선택된다.
	/*	CString strType = m_strWorkPath.Right(4);
		if (strType.CompareNoCase("WIND")!=0
		&& strType.CompareNoCase("CORE")!=0
		&& strType.CompareNoCase("DOOR")!=0) {
			m_bIntoWall = FALSE;
			UpdateData(FALSE);
		}*/
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
		TCHAR title[_MAX_FNAME], ext[_MAX_EXT];	
		_tsplitpath(m_strSelFileName, drive, dir, title, ext);	
		if (!m_dataNaming.CheckOpening(title)) {
			m_bIntoWall = FALSE;
			UpdateData(FALSE);
		}

		PutWallOpenData();
	}

	CDialog::OnOK();
}

BOOL CLibDlg::LoadFileInfo(CString FileName)
{
	if (m_lcXRecord.GetItemCount() > 0) m_lcXRecord.DeleteAllItems();

	TCHAR buf[8193] = {0};
	if (!GetBlockXRecord(FileName, buf)) return FALSE;
//	if (strlen(buf) < 1) return FALSE;

	int i=0;
	TCHAR *token = _tcstok(buf, _T(";"));	
	while (token) {
		CString temp = token;

		int pos = temp.Find(_T("@"));	
		if (pos < 0) m_lcXRecord.InsertItem(i, temp);
		else {
			m_lcXRecord.InsertItem(i, temp.Left(pos));
			m_lcXRecord.SetItemText(i, 1, temp.Right(temp.GetLength()-pos-1));
		}
		
		if(temp.Left(pos) == _T("Width")){
			m_dSpecX = _tstof(temp.Right(temp.GetLength()-pos-1));
		}else if(temp.Left(pos) == _T("Height")){
			m_dSpecY = _tstof(temp.Right(temp.GetLength()-pos-1));
		}

		token = _tcstok(NULL, _T(";"));	
		i++;
	}

	TCHAR buf2[8193] = {0};
	if (!GetBlockAttDef(FileName, buf2)) return TRUE;
	if (_tcslen(buf2) < 1) return TRUE;	

	m_lcXRecord.InsertItem(i++, _T("속성 정의"));	

	TCHAR *tok = _tcstok(buf2, _T(";"));	
	while (tok) {
		CString temp = tok;
		
		m_lcXRecord.InsertItem(i, _T("    -"));	
		int pos = temp.Find(_T("@"));	
		if (pos < 0) m_lcXRecord.SetItemText(i, 1, temp);
		else m_lcXRecord.SetItemText(i, 1, temp.Left(pos));

		tok = _tcstok(NULL, _T(";"));	
		i++;
	}

	return TRUE;
}

void CLibDlg::GetLayerColor(int & byLayer, int & byBlock)
{
//	UpdateData(true);
	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) {
		LAYERLIST *LL = g_LayerList.GetNext(POS);
		if (!m_strLayer.CompareNoCase(LL->Name)) {
			byLayer = LL->ByLayer;
			byBlock = LL->ByBlock;
			break;
		}
	}
}

void CLibDlg::SetColor()
{
	int byLayer, byBlock;
	GetLayerColor(byLayer, byBlock);
	m_bcColor.SetWindowText(AcadColorText(m_nColorIndex, TRUE));
	if (m_nColorIndex == 256) m_bcColor.SetBkColor(AcadRgb(byLayer));
	else m_bcColor.SetBkColor(AcadRgb(m_nColorIndex));
}

BOOL CLibDlg::PutWallOpenData()
{
/*	CString strType = m_strWorkPath.Right(4);
	if (strType.CompareNoCase("WIND")==0)
		m_WallOpenData.eType = WALLOPENDATA::OTWINDOW;
	else if (strType.CompareNoCase("CORE")==0)
		m_WallOpenData.eType = WALLOPENDATA::OTELEVATOR;
	else if (strType.CompareNoCase("DOOR")==0)
		m_WallOpenData.eType = WALLOPENDATA::OTDOOR;
	else {
		m_WallOpenData.eType = WALLOPENDATA::OTNONE;
		return FALSE;
	}*/
	{
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
		TCHAR title[_MAX_FNAME], ext[_MAX_EXT];	
		_tsplitpath(m_strSelFileName, drive, dir, title, ext);	

		switch (m_dataNaming.CheckOpening(title)) {
		case 1:
			m_WallOpenData.eType = WALLOPENDATA::OTDOOR;
			break;
		case 2:
			m_WallOpenData.eType = WALLOPENDATA::OTWINDOW;
			break;
		case 3:
			m_WallOpenData.eType = WALLOPENDATA::OTELEVATOR;
			break;
		case 0:
		default:
			m_WallOpenData.eType = WALLOPENDATA::OTNONE;
			return FALSE;
		}
	}

	LVFINDINFO info;
	info.flags = LVFI_STRING;
	info.psz = _T("Width");	

	int nIndex = m_lcXRecord.FindItem(&info);
	if (nIndex >= 0)
		m_WallOpenData.dWidth = _tstof(m_lcXRecord.GetItemText(nIndex, 1));
	else 
		m_WallOpenData.dWidth = 0;

	info.psz = _T("Opening");	

	nIndex = m_lcXRecord.FindItem(&info);
	if (nIndex >= 0)
		m_WallOpenData.dOpening = _tstof(m_lcXRecord.GetItemText(nIndex, 1));
	else
		m_WallOpenData.dOpening = 0;
/*
	CString temp = m_ImgListCtrl.GetTitleName(m_ImgListCtrl.m_selectIndex);
	if (temp.Find(" ") == -1)
		strcpy(m_WallOpenData.szClass, temp);
	else
		strcpy(m_WallOpenData.szClass, temp.Left(temp.Find(" ")));
*/
	info.psz = _T("Class2");	

	nIndex = m_lcXRecord.FindItem(&info);
	if (nIndex >= 0)
		_tcscpy(m_WallOpenData.szClass, m_lcXRecord.GetItemText(nIndex, 1));	
	else m_WallOpenData.szClass[0] = _T('\0');	

	return TRUE;
}

BOOL CLibDlg::GetConfigData()
{
	CpCoVariable varClass(_T("CpLibMgr\\ComboClass"), false);	
	if (varClass.Type()) m_nView = (int)varClass;
	CpCoVariable varDetail(_T("CpLibMgr\\ComboDetail"), false);	
	if (varDetail.Type()) m_nDetail = (int)varDetail;
	CpCoVariable varIntoWall(_T("CpLibMgr\\CheckIntoWall"), false);	
	if (varIntoWall.Type()) m_bIntoWall = (int)varIntoWall;
	CpCoVariable varDirect(_T("CpLibMgr\\CheckDirect"), false);	
	if (varDirect.Type()) m_bDirect = (int)varDirect;
	CpCoVariable varAngle(_T("CpLibMgr\\Angle"), false);	
	if (varAngle.Type()) m_dAngle = (double)varAngle;
	CpCoVariable varRelPoint(_T("CpLibMgr\\RelPoint"), false);	
	if (varRelPoint.Type() && _tcslen(varRelPoint) > 0) {	
		m_bRelPoint = TRUE;
		m_strRelPoint = (const TCHAR*)varRelPoint;	
	}

	//CpCoVariable varTitleMode("Block&Library\\LibMgrTitleMode");
	CpCoVariable varTitleMode(_T("CpLibMgr\\TitleMode"), false);	
	if (varTitleMode.Type()) m_nTitleMode = (int)varTitleMode;

	CpCoVariable varListMode(_T("CpLibMgr\\ListMode"), false);	
	if (varListMode.Type()) m_nListMode = (int)varListMode;

	if (!m_strCode.IsEmpty()) {
		CpCoVariable varLibPath(_T("Block&Library\\LibPath"));	
		if (varLibPath.Type()) m_strWorkPath = (const TCHAR*)varLibPath;	
		if (m_strWorkPath.Right(1) != _T("\\")) m_strWorkPath += _T("\\");	

		if (m_strCode.CompareNoCase(_T("(none)"))!=0)	
			m_strWorkPath += m_dataNaming.TranslateCode(m_strCode);
	}

	if (m_bFormDlg) {
		CpCoVariable varLibPath(_T("Block&Library\\LibPath"));	
		if (varLibPath.Type()) m_strWorkPath = (const TCHAR*)varLibPath;	

		m_strWorkPath = m_dataNaming.GenSubPath(m_strWorkPath, _T("M"), _T("S"), _T("dr"), _T("fm"));	
	}

	{
		CpCoVariable vaScaleBatch(_T("Block&Library\\ScaleBatch"));
		if (vaScaleBatch.Type())
		{
			int nScaleBatch = (int)vaScaleBatch;
			if (nScaleBatch == 0)
			{
				m_bScaleBatch = false;
				m_bRatioBatch = false;
			}
			else if (nScaleBatch == 1)
			{
				m_bScaleBatch = true;
				m_bRatioBatch = false;
			}
			else if (nScaleBatch == 2)
			{
				m_bScaleBatch = false;
				m_bRatioBatch = true;
			}
		}
	}

	UpdateData(FALSE);
	return TRUE;
}

BOOL CLibDlg::SetConfigData()
{
	UpdateData(TRUE);

	CpCoVariable varClass(_T("CpLibMgr\\ComboClass"), false);	
	varClass = m_nView;
	CpCoVariable varDetail(_T("CpLibMgr\\ComboDetail"), false);	
	varDetail = m_nDetail;
	CpCoVariable varIntoWall(_T("CpLibMgr\\CheckIntoWall"), false);	
	varIntoWall = (int)m_bIntoWall;
	CpCoVariable varDirect(_T("CpLibMgr\\CheckDirect"), false);	
	varDirect = (int)m_bDirect;
	CpCoVariable varAngle(_T("CpLibMgr\\Angle"), false);	
	varAngle = m_dAngle;
	CpCoVariable varRelPoint(_T("CpLibMgr\\RelPoint"), false);	
	if (m_bRelPoint) varRelPoint = (LPCTSTR)m_strRelPoint;
	else varRelPoint = _T("");	

	//CpCoVariable varTitleMode("Block&Library\\LibMgrTitleMode");
	CpCoVariable varTitleMode(_T("CpLibMgr\\TitleMode"), false);	
	varTitleMode = (int)m_nTitleMode;

	CpCoVariable varListMode(_T("CpLibMgr\\ListMode"), false);	
	varListMode = (int)m_nListMode;


	{
		CpCoVariable vaScaleBatch(_T("Block&Library\\ScaleBatch"), false);
		if (m_bScaleBatch)
		{
			vaScaleBatch = 1;
		}
		else if (m_bRatioBatch)
		{
			vaScaleBatch = 2;
		}
		else
		{
			vaScaleBatch = 0;
		}
	}


	return TRUE;
}


void CLibDlg::OnBnClickedCheckRatioBatch()
{
	if (((CButton*)GetDlgItem(IDC_CHECK_RATIO_BATCH))->GetCheck() == BST_CHECKED)
	{
		((CButton*)GetDlgItem(IDC_EDIT_SCALEX))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_EDIT_SCALEY))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_CHECK_SCALE_BATCH))->SetCheck(BST_UNCHECKED);
		m_bRatioBatch = true;
		m_bScaleBatch = false;
	}
	else
	{
		((CButton*)GetDlgItem(IDC_EDIT_SCALEX))->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_EDIT_SCALEY))->EnableWindow(TRUE);
		m_bRatioBatch = false;
	}
}


void CLibDlg::OnBnClickedCheckScaleBatch()
{
	if (((CButton*)GetDlgItem(IDC_CHECK_SCALE_BATCH))->GetCheck() == BST_CHECKED)
	{
		((CButton*)GetDlgItem(IDC_EDIT_SCALEX))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_EDIT_SCALEY))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_CHECK_RATIO_BATCH))->SetCheck(BST_UNCHECKED);
		m_bScaleBatch = true;
		m_bRatioBatch = false;
	}
	else
	{
		((CButton*)GetDlgItem(IDC_EDIT_SCALEX))->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_EDIT_SCALEY))->EnableWindow(TRUE);
		m_bScaleBatch = false;
	}	
}
