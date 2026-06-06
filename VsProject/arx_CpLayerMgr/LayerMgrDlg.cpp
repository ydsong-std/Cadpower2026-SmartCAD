// LayerMgrDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LayerMgrDlg.h"
#include <dbsymtb.h>
#include <dbents.h>
#include <aced.h>
#include <adslib.h>
#include <rxmfcapi.h>
#include "GfxPopupMenu.h"
#include <acestext.h>
#include "acdocman.h"

//#include "CpVersion.h" // added by lado


#define id_LAYERNAME	1
#define id_CURLAYER		2
#define id_OFF			3
#define id_FROZEN		4
#define id_LOCKED		5
#define id_COLOR		6

#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS (WM_ACAD_MFC_BASE + 1)
#endif


extern BOOL startDialog();
extern BOOL endDialog();
	


static HKEY  hKey_p = HKEY_CURRENT_USER;
//static TCHAR BASED_CODE pszSubKey_p[] = _T("Software\\GAUNCAD\\CadPower\\9.0\\CpLayerMgr\\Settings");
static TCHAR BASED_CODE pszSubKey_p[_MAX_PATH]; // modified by lado
static TCHAR BASED_CODE pszValueName_p[] = _T("WindowPos");
static TCHAR szFormat_p[] = _T("%u,%u,%d,%d,%d,%d,%d,%d,%d,%d");

/////////////////////////////////////////////////////////////////////////

static BOOL PASCAL NEAR ReadWindowPlacement(LPWINDOWPLACEMENT pwp)
{
	_stprintf(pszSubKey_p, _T("%s\\CpLayerMgr\\Settings"), acpxProductKey()); // added by lado	
	HKEY hSubKey ;
	LONG lRet =	RegOpenKeyEx(
						hKey_p,			// key handle at root level
						pszSubKey_p,	// path name of child key
						0,				// reserved
						KEY_READ,		// requesting read access
						&hSubKey		// address of key to be returned
					) ;
	
	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegOpenKeyEx() failed.\n");
		return FALSE;
	}

	DWORD dwMaxValueData;
	DWORD dwType;

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					pszValueName_p,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
					0,					// address of data buffer 
					&dwMaxValueData 	// address of data buffer size 
			);

	if (lRet != ERROR_SUCCESS) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(hKey_p);
		return FALSE;
	}

	TCHAR szValue[125];	

	lRet =	RegQueryValueEx(
					hSubKey,			// handle of key to query 
					pszValueName_p,		// address of name of value to query 
					0,					// reserved 
					&dwType,			// address of buffer for value type 
//-- by iknow... 2006.5.15 --//	unicode 예외..
					(LPBYTE)szValue, // address of data buffer
					//(unsigned char *)szValue, // address of data buffer
//
					&dwMaxValueData 	// address of data buffer size 
			);

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegQueryValueEx() failed.\n");
		RegCloseKey(hSubKey);
		RegCloseKey(hKey_p);
		return FALSE;
	}

	RegCloseKey(hSubKey);
	RegCloseKey(hKey_p);

	CString strBuffer;
	strBuffer =  szValue;		// x64...
	if (strBuffer.IsEmpty()) return FALSE;

	WINDOWPLACEMENT wp;
	int nRead = _stscanf(strBuffer, szFormat_p,
		&wp.flags, &wp.showCmd,
		&wp.ptMinPosition.x, &wp.ptMinPosition.y,
		&wp.ptMaxPosition.x, &wp.ptMaxPosition.y,
		&wp.rcNormalPosition.left, &wp.rcNormalPosition.top,
		&wp.rcNormalPosition.right, &wp.rcNormalPosition.bottom);

	if (nRead != 10)
		return FALSE;

	wp.length = sizeof wp;
	*pwp = wp;
	return TRUE;

}

static void PASCAL NEAR WriteWindowPlacement(LPWINDOWPLACEMENT pwp)
	// write a window placement to settings section of app's ini file
{
	TCHAR szBuffer[sizeof(_T("-32767"))*8 + sizeof(_T("65535"))*2];	

	wsprintf(szBuffer, szFormat_p,
		pwp->flags, pwp->showCmd,
		pwp->ptMinPosition.x, pwp->ptMinPosition.y,
		pwp->ptMaxPosition.x, pwp->ptMaxPosition.y,
		pwp->rcNormalPosition.left, pwp->rcNormalPosition.top,
		pwp->rcNormalPosition.right, pwp->rcNormalPosition.bottom);

	
	HKEY hSubKey;
	DWORD dwDisposition;
	_stprintf(pszSubKey_p, _T("%s\\CpLayerMgr\\Settings"), acpxProductKey()); // added by lado	

	LONG lRet =	RegCreateKeyEx(
					hKey_p,					// handle of an open key 
					pszSubKey_p,			// address of subkey name 
					0,						// reserved 
					0,						// address of class string 
					REG_OPTION_NON_VOLATILE,// special options flag 
					KEY_WRITE,				// desired security access 
					0,						// address of key security structure 
					&hSubKey,				// address of buffer for opened handle  
					&dwDisposition 			// address of disposition value buffer 
				);

	if( lRet != ERROR_SUCCESS ) {
		TRACE0("RegCreateKeyEx() failed.\n");
		return;
	}
	
	lRet = RegSetValueEx(
				hSubKey,					// handle of key to set value for
				pszValueName_p,				// address of value to set
				0,							// reserved
				REG_SZ,						// flag for value type
//-- by iknow... 2006.5.15 --//
				(LPBYTE)szBuffer,	// address of value data	
				(DWORD)(_tcslen(szBuffer)*sizeof(TCHAR))		// size of value data
				//(unsigned char *)szBuffer,
				//(DWORD)strlen(szBuffer)	
//
			);


	RegCloseKey(hSubKey);
	RegCloseKey(hKey_p);

}
//////////////////////////////////////////////////////////////////

int SortLayerNameFunc(void *pLayer1, void *pLayer2)
{
	tLAYER *layer1 = (tLAYER *)pLayer1;
	tLAYER *layer2 = (tLAYER *)pLayer2;
	return(layer1->name.CompareNoCase(layer2->name));
}

int FindLayerNameFunc(void *pLayer1, void *pLayerName)
{
	tLAYER *layer1 = (tLAYER *)pLayer1;
	TCHAR *name = (TCHAR *)pLayerName;	
	return(layer1->name.CompareNoCase(name));
}

/////////////////////////////////////////////////////////////////////////////
// CLayerMgrDlg dialog

//IMPLEMENT_LAYOUT(CLayerMgrDlg);

CLayerMgrDlg::CLayerMgrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLayerMgrDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CLayerMgrDlg)
	//}}AFX_DATA_INIT
	FIRST = TRUE;
}


void CLayerMgrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CLayerMgrDlg)
	DDX_Control(pDX, IDC_BUTTON_OFFSET, m_ButtonOffset);
	DDX_Control(pDX, IDC_BUTTON_CHANGE, m_ButtonChange);
	DDX_Control(pDX, IDC_BUTTON_DELETE, m_ButtonDelete);
	DDX_Control(pDX, IDC_BUTTON_LOCK, m_ButtonLock);
	DDX_Control(pDX, IDC_BUTTON_FROZEN, m_ButtonFrozen);
	DDX_Control(pDX, IDC_BUTTON_OFF, m_ButtonOff);
	DDX_Control(pDX, IDC_BUTTON_CURRENT, m_ButtonCurrent);
	DDX_Control(pDX, IDC_BUTTON_NEW, m_ButtonNew);
	DDX_Control(pDX, IDC_LIST1, m_ListCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CLayerMgrDlg, CDialog)
	//{{AFX_MSG_MAP(CLayerMgrDlg)
	ON_WM_CLOSE()
	ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST1, OnGetdispinfoList1)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST1, OnDblclkList1)
	ON_WM_SIZE()
	ON_NOTIFY(NM_RCLICK, IDC_LIST1, OnRclickList1)
	ON_COMMAND(ID_LAYERON, OnPopupMenuLayerOn)
	ON_COMMAND(ID_LAYEROFF, OnPopupMenuLayerOff)
	ON_COMMAND(ID_LAYERONALL, OnPopupMenuLayerOnAll)
	ON_COMMAND(ID_LAYEROFFALL, OnPopupMenuLayerOffAll)
	ON_COMMAND(ID_LAYER_THOW, OnPopupMenuLayerThow)
	ON_COMMAND(ID_LAYER_FROZEN, OnPopupMenuLayerFrozen)
	ON_COMMAND(ID_LAYER_THOW_ALL, OnPopupMenuLayerThowAll)
	ON_COMMAND(ID_LAYER_FROZEN_ALL, OnPopupMenuLayerFrozenAll)
	ON_COMMAND(ID_LAYER_LOCK, OnPopupMenuLayerLock)
	ON_COMMAND(ID_LAYER_UNLOCK, OnPopupMenuLayerUnLock)
	ON_COMMAND(ID_LAYER_LOCK_ALL, OnPopupMenuLayerLockAll)
	ON_COMMAND(ID_LAYER_UNLOCK_ALL, OnPopupMenuLayerUnLockAll)
	ON_BN_CLICKED(IDC_BUTTON_CURRENT, OnButtonCurrent)
	ON_BN_CLICKED(IDC_BUTTON_NEW, OnButtonNew)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_OFF, OnButtonOff)
	ON_BN_CLICKED(IDC_BUTTON_FROZEN, OnButtonFrozen)
	ON_BN_CLICKED(IDC_BUTTON_LOCK, OnButtonLock)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BUTTON_CHANGE, OnButtonChange)
	ON_BN_CLICKED(IDC_BUTTON_OFFSET, OnButtonOffset)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_MESSAGE(WM_LISTEX_NOTIFY, OnListExNotify)
	ON_MESSAGE(WM_LISTITEM_CLICK, OnListItemClick)
	ON_MESSAGE(WM_LISTITEM_EDITED, OnEndLabelEdited)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
//	onAcadKeepFocus()
//	This function gets called repeatedly whenever the mouse is moved over
//	the AutoCAD window.

//afx_msg LONG CLayerMgrDlg::onAcadKeepFocus(UINT, LONG)
//{
//	return TRUE;
//}

/////////////////////////////////////////////////////////////////////////////
// CLayerMgrDlg message handlers

BOOL CLayerMgrDlg::Create(CWnd* pParent)
{
	return CDialog::Create(CLayerMgrDlg::IDD, pParent);
}

void CLayerMgrDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);

	WINDOWPLACEMENT wp;
	if (ReadWindowPlacement(&wp))
	{
		MoveWindow(wp.rcNormalPosition.left,
			wp.rcNormalPosition.top,
			wp.rcNormalPosition.right - wp.rcNormalPosition.left,
			wp.rcNormalPosition.bottom - wp.rcNormalPosition.top);

	}	

}

void CLayerMgrDlg::OnClose() 
{

	if (m_ListCtrl.GetCategoryManager()) m_ListCtrl.EnableCategoryView(false);
	CGfxColumnManager* pManager = m_ListCtrl.GetColumnManager();
	pManager->RetrieveColumnData(&m_ListCtrl);

//	pManager->WriteToProfile(HKEY_CURRENT_USER,
//		"Software\\GAUNCAD\\CadPower\\9.0\\CpLayerMgr");
	pManager->WriteToProfile(HKEY_CURRENT_USER,
		acpxProductKey()+_T("\\CpLayerMgr")); // modified by lado	

	m_LayerList.FreeAll();

	WINDOWPLACEMENT wp;
	wp.length = sizeof wp;
	if (GetWindowPlacement(&wp))
	{
		wp.flags = 0;
		if (IsZoomed())	wp.flags |= WPF_RESTORETOMAXIMIZED;
		WriteWindowPlacement(&wp);
	}
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	//endDialog();
	icedPostCommand(_T("LayerMgr")); // modified by lado	
}

void CLayerMgrDlg::OnOK() 
{
	OnClose();
}

BOOL CLayerMgrDlg::FindDwgLayer(CString csLayerName)
{
	if (!acdbCurDwg()) return FALSE;
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return FALSE;	
	}

	TCHAR* szName;	
	AcDbLayerTableRecord* pRecord;
	for( ; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return FALSE;
		}
		pRecord->getName(szName);
		if (csLayerName.CompareNoCase(szName) == 0) {
			pRecord->close();
			delete pIter;
			pTable->close();
			return TRUE;
		}
		pRecord->close();
	}

	delete pIter;
	pTable->close();

	return FALSE;

}


BOOL CLayerMgrDlg::MakeDwgLayerList()
{
	if (!acdbCurDwg()) return FALSE;

	m_CurLayerObjectId = acdbCurDwg()->clayer();

	//도면의 Layer Table을 읽어 목록에 추가한다.
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return FALSE;	
	}

	TCHAR* szName;	
	AcCmColor color;
	AcDbLayerTableRecord* pRecord;
	AcDbObjectId objectId;

	for( ; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return FALSE;
		}

		pRecord->getName(szName);
		pTable->getAt(szName, objectId);

		tLAYER *pLayer = new tLAYER;
		if (pLayer) {
			pLayer->objectId = objectId;
			pLayer->name =  szName;		// x64...
			color = pRecord->color();
			pLayer->color = color.colorIndex();
			pLayer->isOff = pRecord->isOff();
			pLayer->isFrozen = pRecord->isFrozen();
			pLayer->isLocked = pRecord->isLocked();
			m_LayerList.AddSort(pLayer, SortLayerNameFunc);
		}
		pRecord->close();
	}

	delete pIter;
	pTable->close();

	return TRUE;

}

