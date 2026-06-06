// OneKeyDlg.cpp : implementation file
//

#include "stdafx.h"
#include <adslib.h>
#include "OneKeyDlg.h"

//#include "profilefunc.h"
//#include "CpVersion.h" // added by lado


//extern CString m_OriginPgp; // 쓰지도 않으면서... - blocked by lado

int FindOneKeyName(void *pOneKey, void *pszKeyName)
{
	tONEKEY *pKey = (tONEKEY *)pOneKey;
	TCHAR *pName = (TCHAR *)pszKeyName;	
	return(pKey->name.CompareNoCase(pName));
}

/////////////////////////////////////////////////////////////////////////////
// COneKeyDlg dialog

//IMPLEMENT_LAYOUT(COneKeyDlg);		//-- by iknow... 2006.5.25 --//

COneKeyDlg::COneKeyDlg(CWnd* pParent /*=NULL*/)
	: CResizingDialog(COneKeyDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(COneKeyDlg)
	//}}AFX_DATA_INIT
	//SetRegKey("SOFTWARE\\NCP\\CP\\Arx\\CpOneKey\\WindowSize");
	SetRegKey(acpxProductKey()+_T("\\CpOneKey\\WindowSize")); // modified by lado	
	SetControlInfo(IDC_STATIC_1,	ANCHORE_LEFT);
	SetControlInfo(IDC_COMBO1,	ANCHORE_TOP);
	SetControlInfo(IDC_CURPGP,	ANCHORE_TOP);
	
	SetControlInfo(IDC_LIST1,	RESIZE_HOR | RESIZE_VER);

	SetControlInfo(IDC_BUTTON_CATEGORY,ANCHORE_LEFT | ANCHORE_BOTTOM);
	SetControlInfo(IDC_BUTTON_INSERT, ANCHORE_BOTTOM);
	SetControlInfo(IDC_BUTTON_DELETE, ANCHORE_BOTTOM);
	SetControlInfo(IDC_BUTTON_SAVE, ANCHORE_BOTTOM);
	SetControlInfo(IDOK, ANCHORE_BOTTOM | ANCHORE_RIGHT);
	SetControlInfo(IDCANCEL, ANCHORE_BOTTOM | ANCHORE_RIGHT);

	//-- by iknow... 2006.6.20 --// autocad lt 2007 지원
	m_DefaultPgp = L"SmartCAD";
}

COneKeyDlg::~COneKeyDlg()
{
	m_OneKeyList.FreeAll();
	m_TypeList.FreeAll();
}

void COneKeyDlg::DoDataExchange(CDataExchange* pDX)
{
	CResizingDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COneKeyDlg)
	DDX_Control(pDX, IDC_COMBO1, m_ComboTitle);
	DDX_Control(pDX, IDC_BUTTON_SAVE, m_BtnSave);
	DDX_Control(pDX, IDC_BUTTON_INSERT, m_BtnInsert);
	DDX_Control(pDX, IDC_BUTTON_DELETE, m_BtnDelete);
	DDX_Control(pDX, IDC_BUTTON_CATEGORY, m_BtnCategory);
	DDX_Control(pDX, IDC_LIST1, m_ListCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(COneKeyDlg, CResizingDialog)
	//{{AFX_MSG_MAP(COneKeyDlg)
	ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST1, OnGetdispinfoList1)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_CATEGORY, OnButtonCategory)
	ON_BN_CLICKED(IDC_BUTTON_INSERT, OnButtonInsert)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, OnButtonSave)
	ON_CBN_SELCHANGE(IDC_COMBO1, OnSelChangeCombo1)
	ON_WM_CREATE()
	ON_BN_CLICKED(IDC_CURPGP, OnCurpgp)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_LISTEX_NOTIFY, OnListExNotify)
	ON_MESSAGE(WM_LISTITEM_EDITED, OnEndlabeleditList1)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// COneKeyDlg message handlers

