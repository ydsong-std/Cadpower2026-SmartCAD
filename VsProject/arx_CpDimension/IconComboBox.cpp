
/////////////////////////////////  Includes  //////////////////////////////////
#include "stdafx.h"
#include "IconComboBox.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


////////////////////////////// Locals /////////////////////////////////////////

struct _IconComboData
{
  HICON m_hIcon;
  TCHAR m_szIcon[256];	
  TCHAR m_szText[256];	
};


////////////////////////////// Implementation /////////////////////////////////
//
//void DDX_CBIcon(CDataExchange* pDX, int nIDC, UINT& nIconID)
//{
//	pDX->PrepareCtrl(nIDC)= HWND hWndCtrl;
//	(IconComboBox*) CWnd::FromHandle(hWndCtrl)= IconComboBox* pCombo;
//	ASSERT(pCombo);
//	ASSERT(pCombo->IsKindOf(RUNTIME_CLASS(IconComboBox)));
//
//	if (pDX->m_bSaveAndValidate)
//		nIconID=pCombo->GetCurSelIcon();
//	else
//		pCombo->SetCurSelIcon(nIconID);
//}


IMPLEMENT_DYNAMIC(IconComboBox, CComboBox)
BEGIN_MESSAGE_MAP(IconComboBox, CComboBox)
	//{{AFX_MSG_MAP(IconComboBox)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


void IconComboBox::PreSubclassWindow() 
{
  //Let the parent do its thing
  CComboBox::PreSubclassWindow();

  //combo box must manage the strings
  ASSERT(GetWindowLongPtr(m_hWnd, GWL_STYLE) & CBS_HASSTRINGS);	//-- by iknow... 2007.5.2 --// x64 Migration

  //combo box must be owner draw variable
  ASSERT(GetWindowLongPtr(m_hWnd, GWL_STYLE) & CBS_OWNERDRAWVARIABLE);	//-- by iknow... 2007.5.2 --// x64 Migration

  //Set the Height of the combo box to just contain one small icon
  ::SendMessage(m_hWnd, CB_SETITEMHEIGHT, (WPARAM)-1, 18L);
}


int IconComboBox::AddIcon(const TCHAR* szIcon, const TCHAR* szText)	
{
  //Load up the icon
  HICON hIcon = (HICON) LoadImage(AfxGetResourceHandle(), szIcon, IMAGE_ICON, 16, 16, 0);
  ASSERT(hIcon != NULL);
  if (hIcon == NULL)
    return CB_ERR;

  //Add it to the combo box
  int nOffset = CComboBox::AddString(_T(""));

	//Hive away the info in the item data field
	_IconComboData* pData = new _IconComboData;
	pData->m_hIcon = hIcon;
//	pData->m_nIconID = nIconID;
	_tcscpy(pData->m_szIcon, szIcon);	
	_tcscpy(pData->m_szText, szText);	

	SetItemData(nOffset, (DWORD_PTR) pData);	//-- by iknow... 2007.5.2 --// x64 Migration

  //Return the offset at which it was added
	return nOffset;
}


int IconComboBox::DeleteIcon(int nIndex)
{
  //just let the parent do its thing
  return CComboBox::DeleteString(nIndex);
}


const TCHAR* IconComboBox::GetCurSelIcon()	
{
	int nIndex = GetCurSel();

	_IconComboData* pData = (_IconComboData*)GetItemData(nIndex);

	return pData->m_szIcon;
}



bool IconComboBox::SetCurSelIcon(const TCHAR* szIcon)	
{
	bool ok = false;
	/* 등록된 모든 데이터를 처음부터 비교한다 */
	for(int nIndex = 0; nIndex < GetCount(); nIndex++) {
		_IconComboData* pData = (_IconComboData*)GetItemData(nIndex);

		if(_tcsicmp(pData->m_szIcon, szIcon)==0)	{ /* 동일한 ID가 존재하면 */	
			SetCurSel(nIndex);	/* 해당 인덱스에 Focus 설정을 한다 */
			ok = true;
			break;
		}
	}
	return ok;
}


void IconComboBox::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) 
{
  lpMeasureItemStruct->itemHeight = 18;
}

