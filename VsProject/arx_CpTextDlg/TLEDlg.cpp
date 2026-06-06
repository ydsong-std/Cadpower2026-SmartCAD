// TLEDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TLEDlg.h"
#include <direct.h>
//#include "profilefunc.h"
//#include "cpReg.h"
//#include "CpVersion.h" // modified by lado

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTLEDlg dialog


CTLEDlg::CTLEDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTLEDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CTLEDlg)
	m_boxchk = TRUE;
	m_height = 3.0;
	m_halign = 0;
	m_HMAR = 100.0;
	m_VMAR = 100.0;
	m_valign = 0;
	//}}AFX_DATA_INIT
	_TREESTATUS = _NONE;
//	CPReg cpReg;
//	m_initPath = cpReg.Location();
//	if (m_initPath.Right(1) != "\\") m_initPath += "\\";
//	m_initPath += "Info\\TLIB";
	m_initPath = acpxDataLocation(8) + _T("\\TLIB"); // modified by lado 
	m_lastPath.Empty();
}

CTLEDlg::~CTLEDlg()
{
	if (m_treeimg)
		m_treeimg.DeleteImageList();
}

void CTLEDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CTLEDlg)
	DDX_Control(pDX, IDC_STYLE, m_stylecombo);
	DDX_Control(pDX, IDC_LIST, m_listctrl);
	DDX_Control(pDX, IDC_KIND, m_kindctrl);
	DDX_Check(pDX, IDC_BOX_CHK, m_boxchk);
	DDX_Text(pDX, IDC_HEIGHT, m_height);
	DDX_Radio(pDX, IDC_HJ1, m_halign);
	DDX_Text(pDX, IDC_HOR_MARGIN, m_HMAR);
	DDX_Text(pDX, IDC_VER_MARGIN, m_VMAR);
	DDX_Radio(pDX, IDC_VJ1, m_valign);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CTLEDlg, CDialog)
	//{{AFX_MSG_MAP(CTLEDlg)
	ON_NOTIFY(TVN_BEGINLABELEDIT, IDC_KIND, OnBeginlabeleditKind)
	ON_NOTIFY(TVN_ENDLABELEDIT, IDC_KIND, OnEndlabeleditKind)
	ON_NOTIFY(TVN_ITEMEXPANDED, IDC_KIND, OnItemexpandedKind)
	ON_NOTIFY(TVN_SELCHANGED, IDC_KIND, OnSelchangedKind)
	ON_BN_CLICKED(IDC_KINDNEW, OnKindnew)
	ON_BN_CLICKED(IDC_KINDMOD, OnKindmod)
	ON_BN_CLICKED(IDC_KINDDEL, OnKinddel)
	ON_BN_CLICKED(IDC_LISTNEW, OnListnew)
	ON_BN_CLICKED(IDC_LISTMOD, OnListmod)
	ON_BN_CLICKED(IDC_LISTDEL, OnListdel)
	ON_BN_CLICKED(IDC_LISTCLEAR, OnListclear)
	ON_BN_CLICKED(IDC_LISTADDDWGTEXT, OnListadddwgtext)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTLEDlg message handlers

