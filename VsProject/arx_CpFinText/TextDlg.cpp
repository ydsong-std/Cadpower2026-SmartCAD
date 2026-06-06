// TextDlg.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "TextDlg.h"
#include "ProjDlg.h"
#include "Sample.h"
#include "ConfigDlg.h"
#include "RoomName.h"
#include "RegenDlg.h"
#include "InfoPrintView.h"
#include <imm.h>
#include "acdocman.h"
//#include "cpReg.h"

//#include "CpVersion.h" // modified by lado

extern tROOMRECORD* pDATA;

TCHAR *m_DataFileExtention = _T(".ftd");	


/////////////////////////////////////////////////////////////////////////////
// CTextDlg dialog


CTextDlg::CTextDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTextDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTextDlg)
	m_Base = _T("");
	m_Ceiling1 = _T("");
	m_Ceiling2 = _T("");
	m_Floor1 = _T("");
	m_Floor2 = _T("");
	m_Remark = _T("");
	m_RoomName = _T("");
	m_RoomNo = _T("");
	m_WallExt = _T("");
	m_WallFin = _T("");
	m_WallInt = _T("");
	m_Area = 0.0;
	m_Height = 0.0;
	//}}AFX_DATA_INIT

}

CTextDlg::~CTextDlg () 
{
}

void CTextDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTextDlg)
	DDX_Control(pDX, IDC_EDIT_ROOMNO, m_EditRoomNo);
	DDX_Control(pDX, IDC_EDIT_ROOMNAME, m_EditRoomName);
	DDX_Control(pDX, IDC_EDIT_BASE, m_EditBase);
	DDX_Control(pDX, IDC_EDIT_WALLINT, m_EditWallInt);
	DDX_Control(pDX, IDC_EDIT_WALLFIN, m_EditWallFin);
	DDX_Control(pDX, IDC_EDIT_WALLEXT, m_EditWallExt);
	DDX_Control(pDX, IDC_EDIT_REMARK, m_EditRemark);
	DDX_Control(pDX, IDC_EDIT_FLOOR2, m_EditFloor2);
	DDX_Control(pDX, IDC_EDIT_FLOOR1, m_EditFloor1);
	DDX_Control(pDX, IDC_EDIT_CEILING2, m_EditCeiling2);
	DDX_Control(pDX, IDC_EDIT_CEILING1, m_EditCeiling1);
	DDX_Control(pDX, IDC_LIST, m_ListCtrl);
	DDX_Control(pDX, IDC_BUTTON_DELETE, m_ButtonDelete);
	DDX_Control(pDX, IDC_COMBO_PROJECT, m_ComboProject);
	DDX_Text(pDX, IDC_EDIT_BASE, m_Base);
	DDV_MaxChars(pDX, m_Base, 80);
	DDX_Text(pDX, IDC_EDIT_CEILING1, m_Ceiling1);
	DDV_MaxChars(pDX, m_Ceiling1, 80);
	DDX_Text(pDX, IDC_EDIT_CEILING2, m_Ceiling2);
	DDV_MaxChars(pDX, m_Ceiling2, 80);
	DDX_Text(pDX, IDC_EDIT_FLOOR1, m_Floor1);
	DDV_MaxChars(pDX, m_Floor1, 80);
	DDX_Text(pDX, IDC_EDIT_FLOOR2, m_Floor2);
	DDV_MaxChars(pDX, m_Floor2, 80);
	DDX_Text(pDX, IDC_EDIT_REMARK, m_Remark);
	DDV_MaxChars(pDX, m_Remark, 80);
	DDX_Text(pDX, IDC_EDIT_ROOMNAME, m_RoomName);
	DDV_MaxChars(pDX, m_RoomName, 40);
	DDX_Text(pDX, IDC_EDIT_ROOMNO, m_RoomNo);
	DDV_MaxChars(pDX, m_RoomNo, 10);
	DDX_Text(pDX, IDC_EDIT_WALLEXT, m_WallExt);
	DDV_MaxChars(pDX, m_WallExt, 80);
	DDX_Text(pDX, IDC_EDIT_WALLFIN, m_WallFin);
	DDV_MaxChars(pDX, m_WallFin, 80);
	DDX_Text(pDX, IDC_EDIT_WALLINT, m_WallInt);
	DDV_MaxChars(pDX, m_WallInt, 80);
	DDX_Text(pDX, IDC_EDIT_AREA, m_Area);
	DDX_Text(pDX, IDC_EDIT_HEIGHT, m_Height);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTextDlg, CDialog)
	//{{AFX_MSG_MAP(CTextDlg)
	ON_NOTIFY(NM_CLICK, IDC_LIST, OnClickList)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_CBN_SELCHANGE(IDC_COMBO_PROJECT, OnSelchangeComboProject)
	ON_BN_CLICKED(IDC_BUTTON_STRETCH, OnButtonStretch)
	ON_CBN_KILLFOCUS(IDC_COMBO_PROJECT, OnKillfocusComboProject)
	ON_EN_KILLFOCUS(IDC_EDIT_ROOMNO, OnKillfocusEditRoomno)
	ON_EN_KILLFOCUS(IDC_EDIT_ROOMNAME, OnKillfocusEditRoomname)
	ON_BN_CLICKED(IDC_POP_FLOOR1, OnPopFloor1)
	ON_BN_CLICKED(IDC_POP_ROOMNAME, OnPopRoomname)
	ON_BN_CLICKED(IDC_POP_FLOOR2, OnPopFloor2)
	ON_BN_CLICKED(IDC_POP_WALLEXT, OnPopWallext)
	ON_BN_CLICKED(IDC_POP_WALLFIN, OnPopWallfin)
	ON_BN_CLICKED(IDC_POP_WALLINT, OnPopWallint)
	ON_BN_CLICKED(IDC_POP_BASE, OnPopBase)
	ON_BN_CLICKED(IDC_POP_CEILING1, OnPopCeiling1)
	ON_BN_CLICKED(IDC_POP_CEILING2, OnPopCeiling2)
	ON_BN_CLICKED(IDC_POP_REMARK, OnPopRemark)
	ON_BN_CLICKED(IDC_BUTTON_FLOOR, OnButtonFloor)
	ON_BN_CLICKED(IDC_BUTTON_BASE, OnButtonBase)
	ON_BN_CLICKED(IDC_BUTTON_WALLEXT, OnButtonWallext)
	ON_BN_CLICKED(IDC_BUTTON_WALLINT, OnButtonWallint)
	ON_BN_CLICKED(IDC_BUTTON_CEILING, OnButtonCeiling)
	ON_BN_CLICKED(IDC_BUTTON_CONFIG, OnButtonConfig)
	ON_BN_CLICKED(IDC_BUTTON_ROOMNAME, OnButtonRoomName)
	ON_EN_KILLFOCUS(IDC_EDIT_AREA, OnKillfocusEditArea)
	ON_EN_KILLFOCUS(IDC_EDIT_HEIGHT, OnKillfocusEditHeight)
	ON_BN_CLICKED(IDC_BUTTON_FINISH, OnButtonRoomFin)
	ON_BN_CLICKED(IDC_BUTTON_REGEN, OnButtonRegen)
	ON_EN_CHANGE(IDC_EDIT_FLOOR1, OnChangeEditMaterial)
	ON_BN_CLICKED(IDC_BUTTON_PRINT, OnButtonPrint)
	ON_EN_CHANGE(IDC_EDIT_BASE, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_CEILING1, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_CEILING2, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_FLOOR2, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_REMARK, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_WALLEXT, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_WALLFIN, OnChangeEditMaterial)
	ON_EN_CHANGE(IDC_EDIT_WALLINT, OnChangeEditMaterial)
	ON_BN_CLICKED(IDC_BUTTON_INFO, OnButtonInfo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTextDlg message handlers

void CTextDlg::SetEnglishMode() 
{
	HIMC himc;
	DWORD dwConversion, dwSentence;
	himc = ImmGetContext(GetSafeHwnd());
	ImmGetConversionStatus(himc, &dwConversion, &dwSentence);
	ImmSetConversionStatus(himc, IME_CMODE_ALPHANUMERIC, dwSentence);
	
}

void CTextDlg::SetHangulMode() 
{
	HIMC himc;
	DWORD dwConversion, dwSentence;
	himc = ImmGetContext(GetSafeHwnd());
	ImmGetConversionStatus(himc, &dwConversion, &dwSentence);
	if (!(dwConversion & IME_CMODE_HANGUL))
		ImmSetConversionStatus(himc, dwConversion | IME_CMODE_HANGUL, dwSentence);
	
}

BOOL CTextDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	// Enter 키를 누르면
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == 13) {
		// 만약 IDOK가 아니면
		// Enter키를 Tab키로 바꾼다.
		if (GetDlgItem(IDOK)->m_hWnd != pMsg->hwnd)	pMsg->wParam = 9;
	}
	
	return CDialog::PreTranslateMessage(pMsg);

}

