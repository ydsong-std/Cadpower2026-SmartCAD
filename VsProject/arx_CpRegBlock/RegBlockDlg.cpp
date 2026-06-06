// RegBlockDlg.cpp : implementation file
//

#include "stdafx.h"
#include "stdarx.h"
#include "Resource.h"
#include "RegBlockDlg.h"
#include <io.h>
#include <direct.h>
//#include "XDataFunc.h"
#include "XRecFunc.h"
#include "UtilFunc.h"
//#include "postToDb.h"		



/////////////////////////////////////////////////////////////////////////////
// CRegBlockDlg dialog

const TCHAR CRegBlockDlg::m_szRegApp[] = _T("CP_BLOCK_XRECORD"); 
const TCHAR CRegBlockDlg::m_szXRecKey[] = _T("CpBlockData"); 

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

CRegBlockDlg::CRegBlockDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRegBlockDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRegBlockDlg)
	m_bSelHeight = FALSE;
	m_strAttJustify = _T("");
	m_dAttRotate = 0.0;
	m_dAttSize = 0.0;
	m_strBasePt = _T("");
	m_dDiameter = 0.0;
	m_dHeight = 0.0;
	m_strName = _T("");
	m_dWidth = 0.0;
	m_nSelWD = 0;
	//}}AFX_DATA_INIT

	m_strINIPath = _T("");
	m_bShowAtt = TRUE;
}

CRegBlockDlg::~CRegBlockDlg()
{
	int nCount = m_lcAttribute.GetItemCount();
	for (int i=0; i<nCount; i++)
		delete (ATTDATA*)m_lcAttribute.GetItemData(i);
}

void CRegBlockDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRegBlockDlg)
	DDX_Control(pDX, IDC_COMBO_DETAIL, m_cbDetail);
	DDX_Control(pDX, IDC_COMBO_VIEW, m_cbView);
	DDX_Control(pDX, IDC_LIST_XRECORD, m_lcXRecord);
	DDX_Control(pDX, IDC_LIST_ATTRIBUTE, m_lcAttribute);
	DDX_Control(pDX, IDC_COMBO_ATTSTYLE, m_cbAttStyle);
	DDX_Control(pDX, IDC_COMBO_CLASS2, m_cbClass2);
	DDX_Control(pDX, IDC_COMBO_CLASS1, m_cbClass1);
	DDX_Check(pDX, IDC_CHECK_HEIGHT, m_bSelHeight);
	DDX_CBString(pDX, IDC_COMBO_ATTJUSTIFY, m_strAttJustify);
	DDX_Text(pDX, IDC_EDIT_ATTROTATE, m_dAttRotate);
	DDX_Text(pDX, IDC_EDIT_ATTSIZE, m_dAttSize);
	DDX_Text(pDX, IDC_EDIT_BASEPT, m_strBasePt);
	DDX_Text(pDX, IDC_EDIT_DIAMETER, m_dDiameter);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_dHeight);
	DDX_Text(pDX, IDC_EDIT_NAME, m_strName);
	DDX_Text(pDX, IDC_EDIT_WIDTH, m_dWidth);
	DDX_Radio(pDX, IDC_RADIO_WIDTH, m_nSelWD);
	//}}AFX_DATA_MAP
}

#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE        (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
#endif

#ifndef WM_DMGR_BECAMECURRENT
#define WM_DMGR_BECAMECURRENT (WM_ACAD_MFC_BASE + 102)
#endif

BEGIN_MESSAGE_MAP(CRegBlockDlg, CDialog)
	//{{AFX_MSG_MAP(CRegBlockDlg)
	ON_BN_CLICKED(IDC_BUTTON_BROWSE, OnButtonBrowse)
	ON_CBN_SELCHANGE(IDC_COMBO_CLASS1, OnSelchangeComboClass1)
	ON_BN_CLICKED(IDC_RADIO_DIAMETER, OnRadioDiameter)
	ON_BN_CLICKED(IDC_RADIO_WIDTH, OnRadioWidth)
	ON_BN_CLICKED(IDC_CHECK_HEIGHT, OnCheckHeight)
	ON_BN_CLICKED(IDC_BUTTON_PICK, OnButtonPick)
	ON_BN_CLICKED(IDC_BUTTON_PICKBASE, OnButtonPickbase)
	ON_BN_CLICKED(IDC_BUTTON_ADD1, OnButtonAdd1)
	ON_BN_CLICKED(IDC_BUTTON_DEL1, OnButtonDel1)
	ON_BN_CLICKED(IDC_BUTTON_ADD2, OnButtonAdd2)
	ON_BN_CLICKED(IDC_BUTTON_DEL2, OnButtonDel2)
	ON_BN_CLICKED(IDC_BUTTON_REFRESH, OnButtonRefresh)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST_ATTRIBUTE, OnEndlabeleditListAttribute)
	ON_NOTIFY(LVN_ENDLABELEDIT, IDC_LIST_XRECORD, OnEndlabeleditListXrecord)
	ON_BN_CLICKED(IDC_BUTTON_INSERT, OnButtonInsert)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_ATTRIBUTE, OnItemchangedListAttribute)
	ON_BN_CLICKED(IDC_BUTTON_MODIFY, OnButtonModify)
	ON_CBN_SELCHANGE(IDC_COMBO_VIEW, OnSelchangeComboView)
	ON_CBN_SELCHANGE(IDC_COMBO_CLASS2, OnSelchangeComboClass2)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_COMBOSTYLE_SELCHANGE, OnStyleSelChanged)
	ON_MESSAGE(WM_DMGR_BECAMECURRENT, OnDocBecameCurrent)
	ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRegBlockDlg message handlers


