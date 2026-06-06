// AreaDlg.cpp : implementation file
//

#include "stdafx.h"
#include "AreaDlg.h"
#include "calc.h"
#include "area.h"
#include "ConfigDlg.h"
#include "utility.h"
#include "Register.h"
#include <adslib.h>
#include "acdocman.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // added by lado



#ifndef WM_ACAD_MFC_BASE
#define WM_ACAD_MFC_BASE        (1000)
#endif

#ifndef WM_ACAD_KEEPFOCUS
#define WM_ACAD_KEEPFOCUS       (WM_ACAD_MFC_BASE + 1)
#endif

extern BOOL startDialog();
extern BOOL endDialog();
 

//extern HKEY  g_hRegistryKey; // blocked by lado
//extern char *g_szSection; // blocked by lado

extern tDoubleLinkList<tAREA>	m_AreaList;
extern AcDbObjectIdArray		m_ObjectArray;

int  mBtnIdMax = 5;
UINT mBtnId[] = {
	IDC_BUTTON_SELECT,
	IDC_BUTTON_CONFIG,
	IDC_BUTTON_DRAW,
	IDC_BUTTON_DELETE,
	IDOK,
};


static BOOL PASCAL NEAR ReadWindowPlacement(LPWINDOWPLACEMENT pwp)
{
	TCHAR *szFormat = _T("%u,%u,%d,%d,%d,%d,%d,%d,%d,%d"); 

	CString strBuffer = gRegister.ReadKeyStr(_T("Settings"), _T("WindowPos"), _T("")); 
	if (strBuffer.IsEmpty()) return FALSE;

	WINDOWPLACEMENT wp;
	int nRead = _stscanf(strBuffer, szFormat,
		&wp.flags, &wp.showCmd,
		&wp.ptMinPosition.x, &wp.ptMinPosition.y,
		&wp.ptMaxPosition.x, &wp.ptMaxPosition.y,
		&wp.rcNormalPosition.left, &wp.rcNormalPosition.top,
		&wp.rcNormalPosition.right, &wp.rcNormalPosition.bottom);

	if (nRead != 10) return FALSE;

	wp.length = sizeof wp;
	*pwp = wp;

	return TRUE;

}

// write a window placement to settings section of app's ini file
static void PASCAL NEAR WriteWindowPlacement(LPWINDOWPLACEMENT pwp)
{
	TCHAR *szFormat = _T("%u,%u,%d,%d,%d,%d,%d,%d,%d,%d"); 

	CString csBuffer;
	csBuffer.Format(szFormat, 
		pwp->flags, pwp->showCmd,
		pwp->ptMinPosition.x, pwp->ptMinPosition.y,
		pwp->ptMaxPosition.x, pwp->ptMaxPosition.y,
		pwp->rcNormalPosition.left, pwp->rcNormalPosition.top,
		pwp->rcNormalPosition.right, pwp->rcNormalPosition.bottom);

	gRegister.SaveKeyStr(_T("Settings"), _T("WindowPos"), csBuffer); 

}

/////////////////////////////////////////////////////////////////////////////
// CAreaDlg dialog


CAreaDlg::CAreaDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAreaDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAreaDlg)
	//}}AFX_DATA_INIT
	_FIRST = TRUE;
}


void CAreaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAreaDlg)
	DDX_Control(pDX, IDC_BUTTON_DELETE, m_ButtonDelete);
	DDX_Control(pDX, IDC_LIST1, m_ListCtrl);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAreaDlg, CDialog)
	//{{AFX_MSG_MAP(CAreaDlg)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BUTTON_CONFIG, OnButtonConfig)
	ON_BN_CLICKED(IDC_BUTTON_SELECT, OnButtonSelect)
	ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST1, OnGetdispinfoList1)
	ON_WM_SIZE()
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BUTTON_DRAW, OnButtonDraw)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_ACAD_KEEPFOCUS, onAcadKeepFocus)
	ON_MESSAGE(WM_LISTEX_NOTIFY, OnListExNotify)
	ON_MESSAGE(WM_LISTITEM_EDITED, OnEndLabelEdited)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST1, OnLvnItemchangedList1)
END_MESSAGE_MAP()

////////////////////////////////////////////////////////////////////////////

BOOL CAreaDlg::Create(CWnd* pParent)
{
	return CDialog::Create(CAreaDlg::IDD, pParent);
}

void CAreaDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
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