void CLayerMgrDlg::AddDwgLayerList(AcDbObjectId objectId)
{
	Acad::ErrorStatus es;
	AcDbLayerTableRecord* pRecord;
	es = acdbOpenObject(pRecord, objectId, AcDb::kForRead);
	if (es != Acad::eOk) return;

	TCHAR *pszName;	
	es = pRecord->getName(pszName);
	if (es != Acad::eOk) return;
	AcCmColor color = pRecord->color();
	Adesk::Boolean frozen = pRecord->isFrozen();
	Adesk::Boolean locked = pRecord->isLocked();
	Adesk::Boolean off = pRecord->isOff();
	pRecord->close();

	tLAYER *pLayer = new tLAYER;
	pLayer->objectId = objectId;
	pLayer->name =  pszName;		// x64...
	pLayer->color = color.colorIndex();
	pLayer->isOff = off;
	pLayer->isFrozen = frozen;
	pLayer->isLocked = locked;
	m_LayerList.AddSort(pLayer, SortLayerNameFunc);
	int id = m_LayerList.CurNo();

	m_ListCtrl.DeleteAllItems();

	int count = m_LayerList.Count();
	m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	m_OldIndex = -1;

	m_ListCtrl.SetFocus();
	m_ListCtrl.SetItemState(id, LVIS_SELECTED|LVIS_FOCUSED, LVIS_SELECTED|LVIS_FOCUSED);
	m_ListCtrl.EnsureVisible(id, false);

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

}

void CLayerMgrDlg::ModifyDwgLayerList(AcDbObjectId objectId)
{
	if (!acdbCurDwg()) return;
	AcDbObjectId curObjectId;
	curObjectId = acdbCurDwg()->clayer();

	Acad::ErrorStatus es;
	AcDbLayerTableRecord* pRecord;
	es = acdbOpenObject(pRecord, objectId, AcDb::kForRead);
	if (es != Acad::eOk) return;

	TCHAR *pszName;	
	es = pRecord->getName(pszName);
	if (es != Acad::eOk) return;
	AcCmColor color = pRecord->color();
	Adesk::Boolean frozen = pRecord->isFrozen();
	Adesk::Boolean locked = pRecord->isLocked();
	Adesk::Boolean off = pRecord->isOff();
	pRecord->close();

	tLAYER *pLayer;
	int dwId = -1;
	int id, curId, lsId, curdw;
	int maxn = m_ListCtrl.GetItemCount();
	for (int i = 0; i < maxn; i++)
	{
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer->objectId == objectId) {	dwId = id; lsId = i; }
		if (pLayer->objectId == curObjectId) { curdw = id; curId = i; }
	}

	if (dwId == -1) {
		m_ListCtrl.DeleteAllItems();
		m_LayerList.FreeAll();
		MakeDwgLayerList();
		int count = m_LayerList.Count();
		m_ListCtrl.SetItemCount(count);
		for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
		m_OldIndex = -1;
		return;
	}

	if (m_CurLayerObjectId != curObjectId) {
		m_CurLayerObjectId = curObjectId;
		//이전 포커스가 있는 곳의 마크를 지운다.
		int dw = m_ListCtrl.GetItemData(m_OldIndex);
		ModifyListCtrlItem(m_OldIndex, id_CURLAYER, dw);
		//현재 포커스가 있는 곳에 마크를 그린다.
		m_OldIndex = curId;
		ModifyListCtrlItem(curId, id_CURLAYER, curdw);
	}

	pLayer = m_LayerList.Goto(dwId);

	if (pLayer->name.CompareNoCase(pszName) != 0) {
		pLayer->name = pszName;
		ModifyListCtrlItem(lsId, id_LAYERNAME, dwId);
	}

	int colorid = color.colorIndex();
	if (pLayer->color != colorid) {
		pLayer->color = colorid;
		ModifyListCtrlItem(lsId, id_COLOR, dwId);
	}
	if (pLayer->isOff != off) {
		pLayer->isOff = off;
		ModifyListCtrlItem(lsId, id_OFF, dwId);
	}
	if (pLayer->isFrozen != frozen) {
		pLayer->isFrozen = frozen;
		ModifyListCtrlItem(lsId, id_FROZEN, dwId);
	}
	if (pLayer->isLocked != locked) {
		pLayer->isLocked = locked;
		ModifyListCtrlItem(lsId, id_LOCKED, dwId);
	}

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

}

void CLayerMgrDlg::DeletedDwgLayerList(AcDbObjectId objectId)
{
	//Acad::ErrorStatus es;
	//AcDbLayerTableRecord* pRecord;
	//es = acdbOpenObject(pRecord, objectId, AcDb::kForRead, Adesk::kTrue);
	//if (es != Acad::eOk) return;

	//char *pszName;
	//es = pRecord->getName(pszName);
	//if (es != Acad::eOk) return;
	//pRecord->close();

	tLAYER *pLayer;
	int dwId = -1;
	int id, lsId;
	int maxn = m_ListCtrl.GetItemCount();
	for (int i = 0; i < maxn; i++)
	{
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer->objectId == objectId) { dwId = id; lsId = i; }
	}
	if (dwId == -1) return;
	pLayer = m_LayerList.Goto(dwId);

	if (pLayer) m_LayerList.FreeCur();
	//m_ListCtrl.DeleteItem(lsId);

	m_ListCtrl.DeleteAllItems();
	int count = m_LayerList.Count();
	m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	m_ListCtrl.SetItemHeight(17);

	//id = m_LayerList.CurNo();
	//m_ListCtrl.SetItemState(id, LVIS_SELECTED|LVIS_FOCUSED, LVIS_SELECTED|LVIS_FOCUSED);
	//m_ListCtrl.EnsureVisible(id, false);

	//::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

}

void CLayerMgrDlg::OnSize(UINT nType, int cx, int cy) 
{
	
	CDialog::OnSize(nType, cx, cy);

	if (FIRST) {
		FIRST = FALSE;
		return;
	}
	
	CRect rcWnd;
	GetWindowRect(rcWnd);

	if (rcWnd.Width() < m_DialogMinimumWidth) 
		MoveWindow(rcWnd.left, rcWnd.top, m_DialogMinimumWidth, rcWnd.Height());
	GetWindowRect(rcWnd);
	cx = rcWnd.Width();
	
	CRect r;
	int x, y;
	CWnd *pWnd;
	pWnd = GetDlgItem(IDC_LIST1);
	if (pWnd) {
		pWnd->GetWindowRect(r);
		pWnd->MoveWindow(1, 25, cx-10, cy-28);
	}
	pWnd = GetDlgItem(IDOK);
	if (pWnd) {
		pWnd->GetWindowRect(r);
		x = cx - r.Width() - 9;
		y = cy - r.Height() - 3;
		pWnd->MoveWindow(x, y, r.Width(), r.Height());
	}

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

}

