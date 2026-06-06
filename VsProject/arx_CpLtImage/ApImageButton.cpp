
#include "stdafx.h"	
#include "ApImageButton.h"
  
#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#if _WIN32_WINDOWS >= 0x0410	//msimg32 library is provided only for winver > 95
#pragma comment( lib, "msimg32" )
#endif

// no automatic class substitution for this file!
#ifdef CImageButton
#undef CImageButton      CImageButton
#endif

// CImageButton
IMPLEMENT_DYNAMIC(CImageButton, CButton)

CImageButton::CImageButton() 
{  
#if (_MFC_VER < 0x0250)
  hwndOwner = NULL;  // initialize hwndOwner for GetOwner() and SetOwner() support in MFC < 2.5
#endif 
	m_nWidth=0;
	m_nHeight=0;
	
	m_nBevelThickness=0;
	m_crBorderColor=RGB(0, 255, 255);
	m_bChecked=FALSE;
} 



CImageButton::~CImageButton()
{
} 

void CImageButton::SetSelectType(COLORREF borderColor,int bevel)
{
	m_crBorderColor=borderColor;
	m_nBevelThickness=bevel;
}

void CImageButton::SetCheck(BOOL state)
{
	m_bChecked=state;
	Invalidate(FALSE);
}
void CImageButton::SetImage(UINT nBitmapId)
{
	BOOL bRet;
	BITMAP bm; 

	m_bmImage.Detach(); 
	bRet = m_bmImage.LoadBitmap(nBitmapId); 
	
	if(bRet == TRUE){ 		
		m_bmImage.GetBitmap(&bm); 		
		m_nWidth = bm.bmWidth ; 		
		m_nHeight = bm.bmHeight; 		
	}	
} 


void CImageButton::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	CDC memDC; 
	CBitmap* pOldBitmap; 

	CDC* pDC = CDC::FromHandle(lpDIS->hDC);

	UINT state = lpDIS->itemState; 
	CRect focusRect, btnRect;
	focusRect.CopyRect(&lpDIS->rcItem); 
	btnRect.CopyRect(&lpDIS->rcItem); 

	CRect rect;
	GetWindowRect(rect);
	GetParent()->ScreenToClient(rect); 
	
	if(m_nWidth>0 && m_nHeight>0){
		MoveWindow(rect.left,rect.top,m_nWidth+2,m_nHeight+2);
	}
	
	CDC dcMem;
	dcMem.CreateCompatibleDC(pDC);
	pOldBitmap = dcMem.SelectObject(&m_bmImage);	
	
	
	if (m_bChecked) {		
		CRect tRect(btnRect);
		if(m_nBevelThickness>0){
			pDC->BitBlt(1,1,m_nWidth,m_nHeight, &dcMem, 0, 0, SRCCOPY   );

			DrawSelMark(pDC,0,0,m_nWidth,m_nHeight,RGB(255,255,255),100);
			/*
			tRect.DeflateRect(1,1);	
			for(int i=0;i<m_nBevelThickness;i++){
				tRect.DeflateRect(1,1);		
				pDC->Draw3dRect(tRect,m_crBorderColor,m_crBorderColor);
			}
			*/
		}
		else{
			pDC->BitBlt(1,1,m_nWidth,m_nHeight, &dcMem, 0, 0, NOTSRCCOPY   );
		}
	}
	else {
		pDC->BitBlt(1,1,m_nWidth,m_nHeight, &dcMem, 0, 0, SRCCOPY);
    }
	pDC->Draw3dRect(btnRect,RGB(128,128,128),RGB(255,255,255));
	dcMem.SelectObject(pOldBitmap) ; 
} 

void CImageButton::DrawSelMark(CDC *pDC, int xPos,int yPos,int nWidth,int nHeight,COLORREF color,int nOpacity)
{
	CBitmap bitmap;
	CDC srcDC;

	srcDC.CreateCompatibleDC(pDC);
	bitmap.CreateCompatibleBitmap(pDC,nWidth,nHeight);
	CBitmap* pOldBitmap=srcDC.SelectObject(&bitmap);	
	
	CBrush	brBackground(color);

	CRect rect(0,0,nWidth,nHeight);
	srcDC.FillRect(rect, &brBackground);

	BLENDFUNCTION blendFunc = {AC_SRC_OVER, 0, nOpacity, 0 };
	AlphaBlend(pDC->m_hDC,xPos,yPos,nWidth,nHeight, srcDC.m_hDC,0,0,nWidth,nHeight,blendFunc);
	
	//ApWndToBmp(szFile,pDC,xPos,yPos,nWidth,nHeight);

	srcDC.SelectObject(pOldBitmap);
	DeleteDC(srcDC);	
	if(bitmap.m_hObject) bitmap.DeleteObject();	
}