BOOL CRegBlockDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_dataNaming.SetINIFile(m_strINIPath);
	m_dataNaming.ReadData();

	m_scPath.SetInfo(IDC_STATIC_PATH, this, TRUE);
	m_scPath.SetBkColor(::GetSysColor(COLOR_BTNFACE));
	m_scPath.SetTextColor(::GetSysColor(COLOR_BTNTEXT));

	InitView();
	InitDetail();
	InitClass1();
	InitClass2();

	CRect rect;
	m_lcXRecord.SetFullRowSel(TRUE);

	m_lcXRecord.GetClientRect(&rect);
	m_lcXRecord.InsertColumn(0, _T("항목"), LVCFMT_CENTER, 80); 
	m_lcXRecord.InsertColumn(1, _T("자료값"), LVCFMT_CENTER, rect.Width()-80); 

	m_lcAttribute.SetFullRowSel(TRUE);

	m_lcAttribute.GetClientRect(&rect);
	m_lcAttribute.InsertColumn(0, _T("속성"), LVCFMT_CENTER, 120); 
	m_lcAttribute.InsertColumn(1, _T("예약값 (빈값 허용)"), LVCFMT_CENTER, rect.Width()-150); 
	m_lcAttribute.InsertColumn(2, _T("Ins"), LVCFMT_CENTER, 30); 

	GetWindowRect(&m_rectDlg);

	TCHAR name[64], path[_MAX_PATH]; 
	GetSysVar(_T("DWGNAME"), name); 
	GetSysVar(_T("DWGPREFIX"), path); 
	_tcscat(path, name); 
	m_scPath.SetText(path);
	m_strOpenPath = path;

	TCHAR *pos = _tcsrchr(name, _T('.')); 
	if (pos) *pos = _T('\0'); 
	m_strName = name;

	GetFromFileName(name);
	InitDialog();

	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CRegBlockDlg::InitDialog()
{
	UpdateData(TRUE);

	m_nSelWD = 0;
	GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_DIAMETER)->EnableWindow(FALSE);
	m_bSelHeight = FALSE;
	GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(FALSE); 

	//CString temp;
	//m_cbClass1.GetLBText(m_cbClass1.GetCurSel(), temp);
	//ChangeWindowSize(temp.CompareNoCase("FORM") == 0);
	int index = m_cbClass2.GetCurSel();
	if (index != -1) {
		DWORD dataClass2 = m_cbClass2.GetItemData(index);
		CString keyClass2 = DWORD2Str(dataClass2);
		ChangeWindowSize(keyClass2.CompareNoCase(_T("fm")) == 0); 
	} else ChangeWindowSize(FALSE);

//	AcDbDatabase *pDB = acdbCurDwg(); // for R14
	AcDbDatabase *pDB = acDocManager->curDocument()->database(); // for R15
	m_ptBase = pDB->insbase();
	m_strBasePt.Format(_T("%.2f, %.2f, %.2f"), m_ptBase.x, m_ptBase.y, m_ptBase.z); 

	GetXRecord();
	if (m_bShowAtt) GetAttribute();
}

BOOL CRegBlockDlg::ChangeWindowSize(BOOL bShowAtt)
{	
//	GetDlgItem(IDC_COMBO_VIEW)->EnableWindow(!bShowAtt);
//	GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(!bShowAtt);
//	m_cbClass2.EnableWindow(!bShowAtt);

	if (m_bShowAtt ^ bShowAtt) m_bShowAtt = bShowAtt;
	else return FALSE;

	CRect rectDlg, rectCtrl;
	GetWindowRect(&rectDlg);
	GetDlgItem(IDC_STATIC_SEPAR)->GetWindowRect(rectCtrl);

	if (rectDlg.bottom == rectCtrl.top)
		rectDlg.bottom = rectDlg.top + m_rectDlg.Height();
	else rectDlg.bottom = rectCtrl.top;

	MoveWindow(&rectDlg);

	GetDlgItem(IDC_STATIC_ATTTITLE)->ShowWindow(bShowAtt ? SW_SHOW : SW_HIDE);

	return TRUE;
}

void CRegBlockDlg::InitView()
{
	POSITION pos = m_dataNaming.m_mapView.GetStartPosition();
	while (pos) {
		CString key, value;
		m_dataNaming.m_mapView.GetNextAssoc(pos, key, value);

		DWORD data = Str2DWORD(key);

		int nIndex = m_cbView.AddString(value);
		m_cbView.SetItemData(nIndex, (DWORD_PTR)data);	//-- by iknow... 2007.5.2 --// x64 Migration
	}
}

void CRegBlockDlg::InitDetail()
{
	POSITION pos = m_dataNaming.m_mapDetail.GetStartPosition();
	while (pos) {
		CString key, value;
		m_dataNaming.m_mapDetail.GetNextAssoc(pos, key, value);

		DWORD data = Str2DWORD(key);

		int nIndex = m_cbDetail.AddString(value);
		m_cbDetail.SetItemData(nIndex, (DWORD_PTR)data);	//-- by iknow... 2007.5.2 --// x64 Migration
	}
}

void CRegBlockDlg::InitClass1()
{
/*
	CString path = m_strINIPath;
	int nCount = ::GetPrivateProfileInt("Library Folder Data", "count", 0, path);
	if (nCount < 1) return;
	CString strKey;
	char buf[32];
	for (int i=0; i<nCount; i++) {
		strKey.Format("data%d", i+1);
		::GetPrivateProfileString("Library Folder Data", strKey, "none", buf, 32, path);
		if (stricmp(buf, "none") != 0) m_cbClass1.AddString(buf);
	}

	int nLatest = ::GetPrivateProfileInt("Library Folder Data", "latest", 1, path);
	m_cbClass1.SetCurSel(nLatest-1);
*/
	POSITION pos = m_dataNaming.m_mapClass1.GetStartPosition();
	while (pos) {
		CString key, value;
		m_dataNaming.m_mapClass1.GetNextAssoc(pos, key, value);

		DWORD data = Str2DWORD(key);

		int nIndex = m_cbClass1.AddString(value);
		m_cbClass1.SetItemData(nIndex, (DWORD_PTR)data);	//-- by iknow... 2007.5.2 --// x64 Migration
	}
}

void CRegBlockDlg::InitClass2()
{
/*
	CString temp;
	m_cbClass1.GetLBText(m_cbClass1.GetCurSel(), temp);
	CString path = m_strINIPath;
	CString strKey;
	char buf[32];
	for (int i=0; i<10; i++) {
		strKey.Format("data%d", i+1);
		::GetPrivateProfileString(temp, strKey, "none", buf, 32, path);
		if (stricmp(buf, "none") != 0) {
			int nIndex = m_cbClass2.AddString(buf);
		}
	}
*/
	int index = m_cbClass1.GetCurSel();
	if (index == -1) return;
	DWORD dataClass1 = m_cbClass1.GetItemData(index);
	CString keyClass1 = DWORD2Str(dataClass1);

	POSITION pos = m_dataNaming.m_mapClass2.GetStartPosition();
	while (pos) {
		CString key, value;
		m_dataNaming.m_mapClass2.GetNextAssoc(pos, key, value);

		//if (key.Find(keyClass1) == -1) continue;
		//else key = key.Mid(3);
		if (key.Find(keyClass1) == 0) key = key.Mid(3);
		else continue;

		DWORD data = Str2DWORD(key);

		int nIndex = m_cbClass2.AddString(value);
		m_cbClass2.SetItemData(nIndex, (DWORD_PTR)data);	//-- by iknow... 2007.5.2 --// x64 Migration
	}
}