BOOL CLayerMgrDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	int BtnN = 8;
	UINT BtnId[] = {
		IDC_BUTTON_NEW,
		IDC_BUTTON_DELETE,
		IDC_BUTTON_CURRENT,
		IDC_BUTTON_OFF,
		IDC_BUTTON_FROZEN,
		IDC_BUTTON_LOCK,
		IDC_BUTTON_CHANGE,
		IDC_BUTTON_OFFSET,
	};
	int width = 0;
	CRect rect;
	for (int i = 0; i < BtnN; i++) {
		GetDlgItem(BtnId[i])->GetWindowRect(rect);
		width += rect.Width();
	}
	m_DialogMinimumWidth = width + 12;

	m_ImageList.Create(IDB_LAYERIMAGE, 16, 0, RGB(255,255,255));

	//////////////////////
	CGfxColumnManager *pManager = m_ListCtrl.CreateColumnManager();
	pManager->DefineColumn(0, _T(""), NULL, LVCFMT_LEFT, 0, fhNoSortArrow|fhNoResizeColumn);	
	pManager->DefineColumn(1, _T("Name"), NULL, LVCFMT_LEFT, 55, fhEdit);	
	pManager->DefineColumn(2, _T("Current"), NULL, LVCFMT_LEFT, 22, fhImage, -1, _T("CurrentLayer"));	
	pManager->DefineColumn(3, _T("On"), NULL, LVCFMT_LEFT, 22, fhImage, -1, _T("On/Off"));	
	pManager->DefineColumn(4, _T("Freeze"), NULL, LVCFMT_LEFT, 22, fhImage, -1, _T("Freeze/Thaw"));	
	pManager->DefineColumn(5, _T("Lock"), NULL, LVCFMT_LEFT, 22, fhImage, -1, _T("Lock/UnLock"));	
	pManager->DefineColumn(6, _T("Color"), NULL, LVCFMT_LEFT, 22);	
	int _DEFCOLS[] = { 0,1,2,3,4,5,6 };
	pManager->DefineDefaultColumns(sizeof(_DEFCOLS)/sizeof(int), _DEFCOLS);
	
	//pManager->ReadFromProfile(HKEY_CURRENT_USER,
	//	"Software\\GAUNCAD\\CadPower\\9.0\\CpLayerMgr");
	pManager->ReadFromProfile(HKEY_CURRENT_USER,_T("SOFTWARE\\NCP Global\\Cadpower 2026 SmartCAD\\R25\\CpLayerMgr")); // modified by lado - 2002/02/20	
	
	m_ListCtrl.SetItemImageList(&m_ImageList);
	m_ListCtrl.DontDrawSortArrow(1);
	m_ListCtrl.OnInit();
	m_ListCtrl.ModifyFlag(0,fHighRowSelect|fVertGrid|fHorizGrid|fAutoSort,0);
	m_ListCtrl.SetupColumnData();
	m_ListCtrl.SetEditableLButtonClick(true);
	//m_ListCtrl.SetEditableLButtonClick(false);

	///////
	m_ButtonNew.LoadBitmap(IDB_INSERT, false);
	m_ButtonDelete.LoadBitmap(IDB_DELETE, false);
	m_ButtonCurrent.LoadBitmap(IDB_LAYER_CUR, false);
	m_ButtonOff.LoadBitmap(IDB_LAYER_OFF, false);
	m_ButtonFrozen.LoadBitmap(IDB_LAYER_FROZEN, false);
	m_ButtonLock.LoadBitmap(IDB_LAYER_LOCK, false);
	m_ButtonChange.LoadBitmap(IDB_LAYER_CHANGE, false);
	m_ButtonOffset.LoadBitmap(IDB_LAYER_OFFSET, false);
	
	m_ButtonNew.SetToolTip(_T("새 도면층 만들기"));	
	m_ButtonDelete.SetToolTip(_T("도면층 삭제"));	
	m_ButtonCurrent.SetToolTip(_T("Current Layer로 할 Entity 선택"));	
	m_ButtonOff.SetToolTip(_T("Off 할 Layer의 Entity 선택"));	
	m_ButtonFrozen.SetToolTip(_T("Freeze 할 Layer의 Entity 선택"));	
	m_ButtonLock.SetToolTip(_T("Locking 할 Layer의 Entity 선택"));	
	m_ButtonChange.SetToolTip(_T("Layer를 바꿀 Entity 선택"));	
	m_ButtonOffset.SetToolTip(_T("특정 Layer로 Offset"));	

	///////
	MakeDwgLayerList();
	int count = m_LayerList.Count();
	m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	m_ListCtrl.SetItemHeight(17);
	
	m_OldIndex = -1;

	return TRUE;
}

void CLayerMgrDlg::InitOpenedDwg()
{
	m_ListCtrl.DeleteAllItems();
	m_LayerList.FreeAll();

	MakeDwgLayerList();
	
	int count = m_LayerList.Count();
	m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) m_ListCtrl.InsertItemEx(t,t);
	m_OldIndex = -1;
}

LRESULT CLayerMgrDlg::OnListExNotify(WPARAM wParam, LPARAM lParam)
{
	LXHDREX *pLx = (LXHDREX *)lParam;
	ASSERT(pLx);

	switch(pLx->iNotifyCode)
	{
	case NTEX_ITEMINFO:
		return 1;
		break;
	case NTEX_COMBOREQUEST:
		return 1;
		break;
	case NTEX_SETTEXT:
		m_ListCtrl.SetItemText(pLx->iItem, pLx->iSubItem, pLx->csText);
		return 1;
	};

	return 0L;
}

void CLayerMgrDlg::GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs)
{
	tLAYER *pLayer = m_LayerList.Goto(lCode);
	if (pLayer == NULL) return;

	cs = _T("");	
	int columnId = m_ListCtrl.GetColumnIndex(iSubItem);

	switch (columnId) 
	{
	case id_LAYERNAME:
		cs =  pLayer->name;		// x64...
		break;
	case id_CURLAYER:
		if (m_CurLayerObjectId == pLayer->objectId) {
			cs.Format(_T("%d"), 6); //current	
			if (m_OldIndex == -1) m_OldIndex = iIndex;
		}
		else cs.Format(_T("%d"), 7); //none	
		break;
	case id_OFF:
		if (pLayer->isOff == Adesk::kTrue) cs.Format(_T("%d"), 1); //off	
		else cs.Format(_T("%d"), 0); //on	
		break;
	case id_FROZEN:
		if (pLayer->isFrozen == Adesk::kTrue) cs.Format(_T("%d"), 3); //frezze	
		else cs.Format(_T("%d"), 2); //thow	
		break;
	case id_LOCKED:
		if (pLayer->isLocked == Adesk::kTrue) cs.Format(_T("%d"), 5); //lock	
		else cs.Format(_T("%d"), 4); //unlock	
		break;
	case id_COLOR:  
		cs.Format(_T("%d"), pLayer->color);		
		break;
	}

}