void COneKeyDlg::InitComboPgpFile()
{
	
	//프로그램이 있는 폴더에서 *.pgp파일을 찿아 콤보 콘트롤에 추가 한다.
	TCHAR path[_MAX_PATH];	
	//sprintf(path, "%s2000\\*.pgp", _GetCadpowerFolder());
	//_stprintf(path, _T("%s\\*.pgp"), acpxDataLocation(3)); // modified by lado	
	
	//-ryu code (2009-04-09)
	_stprintf(path, _T("%s\\%s.pgp"), acpxDataLocation(3), m_DefaultPgp);
	
	CString fileTitle;
	CFileFind ff;
	BOOL bOk = ff.FindFile(path);
	while (bOk)	{
		bOk = ff.FindNextFile();
		fileTitle = ff.GetFileTitle();
		if (!fileTitle.IsEmpty() != 0) 
			m_ComboTitle.AddString(fileTitle);
	}
	ff.Close();

	//m_CurrentPgp = "ACAD";
	m_CurrentPgp = m_DefaultPgp;
	//Current로 ComboBox를 SelectString한다.
	m_ComboTitle.SelectString(-1, m_CurrentPgp);
}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void COneKeyDlg::MakeOneKeyList()
{
	m_KeySaved = true;
	m_DeletedKeyId = -1;

	TCHAR path[_MAX_PATH];	
	_stprintf(path, _T("%s\\%s.pgp"), acpxDataLocation(3), m_CurrentPgp); // modified by lado	
	FILE *fp = _tfopen(path, _T("r"));	
	if (fp == NULL) {
		CString msg;
		msg.Format(_T("PGP 파일을 열지 못했습니다.\n%s"), path);	
		AfxMessageBox(msg, MB_ICONSTOP);
		return;
	}

	char buffer[_MAX_PATH], word[_MAX_PATH], func[_MAX_PATH], remark[_MAX_PATH], type[_MAX_PATH];
	int len, i, j;
	strcpy(type, "NONE");

	memset(remark, 0, sizeof(remark));
	while (!feof(fp))
	{
		memset(buffer, 0, sizeof(buffer));
		memset(word, 0, sizeof(word));
		memset(func, 0, sizeof(func));

		fgets(buffer, _MAX_PATH, fp);		
		len = strlen(buffer);

		//Key Kind 
		if (buffer[0] == ';') 
		{	
			if (buffer[1] == '[') 
			{	
				for (j=0, i=2; i<len && buffer[i] != ']'; i++, j++)		
					type[j] = buffer[i];

				type[j] = '\0';	
				if (i != len) 
				{
					tTYPE *pType = new tTYPE;
					pType->name = CA2T(type);
					m_TypeList.Add(pType);
				}
			} else 
			{
				if (strlen(buffer) < 10)	continue;	
				strncpy(word, &buffer[1], 9);
				if (stricmp(word, "$COMMENT:")==0) 
				{	
					strcpy(remark, &buffer[10]);
					remark[strlen(remark)-1] = '\0'; //\n 코드 삭제	
				}
			}
		} 
		else
		{
			char *token=NULL;	
			token = strtok(buffer, ", \t\n\r");	
			i = 0;
			while (token) 
			{
				switch (i) 
				{
				case 0 : strcpy(word, token); break;	
				case 1 : if (*token == '*') strcpy(func, token+1); break;	
				default : break;
				}
				i++;
				token = strtok(NULL, ", \t\n\r");	
			}
			if (strlen(word) > 0 && strlen(func) > 0) 
			{	
				tONEKEY *pKey = new tONEKEY;
				pKey->name = CA2T(word);
				pKey->func = CA2T(func);
				pKey->type = CA2T(type);

				if (remark[0]) 
					pKey->remark=CA2T(remark);
				else 
					pKey->remark.Empty();

				m_OneKeyList.Add(pKey);
				memset(remark, 0, sizeof(remark));
			}
		}
	}
    fclose(fp);
}

int COneKeyDlg::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CResizingDialog::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	return 0;
}