//-- by iknow... 2003.09.04 --//
BOOL CTLEDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message==WM_KEYDOWN) {
		switch (pMsg->wParam) {
		case VK_DELETE:
			if (GetFocus() == GetDlgItem(IDC_KIND))
				OnKinddel();
			else
				OnListdel();
			break;
//-- by iknow... 2004.04.23 --//
//		case VK_SPACE:		
//			OnOK();
//			break;
		default:
			break;
		}		
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CTLEDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.


	InitImageBtn();

	m_treeimg.Create(IDB_TREEIMAGE, 16, 1, RGB(255,0,255));

	m_listctrl.SetMulti(false);//에디터 작업후 중복 등록 불허
	m_kindctrl.SetImageList(&m_treeimg, TVSIL_NORMAL);

	m_kindctrl.InsertItem(_T("분류"), 0, 1); 
	m_kindctrl.Select(m_kindctrl.GetRootItem(), TVGN_CARET);
	
	FindDirectory(m_initPath, m_kindctrl.GetRootItem());
	m_kindctrl.Expand(m_kindctrl.GetRootItem(), TVE_EXPAND);

	//ListBox의 내용은 자동 로드됨 (폴더 체인지 메세지 때문에...)

	InitTextStyle();

//-- by iknow... 2004.04.23 --//
	LoadProfile();
	int index = m_stylecombo.FindString(-1, m_textstyle);
	if (m_stylecombo.SetCurSel(index) == CB_ERR)
		m_stylecombo.SetCurSel(0);

	UpdateData(false);
	//폴더 갱신
	if (!m_lastPath.IsEmpty()) {
		if (m_lastPath.Right(1) != _T("\\")) m_lastPath += _T("\\"); 
		ExpandPath(m_lastPath); 
	}
	//작업 텍스트 선택
	if (!m_text.IsEmpty() && m_listctrl.GetCount()) {
		int index = m_listctrl.FindString(-1, m_text);
		if (index != LB_ERR) m_listctrl.SetCurSel(index);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CTLEDlg::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	SaveList(m_kindctrl.GetSelectedItem());

	return CDialog::DestroyWindow();
}

void CTLEDlg::OnBeginlabeleditKind(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TV_DISPINFO* pTVDispInfo = (TV_DISPINFO*)pNMHDR;
	// TODO: Add your control notification handler code here
	if (m_kindctrl.GetSelectedItem() == m_kindctrl.GetRootItem())
		*pResult = 1;
	else {
		*pResult = 0;
		_TREESTATUS = _MODIFY;
	}
	*pResult = 0;
}

void CTLEDlg::OnEndlabeleditKind(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TV_DISPINFO* pTVDI = (TV_DISPINFO*)pNMHDR;
	// TODO: Add your control notification handler code here
	int change = pTVDI->item.mask;
	HTREEITEM hti, shti;
	CString str, oldstr;
	TCHAR newstr[256]; 
	shti = m_kindctrl.GetSelectedItem();
	oldstr = m_kindctrl.GetItemText(shti);
	newstr[0] = _T('\0'); 
	/*if (change == 0 && _TREESTATUS == _NEW) {
		change = 1;
		sprintf(newstr, "%s", m_kindctrl.GetItemText(shti));
	} else sprintf(newstr, "%s", pTVDI->item.pszText);*/
	if (change == 1) {
		_stprintf(newstr, _T("%s"), pTVDI->item.pszText); 
		TCHAR *trace=newstr, *tmp=NULL; 
		while (*trace) { // '\\'코드 삭제
			if (*trace == _T('\\')) { 
				tmp = trace+1;
				int i = 0;
				while (*tmp) {
					*(trace+i) = *tmp++;
					i++;
				}
				*(trace+i) = _T('\0'); 
			} else trace++;
		}
		if(!newstr[0]) { //Null 
			*pResult = 0;
			return;
		}
	}
	if (change == 1) {
		hti = shti;
		while (m_kindctrl.GetPrevSiblingItem(hti)) 
			hti = m_kindctrl.GetPrevSiblingItem(hti);
		do {
			str = m_kindctrl.GetItemText(hti); //아이템 정보를 얻어온다.
			if (!str.CompareNoCase(newstr) && hti != shti) { //현재 선택된 노드가 아니라면 다른 노드와 이름 동일
				AfxMessageBox(_T("같은 이름의 폴더가 존재합니다."), MB_ICONSTOP); 
				m_kindctrl.EditLabel(shti); 
				*pResult = 0;
				return;
			}
		} while ((hti = m_kindctrl.GetNextSiblingItem(hti)) != NULL);
		switch (_TREESTATUS) {
		/*case _NEW :
			str = GetFullPath(shti, true);
			if (_mkdir(str.GetBuffer(0)) != 0) {
				AfxMessageBox("폴더 생성이 되지 않았습니다.", MB_ICONWARNING);
				m_kindctrl.DeleteItem(shti);
			} else m_kindctrl.SetItemText(shti, newstr);
			break;*/
		case _MODIFY :
			str = GetFullPath(m_kindctrl.GetParentItem(shti), true);
			oldstr =  str + _T("\\") + oldstr; 
			str = str + _T("\\") + newstr; 
			if (!_trename(oldstr, str)) m_kindctrl.SetItemText(shti, newstr); 
			break;
		}
	}
	_TREESTATUS = _NONE;

	*pResult = 0;
}

void CTLEDlg::OnItemexpandedKind(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	if (pNMTreeView->itemNew.hItem == m_kindctrl.GetRootItem()) {
		UINT state = m_kindctrl.GetItemState(pNMTreeView->itemNew.hItem, 0);
		state = state & TVIS_EXPANDED;
		if (!state) { //Collapsed
			m_kindctrl.DeleteAllItems();
			m_kindctrl.InsertItem(_T("분류"), 0, 1); 
			m_kindctrl.Select(m_kindctrl.GetRootItem(), TVGN_CARET);
			FindDirectory(m_initPath, m_kindctrl.GetRootItem());
		}
	}

	*pResult = 0;
}

void CTLEDlg::OnSelchangedKind(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	if (pNMTreeView->itemOld.hItem) SaveList(pNMTreeView->itemOld.hItem);
	m_listctrl.ResetContent();
	if (_TREESTATUS == _NONE) 
		if (pNMTreeView->itemNew.hItem) LoadList(pNMTreeView->itemNew.hItem);

	*pResult = 0;
}

void CTLEDlg::InitImageBtn()
{
	int nID[14] = {IDC_KINDNEW, IDC_KINDMOD, IDC_KINDDEL,
					IDC_LISTNEW, IDC_LISTMOD, IDC_LISTDEL, 
						IDC_LISTCLEAR, IDC_LISTADDDWGTEXT,
					IDC_HJ1, IDC_HJ2, IDC_HJ3, 
					IDC_VJ1, IDC_VJ2, IDC_VJ3
	};
	int rID[14] = {IDB_INSERT, IDB_MODIFY, IDB_DELETE,
					IDB_INSERT, IDB_MODIFY, IDB_DELETE, IDB_CLEAR1, IDB_ADDDWGTEXT,
					IDB_JUST_LEFT, IDB_JUST_CENTER, IDB_JUST_RIGHT,
					IDB_VJUST_BOTTOM, IDB_VJUST_MIDDLE, IDB_VJUST_TOP
	};
	TCHAR msg[14][50] = {_T("분류 추가\0"), _T("분류 수정\0"), _T("분류 삭제\0"),  
						_T("목록 추가\0"), _T("목록 수정\0"), _T("목록 삭제\0"),   
							_T("목록 모두 삭제\0"), _T("도면 Text 추가\0"),  
						_T("좌측 정렬\0"), _T("중앙 정렬\0"), _T("우측 정렬\0"),  
						_T("아래 정렬\0"), _T("중간 정렬\0"), _T("위쪽 정렬\0")  
	};
	for (int i=0; i<14; i++) {
		m_image[i].SetInfo(nID[i], this, rID[i], false);
		m_image[i].SetToolTip(msg[i]);
	}
}

void CTLEDlg::FindDirectory(CString dir, HTREEITEM htreeitem)
{
	CFileFind ff;
	CString file, findfile;
	HTREEITEM new_htreeitem;
	file.Format(_T("%s\\*.*"), dir); 
	int status = ff.FindFile(file);
	while (status) {
		status = ff.FindNextFile();
		findfile = ff.GetFileName();
		if (ff.IsDirectory()) {
			if (!findfile.CompareNoCase(_T(".")) || !findfile.CompareNoCase(_T(".."))) 
				continue;
			m_item.hItem = htreeitem;
			m_item.mask = TVIF_HANDLE | TVIF_CHILDREN;
			m_item.cchTextMax = 20;
			m_item.cChildren = 1;
			m_kindctrl.SetItem(&m_item);
			new_htreeitem = m_kindctrl.InsertItem(findfile, 2, 3, htreeitem, TVI_SORT);
			file.Format(_T("%s\\%s"), dir, findfile); 
			FindDirectory(file, new_htreeitem);
		}
	}
	ff.Close(); // added by lado
}

void CTLEDlg::ExpandPath(CString path)
{
	HTREEITEM hti = m_kindctrl.GetRootItem(), rhti;
	if (hti == NULL) return;
	
	TCHAR Drive[_MAX_DRIVE]; 
	TCHAR Path[_MAX_PATH]; 
	TCHAR Filename[_MAX_FNAME]; 
	TCHAR Ext[_MAX_EXT]; 
	_tsplitpath(path.GetBuffer(path.GetLength()), Drive, Path, Filename, Ext); 
	// '\\' 앞에 붙은 코드를 없앤다.
	if (Path[0] == _T('\\')) _stprintf(Path, _T("%s"), &Path[1]); 

	if (!Path[0]) return;
	CString item;
	do { 
		rhti = FindPath(hti, path);
		if (rhti != NULL) {
			m_kindctrl.EnsureVisible(rhti); //경로가 화면에 보이게..
			m_kindctrl.Select(rhti, TVGN_CARET); //선택.
			return;
		}
	} while ((hti = m_kindctrl.GetNextSiblingItem(hti)) != NULL); //같은 레벨....
}

HTREEITEM CTLEDlg::FindPath(HTREEITEM hti, CString path)
{
	CString cDir, pDir; //cDir(현재 찾아야할 경로), pDir(찾은후 내려가야 할 경로)
	int index;
	index = path.Find(_T('\\')); 
	cDir = path.Left(index);
	pDir = path.Right(path.GetLength() - index - 1);

	if (cDir.IsEmpty()) return hti;
	//Expand(hti, TVE_EXPAND);
	hti = m_kindctrl.GetChildItem(hti);
	if (hti == NULL) return NULL; //자식 노드가 없을경우...
	CString item;
	do {
		item = m_kindctrl.GetItemText(hti); //아이템 정보를 얻어온다.
		if (!cDir.CompareNoCase(item)) {
			if (pDir.IsEmpty()) return hti;
			return FindPath(hti, pDir);
		}
	} while ((hti = m_kindctrl.GetNextSiblingItem(hti)) != NULL);
	return NULL;
}

CString CTLEDlg::GetFullPath(HTREEITEM htreeitem, bool full)
{
    HTREEITEM hParent;
    CString strResult;
	if (m_kindctrl.GetRootItem() == htreeitem)
		strResult.Empty();
	else strResult = m_kindctrl.GetItemText(htreeitem);
	CString string;

    while ((hParent = m_kindctrl.GetParentItem (htreeitem)) != NULL &&
		hParent != m_kindctrl.GetRootItem()) {
        string = m_kindctrl.GetItemText (hParent);
        if (string.Right (1) != _T("\\")) 
            string += _T("\\"); 
        strResult = string + strResult;
        htreeitem = hParent;
    }
	if (full) {
		if (m_initPath.Right(1) != _T("\\")) m_initPath += _T("\\"); 
		strResult = m_initPath + strResult;
	}

    return strResult;
}

void CTLEDlg::OnKindnew() 
{
	// TODO: Add your control notification handler code here
	HTREEITEM hItem;
	hItem = m_kindctrl.GetChildItem(m_kindctrl.GetSelectedItem());
	CString str, newName;
	int count=2;
	newName = _T("새 폴더"); 
	if (hItem) {
		do {
			str = m_kindctrl.GetItemText(hItem); //아이템 정보를 얻어온다.
			if (!newName.CompareNoCase(str)) { 
				newName.Format(_T("새 폴더 (%d)"), count++); 
				hItem = m_kindctrl.GetChildItem(m_kindctrl.GetSelectedItem());
				continue;
			}
		} while ((hItem = m_kindctrl.GetNextSiblingItem(hItem)) != NULL);
	}
	//미리 폴더를 생성하고 _TREESTATUS는 _MODIFY 속성만 가지게 한다.
	str = GetFullPath(m_kindctrl.GetSelectedItem(), true);
	if (str.Right(1) != _T("\\")) str += _T("\\"); 
	str += newName;
	if (_tmkdir(str.GetBuffer(0)) != 0) { 
		AfxMessageBox(_T("폴더 생성이 되지 않았습니다."), MB_ICONWARNING); 
		return;
	} 

	hItem = m_kindctrl.InsertItem(newName, 2, 3, m_kindctrl.GetSelectedItem(), TVI_SORT);
	m_kindctrl.Select(hItem, TVGN_CARET);
	m_kindctrl.EnsureVisible(hItem);
	m_kindctrl.EditLabel(hItem);
	_TREESTATUS = _MODIFY;
}

void CTLEDlg::OnKindmod() 
{
	// TODO: Add your control notification handler code here
	HTREEITEM hItem = m_kindctrl.GetSelectedItem();
	if (hItem) {
		_TREESTATUS = _MODIFY;
		m_kindctrl.EditLabel(hItem);
	}
}

void CTLEDlg::OnKinddel() 
{
	// TODO: Add your control notification handler code here
	HTREEITEM hItem = m_kindctrl.GetSelectedItem();
	if (hItem == m_kindctrl.GetRootItem()) {
		AfxMessageBox(_T("분류 폴더는 삭제할 수 없습니다."), MB_ICONSTOP); 
		return;
	}
	if (hItem) {
		CString str;
		str.Format(_T("%s 폴더를 삭제하시겠습니까?"), m_kindctrl.GetItemText(hItem)); 
		int status = AfxMessageBox(str+_T("\n(주의:폴더내부의 모든 내용 삭제)"),  
			MB_YESNO | MB_ICONQUESTION);
		if (status != IDYES) return;
		str = GetFullPath(hItem, true);
		if (DeleteFolder(str))
			DeleteTreeItem(hItem);
		else {
			AfxMessageBox(_T("폴더의 내용을 전부 삭제하지 못했습니다."), MB_ICONSTOP); 
		}
	}
}

BOOL CTLEDlg::DeleteFolder(CString path)
{
	CFileFind ff;
	CString file, findfile;
	file.Format(_T("%s\\*.*"), path); 
	int status = ff.FindFile(file);
	while (status) {
		status = ff.FindNextFile();
		findfile = ff.GetFileName();
		if (ff.IsDirectory()) {
			if (!findfile.CompareNoCase(_T(".")) || !findfile.CompareNoCase(_T(".."))) 
				continue;
			file.Format(_T("%s\\%s"), path, findfile); 
			if (!DeleteFolder(file)) return FALSE;
		} else {
			if (_tremove(ff.GetFilePath())) return FALSE;//성공 0 
		}
	}
	ff.Close(); // added by lado

	if (!RemoveDirectory(path)) return FALSE;//실패 0
	return TRUE;
}

void CTLEDlg::DeleteTreeItem(HTREEITEM hParent)
{
    HTREEITEM hItem;

    if ((hItem = m_kindctrl.GetChildItem (hParent)) == NULL) {
		hItem = m_kindctrl.GetParentItem(hParent);
		m_kindctrl.DeleteItem(hParent);
		m_kindctrl.Select(hItem, TVGN_CARET);
        return;
	}

    do {
        HTREEITEM hNextItem = m_kindctrl.GetNextSiblingItem (hItem);
		DeleteTreeItem(hItem);
        hItem = hNextItem;
    } while (hItem != NULL);

	hItem = m_kindctrl.GetParentItem(hParent);
	m_kindctrl.DeleteItem(hParent);
	m_kindctrl.Select(hItem, TVGN_CARET);
}

void CTLEDlg::OnListnew() 
{
	// TODO: Add your control notification handler code here
	int count = m_listctrl.GetCount();
	CString str, newName;
	int num=2;
	newName.Format(_T("새 이름")); 
	for (int i=0; i<count; i++) {
		m_listctrl.GetText(i, str);
		if (!newName.CompareNoCase(str)) {
			newName.Format(_T("새 이름 (%d)"), num++); 
			i=0;
		}
	}
	int index = m_listctrl.AddString(newName);
	m_listctrl.SetCurSel(index);
	m_listctrl.Edit(index);
}

void CTLEDlg::OnListmod() 
{
	// TODO: Add your control notification handler code here
	int index = m_listctrl.GetCurSel();
	if (index == LB_ERR) return;
	m_listctrl.Edit(index);
}

void CTLEDlg::OnListdel() 
{
	// TODO: Add your control notification handler code here
	int index = m_listctrl.GetCurSel();
	if (index == LB_ERR) return;
	m_listctrl.DeleteString(index);
	index--;
	if (index == -1 && m_listctrl.GetCount()) index = 0;
	if (index != -1) m_listctrl.SetCurSel(index);
}

void CTLEDlg::OnListclear() 
{
	// TODO: Add your control notification handler code here
	if (!m_listctrl.GetCount()) return;
	int status = AfxMessageBox(_T("목록을 다 지우시겠습니까?"), MB_ICONQUESTION | MB_YESNO); 
	if (status != IDYES) return;
	m_listctrl.ResetContent();	
}

void CTLEDlg::OnListadddwgtext() 
{
	// TODO: Add your control notification handler code here
	UpdateData(true);
	CWnd *pWnd = CWnd::FromHandle(adsw_acadMainWnd());

	pWnd->EnableWindow(true);
	EnableWindow(false);
	ShowWindow(SW_HIDE);
	CString text;
	if (GetDwgText(text)) {
		if (!text.IsEmpty()) {
			int index = m_listctrl.FindString(-1, text);
			if (index == LB_ERR)
				m_listctrl.AddString(text);
			else AfxMessageBox(_T("이미 등록되어 있습니다."), MB_ICONINFORMATION); 
		}
	}
	pWnd->EnableWindow(false);
	EnableWindow(true);
	ShowWindow(SW_SHOW);
}

void CTLEDlg::OnOK() 
{
	// TODO: Add extra validation here
	if (_TREESTATUS != _NONE) {
		m_kindctrl.SetFocus();
		return;
	}
//-- by iknow... 2003.09.05 --//
//	if (GetFocus() != GetDlgItem(IDOK)) return;
	UpdateData(true);
	m_textstyle = _T("STANDARD"); 
	if (m_stylecombo.GetCurSel() != CB_ERR) 
		m_stylecombo.GetLBText(m_stylecombo.GetCurSel(), m_textstyle);
	int index = m_listctrl.GetCurSel();
	if (index == LB_ERR) {
		AfxMessageBox(_T("입력할 문자를 선택해 주십시요."), MB_ICONSTOP); 
		return;
	}
	m_listctrl.GetText(index, m_text);
	SaveProfile();
	CDialog::OnOK();
}

void CTLEDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	if (GetFocus() == GetDlgItem(IDCANCEL))
		CDialog::OnCancel();
	if (_TREESTATUS != _NONE) {
		m_kindctrl.SetFocus();
		return;
	}
	CDialog::OnCancel();
}