BOOL CRegBlockDlg::GetFromFileName(CString strFileName)
{
/*
	m_nDetail = -1;
	m_nView = -1;
	UpdateData(FALSE);
*//*
	// old(before R10) style...
	if (strFileName.GetLength() < 3) return FALSE;
	if (strFileName.GetAt(2) != _T('-')) return FALSE; 

	if (strFileName.GetAt(0) == _T('1')) m_nDetail = 0;  
	else if (strFileName.GetAt(0) == _T('2')) m_nDetail = 1;  
	else if (strFileName.GetAt(0) == _T('3')) m_nView = 2;  
	else return FALSE;

	if (strFileName.GetAt(1) == _T('P') || strFileName.GetAt(1) == _T('p')) m_nView = 0;   
	else if (strFileName.GetAt(1) == _T('E') || strFileName.GetAt(1) == _T('e')) m_nView = 1;   
	else if (strFileName.GetAt(1) == _T('D') || strFileName.GetAt(1) == _T('d')) m_nDetail = -1;   
	else return FALSE;

	if (strFileName.GetAt(0) == _T('3')) { m_nDetail = -1; m_nView = 2; }	
*//*
	// new(after R10) style...
	if (strFileName.GetLength() < 5) return FALSE;
	if (strFileName.GetAt(strFileName.GetLength()-2) != _T('-') ||   
		strFileName.GetAt(strFileName.GetLength()-4) != _T('-')) return FALSE;   

	switch (strFileName.GetAt(strFileName.GetLength()-1)) {
	case _T('P'): case _T('p'): m_nView = 0; break;   
	case _T('E'): case _T('e'): m_nView = 1; break;   
	case _T('3'): m_nView = 2; break;  
	default: return FALSE;
	}

	switch (strFileName.GetAt(strFileName.GetLength()-3)) {
	case _T('S'): case _T('s'): m_nDetail = 0; break;  
	case _T('D'): case _T('d'): m_nDetail = 1; break;   
	case _T('T'): case _T('t'): m_nDetail = -1; break;   
	default: return FALSE;
	}

	UpdateData(FALSE);

	GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(m_nView == 2 ? FALSE : TRUE);
*/
	m_cbView.SetCurSel(-1);
	m_cbDetail.SetCurSel(-1);

	CString view, detail, class1, class2, _tmain;  
	if (!m_dataNaming.GetFromFileName(strFileName, view, detail, class1, class2, _tmain))  
		return FALSE;

	int i=0;
	DWORD data;
	data = Str2DWORD(view);
	for (i=0; i<m_cbView.GetCount(); i++)
		if (m_cbView.GetItemData(i) == data) {
			m_cbView.SetCurSel(i);
			break;
		}

	data = Str2DWORD(detail);
	for (i=0; i<m_cbDetail.GetCount(); i++)
		if (m_cbDetail.GetItemData(i) == data) {
			m_cbDetail.SetCurSel(i);
			break;
		}

	data = Str2DWORD(class1);
	for (i=0; i<m_cbClass1.GetCount(); i++)
		if (m_cbClass1.GetItemData(i) == data) {
			m_cbClass1.SetCurSel(i);
			break;
		}

	m_cbClass2.ResetContent();
	InitClass2();

	data = Str2DWORD(class2);
	for (i=0; i<m_cbClass2.GetCount(); i++)
		if (m_cbClass2.GetItemData(i) == data) {
			m_cbClass2.SetCurSel(i);
			break;
		}

	m_strName = _tmain;  

	UpdateData(FALSE);

	return TRUE;
}

void CRegBlockDlg::GetXRecord()
{
//	m_strName = _T("");
	m_cbClass1.SetCurSel(-1);
	m_cbClass2.SetCurSel(-1);
	m_dWidth = 0.0; m_dDiameter = 0.0; m_dHeight = 0.0;

	CString strRegApp = m_szRegApp;
	CString strXRecKey = m_szXRecKey;
	CString buf;
	struct resbuf *pRb, *pTemp;
	if (!GetXRec(strRegApp, &pRb)) return;

	pTemp = pRb;
	int i = 0;
	bool bIsFirst = true;
	do {
		if (pTemp->restype == AcDb::kDxfText)
			buf = pTemp->resval.rstring;
		else break;

		if (bIsFirst) {
			bIsFirst = false;
			if (buf.CompareNoCase(strXRecKey)==0) continue;
			else break;
		}

		if (buf.Find(_T("Name")) == 0) {  
			m_strName = buf.Mid(buf.Find(_T("@"))+1);  
			continue;
		}
		if (buf.Find(_T("Class1")) == 0) {  
			m_cbClass1.SelectString(-1, buf.Mid(buf.Find(_T("@"))+1));  
			m_cbClass2.ResetContent();
			InitClass2();
			continue;
		}
		if (buf.Find(_T("Class2")) == 0) {  
			m_cbClass2.SelectString(-1, buf.Mid(buf.Find(_T("@"))+1));  
			continue;
		}
		if (buf.Find(_T("Width")) == 0) {  
			m_nSelWD = 0;
			GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDIT_DIAMETER)->EnableWindow(FALSE);
			m_dWidth = _tstof(buf.Mid(buf.Find(_T("@"))+1));
			continue;
		}
		if (buf.Find(_T("Height")) == 0) { 
			m_bSelHeight = TRUE;
			GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(TRUE);
			m_dHeight = _tstof(buf.Mid(buf.Find(_T("@"))+1));
			continue;
		}
		if (buf.Find(_T("Diameter")) == 0) { 
			m_nSelWD = 1;
			GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDIT_DIAMETER)->EnableWindow(TRUE);
			m_dDiameter = _tstof(buf.Mid(buf.Find(_T("@"))+1));
			continue;
		}

		int pos = buf.Find(_T("@")); 
		m_lcXRecord.InsertItem(i, buf.Left(pos));
		m_lcXRecord.SetItemText(i, 1, buf.Mid(pos+1));
		i++;
	} while (pTemp = pTemp->rbnext);

	ads_relrb(pRb);
}