void CAreaDlg::HideDialog() 
{
	WINDOWPLACEMENT wp;
	wp.length = sizeof wp;
	if (GetWindowPlacement(&wp))
	{
		wp.flags = 0;
		if (IsZoomed())	wp.flags |= WPF_RESTORETOMAXIMIZED;
		WriteWindowPlacement(&wp);
	}
	ShowWindow(SW_HIDE);
}

void CAreaDlg::OnClose() 
{
	endDialog();
}

void CAreaDlg::OnCancel() 
{
	endDialog();
}
/////////////////////////////////////////////////////////////////////////////
//	onAcadKeepFocus()
//	This function gets called repeatedly whenever the mouse is moved over
//	the AutoCAD window.

// 2007.1 x64 Migration
//afx_msg LONG CAreaDlg::onAcadKeepFocus(UINT, LONG)
//{
//	return TRUE;
//}

/////////////////////////////////////////////////////////////////////////////
// CAreaDlg message handlers

void CAreaDlg::OnSize(UINT nType, int cx, int cy) 
{
	if (cx < m_DialogMinimumWidth) cx = m_DialogMinimumWidth;

	CDialog::OnSize(nType, cx, cy);

	if (_FIRST) { _FIRST = FALSE; return; }

	CRect rect;
	GetWindowRect(rect);
	if (rect.Width() < m_DialogMinimumWidth)
		MoveWindow(rect.left, rect.top, m_DialogMinimumWidth, rect.Height());
	
	GetWindowRect(rect);
	CWnd *pWnd = GetDlgItem(IDC_LIST1);
	pWnd->MoveWindow(2, 30, rect.Width()-12, rect.Height()-60);

}

void CAreaDlg::OnButtonConfig() 
{
	CAcModuleResourceOverride useThisDllResource;
	gConfig.DoModal();
}

void CAreaDlg::OnButtonSelect() 
{
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CpPointingArea")); 
}

void CAreaDlg::OnButtonDraw() 
{
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	icedPostCommand(_T("CpDrawAreaBox")); 
}

BOOL CAreaDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	SET_ICON_ARX_APP	//-- by iknow... 2006.9.6 --// 아이콘 추가.

	CRect rect;
	CWnd *pWnd;
	m_DialogMinimumWidth = 0;
	int i;
	for (i = 0; i < mBtnIdMax; i++) {
		pWnd = GetDlgItem(mBtnId[i]);
		pWnd->GetWindowRect(rect);
		m_DialogMinimumWidth = m_DialogMinimumWidth + rect.Width();
	}
	m_DialogMinimumWidth = m_DialogMinimumWidth + 10;

	m_ButtonDelete.LoadBitmap(IDB_DELETE, false);
	m_ButtonDelete.SetToolTip(_T("모든 면적 산출식 삭제")); 

	//////////////////////
	CGfxColumnManager *pManager = m_ListCtrl.CreateColumnManager();
	pManager->DefineColumn(0, _T(""), NULL, LVCFMT_LEFT, 0, fhNoSortArrow|fhNoResizeColumn); 
	pManager->DefineColumn(1, _T("실명"), NULL, LVCFMT_LEFT, 80, fhEdit); 
	pManager->DefineColumn(2, _T("번호"), NULL, LVCFMT_LEFT, 40, fhEdit|fhNumeric); 
	pManager->DefineColumn(3, _T("계산식"), NULL, LVCFMT_LEFT, 150, fhEdit); 
	pManager->DefineColumn(4, _T("면적(m2)"), NULL, LVCFMT_RIGHT, 80); 
	pManager->DefineColumn(5, _T("면적(평)"), NULL, LVCFMT_RIGHT, 80); 
	int _DEFCOLS[] = { 0,1,2,3,4,5 };
	pManager->DefineDefaultColumns(sizeof(_DEFCOLS)/sizeof(int), _DEFCOLS);

	//pManager->ReadFromProfile(g_hRegistryKey, g_szSection);
	pManager->ReadFromProfile(HKEY_CURRENT_USER, acpxProductKey()+_T("\\CpAreaCalc")); // modified by lado   

	m_ListCtrl.SetEditableLButtonClick(false);
	m_ListCtrl.OnInit();
	m_ListCtrl.ModifyFlag(0,fHighRowSelect|fVertGrid|fHorizGrid|fAutoSort,0);
	m_ListCtrl.SetupColumnData();
	m_ListCtrl.SetItemHeight(18);

	return TRUE;
}