void CTLEDlg::SaveList(HTREEITEM hItem)
{
	if (hItem == NULL) return;
	int count = m_listctrl.GetCount();
	CString inifile = GetFullPath(hItem, true) + _T("\\TLE.DAT"), str; 
	if (!count) {
		CFileFind ff;
		if (ff.FindFile(inifile)) _tremove(inifile); //파일 삭제 
		return;
	}
	
	TCHAR Section[50] = _T("Text List"), Title[50]; 
	str.Format(_T("%d"), count); 
	_SavePro(Section, _T("COUNT"), count, inifile); 
	for (int i=0; i<count; i++) {
		m_listctrl.GetText(i, str);
		_stprintf(Title, _T("ITEM%d"), i); 
		_SavePro(Section, Title, str, inifile);
	}
}

void CTLEDlg::LoadList(HTREEITEM hItem)
{
	if (hItem == NULL) return;
	m_listctrl.ResetContent();
	int count;
	CString inifile = GetFullPath(hItem, true) + _T("\\TLE.DAT"), str; 
	TCHAR Section[50] = _T("Text List"), Title[50]; 
	_LoadPro(Section, _T("COUNT"), count, 0, inifile); 
	
	for (int i=0; i<count; i++) {
		_stprintf(Title, _T("ITEM%d"), i); 
		_LoadPro(Section, Title, str, _T(""), inifile); 
		if (!str.IsEmpty()) 
			m_listctrl.AddString(str);
	}
	if (m_listctrl.GetCount()) m_listctrl.SetCurSel(0);
}