void CRegBlockDlg::GetAttribute()
{
	m_cbAttStyle.ResetContent();
	m_cbAttStyle.Init();
	m_strAttJustify = _T("Left"); 

	Acad::ErrorStatus es;
	//AcDbDatabase *pDB = acdbCurDwg(); // for R14
	AcDbDatabase *pDB = acDocManager->curDocument()->database(); // for R15

	AcDbBlockTable *pTable;
	es = pDB->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbBlockTableRecord *pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForRead);
	pTable->close();
	if (es != Acad::eOk) return;

	AcDbBlockTableRecordIterator *pIter;
	es = pRecord->newIterator(pIter);
	if (es != Acad::eOk) {
		delete pIter;
		pRecord->close();
	}

	int i=0;
	for (pIter->start(); !pIter->done(); pIter->step()) {
		AcDbEntity *pEnt;
		es = pIter->getEntity(pEnt, AcDb::kForRead);
		if (es != Acad::eOk) break;
		if (pEnt->isKindOf(AcDbAttributeDefinition::desc())) {
			AcDbAttributeDefinition *pAttDef = AcDbAttributeDefinition::cast(pEnt);
			if (!pAttDef->isInvisible() && !pAttDef->isConstant()) {
				TCHAR *buf; 
				buf = pAttDef->tag(); m_lcAttribute.InsertItem(i, buf); free(buf);
				buf = pAttDef->textString(); m_lcAttribute.SetItemText(i, 1, buf); free(buf);

				ATTDATA *pData = new ATTDATA;
				pData->idStyle = pAttDef->textStyle();
				pData->eHorzMode = pAttDef->horizontalMode();
				pData->eVertMode = pAttDef->verticalMode();
				pData->dSize = pAttDef->height();
				pData->dRotate = pAttDef->rotation();
				pData->idAtt = pAttDef->objectId();
				m_lcAttribute.SetItemData(i, (DWORD_PTR)pData);	//-- by iknow... 2007.5.2 --// x64 Migration

				m_lcAttribute.SetItemText(i, 2, _T("Y"));
			}
			i++;
		}
		pEnt->close();
	}

	delete pIter;
	pRecord->close();
}

void CRegBlockDlg::OnButtonBrowse() 
{
	// TODO: Add your control notification handler code here
	struct resbuf rb;
	if (ads_getfiled(_T("등록할 블록 파일 선택"), m_strOpenPath, _T("dwg;dxf"), 0, &rb) != RTNORM) 
		return;
	CString dwgPath = rb.resval.rstring;
	free(rb.resval.rstring);

//	if (acedSyncFileOpen(dwgPath) != Acad::eOk) { // for R14
	if (acDocManager->appContextOpenDocument(dwgPath) != Acad::eOk) { // for R15
		ads_alert(_T("\nError opening DWG!!"));  
		return; 
	}

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
/*
	m_lcXRecord.DeleteAllItems();
	if (m_bShowAtt) m_lcAttribute.DeleteAllItems();

	m_strOpenPath = dwgPath;

	char drive[_MAX_DRIVE], dir[_MAX_DIR];
	char title[_MAX_FNAME], ext[_MAX_EXT];
	_splitpath(dwgPath, drive, dir, title, ext);

	m_strName = title;
	m_scPath.SetText(dwgPath);

	UpdateData(FALSE); // 이거 막지 마라...

	GetFromFileName(title);
	InitDialog();

	UpdateData(FALSE);*/ // blocked for R15
}

// for R15
LPARAM CRegBlockDlg::OnDocBecameCurrent(WPARAM wParam, LPARAM lParam)
{
	m_lcXRecord.DeleteAllItems();
	if (m_bShowAtt) m_lcAttribute.DeleteAllItems();

	AcApDocument* pDoc = (AcApDocument*)lParam;

	CString dwgPath = pDoc->fileName();
	m_strOpenPath = dwgPath;

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];  
	TCHAR title[_MAX_FNAME], ext[_MAX_EXT];  
	_tsplitpath(dwgPath, drive, dir, title, ext);  

	m_strName = title;
	m_scPath.SetText(dwgPath);

	UpdateData(FALSE); // 이거 막지 마라...

	GetFromFileName(title);
	InitDialog();

	UpdateData(FALSE);

	return 1l;
}

void CRegBlockDlg::OnSelchangeComboClass1() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	m_cbClass2.ResetContent();
/*
	CString temp;
	m_cbClass1.GetLBText(m_cbClass1.GetCurSel(), temp);
	if (temp.CompareNoCase("FORM") == 0) {
		ChangeWindowSize(TRUE);
		GetAttribute();
	}
	else {
		ChangeWindowSize(FALSE);
		InitClass2();
	}
*/
	InitClass2();

	OnSelchangeComboClass2();

	UpdateData(FALSE);
}

void CRegBlockDlg::OnSelchangeComboClass2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int index = m_cbClass2.GetCurSel();
	if (index != -1) {
		DWORD dataClass2 = m_cbClass2.GetItemData(index);
		CString keyClass2 = DWORD2Str(dataClass2);
		ChangeWindowSize(keyClass2.CompareNoCase(_T("fm")) == 0);  
	} else ChangeWindowSize(FALSE);

	if (m_bShowAtt) {
		m_cbAttStyle.ResetContent();
		m_cbAttStyle.Init();
		m_strAttJustify = _T("Left");  
	}

	UpdateData(FALSE);
}

void CRegBlockDlg::OnSelchangeComboView() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	//GetDlgItem(IDC_COMBO_DETAIL)->EnableWindow(m_nView == 2 ? FALSE : TRUE);
/*	DWORD data = m_cbView.GetItemData(m_cbView.GetCurSel());
	CString temp;
	if (LOWORD(data) == 0)
		temp.Format("%c", HIWORD(data));
	else temp.Format("%c%c", HIWORD(data), LOWORD(data));
	m_cbDetail.EnableWindow(temp == "3" ? FALSE : TRUE);*/
}

void CRegBlockDlg::OnRadioWidth() 
{
	// TODO: Add your control notification handler code here
	GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_DIAMETER)->EnableWindow(FALSE);
}

void CRegBlockDlg::OnRadioDiameter() 
{
	// TODO: Add your control notification handler code here
	GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(FALSE);
	GetDlgItem(IDC_EDIT_DIAMETER)->EnableWindow(TRUE);
}

void CRegBlockDlg::OnCheckHeight() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	if (m_bSelHeight) GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(TRUE);
	else GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(FALSE);

	UpdateData(FALSE);
}