BOOL CAreaDlg::DestroyWindow() 
{
	if (m_ListCtrl.GetCategoryManager()) 
		m_ListCtrl.EnableCategoryView(false);
	
	CGfxColumnManager *pManager = m_ListCtrl.GetColumnManager();
	pManager->RetrieveColumnData(&m_ListCtrl);
	//pManager->WriteToProfile(g_hRegistryKey, g_szSection);
	pManager->WriteToProfile(HKEY_CURRENT_USER, acpxProductKey()+_T("\\CpAreaCalc")); // modified by lado  

	if (gConfig.m_bModified) gConfig.SaveConfigIniValue();

	WINDOWPLACEMENT wp;
	wp.length = sizeof wp;
	if (GetWindowPlacement(&wp))
	{
		wp.flags = 0;
		if (IsZoomed())	wp.flags |= WPF_RESTORETOMAXIMIZED;
		WriteWindowPlacement(&wp);
	}
	return CDialog::DestroyWindow();
}

void CAreaDlg::GetTextCallback(int iIndex, int iSubItem, long lCode, CString& cs)
{
	int lastId = m_AreaList.Count()-1;
	tAREA *pArea = m_AreaList.Goto(lCode);
	if (pArea == NULL) return;

	CString fm;
	double area;
	cs = _T("");  
	int columnId = m_ListCtrl.GetColumnIndex(iSubItem);

	switch (columnId) 
	{
	case 1:
		cs = pArea->name;
		break;
	case 2:
		if (pArea->no == 0) cs = _T("소계"); 
		else if (pArea->no == -1) cs = _T("합계"); 
		else cs.Format(_T("%d"), pArea->no); 
		break;
	case 3:
		cs = pArea->string;  	// x64...
		break;
	case 4:
		if (pArea->no < 1) {
			//소계면적
			fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea);  
			area = pArea->area;
			cs.Format(fm, area); 
		}
		else {
			//Line면적
			fm.Format(_T("%%.%df"), gConfig.m_iDigitArea);  
			area = pArea->area;
			cs.Format(fm, area); 
		}
		break;
	case 5:  
		if (pArea->no < 1) {
			fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea);  
			area = pArea->area * 0.3025;
			if (gConfig.m_bRoundUpSumArea) 
				 area = RoundUp(area, gConfig.m_iDigitSumArea);
			else area = RoundDn(area, gConfig.m_iDigitSumArea);
			cs.Format(fm, area); 
		}
		break;
	}

}