BOOL CTextDlg::DestroyWindow() 
{
	if (m_DataHead) delete m_DataHead;
	if (m_ImageList) delete m_ImageList;
	
	m_DataList.Close();
	
	pCFG.setProject(m_Project);
	pCFG.setListCurId(m_ListCurId);
	pCFG.SaveConfigValue();

	SetEnglishMode();

	return CDialog::DestroyWindow();
}


BOOL CTextDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	m_Order = -1;
	m_Modify = false;

	//이미지 리스트를 컨트롤 클래스에 등록
	//글자 줄 간격을 13에서 16으로 하기위한 편법
	m_ImageList = new CImageList;
	m_ImageList->Create(1, 16, ILC_COLOR32, 2, 2); 
	CBitmap cBit;
	cBit.LoadBitmap(_T("DUMMY"));	
	m_ImageList->Add(&cBit, RGB(0, 0, 0));
	cBit.DeleteObject();
	m_ListCtrl.SetImageList(m_ImageList, LVSIL_SMALL);

	// List control Head Title
	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt = LVCFMT_LEFT;
	col.pszText = _T("번호");	
	col.iSubItem =0;
	col.cx = 38;
	m_ListCtrl.InsertColumn(0, &col);
	col.pszText = _T("실명");	
	col.iSubItem =1;
	col.cx = 200;
	m_ListCtrl.InsertColumn(1, &col);

	m_Project = pCFG.getProject();
	m_ListCurId = pCFG.getListCurId();
	if (m_ListCurId==-1)	m_ListCurId=0;	//-- by iknow... 2006.7.4 --// 기본값 때문에 버튼실행 안돼던문제 수정.

	InitProjectComboBox(); //-- by iknow... 2003.06.10 --//	위치이동. 초기화시 선택안돼던 오류 방지.
	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
#if defined(_ACR23)
	CString appFileName = acedGetAppName();    
    _tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
	TCHAR *appname = ads_getappname();  
	_tsplitpath(appname, drive, dir, fname, ext); 
#endif

	_stprintf(m_DataPath, _T("%s\\%s%s"), acpxDataLocation(8), m_Project, m_DataFileExtention);	

//	InitProjectComboBox(); //-- by iknow... 2003.06.10 --//	위치이동. 초기화시 선택안돼던 오류 방지.

	m_DataList.Open(m_DataPath, OPEN_ALWAYS, sizeof(tROOMHEAD));	
	m_DataHead = new tROOMHEAD;
	if (m_DataList.GetLastRecordNo() == 0) {
		m_DataHead->code = -1;
		m_DataList.SaveHead(m_DataHead);
	}
	else m_DataList.ReadHead(m_DataHead);

	m_DataList.IndexMake(m_DataHead->code);
	m_ListCtrl.SetFullRowSel(true);

	m_Modify = false;
	InitDataListBox();

	m_ListCtrl.SetFocus();
	if (m_ListCurId >= 0) {
		tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
		if (data) {
			PutDataEditBox(m_ListCurId);
		}
		else {		//-- by iknow... 2003.06.10 --// m_ListCurId가 바르지 않을때 예외처리
			m_ListCurId = 0;
			tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
			if (data) {
				PutDataEditBox(m_ListCurId);
			}
		}
	}

	if (m_ComboProject.GetCurSel() != CB_ERR) 
		m_ComboProject.GetLBText(m_ComboProject.GetCurSel(), m_Project);

	SetHangulMode();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CTextDlg::OnOK() 
{
	if (m_Modify) SaveDataRecord();
	CDialog::OnCancel();
}