void CRegBlockDlg::OnButtonPick() 
{
	// TODO: Add your control notification handler code here
//	UpdateData(TRUE);
//	ShowWindow(SW_HIDE);

//	PickSize();

//	ShowWindow(SW_SHOW);
//	UpdateData(FALSE);
	// 위의 코드를 쓰지 않고 icedPostCommand()로 명령을 던지는 이유는,
	// 다른 명령이 실행 중일 때 빠져나오는 방법이 icedPostCommand()로 cancel을
	// 던지는 방법 밖에 없는데(다른 방법이 있다면 문제는 달라진다), 그렇게 할 경우
	// code 순차 실행을 가능하게 하려면 그 이후의 모든 process를 icedPostCommand()가
	// 실행할 수 있는 명령 아래에 두는 수 밖에 없다는 것이다.

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("_CpPickSize"));  
}

void CRegBlockDlg::OnButtonPickbase() 
{
	// TODO: Add your control notification handler code here
//	UpdateData(TRUE);
//	ShowWindow(SW_HIDE);

//	PickBasePt();

//	ShowWindow(SW_SHOW);
//	UpdateData(FALSE);

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다.  
	icedPostCommand(_T("_CpPickBasePt"));  
}
/*
BOOL CRegBlockDlg::PickSize()
{
	AcGePoint3d pt1, pt2, ptNull(0.0, 0.0, -1000.0);
	g_bSelHeight = (bool)m_bSelHeight;
	g_ptFirst = ptNull; g_ptSecond = ptNull;
	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	icedPostCommand("_CpPickSize");
	if (g_ptFirst == ptNull || g_ptSecond == ptNull) return FALSE;
	pt1 = g_ptFirst; pt2 = g_ptSecond;

	if (m_bSelHeight) {
//		if (ads_getpoint(NULL, "\n좌측 하단 : ", pt1) != RTNORM) return FALSE;
//		if (ads_getcorner(pt1, "\n우측 상단 : ", pt2) != RTNORM) return FALSE;

		long height = long(pt2.y-pt1.y+0.5);
		if (height<0) height *= -1;
		m_dHeight = height;
	}
	else {
//		if (ads_getpoint(NULL, "\n시작점 : ", pt1) != RTNORM) return FALSE;
//		if (ads_getpoint(pt1, "\n끝점 : ", pt2) != RTNORM) return FALSE;
	}

	long temp = long(pt2.x-pt1.x+0.5);
	if (temp<0) temp *= -1;
	if (m_nSelWD == 0) m_dWidth = temp;
	else if (m_nSelWD == 1) m_dDiameter = temp;

	return TRUE;
}

BOOL CRegBlockDlg::PickBasePt()
{
	AcGePoint3d pt, ptNull(0.0, 0.0, -1000.0);
	g_ptFirst = ptNull;
	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	icedPostCommand("_CpPickBasePt");
	if (g_ptFirst == ptNull) return FALSE;
	pt = g_ptFirst;

//	ads_point pt;
//	if (ads_getpoint(NULL, "\n기준점 : ", pt) != RTNORM) return FALSE;

	m_strBasePt.Format("%.2f, %.2f, %.2f", pt.x, pt.y, pt.z);
	m_ptBase = pt;

	return TRUE;
}

BOOL CRegBlockDlg::PickAttPos(AcGePoint3d& ptResult)
{
//	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.

	TCHAR kwd[8];  
	ads_initget(0, _T("1 2"));  
	int ret = ads_getkword(_T("\n  입력점 찍기 - <한점(1)>/사각 영역(2): "), kwd);  
	switch (ret) {
	case RTNORM: break;
	case RTNONE: _tcscpy(kwd, _T("1")); break;  
	default: return FALSE;
	}

	ads_point pt1, pt2;
	if (_tcsicmp(kwd, _T("1"))==0) {  
		if (ads_getpoint(NULL, _T("\n  입력점 : "), pt1) != RTNORM) return FALSE;  
		ptResult = asPnt3d(pt1);
	}
	else if (_tcsicmp(kwd, _T("2"))==0) {  
		if (ads_getpoint(NULL, _T("\n  좌측 하단점 : "), pt1) != RTNORM) return FALSE;  
		if (ads_getcorner(pt1, _T("\n  우측 상단점 : "), pt2) != RTNORM) return FALSE;  
		ptResult.x = (pt1[0]+pt2[0])*0.5;
		ptResult.y = (pt1[1]+pt2[1])*0.5;
		ptResult.z = (pt1[2]+pt2[2])*0.5;
	}

	return TRUE;
}
*/
void CRegBlockDlg::OnButtonAdd1() 
{
	// TODO: Add your control notification handler code here
	int nIndex = m_lcXRecord.GetItemCount();
	m_lcXRecord.InsertItem(nIndex, _T(""));  
	m_lcXRecord.EditSubLabel(nIndex, 0);
}

void CRegBlockDlg::OnButtonDel1() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_lcXRecord.GetNextItem(-1, LVNI_SELECTED);
	while (nPos >= 0) {
		m_lcXRecord.DeleteItem(nPos);
		nPos = m_lcXRecord.GetNextItem(nPos, LVNI_SELECTED);
	}
}

void CRegBlockDlg::OnButtonAdd2() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nIndex = m_lcAttribute.GetItemCount();
	TCHAR buf[16]; 
	_stprintf(buf, _T("Attribute%d"), nIndex+1); 
	m_lcAttribute.InsertItem(nIndex, buf);

	AcDbObjectId styleId;
	styleId.setFromOldId((LONG_PTR)m_cbAttStyle.GetItemData(m_cbAttStyle.GetCurSel())); // 2007.1 x64 Migration long->LONG_PTR
	ATTDATA *pData = new ATTDATA;
	pData->idStyle = styleId;
	pData->dSize = m_dAttSize;
	pData->dRotate = m_dAttRotate;
	pData->idAtt = AcDbObjectId::kNull;
	ExtractJustify(m_strAttJustify, pData->eHorzMode, pData->eVertMode);
	m_lcAttribute.SetItemData(nIndex, (DWORD_PTR)pData);	//-- by iknow... 2007.5.2 --// x64 Migration

	m_lcAttribute.EditSubLabel(nIndex, 0);

	UpdateData(FALSE);
}