void CLayerMgrDlg::OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	*pResult = 0;

	if (!acdbCurDwg()) return;
	
	long index = pDispInfo->item.iItem;
	long subItem = pDispInfo->item.iSubItem;
	long objCode = pDispInfo->item.lParam;

	if (pDispInfo->item.mask & LVIF_TEXT)
	{
		CString cs;
		GetTextCallback(index, subItem, objCode, cs);
		lstrcpyn(pDispInfo->item.pszText, cs, pDispInfo->item.cchTextMax);
		*pResult = 1;

	}
	//set image to first in list
	if (pDispInfo->item.mask & LVIF_IMAGE) 
	{
		pDispInfo->item.iImage = 0;
	}

}

void CLayerMgrDlg::OnDblclkList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	*pResult = 0;
}

LRESULT CLayerMgrDlg::OnListItemClick(WPARAM wParam, LPARAM lParam)
{
	int index = (int)wParam;
	int column = (int)lParam;
	
	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return 0L;

	int columnId = m_ListCtrl.GetColumnIndex(column);
	BOOL bCheck = FALSE;
	acDocManager->lockDocument(acDocManager->mdiActiveDocument());

	switch (columnId) 
	{
	case id_CURLAYER:
		pLayer = m_LayerList.Goto(objCode);
		if (pLayer->isFrozen == Adesk::kTrue) {
			//현재 포커스가 있는 곳에 Frozen이 되어 있으면 Thaw한다.
			pLayer->isFrozen = Adesk::kFalse;
			ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
			ModifyListCtrlItem(index, id_FROZEN, objCode);
			icedPostCommand(_T("CpLayerRegen"));	
		}
		if (pLayer->isLocked == Adesk::kTrue) {
			//현재 포커스가 있는 곳에 Lock이 되어 있으면 UnLock한다.
			pLayer->isLocked = Adesk::kFalse;
			ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
			ModifyListCtrlItem(index, id_LOCKED, objCode);
		}
		if (pLayer->isOff == Adesk::kTrue) {
			//현재 포커스가 있는 곳에 Off이 되어 있으면 On한다.
			pLayer->isOff = Adesk::kFalse;
			ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
			ModifyListCtrlItem(index, id_OFF, objCode);
		}
		m_CurLayerObjectId = pLayer->objectId;
		acdbCurDwg()->setClayer(m_CurLayerObjectId);
		if (m_OldIndex != objCode) {
			//이전 포커스가 있는 곳의 마크를 지운다.
			int dw = m_ListCtrl.GetItemData(m_OldIndex);
			ModifyListCtrlItem(m_OldIndex, id_CURLAYER, dw);
			//현재 포커스가 있는 곳에 마크를 그린다.
			m_OldIndex = objCode;
			ModifyListCtrlItem(objCode, id_CURLAYER, objCode);
		}
		break;
	case id_OFF:
		if (pLayer->isOff == Adesk::kTrue) 
			 pLayer->isOff = Adesk::kFalse;
		else pLayer->isOff = Adesk::kTrue;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
		ModifyListCtrlItem(index, id_OFF, objCode);
		break;
	case id_FROZEN:
		if (pLayer->isFrozen == Adesk::kTrue) { 
			 pLayer->isFrozen = Adesk::kFalse;
			 bCheck = TRUE;
		}
		else 
		{
			if (objCode == m_OldIndex)
				 AfxMessageBox(_T("Current Layer는 FREEZE할 수 없습니다."));	
			else pLayer->isFrozen = Adesk::kTrue;
		}
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
		ModifyListCtrlItem(index, id_FROZEN, objCode);
		if (bCheck) icedPostCommand(_T("CpLayerRegen"));	
		break;
	case id_LOCKED:
		if (pLayer->isLocked == Adesk::kTrue) 
			 pLayer->isLocked = Adesk::kFalse;
		else pLayer->isLocked = Adesk::kTrue;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
		ModifyListCtrlItem(index, id_LOCKED, objCode);
		break;
	case id_COLOR:
		int color = pLayer->color;
		Adesk::Boolean bOk;
		bOk = acedSetColorDialog(color, false, pLayer->color);
		if (bOk == Adesk::kTrue) {
			if (pLayer->color != color) {
				pLayer->color = color;
				ModifyLayerTableRecordColor(pLayer->objectId, color);
				ModifyListCtrlItem(index, id_COLOR, objCode);
			}
		}
		break;
	}
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());

	return 0L;
}

void CLayerMgrDlg::ModifyListCtrlItem(int index, int column, int objCode)
{
	CString cs;
	GetTextCallback(index, column, objCode, cs);
	m_ListCtrl.ModifyItemEx(index, column, objCode, cs);
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
}