void CTLEDlg::SaveProfile()
{
	//CString inifile = _GetINIDlgFile();
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile = "Info\\" + _GetDlgInfoFile();
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado 
	TCHAR section[50] = _T("Text Library"); 

	m_lastPath = GetFullPath(m_kindctrl.GetSelectedItem(), false);
	_SavePro(section, _T("BOXCHK"), m_boxchk, inifile); 
	_SavePro(section, _T("TEXTHEIGHT"), m_height, inifile); 
	_SavePro(section, _T("HOR_ALIGN"), m_halign, inifile); 
	_SavePro(section, _T("VER_ALIGN"), m_valign, inifile); 
	_SavePro(section, _T("HOR_MARGIN"), m_HMAR, inifile); 
	_SavePro(section, _T("VER_MARGIN"), m_VMAR, inifile); 
	_SavePro(section, _T("WORKPATH"), m_lastPath, inifile); 
	_SavePro(section, _T("WORKTEXT"), m_text, inifile); 
	_SavePro(section, _T("TEXTSTYLE"), m_textstyle, inifile);	//-- by iknow... 2003.09.04 --//  
	
}

void CTLEDlg::LoadProfile()
{
	//CString inifile = _GetINIDlgFile();
//	CPReg cpReg;
//	CString inifile;
//	inifile = cpReg.Location();
//	if (inifile.Right(1) != "\\") inifile += "\\";
//	inifile = "Info\\" + _GetDlgInfoFile();
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); // modified by lado 
	TCHAR section[50] = _T("Text Library");  

	_LoadPro(section, _T("BOXCHK"), m_boxchk, m_boxchk, inifile);  
	_LoadPro(section, _T("TEXTHEIGHT"), m_height, m_height, inifile);  
	_LoadPro(section, _T("HOR_ALIGN"), m_halign, m_halign, inifile);  
	_LoadPro(section, _T("VER_ALIGN"), m_valign, m_valign, inifile);  
	_LoadPro(section, _T("HOR_MARGIN"), m_HMAR, m_HMAR, inifile);  
	_LoadPro(section, _T("VER_MARGIN"), m_VMAR, m_VMAR, inifile);  
	_LoadPro(section, _T("WORKPATH"), m_lastPath, m_lastPath, inifile);  
	_LoadPro(section, _T("WORKTEXT"), m_text, m_text, inifile);  
	_LoadPro(section, _T("TEXTSTYLE"), m_textstyle, m_textstyle, inifile);	//-- by iknow... 2003.09.04 --//  
}