void CRegBlockDlg::OnButtonDel2() 
{
	// TODO: Add your control notification handler code here
	int nPos = m_lcAttribute.GetNextItem(-1, LVNI_SELECTED);
	while (nPos >= 0) {
		ATTDATA *pData = (ATTDATA*)m_lcAttribute.GetItemData(nPos);
		if (pData->idAtt != AcDbObjectId::kNull) {
			acDocManager->lockDocument(acDocManager->curDocument()); // for R15

			AcDbAttributeDefinition *pAttDef;
			if (acdbOpenObject(pAttDef, pData->idAtt, AcDb::kForWrite) == Acad::eOk) {
				pAttDef->erase();
				pAttDef->close();
			}

			acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
		}
		delete pData;
		m_lcAttribute.SetItemData(nPos, (DWORD_PTR)NULL);	//-- by iknow... 2007.5.2 --// x64 Migration
		// 여기와 OnItemchangedListAttribute를 같이 보면 이해가 갈 것임...
		m_lcAttribute.DeleteItem(nPos);
		nPos = m_lcAttribute.GetNextItem(nPos, LVNI_SELECTED);
	}

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다. 
}

void CRegBlockDlg::OnButtonInsert() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nIndex = m_lcAttribute.GetNextItem(-1, LVNI_SELECTED);
	if (nIndex >= 0) {// 마지막으로 수정한 항목 data 갱신...
		ATTDATA *pCurData = (ATTDATA*)m_lcAttribute.GetItemData(nIndex);
		pCurData->idStyle.setFromOldId((LONG_PTR)m_cbAttStyle.GetItemData(m_cbAttStyle.GetCurSel()));  // 2007.1 x64 Migration
		ExtractJustify(m_strAttJustify, pCurData->eHorzMode, pCurData->eVertMode);
		pCurData->dSize = m_dAttSize;
		pCurData->dRotate = m_dAttRotate;
	}
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->SendMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	//::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다. 
	icedPostCommand(_T("_CpInsertAtt")); 
}

void CRegBlockDlg::OnButtonRefresh() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	int nIndex = m_lcAttribute.GetNextItem(-1, LVNI_SELECTED);
	if (nIndex >= 0) {// 마지막으로 수정한 항목 data 갱신...
		ATTDATA *pCurData = (ATTDATA*)m_lcAttribute.GetItemData(nIndex);
		pCurData->idStyle.setFromOldId((LONG_PTR)m_cbAttStyle.GetItemData(m_cbAttStyle.GetCurSel()));  // 2007.1 x64 Migration
		ExtractJustify(m_strAttJustify, pCurData->eHorzMode, pCurData->eVertMode);
		pCurData->dSize = m_dAttSize;
		pCurData->dRotate = m_dAttRotate;
	}

	int nCount = m_lcAttribute.GetItemCount();
	for (int i=0; i<nCount; i++) {
		if (!HandleAttribute(i, AcGePoint3d(0.0, 0.0, -1000.0))) {
			delete (ATTDATA*)m_lcAttribute.GetItemData(i);
			m_lcAttribute.DeleteItem(i);
			nCount--; i--;
			continue;
		}
	}

	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, _T('^'), 0); 
	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_BACK, 0); // regen 대용..
}

void CRegBlockDlg::OnEndlabeleditListXrecord(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	// TODO: Add your control notification handler code here
	UINT code = pDispInfo->item.state;
	if (code == ITEM_KILLFOCUS || code == ITEM_ENTER) {
		if (!pDispInfo->item.pszText) return;
		m_lcXRecord.SetItemText(pDispInfo->item.iItem, pDispInfo->item.iSubItem, pDispInfo->item.pszText);
	}

	*pResult = 0;
}

void CRegBlockDlg::OnEndlabeleditListAttribute(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	// TODO: Add your control notification handler code here
	UINT code = pDispInfo->item.state;
	if (code == ITEM_KILLFOCUS || code == ITEM_ENTER) {
		if (!pDispInfo->item.pszText) return;
		m_lcAttribute.SetItemText(pDispInfo->item.iItem, pDispInfo->item.iSubItem, pDispInfo->item.pszText);
	}

	*pResult = 0;
}

LRESULT CRegBlockDlg::OnStyleSelChanged(WPARAM wParam, LPARAM lParam)
{
	int nIndex = (int)lParam;

//	ATTDATA *pData = (ATTDATA*)m_lcAttribute.GetItemData(m_lcAttribute.GetNextItem(-1, LVNI_SELECTED));
//	pData->idStyle.setFromOldId((long)m_cbAttStyle.GetItemData(nIndex));
	//m_dSize = m_cbAttStyle.m_dHeight; // 두고 본 후 결정하자..

	return 1L;
}

void CRegBlockDlg::OnItemchangedListAttribute(NMHDR* pNMHDR, LRESULT* pResult) 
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
	ATTDATA *pData = (ATTDATA*)m_lcAttribute.GetItemData(pNMListView->iItem);
	if (!pData) { *pResult = 0; return; }

	if ((uOld & LVIS_SELECTED) && !(uNew & LVIS_SELECTED)) {
		pData->idStyle.setFromOldId((LONG_PTR)m_cbAttStyle.GetItemData(m_cbAttStyle.GetCurSel()));  // 2007.1 x64 Migration
		ExtractJustify(m_strAttJustify, pData->eHorzMode, pData->eVertMode);
		pData->dSize = m_dAttSize;
		pData->dRotate = m_dAttRotate;
	}

	if (!(uOld & LVIS_SELECTED) && (uNew & LVIS_SELECTED)) {
		for (int i=0; i<m_cbAttStyle.GetCount(); i++) {
			if ((long)m_cbAttStyle.GetItemData(i) == pData->idStyle.asOldId())
				m_cbAttStyle.SetCurSel(i);
		}
		TCHAR buf[16]; 
		GenJustify(pData->eHorzMode, pData->eVertMode, buf);
		m_strAttJustify = buf;
		m_dAttSize = pData->dSize;
		m_dAttRotate = pData->dRotate;
	}

	UpdateData(FALSE);

	*pResult = 0;
}

void CRegBlockDlg::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
/*
	CString path = m_strINIPath;
	char buf[8];
	sprintf(buf, "%d", m_cbClass1.GetCurSel()+1);
	::WritePrivateProfileString("Library Folder Data", "latest", buf, path);
*/
	acDocManager->lockDocument(acDocManager->curDocument()); // for R15