void CLayerMgrDlg::OnRclickList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	*pResult = 0;

	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;
	int column = pDispInfo->item.iItem;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	CString s1, s2, s3, s4;

	CGfxPopupMenu cMenu;
	cMenu.CreatePopupMenu();

	if (m_ListCtrl.pManager != NULL)
	{
		int col = m_ListCtrl.pManager->FindColumnById(m_ListCtrl.GetColumnIndex(column));
		switch (col)
		{
		case id_OFF:
			if (pLayer->isOff == Adesk::kTrue)
			{
				s1.Format(_T("[%s] layer ON"), pLayer->name);	
				cMenu.AppendMenu(MF_STRING, ID_LAYERON, s1);
			}
			else
			{
				s2.Format(_T("[%s] layer OFF"), pLayer->name);	
				cMenu.AppendMenu(MF_STRING, ID_LAYEROFF, s2);
			}
			s3.Format(_T("[%s] layer 제외 한 ALL layer OFF"), pLayer->name);	
			cMenu.AppendMenu(MF_STRING, ID_LAYEROFFALL, s3);
			cMenu.AppendMenu(MF_SEPARATOR);
			s4 = _T("ALL layer ON");	
			cMenu.AppendMenu(MF_STRING, ID_LAYERONALL, s4);
			break;
		case id_FROZEN:
			if (pLayer->isFrozen == Adesk::kTrue)
			{
				s1.Format(_T("[%s] layer THAW"), pLayer->name);	
				cMenu.AppendMenu(MF_STRING, ID_LAYER_THOW, s1);
			}
			else
			{
				s2.Format(_T("[%s] layer FROZEN"), pLayer->name);	
				cMenu.AppendMenu(MF_STRING, ID_LAYER_FROZEN, s2);
			}
			s3.Format(_T("[%s] layer 제외 한 ALL layer FROZEN"), pLayer->name);	
			cMenu.AppendMenu(MF_STRING, ID_LAYER_FROZEN_ALL, s3);
			cMenu.AppendMenu(MF_SEPARATOR);
			s4 = _T("ALL layer THAW");	
			cMenu.AppendMenu(MF_STRING, ID_LAYER_THOW_ALL, s4);
			break;
		case id_LOCKED:
			if (pLayer->isLocked == Adesk::kTrue)
			{
				s1.Format(_T("[%s] layer UNLOCK"), pLayer->name);	
				cMenu.AppendMenu(MF_STRING, ID_LAYER_UNLOCK, s1);
			}
			else
			{
				s2.Format(_T("[%s] layer LOCK"), pLayer->name);	
				cMenu.AppendMenu(MF_STRING, ID_LAYER_LOCK, s2);
			}
			s3.Format(_T("[%s] layer 제외 한 ALL layer LOCK"), pLayer->name);	
			cMenu.AppendMenu(MF_STRING, ID_LAYER_LOCK_ALL, s3);
			cMenu.AppendMenu(MF_SEPARATOR);
			s4 = _T("ALL layer UNLOCK");	
			cMenu.AppendMenu(MF_STRING, ID_LAYER_UNLOCK_ALL, s4);
			break;
		}
	}
	
	cMenu.LoadToolBarResource(IDR_LISTMENUBMP);
	cMenu.RemapMenu(&cMenu);
	cMenu.EnableMenuItems(&cMenu, this);

	POINT pt;
	::GetCursorPos(&pt);
	cMenu.TrackPopupMenu(TPM_LEFTALIGN|TPM_RIGHTBUTTON, pt.x, pt.y, this);

	cMenu.DestroyMenu();

}
////////////////////
void CLayerMgrDlg::ModifyLayerTableRecordBoolean(AcDbObjectId objectId, int type, Adesk::Boolean bBool)
{
	acDocManager->lockDocument(acDocManager->mdiActiveDocument());
	Acad::ErrorStatus es;
	AcDbLayerTableRecord* pRecord;
	es = acdbOpenObject(pRecord, objectId, AcDb::kForWrite);
	if (es != Acad::eOk) {
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
		return;
	}
	switch (type)
	{
	case id_OFF:
		if (pRecord->isOff() != bBool) pRecord->setIsOff(bBool);
		break;
	case id_FROZEN:
		if (pRecord->isFrozen() != bBool) pRecord->setIsFrozen(bBool);
		break;
	case id_LOCKED:
		if (pRecord->isLocked() != bBool) pRecord->setIsLocked(bBool);
		break;
	}
	pRecord->close();
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());

	if(type == id_LOCKED)
	{
		resbuf prelaylock, laylock;
		acedGetVar(_T("LAYLOCKFADECTL"), &prelaylock);
		laylock = prelaylock;
		laylock.resval.rint = 0;
		acedSetVar(_T("LAYLOCKFADECTL"), &laylock);
		acedSetVar(_T("LAYLOCKFADECTL"), &prelaylock);
	}
}

