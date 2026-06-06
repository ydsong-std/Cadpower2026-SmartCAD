// HeaderCtrlEx1.cpp : implementation file
//

#include "stdafx.h"
//#include "RgHeaderCtrlExt.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// NsHeaderCtrlEx

RgHeaderCtrlExt::RgHeaderCtrlExt()
{
	m_FillColor = GetSysColor(COLOR_BTNFACE);
}

RgHeaderCtrlExt::~RgHeaderCtrlExt()
{
}


BEGIN_MESSAGE_MAP(RgHeaderCtrlExt, CHeaderCtrl)
	//{{AFX_MSG_MAP(RgHeaderCtrlExt)
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// NsHeaderCtrlEx message handlers

BOOL RgHeaderCtrlExt::OnEraseBkgnd(CDC* pDC) 
{
	CRect rect;
	GetClientRect(&rect);
	pDC->FillSolidRect(rect, m_FillColor);
	return true;
//	return CFormView::OnEraseBkgnd(pDC);
}


void RgHeaderCtrlExt::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{

   ASSERT(lpDrawItemStruct->CtlType == ODT_HEADER);

   HDITEM hdi;
   TCHAR  lpBuffer[256];

   hdi.mask = HDI_TEXT;
   hdi.pszText = lpBuffer;
   hdi.cchTextMax = 256;

   GetItem(lpDrawItemStruct->itemID, &hdi);

   	
	CDC* pDC;
	pDC = CDC::FromHandle(lpDrawItemStruct->hDC);

	CRect rect = lpDrawItemStruct->rcItem;
	pDC->FillSolidRect(&rect, m_FillColor);


	//THIS FONT IS ONLY FOR DRAWING AS LONG AS WE DON'T DO A SetFont(...)
	pDC->SelectObject(GetStockObject(DEFAULT_GUI_FONT));
   // Draw the button frame.
//   ::DrawFrameControl(lpDrawItemStruct->hDC, 
//      &lpDrawItemStruct->rcItem, DFC_BUTTON, DFCS_BUTTONPUSH);

	UINT uFormat = DT_CENTER|DT_SINGLELINE|DT_VCENTER;
	//DRAW THE TEXT
   ::DrawText(lpDrawItemStruct->hDC, lpBuffer, _tcslen(lpBuffer), 
      &lpDrawItemStruct->rcItem, uFormat);

   pDC->SelectStockObject(SYSTEM_FONT);
}


void RgHeaderCtrlExt::SubclassWnd(CListCtrl* pListCtrl)
{
	CHeaderCtrl* pHeader = pListCtrl->GetHeaderCtrl();
	if (pHeader==NULL)
		return;

	VERIFY(SubclassWindow(pHeader->m_hWnd));

	HDITEM hdItem;
	hdItem.mask = HDI_FORMAT;
	for (int i=0; i<GetItemCount(); i++)
	{
		GetItem(i,&hdItem);
		hdItem.fmt|= HDF_OWNERDRAW;
		SetItem(i,&hdItem);
	}
}