//	AcDbDatabase *pDB = acdbCurDwg(); // for R14
	AcDbDatabase *pDB = acDocManager->curDocument()->database(); // for R15
	pDB->setInsbase(m_ptBase);
	SaveXRecord();
	if (m_bShowAtt) {
		OnButtonRefresh();
		SetCPFormTag();
	}
	
	CString file = GenFileName();
	if (!file.IsEmpty()) {
		if (!CreateFolder(file.Left(file.ReverseFind(_T('\\'))))) { 
			acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
			MessageBox(_T("파일을 저장할 수 없습니다."), _T("CpRegBlock"));
			return;
		}

		pDB->saveAs(file); pDB->saveAs(file);
	//	acdbSaveAsR14(pDB, file); // 이 코드로 갈 경우 현재 도면과 저장한 도면의 불일치가 생긴다. 그렇게 되면...
		m_scPath.SetText(file);

		acDocManager->unlockDocument(acDocManager->curDocument()); // for R15

		// delete '.bak' file..
		int nIndex = file.ReverseFind(_T('.')); 
		file.SetAt(nIndex+1, _T('b')); file.SetAt(nIndex+2, _T('a')); file.SetAt(nIndex+3, _T('k')); 
		_tremove(file); 
	}

//	CDialog::OnOK();
}

void CRegBlockDlg::OnButtonModify() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
/*
	CString path = m_strINIPath;
	char buf[8];
	sprintf(buf, "%d", m_cbClass1.GetCurSel()+1);
	::WritePrivateProfileString("Library Folder Data", "latest", buf, path);
*/
	acDocManager->lockDocument(acDocManager->curDocument()); // for R15

//	AcDbDatabase *pDB = acdbCurDwg(); // for R14
	AcDbDatabase *pDB = acDocManager->curDocument()->database(); // for R15
	pDB->setInsbase(m_ptBase);
	SaveXRecord();
	if (m_bShowAtt) OnButtonRefresh();

	CString file = GenFileName();
	CString oldfile = m_scPath.GetText();
	if (CompareFilename4Modify(file, oldfile)) { // 파일명이 동일한 경우
	//	pDB->save(); // 이거 안되네...
		acDocManager->unlockDocument(acDocManager->curDocument()); // for R15

		icedPostCommand(_T("\x1B\x1B")); 
		icedPostCommand(_T("_qsave"));  
	} else if (!file.IsEmpty()) { // 파일명이 바뀐 경우
		if (!CreateFolder(file.Left(file.ReverseFind(_T('\\'))))) { 
			acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
			MessageBox(_T("파일을 저장할 수 없습니다."), _T("CpRegBlock"));
			return;
		}

		pDB->saveAs(file); pDB->saveAs(file);
		_tremove(oldfile); 
		m_scPath.SetText(file);

		acDocManager->unlockDocument(acDocManager->curDocument()); // for R15

		// delete '.bak' file..
		int nIndex = file.ReverseFind(_T('.')); 
		file.SetAt(nIndex+1, _T('b')); file.SetAt(nIndex+2, _T('a')); file.SetAt(nIndex+3, _T('k')); 
		_tremove(file); 
	}
}

void CRegBlockDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
/*
	CString path = m_strINIPath;
	char buf[8];
	sprintf(buf, "%d", m_cbClass1.GetCurSel()+1);
	::WritePrivateProfileString("Library Folder Data", "latest", buf, path);
*/
	icedPostCommand(_T("\x1B\x1B")); // Ctrl+C 두번한 것과 같다. 
	icedPostCommand(_T("_RegBlock")); 
//	CDialog::OnCancel();
}

BOOL CRegBlockDlg::CompareFilename4Modify(CString strNewName, CString strOldName)
{
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
	TCHAR title[_MAX_FNAME], ext[_MAX_EXT]; 
	_tsplitpath(strNewName, drive, dir, title, ext); 
	title[5] = _T('\0'); 
	CString strNewTitle = title;
	_tsplitpath(strOldName, drive, dir, title, ext); 
	title[5] = _T('\0'); 
	CString strOldTitle = title;

	return (strNewTitle.CompareNoCase(strOldTitle) == 0);
}

CString CRegBlockDlg::GenFileName()
{
	CString strRet(_T("")); 
//	CString strBasePath = "C:\\CPR10\\Libr";
	strRet = m_strBasePath;
	if (strRet.Right(1) != _T("\\")) strRet += _T("\\"); 
/*
	char drive[_MAX_DRIVE], dir[_MAX_DIR];
	char title[_MAX_FNAME], ext[_MAX_EXT];
	_splitpath(m_scPath.GetText(), drive, dir, title, ext);

	CString temp, buf;
	m_cbClass1.GetLBText(m_cbClass1.GetCurSel(), temp);
	temp.MakeUpper();
	if (temp.CompareNoCase("FORM")==0)
		return (strRet + "FORM\\" + title + ".dwg");

	strRet += temp.Left(4);
	strRet += "\\";
*//*
	// old(before R10) style...
	switch (m_nView) {
	case 0: strRet += m_nDetail ? _T("2P-") : _T("1P-") ; break;  
	case 1: strRet += m_nDetail ? _T("2E-") : _T("1E-") ; break;  
	case 2: strRet += _T("3D-"); break;  
	}

	if (title[2]==_T('-')) _tcscpy(title, title+3);  
	return (strRet + title + _T(".dwg"));   
*//*
	// new(after R10) style...
	strRet += title;

	CString postfix;
	switch (m_nDetail) {
	case 0: postfix += _T("-S");  
	case 1: postfix += _T("-D");   
	default: postfix += _T("-T");  
	}
	switch (m_nView) {
	case 0: postfix += _T("-P");   
	case 1: postfix += _T("-E");   
	case 2: postfix = _T("-T-3");   
	default: postfix.Empty();
	}

	return (strRet + postfix + _T(".dwg"));  
*/
	if (m_cbView.GetCurSel()==CB_ERR ||
		m_cbDetail.GetCurSel()==CB_ERR ||
		m_cbClass1.GetCurSel()==CB_ERR ||
		m_cbClass2.GetCurSel()==CB_ERR) {
		MessageBox(_T("선택 사항을 모두 선택하시기 바랍니다."), _T("CpRegBlock"));
		return strRet;
	}

	DWORD data;
	data = m_cbView.GetItemData(m_cbView.GetCurSel());
	CString view = DWORD2Str(data);

	data = m_cbDetail.GetItemData(m_cbDetail.GetCurSel());
	CString detail = DWORD2Str(data);

	data = m_cbClass1.GetItemData(m_cbClass1.GetCurSel());
	CString class1 = DWORD2Str(data);

	data = m_cbClass2.GetItemData(m_cbClass2.GetCurSel());
	CString class2 = DWORD2Str(data);

	strRet = m_dataNaming.GenFileName(m_strBasePath, view, detail, class1, class2, m_strName);

	return strRet;
}