////////////////////
void CLayerMgrDlg::ModifyLayerTableRecordColor(AcDbObjectId objectId, Adesk::UInt16 color)
{
	Acad::ErrorStatus es;
	AcDbLayerTableRecord* pRecord;
	es = acdbOpenObject(pRecord, objectId, AcDb::kForWrite);
	if (es != Acad::eOk) return;
	
	AcCmColor ac = pRecord->color();
	if (ac.colorIndex() != color) {
		ac.setColorIndex(color);
		pRecord->setColor(ac);
	}
	pRecord->close();

}
////////////////////
void CLayerMgrDlg::OnPopupMenuLayerOn()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	pLayer->isOff = Adesk::kFalse;
	ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
	ModifyListCtrlItem(index, id_OFF, objCode);
}
void CLayerMgrDlg::OnPopupMenuLayerOff()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	pLayer->isOff = Adesk::kTrue;
	ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
	ModifyListCtrlItem(index, id_OFF, objCode);

}
void CLayerMgrDlg::OnPopupMenuLayerOnAll()
{
	tLAYER *pLayer;
	int i, id;
	int maxn = m_ListCtrl.GetItemCount();
	for (i = 0; i < maxn; i++) {
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer)
		{
			pLayer->isOff = Adesk::kFalse;
			ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
			ModifyListCtrlItem(i, id_OFF, id);
		}
	}

}
void CLayerMgrDlg::OnPopupMenuLayerOffAll()
{
	if (!acdbCurDwg()) return;
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	int objCode = m_ListCtrl.GetItemData(index);

	tLAYER *pLayer;
	pLayer = m_LayerList.Goto(objCode);
	if (pLayer->isFrozen == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Frozen이 되어 있으면 Thaw한다.
		pLayer->isFrozen = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
		ModifyListCtrlItem(index, id_FROZEN, objCode);
	}
	if (pLayer->isLocked == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Lock이 되어 있으면 UnLock한다.
		pLayer->isLocked = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
		ModifyListCtrlItem(index, id_LOCKED, objCode);
	}
	if (pLayer->isOff == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Off이 되어 있으면 On한다.
		pLayer->isOff = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
		ModifyListCtrlItem(index, id_OFF, objCode);
	}
	m_CurLayerObjectId = pLayer->objectId;
	acdbCurDwg()->setClayer(m_CurLayerObjectId);
	if (m_OldIndex != objCode) {
		//이전 포커스가 있는 곳의 마크를 지운다.
		int dw = m_ListCtrl.GetItemData(m_OldIndex);
		ModifyListCtrlItem(m_OldIndex, id_CURLAYER, dw);
		//현재 포커스가 있는 곳에 마크를 그린다.
		m_OldIndex = objCode;
		ModifyListCtrlItem(objCode, id_CURLAYER, objCode);
	}

	int i, id;
	int maxn = m_ListCtrl.GetItemCount();
	for (i = 0; i < maxn; i++) {
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer) {
			if (id != objCode) {
				pLayer->isOff = Adesk::kTrue;
				ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
				ModifyListCtrlItem(i, id_OFF, id);
			}
		}
	}

}
/////////////////////
void CLayerMgrDlg::OnPopupMenuLayerThow()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	if (pLayer->isFrozen == Adesk::kTrue) {
		pLayer->isFrozen = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
		ModifyListCtrlItem(index, id_FROZEN, objCode);
		icedPostCommand(_T("CpLayerRegen"));	
	}

}
void CLayerMgrDlg::OnPopupMenuLayerFrozen()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	pLayer->isFrozen = Adesk::kTrue;
	ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
	ModifyListCtrlItem(index, id_FROZEN, objCode);

}
void CLayerMgrDlg::OnPopupMenuLayerThowAll()
{
	tLAYER *pLayer;
	int i, id, count = 0;

	int maxn = m_ListCtrl.GetItemCount();
	for (i = 0; i < maxn; i++) {
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer) {
			if (pLayer->isFrozen == Adesk::kTrue) {
				pLayer->isFrozen = Adesk::kFalse;
				ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
				ModifyListCtrlItem(i, id_FROZEN, id);
				count++;
			}
		}
	}
	if (count) {
		//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
		//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
		//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
		acedGetAcadDwgView()->SetFocus();
		icedPostCommand(_T("CpLayerRegen"));	
	}

}
void CLayerMgrDlg::OnPopupMenuLayerFrozenAll()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	int objCode = m_ListCtrl.GetItemData(index);

	tLAYER *pLayer;
	pLayer = m_LayerList.Goto(objCode);
	if (pLayer->isFrozen == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Frozen이 되어 있으면 Thow한다.
		pLayer->isFrozen = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
		ModifyListCtrlItem(index, id_FROZEN, objCode);
	}
	if (pLayer->isLocked == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Lock이 되어 있으면 UnLock한다.
		pLayer->isLocked = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
		ModifyListCtrlItem(index, id_LOCKED, objCode);
	}
	if (pLayer->isOff == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Off이 되어 있으면 On한다.
		pLayer->isOff = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
		ModifyListCtrlItem(index, id_OFF, objCode);
	}
	m_CurLayerObjectId = pLayer->objectId;
	acdbCurDwg()->setClayer(m_CurLayerObjectId);
	if (m_OldIndex != objCode) {
		//이전 포커스가 있는 곳의 마크를 지운다.
		int dw = m_ListCtrl.GetItemData(m_OldIndex);
		ModifyListCtrlItem(m_OldIndex, id_CURLAYER, dw);
		//현재 포커스가 있는 곳에 마크를 그린다.
		m_OldIndex = objCode;
		ModifyListCtrlItem(objCode, id_CURLAYER, objCode);
	}

	int i, id;
	int maxn = m_ListCtrl.GetItemCount();
	for (i = 0; i < maxn; i++)
	{
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer) {
			if (id != objCode) {
				pLayer->isFrozen = Adesk::kTrue;
				ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
				ModifyListCtrlItem(i, id_FROZEN, id);
			}
		}
	}

}
/////////////////////
void CLayerMgrDlg::OnPopupMenuLayerLock()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	pLayer->isLocked = Adesk::kTrue;
	ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
	ModifyListCtrlItem(index, id_LOCKED, objCode);

}
void CLayerMgrDlg::OnPopupMenuLayerUnLock()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;

	int objCode = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(objCode);
	if (pLayer == NULL) return;

	pLayer->isLocked = Adesk::kFalse;
	ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
	ModifyListCtrlItem(index, id_LOCKED, objCode);

}
void CLayerMgrDlg::OnPopupMenuLayerUnLockAll()
{
	tLAYER *pLayer;
	int i, id, count = 0;

	int maxn = m_ListCtrl.GetItemCount();
	for (i = 0; i < maxn; i++) {
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer) {
			if (pLayer->isLocked == Adesk::kTrue) {
				pLayer->isLocked = Adesk::kFalse;
				ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
				ModifyListCtrlItem(i, id_LOCKED, id);
				count++;
			}
		}
	}
	if (count > 0) {
		//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
		//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
		//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
		acedGetAcadDwgView()->SetFocus();
		icedPostCommand(_T("CpLayerRegen"));	
	}

}
void CLayerMgrDlg::OnPopupMenuLayerLockAll()
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	int objCode = m_ListCtrl.GetItemData(index);

	tLAYER *pLayer;
	pLayer = m_LayerList.Goto(objCode);
	if (pLayer->isFrozen == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Frozen이 되어 있으면 Thow한다.
		pLayer->isFrozen = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_FROZEN, pLayer->isFrozen);
		ModifyListCtrlItem(index, id_FROZEN, objCode);
	}
	if (pLayer->isLocked == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Lock이 되어 있으면 UnLock한다.
		pLayer->isLocked = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
		ModifyListCtrlItem(index, id_LOCKED, objCode);
	}
	if (pLayer->isOff == Adesk::kTrue) {
		//현재 포커스가 있는 곳에 Off이 되어 있으면 On한다.
		pLayer->isOff = Adesk::kFalse;
		ModifyLayerTableRecordBoolean(pLayer->objectId, id_OFF, pLayer->isOff);
		ModifyListCtrlItem(index, id_OFF, objCode);
	}
	m_CurLayerObjectId = pLayer->objectId;
	acdbCurDwg()->setClayer(m_CurLayerObjectId);
	if (m_OldIndex != objCode) {
		//이전 포커스가 있는 곳의 마크를 지운다.
		int dw = m_ListCtrl.GetItemData(m_OldIndex);
		ModifyListCtrlItem(m_OldIndex, id_CURLAYER, dw);
		//현재 포커스가 있는 곳에 마크를 그린다.
		m_OldIndex = objCode;
		ModifyListCtrlItem(objCode, id_CURLAYER, objCode);
	}

	int i, id;
	int maxn = m_ListCtrl.GetItemCount();
	for (i = 0; i < maxn; i++) {
		id = m_ListCtrl.GetItemData(i);
		pLayer = m_LayerList.Goto(id);
		if (pLayer) {
			if (id != objCode) {
				pLayer->isLocked = Adesk::kTrue;
				ModifyLayerTableRecordBoolean(pLayer->objectId, id_LOCKED, pLayer->isLocked);
				ModifyListCtrlItem(i, id_LOCKED, id);
			}
		}
	}

}

void CLayerMgrDlg::OnButtonNew() 
{
	acDocManager->lockDocument(acDocManager->mdiActiveDocument());
	CString sName;
	int i = 1;
	BOOL bexist;
	for (;;) 
	{
		sName.Format(_T("Layer%d"), i);	
		bexist = FindDwgLayer(sName);
		if (bexist == FALSE) break;
		i++;
	}
	CreateLayer(sName);
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
}