void CTextDlg::InitProjectComboBox()
{
	TCHAR path[_MAX_PATH];	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
#if defined(_ACR23)
	CString appFileName = acedGetAppName();    
    _tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
	TCHAR *appname = ads_getappname();  
	_tsplitpath(appname, drive, dir, fname, ext); 
#endif

//	sprintf(path, "%sInfo\\*%s", acpxDataLocation(), m_DataFileExtention);
	_stprintf(path, _T("%s\\*%s"), acpxDataLocation(8), m_DataFileExtention);	

	WIN32_FIND_DATA ff;
	HANDLE hfile;
	int ok = true;
	hfile = FindFirstFile(path, &ff);
	while (ok && (hfile != INVALID_HANDLE_VALUE)) {
//-- by iknow... 2007.5.3 --//
		if ((ff.dwFileAttributes & FILE_ATTRIBUTE_ARCHIVE) ||
			(ff.dwFileAttributes & FILE_ATTRIBUTE_NORMAL)) {
		//if ((ff.dwFileAttributes == FILE_ATTRIBUTE_ARCHIVE) ||
		//	(ff.dwFileAttributes == FILE_ATTRIBUTE_NORMAL)) {
//
				_tsplitpath(ff.cFileName, drive, dir, fname, ext);	
				if (_tcsicmp(ext, m_DataFileExtention) == 0) {	
					m_ComboProject.AddString(fname);
				}
		}
		ok = FindNextFile(hfile, &ff);
	}
	FindClose(hfile);

	if (m_ComboProject.GetCount() == 0) 
		m_ComboProject.AddString(m_Project.GetBuffer(m_Project.GetLength()));

	int id =  m_ComboProject.FindString(-1, m_Project.GetBuffer(m_Project.GetLength()));

//-- by iknow... 2003.05.30 --//	이전의 프로젝트가 존재하지 않을때. 초기화...
	int nIndex=(id==CB_ERR)?0:id;
	m_ComboProject.SetCurSel(nIndex);
	m_ComboProject.GetLBText(nIndex, m_Project);
//	if (id != CB_ERR) m_ComboProject.SetCurSel(id);
}


//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
void CTextDlg::InitDataListBox()
{
	if (m_Modify) SaveDataRecord();
	LV_ITEM item;
	m_ListCtrl.DeleteAllItems();


	tROOMRECORD* data;
	data = m_DataList.Top();
	while (data) {
		item.mask = LVIF_TEXT | LVIF_IMAGE;
		item.iItem = m_DataList.CurNo();
		item.iSubItem = 0;
		item.pszText = CA2T(data->RoomNo);	
		item.iImage = 1;
		m_ListCtrl.InsertItem(&item);
		
		item.iSubItem = 1;
		item.pszText = CA2T(data->RoomName);
		item.iImage = -1;
		m_ListCtrl.SetItem(&item);

		data = m_DataList.Next();
	}
	if (m_ListCtrl.GetItemCount() != 0) {
		m_ListCtrl.SelectItem(0);
		UpdateData(true);

		tROOMRECORD *data = m_DataList.Goto(0);
		m_RoomNo = CA2T(data->RoomNo);
		m_RoomName = CA2T(data->RoomName);
		m_Floor1 = CA2T(data->Floor1);
		m_Floor2 = CA2T(data->Floor2);
		m_Base = CA2T(data->Base);
		m_WallExt = CA2T(data->WallExt);
		m_WallInt = CA2T(data->WallInt);
		m_WallFin = CA2T(data->WallFin);
		m_Ceiling1 = CA2T(data->Ceiling1);
		m_Ceiling2 = CA2T(data->Ceiling2);
		m_Remark = CA2T(data->Remark);
		m_Height = data->Height;
		m_Area = data->Area;

		UpdateData(FALSE);
	}
}

//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
void CTextDlg::OnClickList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	if (m_Modify) SaveDataRecord();

	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int id = pNMListView->iItem;
	if (id < 0) return;
	m_ListCurId = id;
	
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data == NULL) {
		m_RoomNo.Empty();
		m_RoomName.Empty();
		m_Floor1.Empty();
		m_Floor2.Empty();
		m_Base.Empty();
		m_WallExt.Empty();
		m_WallInt.Empty();
		m_WallFin.Empty();
		m_Ceiling1.Empty();
		m_Ceiling2.Empty();
		m_Remark.Empty();
		m_Height = 0;
		m_Area = 0;
	}
	else 
	{
		m_RoomNo = CA2T(data->RoomNo);
		m_RoomName = CA2T(data->RoomName);
		m_Floor1 = CA2T(data->Floor1);
		m_Floor2 = CA2T(data->Floor2);
		m_Base = CA2T(data->Base);
		m_WallExt = CA2T(data->WallExt);
		m_WallInt = CA2T(data->WallInt);
		m_WallFin = CA2T(data->WallFin);
		m_Ceiling1 = CA2T(data->Ceiling1);
		m_Ceiling2 = CA2T(data->Ceiling2);
		m_Remark = CA2T(data->Remark);
		m_Height = data->Height;
		m_Area = data->Area;
	}
	UpdateData(FALSE);
	*pResult = 0;
}