BOOL CRegBlockDlg::CreateFolder(LPCTSTR lpszPath)
{
	if (_taccess(lpszPath, 0) == -1 && _tmkdir(lpszPath) == -1) 
	{
		LPCTSTR pos = _tcsrchr(lpszPath, _T('\\'));	//-- by iknow... 2006.5.25 --// LPTSTR pos
		TCHAR szSub[_MAX_PATH];
		::lstrcpyn(szSub, lpszPath, pos-lpszPath+1);
		if (CreateFolder(szSub))
			if (_tmkdir(lpszPath) == -1) return FALSE;
	}

	return TRUE;
}

BOOL CRegBlockDlg::SaveXRecord()
{
	CString strRegApp = m_szRegApp;
	CString strXRecKey = m_szXRecKey;
	DelXRec(strRegApp); // 중요...
	if (!CreateXRec(strRegApp)) return FALSE;

	if (!AppendXRec(strRegApp, strXRecKey)) return FALSE; // input Key..

	CString buf(_T("")), temp;  
	buf.Format(_T("Name@%s"), m_strName);  
	if (!AppendXRec(strRegApp, buf)) return FALSE;

	if(m_cbClass1.GetCurSel()<0) return FALSE;
	m_cbClass1.GetLBText(m_cbClass1.GetCurSel(), temp);
	buf.Format(_T("Class1@%s"), temp);  
	if (!AppendXRec(strRegApp, buf)) return FALSE;

	if(m_cbClass2.GetCurSel()<0) return FALSE;
	m_cbClass2.GetLBText(m_cbClass2.GetCurSel(), temp);
	buf.Format(_T("Class2@%s"), temp);  
	if (!AppendXRec(strRegApp, buf)) return FALSE;

	buf.Empty();
	if (m_nSelWD == 0 && m_dWidth > 0.0) buf.Format(_T("Width@%.0f"), m_dWidth);  
	else if (m_nSelWD == 1 && m_dDiameter > 0.0) buf.Format(_T("Diameter@%.0f"), m_dDiameter);  
	if (!buf.IsEmpty()) if (!AppendXRec(strRegApp, buf)) return FALSE;

	if (m_bSelHeight) {
		buf.Format(_T("Height@%.0f"), m_dHeight); 
		if (!AppendXRec(strRegApp, buf)) return FALSE;
	}

	int nCount = m_lcXRecord.GetItemCount();
	for (int i=0; i<nCount; i++) {
		buf.Format(_T("%s@%s"), m_lcXRecord.GetItemText(i, 0), m_lcXRecord.GetItemText(i, 1)); 
		if (!AppendXRec(strRegApp, buf)) return FALSE;
	}

	return TRUE;
}

BOOL CRegBlockDlg::HandleAttribute(int nPos, const AcGePoint3d& ptBase)
{
	acDocManager->lockDocument(acDocManager->curDocument()); // for R15

	CString strTag = m_lcAttribute.GetItemText(nPos, 0);
	CString strValue = m_lcAttribute.GetItemText(nPos, 1);
	ATTDATA *pData = (ATTDATA*)m_lcAttribute.GetItemData(nPos);
	AcDbAttributeDefinition *pAttDef;
	if (pData->idAtt == AcDbObjectId::kNull)
		pAttDef = new AcDbAttributeDefinition;
	else if (acdbOpenObject(pAttDef, pData->idAtt, AcDb::kForWrite) != Acad::eOk)
		return FALSE;

	AcGePoint3d ptTemp1, ptTemp2;
	if (ptBase == AcGePoint3d(0.0, 0.0, -1000.0)) {
		ptTemp1 = pAttDef->position();
		ptTemp2 = pAttDef->alignmentPoint();
		if (ptTemp2==AcGePoint3d::kOrigin) ptTemp2 = ptTemp1;
		else ptTemp1 = ptTemp2;
	}

	pAttDef->setTag(strTag);
	pAttDef->setPrompt(strTag);
	pAttDef->setTextString(strValue);
	pAttDef->setTextStyle(pData->idStyle);
	pAttDef->setHeight(pData->dSize);
	pAttDef->setRotation(pData->dRotate);
	pAttDef->setHorizontalMode(pData->eHorzMode);
	pAttDef->setVerticalMode(pData->eVertMode);
	if (ptBase == AcGePoint3d(0.0, 0.0, -1000.0)) {
		pAttDef->setPosition(ptTemp1);
		pAttDef->setAlignmentPoint(ptTemp2);
	} else {
		pAttDef->setPosition(ptBase);
		pAttDef->setAlignmentPoint(ptBase);
	}

	if (pData->idAtt == AcDbObjectId::kNull) {
		AcDbObjectId objId;
		if (postToDb(pAttDef, objId) != Acad::eOk) {
			delete pAttDef;
			return FALSE;
		}
		pData->idAtt = objId;
	}

	pAttDef->close();

	acDocManager->unlockDocument(acDocManager->curDocument()); // for R15

	return TRUE;
}

BOOL CRegBlockDlg::SetCPFormTag()
{
	//AcDbDatabase *pDB = acdbCurDwg(); // for R14
	AcDbDatabase *pDB = acDocManager->curDocument()->database(); // for R15

	AcDbAttributeDefinition *pAttDef = new AcDbAttributeDefinition;

	pAttDef->setTag(_T("CPForm")); 
	pAttDef->setPrompt(_T("CPForm")); 
	pAttDef->setTextString(_T("CPForm")); 
	pAttDef->setTextStyle(pDB->textstyle());
	pAttDef->setHeight(0.1);
	pAttDef->setRotation(0);
	pAttDef->setHorizontalMode(AcDb::kTextLeft);
	pAttDef->setVerticalMode(AcDb::kTextTop);
	pAttDef->setPosition(m_ptBase);
	pAttDef->setAlignmentPoint(m_ptBase);

	pAttDef->setInvisible(Adesk::kTrue);
	pAttDef->setConstant(Adesk::kTrue);

	AcDbObjectId objId;
	if (postToDb(pAttDef, objId) != Acad::eOk) {
		delete pAttDef;
		return FALSE;
	}

	pAttDef->close();
	return TRUE;
}