//----------------------------------------------------------------
// 새로운 레이어를 생성한다.
//----------------------------------------------------------------
BOOL CLayerMgrDlg::CreateLayer(CString csName, Adesk::UInt16 nColor, TCHAR* szLinetype)	
{
	if (!acdbCurDwg()) return FALSE;
	AcDbLayerTable* pTable;
	Acad::ErrorStatus es;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es));	
	}

	AcDbLayerTableRecord* pLayerTblRcd = new AcDbLayerTableRecord;
	if (pLayerTblRcd == NULL) return FALSE;

	es = pLayerTblRcd->setName(csName);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		return FALSE;
	}
	
	AcDbLayerTable* pLayerTbl;
	es = acdbCurDwg()->getLayerTable(pLayerTbl, AcDb::kForWrite);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		return FALSE;
	}

	AcCmColor cmColor;
	cmColor.setColorIndex(nColor);
	pLayerTblRcd->setColor(cmColor);

	AcDbLinetypeTable* pLinetypeTbl;
	es = acdbCurDwg()->getLinetypeTable(pLinetypeTbl, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es2));	
		}
		return FALSE;
	}

	AcDbObjectId ltypeObjId;
	es = pLinetypeTbl->getAt(szLinetype, ltypeObjId);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es2));	
		}
		return FALSE;
	}

	pLayerTblRcd->setLinetypeObjectId(ltypeObjId);

	es = pLayerTbl->add(pLayerTblRcd);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es2));			
		}
		delete pLayerTblRcd;
		return FALSE;
	}
	
	es = pLayerTbl->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es));	
		return FALSE;
	}

	es = pLayerTblRcd->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es));	
		return FALSE;
	}

	return TRUE;

}

/////////////////////////////////////////////////////////////////////////////////
LRESULT CLayerMgrDlg::OnEndLabelEdited(WPARAM wParam, LPARAM lParam) 
{
	LV_ITEM	*plvItem = (LV_ITEM	*)wParam;
	int index = (int)lParam;
	int column = m_ListCtrl.GetColumnIndex(plvItem->iSubItem);
	if (column != 1) return 0;

	CString newstr = plvItem->pszText;
	tLAYER *pLayer = m_LayerList.Goto(index);
	if (!pLayer) {
		AfxMessageBox(_T("Layer 이름 변경하기 실패.!"));	
		return 0;
	}

	tLAYER *pFind;
	pFind = m_LayerList.Find(FindLayerNameFunc, newstr.GetBuffer(newstr.GetLength()));
	if (pFind)
	{
		CString msg;
		msg.Format(_T("[ %s ]Layer는 이미 존재하오니 다른 이름으로 입력하십시요."), newstr);	
		AfxMessageBox(msg, MB_OK|MB_ICONSTOP);
		m_ListCtrl.SetItemText(plvItem->iItem, plvItem->iSubItem, pLayer->name);
		return 0;
	}
	
	acDocManager->lockDocument(acDocManager->mdiActiveDocument());
	Acad::ErrorStatus es;
	AcDbLayerTableRecord* pRecord;
	es = acdbOpenObject(pRecord, pLayer->objectId, AcDb::kForWrite);
	if (es != Acad::eOk) {
		AfxMessageBox(_T("Layer 이름 변경하기 실패.!"));	
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
		return 0;
	}

	es = pRecord->setName(newstr);
	pRecord->close();
	if (es != Acad::eOk) {
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
		AfxMessageBox(_T("Layer 이름 변경하기 실패.!"));	
		return 0;
	}
	pLayer->name = newstr;
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());

	return 1;

}

void CLayerMgrDlg::OnButtonDelete() 
{
	int index = m_ListCtrl.GetNextItem(-1, LVNI_FOCUSED|LVNI_SELECTED);
	if (index == -1) return;
	int dwId = m_ListCtrl.GetItemData(index);
	tLAYER *pLayer = m_LayerList.Goto(dwId);
	if (!pLayer) {
		AfxMessageBox(_T("Layer 삭제 실패.!"));	
		return;
	}

	if (pLayer->name.CompareNoCase(_T("defpoints")) == 0 ||		
		pLayer->name.CompareNoCase(_T("0")) == 0) {	
		CString msg;
		msg.Format(_T("[ %s ] Layer는 기본 Layer이므로 삭제할 수 없습니다."),	
			pLayer->name);
		AfxMessageBox(msg, MB_OK|MB_ICONSTOP);
		return;
	}

	acDocManager->lockDocument(acDocManager->mdiActiveDocument());
	struct resbuf eb;
	eb.restype = 8;
	eb.resval.rstring = pLayer->name.GetBuffer(pLayer->name.GetLength());
	eb.rbnext = NULL;

	ads_name sset;
	long maxn;
	if (ads_ssget(_T("X"), NULL, NULL, &eb, sset) != RTNORM)	
	{
		Acad::ErrorStatus es;
		AcDbLayerTableRecord* pRecord;
		es = acdbOpenObject(pRecord, pLayer->objectId, AcDb::kForWrite);
		if (es != Acad::eOk) {
			AfxMessageBox(_T("Layer 이름 삭제하기 실패.!"));	
			acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
			return;
		}
		es = pRecord->erase();
		if (es != Acad::eOk) {
			pRecord->close();
			AfxMessageBox(_T("Layer 이름 삭제하기 실패.!"));	
			acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
			return;
		}
		pRecord->close();
		acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
		return;
	}
	ads_sslength(sset, (Adesk::Int32*)&maxn);
	ads_ssfree(sset);
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());
	if (maxn > 0L) {
		CString msg;
		msg.Format(_T("[ %s ] Layer에 부속된 Entitiy가 있어서 삭제할 수 없습니다."),	
			pLayer->name);
		AfxMessageBox(msg, MB_OK|MB_ICONSTOP);
		return; 
	}

	Acad::ErrorStatus es;
	AcDbLayerTableRecord* pRecord;
	es = acdbOpenObject(pRecord, pLayer->objectId, AcDb::kForWrite);
	if (es != Acad::eOk) {
		AfxMessageBox(_T("Layer 이름 삭제하기 실패.!"));	
		return;
	}
	es = pRecord->erase();
	if (es != Acad::eOk) {
		pRecord->close();
		AfxMessageBox(_T("Layer 이름 삭제하기 실패.!"));	
		return;
	}
	pRecord->close();

}
/*
BOOL CLayerMgrDlg::PreTranslateMessage(MSG* pMsg) 
{
	// ESC 키를 누르면
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE) {
		// ESC키를 Tab키로 바꾼다.
		if (GetDlgItem(IDOK)->m_hWnd != pMsg->hwnd)	pMsg->wParam = VK_TAB;
	}
	return CDialog::PreTranslateMessage(pMsg);
}
*/ // 이걸 왜 하는걸까? - by lado - 2002/02/20
void CLayerMgrDlg::OnButtonCurrent() 
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("CpLayerCur"));	
}

void CLayerMgrDlg::OnButtonOff() 
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("CpLayerOff"));	
}

void CLayerMgrDlg::OnButtonFrozen() 
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("CpLayerFreeze"));	
}

void CLayerMgrDlg::OnButtonLock() 
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("CpLayerLock"));	
}

void CLayerMgrDlg::OnButtonChange() 
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("CpLayerChange"));	
}

void CLayerMgrDlg::OnButtonOffset() 
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
	icedPostCommand(_T("CpLayerOffset"));	
}

void CLayerMgrDlg::ClearScreen() 
{
	m_ListCtrl.DeleteAllItems();
	m_LayerList.FreeAll();
}