void CTextDlg::OnButtonDelete() 
{
	if (m_ListCurId < 0) return;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data == NULL) return;

	//-- by iknow... 2006.7.4 --// 유니코드 호환 처리.. 매크로 문제로 구분사용..
	CString strRoomNo = CA2T(data->RoomNo);
	CString strRoomName = CA2T(data->RoomName);
	CString msg;
	msg.Format(_T("[%s / %s]\n내용을 삭제 할까요.?"), strRoomNo, strRoomName);	
	if (AfxMessageBox(msg, MB_YESNO) != IDYES) return;

	if (!m_ListCtrl.DeleteItem(m_ListCurId)) return;
	
	data->deleted = true;
	m_DataList.Delete();
	int code = m_DataList.GetTopCode();
	if (m_DataHead->code != code) {
		m_DataHead->code = code;
		m_DataList.SaveHead(m_DataHead);
	}
//-- by iknow... 2003.05.30 --//
	if (m_DataList.CurPtr()!=NULL)	{
		m_ListCurId = m_DataList.CurNo();
		PutDataEditBox(m_ListCurId);
	}	
//	data = m_DataList.CurPtr();
//	m_ListCurId = m_DataList.CurNo();
//	PutDataEditBox(m_ListCurId);	
}


void CTextDlg::OnSelchangeComboProject() 
{
	if (m_Modify) SaveDataRecord();

	CString	proj;
	//m_ComboProject.GetWindowText(proj);
	if (m_ComboProject.GetCurSel() != CB_ERR)
		m_ComboProject.GetLBText(m_ComboProject.GetCurSel(), proj);
	else return;
	if (proj == m_Project) return;
	if (proj.GetLength() == 0) return;
	int id =  m_ComboProject.FindString(-1, proj.GetBuffer(proj.GetLength()));
	if (id == CB_ERR) {
		InitNewProject(proj);
		return;
	}

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];		
	_tsplitpath(m_DataPath, drive, dir, fname, ext);	

	//_makepath(m_DataPath, drive, dir, proj.GetBuffer(proj.GetLength()), ext);
	_stprintf(m_DataPath, _T("%s\\%s%s"), acpxDataLocation(8), proj.GetBuffer(0), m_DataFileExtention); // modified by lado	
	m_Project = proj;

	m_DataList.Close(); // 기존에 open된 project close

	m_DataList.Open(m_DataPath, OPEN_ALWAYS, sizeof(tROOMHEAD));
	
	if (m_DataList.GetLastRecordNo() == 0) {
		m_DataHead->code = -1;
		m_DataList.SaveHead(m_DataHead);
	}
	else m_DataList.ReadHead(m_DataHead);

	m_DataList.IndexMake(m_DataHead->code);
	
	InitDataListBox();


}


void CTextDlg::OnButtonStretch() 
{
	if (m_Modify) SaveDataRecord();
	m_Order = IDO_STRETCH;
	CDialog::OnOK();	
}


void CTextDlg::OnKillfocusComboProject() 
{
	CString proj;
	m_ComboProject.GetWindowText(proj);
	if (proj.GetLength() == 0) return;
	int id =  m_ComboProject.FindString(-1, proj.GetBuffer(proj.GetLength()));
	if (id == CB_ERR) InitNewProject(proj);

}

void CTextDlg::SaveDataRecord()
{
	if (m_ListCurId < 0) return;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data == NULL) return;

	UpdateData(TRUE);
	CString cs;

//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
	if (m_RoomName.GetLength() <= LIMIT_ROOMNAME) cs = m_RoomName;
	else cs = m_RoomName.Left(LIMIT_ROOMNAME);
	strcpy(data->RoomName, CT2A(cs));

	if (m_Floor1.GetLength() <= LIMIT_MATERIAL) cs = m_Floor1;
	else cs = m_Floor1.Left(LIMIT_MATERIAL);
	strcpy(data->Floor1, CT2A(cs));

	if (m_Floor2.GetLength() <= LIMIT_MATERIAL) cs = m_Floor2;
	else cs = m_Floor2.Left(LIMIT_MATERIAL);
	strcpy(data->Floor2, CT2A(cs));

	if (m_Base.GetLength() <= LIMIT_MATERIAL) cs = m_Base;
	else cs = m_Base.Left(LIMIT_MATERIAL);
	strcpy(data->Base, CT2A(cs));

	if (m_WallExt.GetLength() <= LIMIT_MATERIAL) cs = m_WallExt;
	else cs = m_WallExt.Left(LIMIT_MATERIAL);
	strcpy(data->WallExt, CT2A(cs));

	if (m_WallInt.GetLength() <= LIMIT_MATERIAL) cs = m_WallInt;
	else cs = m_WallInt.Left(LIMIT_MATERIAL);
	strcpy(data->WallInt, CT2A(cs));

	if (m_WallFin.GetLength() <= LIMIT_MATERIAL) cs = m_WallFin;
	else cs = m_WallFin.Left(LIMIT_MATERIAL);
	strcpy(data->WallFin, CT2A(cs));

	if (m_Ceiling1.GetLength() <= LIMIT_MATERIAL) cs = m_Ceiling1;
	else cs = m_Ceiling1.Left(LIMIT_MATERIAL);
	strcpy(data->Ceiling1, CT2A(cs));

	if (m_Ceiling2.GetLength() <= LIMIT_MATERIAL) cs = m_Ceiling2;
	else cs = m_Ceiling2.Left(LIMIT_MATERIAL);
	strcpy(data->Ceiling2, CT2A(cs));

	if (m_Remark.GetLength() <= LIMIT_MATERIAL) cs = m_Remark;
	else cs = m_Remark.Left(LIMIT_MATERIAL);
	strcpy(data->Remark, CT2A(cs));

	data->Height = m_Height;
	data->Area = m_Area;

	m_DataList.Save(data);
	m_Modify = false;

}