BOOL COneKeyDlg::OnInitDialog() 
{
	CResizingDialog::OnInitDialog();

	//-ryu code (2009-04-09)
	m_Inserted = 0;
	m_Deleted = 0;
	m_KeySaved = false;
	m_KeyEdited = false;

	pDeletedKey = new tONEKEY;
	pDeletedKey->name.Empty();
	pDeletedKey->func.Empty();
	pDeletedKey->type.Empty();
	pDeletedKey->remark.Empty();
	
	//-ryu code (2009-04-09)
	//m_BtnCategory.LoadBitmap(IDB_CATEGORY, false);
	m_BtnInsert.LoadBitmap(IDB_INSERT, false);
	m_BtnDelete.LoadBitmap(IDB_DELETE, false);
	m_BtnSave.LoadBitmap(IDB_SAVE, false);
	
	//-ryu code (2009-04-09)
	//m_BtnCategory.SetToolTip(_T("종류별 보기 On/Off"));	
	m_BtnInsert.SetToolTip(_T("단축 명령에 새로 등록"));	
	m_BtnDelete.SetToolTip(_T("단축 명령에서 삭제"));	
	m_BtnSave.SetToolTip(_T("하드디스크에 저장"));	
	
	m_BtnSave.ShowWindow(SW_HIDE);

	InitComboPgpFile();
	MakeOneKeyList();

	//////////////////////
	CGfxColumnManager *pManager = m_ListCtrl.CreateColumnManager();
	pManager->DefineColumn(0, _T(""), NULL, LVCFMT_LEFT, 0, fhNoSortArrow|fhNoResizeColumn);	
	pManager->DefineColumn(1, _T("Key"), NULL, LVCFMT_LEFT, 60, fhEdit|fhSortAble);	
	pManager->DefineColumn(2, _T("FullCommand"), NULL, LVCFMT_LEFT, 200, fhEdit|fhSortAble);	
	pManager->DefineColumn(3, _T("설명"), NULL, LVCFMT_LEFT, 200, fhEdit|fhSortAble);	
	pManager->DefineColumn(4, _T("분류"), NULL, LVCFMT_LEFT, 80, fhComboBoxEx|fhSortAble);	
	int _DEFCOLS[] = { 0,1,2,3,4 };
	pManager->DefineDefaultColumns(sizeof(_DEFCOLS)/sizeof(int), _DEFCOLS);	
	pManager->ReadFromProfile(HKEY_CURRENT_USER,
		//"SOFTWARE\\NCP\\CP\\ARX\\CpOneKey");
		acpxProductKey()+_T("\\CpOneKey")); // modified by lado	
	m_ListCtrl.DontDrawSortArrow(1);
	m_ListCtrl.DontDrawSortArrow(2);
	m_ListCtrl.DontDrawSortArrow(3);
	m_ListCtrl.DontDrawSortArrow(4);
	m_ListCtrl.OnInit();
	m_ListCtrl.ModifyFlag(0,fHighRowSelect|fVertGrid|fHorizGrid|fAutoSort,0);
	m_ListCtrl.SetupColumnData();
	//LButtonDblClick으로 Editing한다.
	m_ListCtrl.SetEditableLButtonClick(false); 

	int count = m_OneKeyList.Count();
	m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	m_ListCtrl.SetItemHeight(17);

//-- by iknow... 2007.5.2 --// x64 Migration
	m_ListCtrl.SetCategoryCallback((void (CWnd::*)(CGfxCategoryManager*, LONG_PTR&))(&COneKeyDlg::CategoryCallBack));
	//m_ListCtrl.SetCategoryCallback((void (CWnd::*)(CGfxCategoryManager*, long&))CategoryCallBack);
//
	return TRUE;

}

void COneKeyDlg::OnDestroy() 
{
	CResizingDialog::OnDestroy();
	
	if (!m_KeySaved)
		if (AfxMessageBox(_T("변경된 사항을 저장 할까요 ?"), MB_YESNO) == IDYES)	
			OnButtonSave();

	if (m_ListCtrl.GetCategoryManager()) m_ListCtrl.EnableCategoryView(false);
	CGfxColumnManager *pManager = m_ListCtrl.GetColumnManager();
	pManager->RetrieveColumnData(&m_ListCtrl);
	
	pManager->WriteToProfile(HKEY_CURRENT_USER,
		//"SOFTWARE\\NCP\\CP\\ARX\\CpOneKey");
		acpxProductKey()+_T("\\CpOneKey")); // modified by lado	

	if (pDeletedKey) delete pDeletedKey;
	m_OneKeyList.FreeAll();
	m_TypeList.FreeAll();
}

void COneKeyDlg::OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	
	long index = pDispInfo->item.iItem;
	long subItem = pDispInfo->item.iSubItem;
	long objCode = pDispInfo->item.lParam;

	if(pDispInfo->item.mask & LVIF_TEXT)
	{
		CString cs;
		GetTextCallback(index, subItem, objCode, cs);
		lstrcpyn(pDispInfo->item.pszText, cs, pDispInfo->item.cchTextMax);
		*pResult = 1;
	}
	
	//set image to first in list
	if(pDispInfo->item.mask & LVIF_IMAGE) pDispInfo->item.iImage = 0;

	*pResult = 0;
}