LRESULT CAreaDlg::OnListExNotify(WPARAM wParam, LPARAM lParam)
{
	LXHDREX * pLx = (LXHDREX *)lParam;
	ASSERT(pLx);
	tAREA *pArea = m_AreaList.Goto(pLx->iItem);

	switch(pLx->iNotifyCode)
	{
	case NTEX_ITEMINFO:
		if (pArea->no == 0) {
			if (pLx->iSubItem == 2 || pLx->iSubItem == 4 || pLx->iSubItem == 5)
			{
				pLx->dwFlag |= LXHDREX::exTextColor;
				pLx->crText = RGB(255,0,0);
			}
		}
		if (pArea->no == -1) {
			if (pLx->iSubItem == 2 || pLx->iSubItem == 4 || pLx->iSubItem == 5)
			{
				pLx->dwFlag |= LXHDREX::exTextColor;
				pLx->crText = RGB(0,0,255);
			}
		}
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

void CAreaDlg::OnGetdispinfoList1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	LV_DISPINFO* pDispInfo = (LV_DISPINFO*)pNMHDR;
	*pResult = 0;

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

}
///////////////////////////////////////////////////////////////////////////
LRESULT CAreaDlg::OnEndLabelEdited(WPARAM wParam, LPARAM lParam) 
{
	LV_ITEM	*plvItem = (LV_ITEM	*)wParam;
	int index = (int)lParam;
	int column = m_ListCtrl.GetColumnIndex(plvItem->iSubItem);

	CString string = plvItem->pszText;

	tAREA *pArea = m_AreaList.Goto(index);
	if (pArea == NULL) return 0;

	int no;
	AcDbObject *pObj;
	AcDbText *pText;
	CCalc cCalc;
	double area, sum, total;
	CString fm, cs;
	Acad::ErrorStatus es;
	ads_name ename;

	switch (column)
	{
	case 1:
		pArea->name = string;
		break;
	case 2:
		no = _ttoi(string.GetBuffer(string.GetLength()));
		if (pArea->no != no) {
			if (pArea->objectId != AcDbObjectId::kNull) {
				es = acdbOpenAcDbObject(pObj, pArea->objectId, AcDb::kForWrite);
				if (es == Acad::eOk) {
					pText = AcDbText::cast(pObj);
					pText->setTextString(string.GetBuffer(string.GetLength()));
					pText->close();
					acdbGetAdsName(ename, pArea->objectId);
					ads_redraw(ename, 1);
					pArea->no = no;
				}
				else {
					cs.Empty();
					if (pArea->no > 0) cs.Format(_T("%d"), pArea->no); 
					m_ListCtrl.SetItemText(plvItem->iItem, column, cs);
				}
			}
			else {
				if (pArea->no == 0) {
					cs = _T("소계"); 
					m_ListCtrl.SetItemText(plvItem->iItem, column, cs);
				}
				if (pArea->no == -1) {
					cs = _T("합계"); 
					m_ListCtrl.SetItemText(plvItem->iItem, column, cs);
				}
			}
		}
		break;
	case 3:
		if (pArea->string.CompareNoCase(string) != 0)
		{
			//기존과틀리면 재 계산.
			area = cCalc.Calculate(string);
			if (pArea->area != area) 
			{
				pArea->string = string;
				if (gConfig.m_bRoundUpArea) 
					 area = RoundUp(area, gConfig.m_iDigitArea);
				else area = RoundDn(area, gConfig.m_iDigitArea);
				pArea->area = area;

				fm.Format(_T("%%.%df"), gConfig.m_iDigitArea); 
				cs.Format(fm, area); 
				m_ListCtrl.SetItemText(plvItem->iItem, 4, cs);
				
				//소계면적수정
				sum = total = 0;
				pArea = m_AreaList.Top();
				while (pArea)
				{
					if (pArea->no > 0) sum = sum + pArea->area;
					else if (pArea->no == 0) {
						fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea); 
						if (gConfig.m_bRoundUpSumArea) 
							 sum = RoundUp(sum, gConfig.m_iDigitSumArea);
						else sum = RoundDn(sum, gConfig.m_iDigitSumArea);
						pArea->area = sum;
						cs.Format(fm, sum);
						m_ListCtrl.SetItemText(m_AreaList.CurNo(), 4, cs);
						total = total + sum;

						sum = pArea->area * 0.3025;
						if (gConfig.m_bRoundUpSumArea) 
							 sum = RoundUp(sum, gConfig.m_iDigitSumArea);
						else sum = RoundDn(sum, gConfig.m_iDigitSumArea);
						cs.Format(fm, sum);
						m_ListCtrl.SetItemText(m_AreaList.CurNo(), 5, cs);
						
						sum = 0;
					}
					pArea = m_AreaList.Next();
				}
				//합계면적수정
				pArea = m_AreaList.Bottom();
				if (pArea)
				{
					if (pArea->no == -1)
					{
						pArea->area = total;
						fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea); 
						cs.Format(fm, total);
						m_ListCtrl.SetItemText(m_AreaList.CurNo(), 4, cs);

						total = pArea->area * 0.3025;
						if (gConfig.m_bRoundUpSumArea) 
							 total = RoundUp(total, gConfig.m_iDigitSumArea);
						else total = RoundDn(total, gConfig.m_iDigitSumArea);
						cs.Format(fm, total);
						m_ListCtrl.SetItemText(m_AreaList.CurNo(), 5, cs);
					}
				}
			}
		}
		break;
	}

	return 1;

}

BOOL CAreaDlg::PreTranslateMessage(MSG* pMsg) 
{
	// ESC 키를 누르면
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE) {
		// ESC키를 Tab키로 바꾼다.
		if (GetDlgItem(IDOK)->m_hWnd != pMsg->hwnd)	pMsg->wParam = VK_TAB;
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

void CAreaDlg::OnButtonDelete() 
{
	int n = m_AreaList.Count();
	if (n > 0) {
		CString msg;
		msg.Format(_T("%d 개의 목록이 있습니다. 모두 지우시겠습니까 ?"), n); 
		if (AfxMessageBox(msg, MB_YESNO) == IDNO) return;
	}
	m_AreaList.FreeAll();
	m_ListCtrl.DeleteAllItems();
	
	n = m_ObjectArray.length();
	if (n == 0) return;
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, _T('^'), 0); 
	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_BACK, 0);
	acDocManager->lockDocument(acDocManager->mdiActiveDocument());
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	for (int i = 0; i < n; i++) {
		objectId = m_ObjectArray.at(i);
		if (acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite) == Acad::eOk)
		{
			pEntity->erase();
			pEntity->close();
		}
	}
	acDocManager->unlockDocument(acDocManager->mdiActiveDocument());

	while(m_ObjectArray.isEmpty() != Adesk::kTrue) 
		m_ObjectArray.removeFirst();

}


void CAreaDlg::OnLvnItemchangedList1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}