void CTextDlg::InitNewProject(CString NewProject) 
{
	if (m_Modify) SaveDataRecord();

	m_ComboProject.AddString(NewProject.GetBuffer(NewProject.GetLength()));

	m_Project = NewProject;

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
	_tsplitpath(m_DataPath, drive, dir, fname, ext);	

	// 새로 정의된 프로젝트이므로 기존 프로젝트에서 상속받는다.
	CProjDlg dlg;
	dlg.m_Project = NewProject;
	int status = dlg.DoModal();
	if (status == IDOK) {
		CString source;
		source = dlg.m_Project;
		if (source.GetLength() > 0) {
			TCHAR src[_MAX_PATH], des[_MAX_PATH];	
			_tmakepath(src, drive, dir, source.GetBuffer(source.GetLength()), ext);	
			_tmakepath(des, drive, dir, NewProject.GetBuffer(NewProject.GetLength()), ext);	
			
			if (::CopyFile(src, des, FALSE)) {
				CString msg;
				msg.Format(_T("%s 에서\n%s 으로 상속 완료."), src, des);	
				AfxMessageBox(msg);
			}

		}
	}
	
	//_makepath(m_DataPath, drive, dir, NewProject.GetBuffer(NewProject.GetLength()), ext);
	_stprintf(m_DataPath, _T("%s\\%s%s"), acpxDataLocation(8), NewProject.GetBuffer(0), ext); // modified by lado	
	m_Project = NewProject;

	m_DataList.Close(); // 기존에 open된 project close

	m_DataList.Open(m_DataPath, OPEN_ALWAYS, sizeof(tROOMHEAD));
	if (m_DataList.GetLastRecordNo() == 0) {
		m_DataHead->code = -1;
		m_DataList.SaveHead(m_DataHead);
	}
	else m_DataList.ReadHead(m_DataHead);

	m_DataList.IndexMake(m_DataHead->code);
	m_Modify = false;

	InitDataListBox();	
}

//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
void CTextDlg::PutDataEditBox(int index) 
{
	tROOMRECORD *data;
	data = m_DataList.Goto(index);
	if (!data) return;

	m_RoomNo = CA2T(data->RoomNo);
	m_RoomName = CA2T(data->RoomName);
	m_Floor1 = CA2T(data->Floor1);
	m_Floor2 = CA2T(data->Floor2);
	m_Base = CA2T(data->Base);
	m_WallExt = CA2T(data->WallExt);
	m_WallInt = CA2T(data->WallInt);
	m_WallFin = CA2T(data->WallFin);
	m_Ceiling1 = CA2T(data->Ceiling1);
	m_Ceiling2 = CA2T(data->Ceiling2);
	m_Remark = CA2T(data->Remark);
	m_Height = data->Height;
	m_Area = data->Area;

	UpdateData(FALSE); // EditBox에 출력

	//리스트 콘트롤의 index item에 Focus설정.
	LV_ITEM lvi;
	lvi.mask = LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = index;
	lvi.iSubItem = 0;
	lvi.stateMask = 0xFFFF;		// get all state flags
	m_ListCtrl.GetItem(&lvi);
	lvi.state = LVIS_SELECTED | LVIS_FOCUSED;
	m_ListCtrl.SetItem(&lvi);	
}


