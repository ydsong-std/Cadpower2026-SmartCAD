// NsListCtrlExt.cpp : implementation file
//

#include "stdafx.h"
//#include "RgListCtrlExt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// NsListCtrlExt

RgListCtrlExt::RgListCtrlExt()
{
}

RgListCtrlExt::~RgListCtrlExt()
{
//	if (m_smallImage.m_hImageList)
//		m_smallImage.Detach();
//	if (m_largeImage.m_hImageList)
//		m_largeImage.Detach();
}


BEGIN_MESSAGE_MAP(RgListCtrlExt, CListCtrl)
	//{{AFX_MSG_MAP(NsListCtrlExt)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NsListCtrlExt message handlers

//--- 이미지 변경
void RgListCtrlExt::SetItemImage(int index, int image)
{
	LV_ITEM		lvitem;
	lvitem.mask = LVIF_IMAGE ;
	lvitem.iImage = image;
	lvitem.iItem = index;
	lvitem.iSubItem = 0;
	SetItem(&lvitem);
}

//--- 아이템들을 update한다. ( SetItemCount() 후에 변경 반영시 )
void RgListCtrlExt::UpdateItems()
{
	int iTop = GetTopIndex();
	int iBottom = iTop + GetCountPerPage();
	if (GetItemCount() > iBottom)
		return;

	RedrawItems(iTop, iBottom);
	Invalidate();
	UpdateWindow();
}

void RgListCtrlExt::SetSelectdItemClear()
{
	int CNT = this->GetSelectedCount();

	int index=-1;
	for (int in=0; in<CNT; in++)
	{
		index = GetNextItem(index, LVNI_SELECTED);
		if (index!=-1)
			SetItemState(index, 0, LVIS_SELECTED);
	}
}

//--- 다중 선택된 아이템 리스트
int RgListCtrlExt::GetSelectdItemList(RgIntArray& numlist)
{
	int CNT = this->GetSelectedCount();
	if (CNT==0)
		return 0;

	int index=-1;
	for (int in=0; in<CNT; in++)
	{
		index = GetNextItem(index, LVNI_SELECTED);
		if (index!=-1)
			numlist.Append(index);
	}
	return CNT;
}

//--- 다중 선택된 아이템 리스트
int RgListCtrlExt::GetSelectdItemList(RgStringArray& sNamelist)
{
	int CNT = this->GetSelectedCount();
	if (CNT==0)
		return 0;

	CString str;
	int index=-1;
	for (int in=0; in<CNT; in++)
	{
		index = GetNextItem(index, LVNI_SELECTED);
		if (index!=-1)
		{
			str = GetItemText(index,0);
			sNamelist.Append(str);
		}
	}
	return CNT;
}

//--- 해당하는 문자의 아이템 Index
int RgListCtrlExt::GetTextItem(LPCTSTR lpstr)
{
	CString str;
	int CNT = this->GetItemCount();
	for (int in=0; in<CNT; in++)
	{
		str = GetItemText(in,0);
		if (str.CompareNoCase(lpstr)==0)
			return in;
	}
	return -1;
}

void RgListCtrlExt::GetColumnAtiveSize(int CNT, CString sHead[], CString sFormat[], int size[])
{
	int iPaddingSize = 4*GetSystemMetrics(SM_CXDLGFRAME);
	CDC* cdc = this->GetDC();
	
	CFont *pFont = this->GetFont();
	ASSERT(pFont);
	CFont* pPrevFont = cdc->SelectObject(pFont);

	for (int in=0; in<CNT; in++)
	{
 		TEXTMETRIC tm;
 		cdc->GetTextMetrics(&tm);
		size[in] = cdc->GetOutputTextExtent(sHead[in]).cx + 2*tm.tmAveCharWidth; // header width

		int width = cdc->GetOutputTextExtent(sFormat[in]).cx;
		if (width > size[in])
			size[in] = width + iPaddingSize;
	}

	cdc->SelectObject(pPrevFont);
	this->ReleaseDC(cdc);
}