////////////////////For Arx/////////////////////////////////////////

void CTLEDlg::InitTextStyle()
{
	Acad::ErrorStatus      es;
	AcDbTextStyleTable *pTable;
	AcDbTextStyleTableIterator *pIter;
	AcDbTextStyleTableRecord *pRecord;
	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	} 
	TCHAR *str=NULL;  
	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}
		pRecord->getName(str);
		m_stylecombo.AddString(str);
		pRecord->close();
	}
	delete pIter;
	pTable->close();
}

void _removeMTextSpecialCode(TCHAR *text); 
void _removeTextSpecialCode(TCHAR *text);  

BOOL CTLEDlg::GetDwgText(CString & text)
{
	ads_name ename;
	int status;
	ads_point pt;
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	TCHAR *str=NULL;  

	while (1) {
		status = EntSel(_T("\n문자 선택: "), ename, pt); 
		if (status == RTCAN) return FALSE;
		if (status != RTNORM) continue;
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : ObjectID를 획득하지 못했습니다.")); 
			return FALSE;
		}
		if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : Entity를 획득하지 못했습니다.")); 
			return FALSE;
		}
		if (pEnt->isKindOf(AcDbText::desc())) break;
		if (pEnt->isKindOf(AcDbMText::desc())) break;
		pEnt->close();
	}

	if (pEnt->isKindOf(AcDbText::desc())) { //Text
		pText = (AcDbText *)AcDbEntity::cast(pEnt);
		if (pText == NULL) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> : Casting fail.(AcDbText)")); 
			return FALSE;
		}
		str = pText->textString();
		pEnt->close();
		//_removeTextSpecialCode(str);
	} else { //MText
		ads_printf(_T("\n<*INFOMATION*> MText의 특수 코드들은 삭제되었습니다.")); 
		pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
		if (pMText == NULL) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> : Casting fail.(AcDbMText)")); 
			return FALSE;
		}
		str = pMText->contents();
		pEnt->close();
		_removeMTextSpecialCode(str);
	}
	if (*str) {
		text =  str; // x64...
		free(str);
	} else text.Empty();
	
	return TRUE;
}