void IconComboBox::DrawItem(LPDRAWITEMSTRUCT lpDIS) 
{
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);
	UINT action = lpDIS->itemAction;
	UINT state = lpDIS->itemState;
	CRect rcItem = lpDIS->rcItem;

	/* Dropdown Item List 에서 마우스가 특정 아이템에 위치한다면 */
	if((state & ODS_SELECTED) && (action & (ODA_SELECT | ODA_DRAWENTIRE))) {
		CBrush brHighlight(::GetSysColor(COLOR_HIGHLIGHT));
		CBrush* pOldBrush = (CBrush*)pDC->SelectObject(&brHighlight);

		CPen penHighlight(PS_SOLID, 1, ::GetSysColor(COLOR_HIGHLIGHT));
		CPen* pOldPen = (CPen*)pDC->SelectObject(&penHighlight);

		pDC->Rectangle(&rcItem);
		pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
		pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));

		/* SetItemData 함수를 사용하여 설정한 데이터를 얻는다 */
		_IconComboData* pData = (_IconComboData*)lpDIS->itemData;
		ASSERT(pData != NULL);
		
		if(pData && lpDIS->itemData != 0xFFFFFFFF) {
			/* 아이콘 그리기 */
			DrawIconEx(pDC->m_hDC, rcItem.left + 1, rcItem.top + 1, pData->m_hIcon, 16, 16, 0, NULL, DI_NORMAL);

			/* 문자열 그리기 */
			rcItem.left += 19;
			pDC->DrawText(pData->m_szText, rcItem, DT_SINGLELINE |DT_VCENTER ); 
		}

		pDC->SelectObject(pOldBrush);
		pDC->SelectObject(pOldPen);
	}

	/* Dropdown Item List 에서 마우스가 특정 아이템에 위치했던 예전 위치이면 */
	if(!(state & ODS_SELECTED) && (action & (ODA_SELECT | ODA_DRAWENTIRE))) {
		CBrush brWindow(::GetSysColor(COLOR_WINDOW));
		CBrush* pOldBrush = (CBrush*)pDC->SelectObject(&brWindow);

		CPen penHighlight(PS_SOLID, 1, ::GetSysColor(COLOR_WINDOW));
		CPen* pOldPen = (CPen*)pDC->SelectObject(&penHighlight);

		pDC->Rectangle(&rcItem);
		pDC->SetBkColor(::GetSysColor(COLOR_WINDOW));
		pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));

		pDC->Rectangle(&rcItem);
		pDC->SetBkColor(::GetSysColor(COLOR_WINDOW));
		pDC->SetTextColor(::GetSysColor(COLOR_WINDOWTEXT));

		/* SetItemData 함수를 사용하여 설정한 데이터를 얻는다 */
		_IconComboData* pData = (_IconComboData*)lpDIS->itemData;
		ASSERT(pData != NULL);

		if(pData && lpDIS->itemData != 0xFFFFFFFF) {
			/* 아이콘 그리기 */
			DrawIconEx(pDC->m_hDC, rcItem.left + 1, rcItem.top + 1, pData->m_hIcon, 16, 16, 0, NULL, DI_NORMAL);

			/* 문자열 그리기 */
			rcItem.left += 19;
			pDC->DrawText(pData->m_szText, rcItem, DT_SINGLELINE |DT_VCENTER ); 
		}

		pDC->SelectObject(pOldBrush);
		pDC->SelectObject(pOldPen);
	}

}

void IconComboBox::DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct) 
{
  //Free up any existing HICON's used for drawing
	_IconComboData* pData = (_IconComboData*) GetItemData(lpDeleteItemStruct->itemID);
	ASSERT(pData);
	DestroyIcon(pData->m_hIcon);

	//Free up our internal structure which is stored in the item data
	delete pData;
	
	//Let the parent do its thing
	CComboBox::DeleteItem(lpDeleteItemStruct);
}

int IconComboBox::AddString(LPCTSTR /*lpszString*/)
{
	ASSERT(FALSE); //Use AddIcon not AddString
	return CB_ERR;
}

int IconComboBox::InsertString(int /*nIndex*/, LPCTSTR /*lpszString*/)
{
	ASSERT(FALSE); //Use InsertIcon not InsertString
	return CB_ERR;
}

int IconComboBox::DeleteString(int /*nIndex*/)
{
	ASSERT(FALSE); //Use DeleteIcon not DeleteString
	return CB_ERR;
}