void CTextDlg::OnKillfocusEditRoomno() 
{
	if (m_Modify) SaveDataRecord();
	
	CString string;
	GetDlgItem(IDC_EDIT_ROOMNO)->GetWindowText(string);
	if (string.IsEmpty()) {
		PutDataEditBox(m_ListCurId);
		return;
	}
	else if (string.Left(1) == _T(" "))
	{
		PutDataEditBox(m_ListCurId);
		return;
	}

	tROOMRECORD *data = m_DataList.CurPtr();
	if (data) 
	{
		//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
		if (string.CompareNoCase(CA2T(data->RoomNo)) == 0) return;
	}
	data = NULL;

	LV_FINDINFO *pFindInfo = new LV_FINDINFO;
	pFindInfo->flags = LVFI_STRING;
	pFindInfo->psz = string.GetBuffer(string.GetLength());

	int id = m_ListCtrl.FindItem(pFindInfo);
	if (id == -1) {
		CString msg;
		msg.Format(_T("[ %s ] 새로운 실번호를 등록 하겠습니까.?"), string);
		if (AfxMessageBox(msg, MB_YESNO) == IDYES) {
			data = new tROOMRECORD;
			
			CString cs;
			if (string.GetLength() <= LIMIT_ROOMNO) cs = string;
			else cs = string.Left(LIMIT_ROOMNO);
//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
			memset(data->RoomNo, 0, sizeof(data->RoomNo));
			strcpy(data->RoomNo, CT2A(cs));
			memset(data->RoomName, 0, sizeof(data->RoomName));
			memset(data->Floor1, 0, sizeof(data->Floor1));
			memset(data->Floor2, 0, sizeof(data->Floor2));
			memset(data->Base, 0, sizeof(data->Base));
			memset(data->WallExt, 0, sizeof(data->WallExt));
			memset(data->WallInt, 0, sizeof(data->WallInt));
			memset(data->WallFin, 0, sizeof(data->WallFin));
			memset(data->Ceiling1, 0, sizeof(data->Ceiling1));
			memset(data->Ceiling2, 0, sizeof(data->Ceiling2));
			memset(data->Remark, 0, sizeof(data->Remark));

			data->Height = 0.0;
			data->Area = 0.0;
			data->deleted = false;
			data->Count = 0;
			data->prev = -1;
			data->next = -1;
			data->code = -1;
			m_DataList.AddSort(data, NULL);
			int TopCode = m_DataList.GetTopCode();
			if (TopCode != m_DataHead->code) {
				m_DataHead->code = TopCode;
				m_DataList.SaveHead(m_DataHead);
			}
			delete data;
			
			InitDataListBox();
			
			id = m_ListCtrl.FindItem(pFindInfo);
			m_ListCurId = id;
			m_Modify = true;
		}
	}
	else m_ListCurId = id;

	delete pFindInfo;

	PutDataEditBox(m_ListCurId);

}


//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
void CTextDlg::OnKillfocusEditRoomname() 
{
	tROOMRECORD *data = m_DataList.CurPtr();
	if (!data) return;

	CString string;
	m_EditRoomName.GetWindowText(string);

	if (string.CompareNoCase(CA2T(data->RoomName)) == 0) return;

	//수정되었으면 DataRecord에 복사하고 List목록을 수정한다.
	strcpy(data->RoomName, CT2A(string));	// _tcscpy(data->RoomName, string.GetBuffer(string.GetLength()));

	m_ListCtrl.SetItemText(m_DataList.CurNo(), 1, CA2T(data->RoomName));

	m_Modify = true;

}