void COneKeyDlg::GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs)
{
	tONEKEY *pKey = m_OneKeyList.Goto(lCode);
	if (pKey == NULL) return;

	cs = _T("");	
	int rc = m_ListCtrl.GetColumnIndex(iSubItem);

	switch (rc) 
	{
	case 1:  cs =  pKey->name; break;	
	case 2:  cs =  pKey->func; break;	
	case 3:  cs =  pKey->remark; break;	
	case 4:  cs =  pKey->type; break;	
	}

}

LRESULT COneKeyDlg::OnListExNotify(WPARAM wParam, LPARAM lParam)
{
	LXHDREX * pLx = (LXHDREX *) lParam;
	ASSERT(pLx);
	tTYPE *pType;

	switch(pLx->iNotifyCode)
	{
	case NTEX_ITEMINFO:
		if (pLx->iSubItem == 1)	{
			pLx->dwFlag |= LXHDREX::exTextColor;
			pLx->crText = RGB(255,0,0);
		}
		return 1;
		break;
	case NTEX_COMBOREQUEST:
		pType = m_TypeList.Top();
		while (pType) {
			pLx->pComboArray->Add(pType->name);
			pType = m_TypeList.Next();
		}
		return 1;
		break;
	case NTEX_SETTEXT:
		m_ListCtrl.SetItemText(pLx->iItem, pLx->iSubItem, pLx->csText);
		return 1;
	};

	return 0L;

}

void COneKeyDlg::CategoryCallBack(CGfxCategoryManager* pCatMan, long& lData)
{
	tONEKEY *pKey = NULL;
	pKey = m_OneKeyList.Goto(lData);
	if (pKey == NULL) return;

	CString Category;
	if (pKey->type.IsEmpty()) Category = _T("분류명없음");	
	else Category = pKey->type;

	int idCat = pCatMan->FindCategory(Category);
	if (idCat < 0)
	{
		// 새 분류 추가.
		idCat = pCatMan->AddCategory(Category, Category);
	}
	if (idCat >= 0)
	{
		// 기존 분류에 Node추가
		pCatMan->AddItemToCategory(idCat, lData);
	}

}	

LRESULT COneKeyDlg::OnEndlabeleditList1(WPARAM wParam, LPARAM lParam)
{
	LV_ITEM	*plvItem = (LV_ITEM	*)wParam;
	int objCode = lParam;

	tONEKEY *pKey = m_OneKeyList.Goto(objCode);
	if (pKey == NULL) return(0);

	if (plvItem->iSubItem == 1) {
		if (_tcslen(plvItem->pszText) > 0) {	
			if (pKey->name.CompareNoCase(plvItem->pszText) != 0) {
				tONEKEY *pFindKey;
				pFindKey = m_OneKeyList.Find(FindOneKeyName, plvItem->pszText);
				if (pFindKey) {
					CString msg;
					msg.Format(_T("[%s] key는 기존에 있는 key이오니,\n\n다른 이름으로 입력하십시요.!"),	
						plvItem->pszText);
					AfxMessageBox(msg);
					m_ListCtrl.SetItemText(plvItem->iItem, plvItem->iSubItem, pKey->name);
				} else {
					//if (m_CurrentPgp.CompareNoCase("ACAD") ==0)
					if (m_CurrentPgp.CompareNoCase(m_DefaultPgp)==0) // modified by lado
						m_KeyEdited = true;
					_tcsupr(plvItem->pszText);	
					pKey->name = plvItem->pszText;
					m_ListCtrl.SetItemText(plvItem->iItem, plvItem->iSubItem, pKey->name);
					m_BtnSave.ShowWindow(SW_SHOW);
					m_KeySaved = false;
				}
			}
		}
		else {
			AfxMessageBox(_T("단축key는 빈칸으로 설정할 수 없습니다.!"));	
			m_ListCtrl.SetItemText(plvItem->iItem, plvItem->iSubItem, pKey->name);
		}
	}
	if (plvItem->iSubItem == 2) {
		if (_tcslen(plvItem->pszText) > 0) {	
			if (pKey->func.CompareNoCase(plvItem->pszText) != 0) {
				pKey->func = plvItem->pszText;
				m_BtnSave.ShowWindow(SW_SHOW);
				m_KeySaved = false;
			}
		}
		else {
			AfxMessageBox(_T("Command는 빈칸으로 설정할 수 없습니다.!"));	
			m_ListCtrl.SetItemText(plvItem->iItem, plvItem->iSubItem, pKey->func);
		}
	}
	if (plvItem->iSubItem == 3) {
		if (pKey->remark.CompareNoCase(plvItem->pszText) != 0) {
			pKey->remark = plvItem->pszText;
			m_BtnSave.ShowWindow(SW_SHOW);
			m_KeySaved = false;
		}
	}
	if (plvItem->iSubItem == 4) {
		if (pKey->type.CompareNoCase(plvItem->pszText) != 0) {
			pKey->type = plvItem->pszText;
			m_BtnSave.ShowWindow(SW_SHOW);
			m_KeySaved = false;
			bool bExist = false;
			tTYPE *pType = m_TypeList.Top();
			while (pType) {
				if (pType->name.CompareNoCase(pKey->type) == 0) bExist = true;
				pType = m_TypeList.Next();
			}
			if (!bExist) {
				tTYPE *pType = new tTYPE;
				pType->name = pKey->type;
				m_TypeList.Add(pType);
			}
		}
	}

	return(1);

}