void _removeMTextSpecialCode(TCHAR *text) 
{
	TCHAR *str=NULL; 
	CString t;
	bool slash;
	bool defineFont;

	str = text;
	slash = false;
	defineFont = false;
	t.Empty();
	while (*str) {
		if (*str == _T('\\') && !defineFont) { 
			slash = true;
		} else {
			if (slash && (*str == _T('F') || *str == _T('f'))) { 
				defineFont = true;
			} else if (slash && *str == _T('L')); //start underline code   
			else if (slash && *str == _T('l')); //end underline code    
			else if (slash && (*str == _T('P') || *str == _T('p')))  
				t += _T(" "); //new line code -> Space    
			else {
				if (defineFont) {
					if (*str == _T(';')) defineFont = false;   
				} else {
					t.Format(_T("%s%c"), t, *str); 
				} //end if
			} //end else
			slash = false;
		}
		str++;
	}//end while
	_tcscpy(text, t.GetBuffer(t.GetLength()));  
}
/*
void _removeTextSpecialCode(char *text)
{
	char *str;
	bool Per1, Per2;
	Per1 = Per2 = false;
	str = text;
	while (*str) {
		if (*str == '%') {
			if (!Per1) Per1 = true;
			else if (!Per2) Per2 = true;
		} else if (Per1 && Per2) {
			switch (*str) {
			case 'U' : case 'u' :
			case 'O' : case 'o' :
			case 'D' : case 'd' :
			case 'P' : case 'p' :
			case 'C' : case 'c' :
			case '%' :
			}
			Per1 = Per2 = false;
		} else {
		}
		str++;
	}
}*/