void CTextDlg::OnPopRoomname() 
{
	if (m_DataList.CurPtr()==NULL)	{	//-- by iknow... 2003.05.30 --// 예외처리.
		AfxMessageBox(_T("실번호를 먼저 등록해 주십시오!"));	
		return;
	}

	CSample dlg;
	dlg.InitializeSample(IDM_ROOMNAME, _T("실명 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_RoomName = dlg.getText();	
	m_EditRoomName.SetWindowText(m_RoomName);

	m_ListCtrl.SetItemText(m_DataList.CurNo(), 1, m_RoomName);
	m_Modify = true;
}

void CTextDlg::OnPopFloor1() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_FLOOR, _T("바닥 바탕재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_Floor1 = dlg.getText();	
	m_EditFloor1.SetWindowText(m_Floor1);
	m_Modify = true;
}

void CTextDlg::OnPopFloor2() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_FLOOR, _T("바닥 마감재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_Floor2 = dlg.getText();	
	m_EditFloor2.SetWindowText(m_Floor2);
	m_Modify = true;
	
}

void CTextDlg::OnPopWallext() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_WALL, _T("외측벽 바탕재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_WallExt = dlg.getText();	
	m_EditWallExt.SetWindowText(m_WallExt);
	m_Modify = true;	
}

void CTextDlg::OnPopWallfin() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_WALL, _T("벽 마감재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_WallFin = dlg.getText();	
	m_EditWallFin.SetWindowText(m_WallFin);
	m_Modify = true;	
}

void CTextDlg::OnPopWallint() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_WALL, _T("내측벽 바탕재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_WallInt = dlg.getText();	
	m_EditWallInt.SetWindowText(m_WallInt);
	m_Modify = true;	
}

void CTextDlg::OnPopBase() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_BASE, _T("걸레받이 재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_Base = dlg.getText();	
	m_EditBase.SetWindowText(m_Base);
	m_Modify = true;	
}

void CTextDlg::OnPopCeiling1() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_CEILING, _T("천정 바탕재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_Ceiling1 = dlg.getText();	
	m_EditCeiling1.SetWindowText(m_Ceiling1);
	m_Modify = true;	
}

void CTextDlg::OnPopCeiling2() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_CEILING, _T("천정 마감재료 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_Ceiling2 = dlg.getText();	
	m_EditCeiling2.SetWindowText(m_Ceiling2);
	m_Modify = true;	
}

void CTextDlg::OnPopRemark() 
{
	CSample dlg;
	dlg.InitializeSample(IDM_REMARK, _T("비고 목록"));	
	int status = dlg.DoModal();
	if (status != IDOK) return;
	m_Remark = dlg.getText();	
	m_EditRemark.SetWindowText(m_Remark);
	m_Modify = true;

}

void CTextDlg::OnButtonFloor() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	if (m_Floor1.IsEmpty() && m_Floor2.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 재료명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_FLOOR;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();

}

void CTextDlg::OnButtonBase() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	if (m_Base.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 재료명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_BASE;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();
	
}

void CTextDlg::OnButtonWallext() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	if (m_WallExt.IsEmpty() && m_WallFin.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 재료명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_WALLEXT;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();	
}

void CTextDlg::OnButtonWallint() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	if (m_WallInt.IsEmpty() && m_WallFin.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 재료명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_WALLINT;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();
	
}

void CTextDlg::OnButtonCeiling() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	if (m_Ceiling1.IsEmpty() && m_Ceiling2.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 재료명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_CEILING;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();
	
}

void CTextDlg::OnButtonConfig() 
{
	//CConfigDlg dlg;
	pCFG.DoModal();
}

void CTextDlg::OnButtonRoomName() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	if (m_RoomName.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 실명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_ROOMNAME;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();
	
}

void CTextDlg::OnKillfocusEditArea() 
{
	m_Modify = true;
}

void CTextDlg::OnKillfocusEditHeight() 
{
	m_Modify = true;
}

void CTextDlg::OnButtonRoomFin() 
{
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	if (m_RoomName.IsEmpty()) {
		AfxMessageBox(_T("도면에 쓸 실명이 없습니다.!"));	
		return;
	}
	m_Order = IDO_ROOMFIN;
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));
	else CDialog::OnCancel();
	
	CDialog::OnOK();
}

void CTextDlg::OnButtonRegen() 
{
	if (acDocManager->documentCount() > 1) {
		AfxMessageBox(
			_T("도면을 하나만 남기고 닫아 주시기 바랍니다.\n그 후 다시 실행해 주십시요.")
			, MB_ICONINFORMATION);
		return;
	}
	if (m_ListCurId == -1) return;
	if (m_Modify) SaveDataRecord();
	
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.5.4 --//
	CRegenDlg RegenDlg;
	int status = RegenDlg.DoModal();
	if (status == IDOK) {
		m_Order = IDO_REGEN;
		CDialog::OnOK();
	}

}

void CTextDlg::OnChangeEditMaterial() 
{
	m_Modify = true;	
}

void CTextDlg::OnButtonPrint() 
{
	if (m_Modify) SaveDataRecord();
	
	tROOMRECORD *data = m_DataList.Goto(m_ListCurId);
	if (data) memcpy(pDATA, data, sizeof(tROOMRECORD));

	CInfoPrintView print;
	print.SetInfoPrintView(1, m_DataList);
	print.Printing();

}

void CTextDlg::OnButtonInfo() 
{
	if (m_Modify) SaveDataRecord();
	
	m_Order = IDO_INFO;
	CDialog::OnOK();

}