void COneKeyDlg::OnButtonCategory() 
{
	if (m_ListCtrl.GetCategoryManager()) {
		m_ListCtrl.EnableCategoryView(false);
		m_BtnInsert.ShowWindow(SW_SHOW);
		m_BtnDelete.ShowWindow(SW_SHOW);
	}
	else {
		m_ListCtrl.EnableCategoryView(true);
		m_BtnInsert.ShowWindow(SW_HIDE);
		m_BtnDelete.ShowWindow(SW_HIDE);
	}
}

void COneKeyDlg::OnButtonInsert() 
{
	m_KeySaved = false;
	//if (m_CurrentPgp.CompareNoCase("ACAD") == 0)
	if (m_CurrentPgp.CompareNoCase(m_DefaultPgp)==0) // modified by lado
		m_KeyEdited = true;
	int inewitem = m_ListCtrl.GetItemCount();
	tONEKEY *pKey = new tONEKEY;
	pKey->name.Empty();
	pKey->func.Empty();
	pKey->type.Empty();
	pKey->remark.Empty();
	m_OneKeyList.Add(pKey);

	m_ListCtrl.InsertItemEx(inewitem, inewitem);
	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(inewitem, LVIS_SELECTED|LVIS_FOCUSED, 
		LVIS_SELECTED|LVIS_FOCUSED);
	m_ListCtrl.EnsureVisible(inewitem, false);
	m_Inserted++;

	m_BtnSave.ShowWindow(SW_SHOW);
}

void COneKeyDlg::OnButtonDelete() 
{
	int id = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (id == -1) return;

	m_KeySaved = false;

	//if (m_CurrentPgp.CompareNoCase("ACAD") == 0)
	if (m_CurrentPgp.CompareNoCase(m_DefaultPgp)==0) // modified by lado
		m_KeyEdited = true;

	DWORD dwItemData = m_ListCtrl.GetItemData(id);
	tONEKEY *pKey = m_OneKeyList.Goto(dwItemData);
	
	m_DeletedKeyId = m_OneKeyList.CurNo();
	pDeletedKey->name = pKey->name;
	pDeletedKey->func = pKey->func;
	pDeletedKey->type = pKey->type;
	pDeletedKey->remark = pKey->remark;

	m_OneKeyList.FreeCur();

	m_ListCtrl.DeleteItemEx(id, m_DeletedKeyId);
	
	int count = m_OneKeyList.Count();
	m_ListCtrl.SetItemCount(count);

	//control item은 지워지나, 그 뒤번호의 dwItemData번호는 원래것을 가지고 있기에
	//dwItemData번호를 수정 하여야 한다.
	DWORD dwId;
	for (int i = 0; i < count; i++)
	{
		dwId = m_ListCtrl.GetItemData(i);
		if (dwId > dwItemData) 
		{
			dwId = dwId - 1;
			m_ListCtrl.SetItemData(i, (DWORD_PTR)dwId);	//-- by iknow... 2007.5.2 --// x64 Migration
		}
	}
	
	if (id > (count - 1)) id = count - 1;

	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(id, LVIS_SELECTED|LVIS_FOCUSED, LVIS_SELECTED|LVIS_FOCUSED);
	m_ListCtrl.EnsureVisible(id, false);
	m_Deleted++;

	m_BtnSave.ShowWindow(SW_SHOW);
}


//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
void COneKeyDlg::OnButtonSave() 
{
	//pgp 파일을 수정
	TCHAR pgppath[_MAX_PATH];	
	TCHAR bakpath[_MAX_PATH];	
	_stprintf(pgppath, _T("%s\\%s.pgp"), acpxDataLocation(3), m_CurrentPgp); // modified by lado	
	_stprintf(bakpath, _T("%s\\%s.bak"), acpxDataLocation(3), m_CurrentPgp); // modified by lado	
	if (!CopyFile(pgppath, bakpath, FALSE)) return; 

	FILE *fp = _tfopen(pgppath, _T("w")), *ofp = _tfopen(bakpath, _T("r"));	
	if (fp == NULL || ofp == NULL) return;

	char buffer[_MAX_PATH]={0}, type[_MAX_PATH]={0}, word[_MAX_PATH]={0};
	int i, j, len;	
	strcpy(type, "NONE");
	while (!feof(ofp)) 
	{
		memset(buffer, 0, sizeof(buffer));	//-- by iknow... 2006.5.25 --//	strset(buffer, _T('\0'));
		fgets(buffer, _MAX_PATH, ofp);		
		len = strlen(buffer);

		//Key Kind 
		if (buffer[0] == ';') 
		{		
			if (buffer[1] == '[') 
			{	
				for (j=0, i=2; i<len && buffer[i] != ']'; i++, j++)		
					type[j] = buffer[i];
				type[j] = '\0';	

				if (i != len)	break; //Kind가 발견되었음
			} 
			else
				fputs(buffer, fp);	
		} 
		else 
			fputs(buffer, fp);	
	}
	fclose(ofp);

	tONEKEY *pKey;
	tTYPE *pType = m_TypeList.Top();
	while (pType)
	{
//-- by iknow... 2007.5.3 --// x64 Migration... CStringT 캐스팅 사용..
		TCHAR szType[_MAX_PATH] = {0};
		_stprintf(szType, _T(";[%s]\n"), pType->name);
		fprintf(fp, CT2A(szType));
		pKey = m_OneKeyList.Top();
		while (pKey) 
		{
			if (pType->name.CompareNoCase(pKey->type) == 0)
			{
				if (!pKey->name.IsEmpty() && !pKey->func.IsEmpty()) 
				{
					if (!pKey->remark.IsEmpty())
					{
						TCHAR szRemark[_MAX_PATH] = {0};
						_stprintf(szRemark, _T(";$COMMENT:%s\n"), pKey->remark);
						fprintf(fp, CT2A(szRemark));	
					}
					TCHAR szName[_MAX_PATH] = {0}, szFunc[_MAX_PATH] = {0};
					_stprintf(szName, _T("%s,"), pKey->name);
					_stprintf(szFunc, _T("%-15s*%s\n"), szName, pKey->func);
					fprintf(fp, CT2A(szFunc));
				}
			}
			pKey = m_OneKeyList.Next();
		}
		pType = m_TypeList.Next();
		//fprintf(fp, ";[%s]\n", CT2A(pType->name));
		//pKey = m_OneKeyList.Top();
		//while (pKey) 
		//{
		//	if (pType->name.CompareNoCase(pKey->type) == 0)
		//	{
		//		if (!pKey->name.IsEmpty() && !pKey->func.IsEmpty()) 
		//		{
		//			if (!pKey->remark.IsEmpty())
		//				fprintf(fp, ";$COMMENT:%s\n", CT2A(pKey->remark));	
		//			sprintf(word, "%s,", CT2A(pKey->name));		
		//			fprintf(fp, "%-15s*%s\n", word, CT2A(pKey->func));
		//		}
		//	}
		//	pKey = m_OneKeyList.Next();
		//}
		//pType = m_TypeList.Next();
	}
	fclose(fp);

	m_KeySaved = true;

	//if (m_CurrentPgp.CompareNoCase("ACAD") == 0)
	if (m_CurrentPgp.CompareNoCase(m_DefaultPgp)==0) // modified by lado
		m_KeyEdited = true;

	//Save Button를 Hide한다.
	m_BtnSave.ShowWindow(SW_HIDE);
}


void COneKeyDlg::OnSelChangeCombo1() 
{
	//if (m_CurrentPgp.CompareNoCase("ACAD") == 0) 
	if (m_CurrentPgp.CompareNoCase(m_DefaultPgp)==0) // modified by lado
		GetDlgItem(IDC_CURPGP)->EnableWindow(FALSE);
	int id = m_ComboTitle.GetCurSel();
	if (id == CB_ERR) return;

	CString title;
	m_ComboTitle.GetLBText(id, title);
	if (title.IsEmpty()) return;

	if (m_CurrentPgp.CompareNoCase(title) == 0) return;
	if (!m_KeySaved) {
		CString msg;
		msg.Format(_T("%s.PGP 내용이 변경되었습니다.\n저장하시겠습니까?"), m_CurrentPgp);	
		int status = AfxMessageBox(msg, MB_YESNO | MB_ICONQUESTION);
		if (status == IDYES) 
			OnButtonSave();
		else {
			m_KeySaved = true;
			m_BtnSave.ShowWindow(SW_HIDE);
		}
	}
	m_CurrentPgp = title;

	//새로 OneKey list를 만든다.
	m_OneKeyList.FreeAll();
	m_TypeList.FreeAll();
	MakeOneKeyList();
	m_ListCtrl.DeleteAllItems();
	int count = m_OneKeyList.Count();
	m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	//if (m_CurrentPgp.CompareNoCase("ACAD")) 
	if (m_CurrentPgp.CompareNoCase(m_DefaultPgp)) // modified by lado
		GetDlgItem(IDC_CURPGP)->EnableWindow(TRUE);
	else GetDlgItem(IDC_CURPGP)->EnableWindow(FALSE);
}

void COneKeyDlg::OnOK() 
{
	int id = m_ListCtrl.GetNextItem(-1, LVNI_SELECTED|LVNI_FOCUSED);
	if (id == -1) {
		AfxMessageBox(_T("선택된 명령이 없어서 실행 시킬 수 없습니다.!"));	
		return;
	}
	int objId = (int)m_ListCtrl.GetItemData(id);
	tONEKEY *pKey = m_OneKeyList.Goto(objId);
	if (pKey == NULL) {
		AfxMessageBox(_T("선택된 명령을 찾을 수 없습니다.!"));	
		return;	
	}

	if (pKey->func.IsEmpty()) {
		AfxMessageBox(_T("빈 명령 입니다.....!"));	
		return;
	}

	m_Key = pKey->name;
	m_Command = pKey->func;

	if (!m_KeySaved)
		if (AfxMessageBox(_T("변경된 사항을 저장 할까요 ?"), MB_YESNO) == IDYES)	
			OnButtonSave();

	CResizingDialog::OnOK();

}

void COneKeyDlg::OnCurpgp() 
{
	if (!m_KeySaved) {
		int status = AfxMessageBox(_T("변경된 사항을 저장한후 바꾸시겠습니까?"),	
			MB_YESNO | MB_ICONQUESTION);
		if (status == IDYES) OnButtonSave();
		else m_KeySaved = true;
	}
	CString curpgp, acadpgp;
	//curpgp.Format("%s2000\\%s.pgp", _GetCadpowerFolder(), m_CurrentPgp);
	//acadpgp.Format("%s2000\\ACAD.PGP", _GetCadpowerFolder());
	curpgp.Format(_T("%s\\%s.pgp"), acpxDataLocation(3), m_CurrentPgp); // modified by lado	
	acadpgp.Format(_T("%s\\%s.PGP"), acpxDataLocation(3), m_DefaultPgp); // modified by lado	
	if (!::CopyFile(curpgp, acadpgp, FALSE)) {
		AfxMessageBox(_T("기본 PGP 파일로 복사 실패!!"), MB_ICONSTOP);	
		return;
	}
	//int index = m_ComboTitle.FindString(-1, "ACAD");
	int index = m_ComboTitle.FindString(-1, m_DefaultPgp); // modified by lado
	if (index != CB_ERR) {
		m_ComboTitle.SetCurSel(index);
		m_KeyEdited = true;
		//m_CurrentPgp = "ACAD";
		m_CurrentPgp = m_DefaultPgp; // modified by lado
		m_OneKeyList.FreeAll();
		m_TypeList.FreeAll();
		MakeOneKeyList();
		m_ListCtrl.DeleteAllItems();
		int count = m_OneKeyList.Count();
		m_ListCtrl.SetItemCount(count);
		for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	}
	GetDlgItem(IDC_CURPGP)->EnableWindow(FALSE);
}

