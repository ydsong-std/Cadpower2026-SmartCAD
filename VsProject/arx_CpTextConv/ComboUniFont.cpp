// ComboBoxUniFont.cpp : implementation file
//

#include "stdafx.h"
#include "ComboUniFont.h"

#include <fstream>	//-- by iknow... 2006.5.12 --//	#include <fstream.h>

#include <adslib.h>

//*************************************************************************
int CALLBACK EnumFontProc(ENUMLOGFONT* lpelf, NEWTEXTMETRIC* lpntm,
						  unsigned long nFontType, LPARAM lParam)
{
	int id;
	CComboBox *pCombo = (CComboBox *)lParam;
	if (nFontType & TRUETYPE_FONTTYPE) {
		id = pCombo->AddString(lpelf->elfLogFont.lfFaceName);
		pCombo->SetItemData(id, (DWORD_PTR)ID_TRUEFONT);		//-- by iknow... 2007.5.2 --// x64 Migration
	}
	return(TRUE);
}

/////////////////////////////////////////////////////////////////////////////
// CComboUniFont

CComboUniFont::CComboUniFont()
{
	m_First = TRUE;
}

CComboUniFont::~CComboUniFont()
{
	ResetContent();
	if (m_pBitmapTrueFont) delete m_pBitmapTrueFont;
	if (m_pBitmapAcadFont) delete m_pBitmapAcadFont;
}


BEGIN_MESSAGE_MAP(CComboUniFont, CComboBox)
	//{{AFX_MSG_MAP(CComboUniFont)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboUniFont message handlers

void CComboUniFont::PreSubclassWindow() 
{
	m_pBitmapTrueFont = new CBitmap;
	m_pBitmapTrueFont->LoadBitmap(_T("TRUEFONT")); 
	
	m_pBitmapAcadFont = new CBitmap;
	m_pBitmapAcadFont->LoadBitmap(_T("ACADFONT")); 

	CComboBox::PreSubclassWindow();
}

///////////////////////////////////////////////////////////////////////////
// Type = 0;  TrueType Font와 Acad *.shx Font의 목록을 만든다.
// Type = 1;  Acad *.shx Font의 목록을 만든다.
void CComboUniFont::Init(CString csCurFontName, 
						 UINT idComboBigFont, 
						 CWnd *pParant)
{
	m_csCurFontName = csCurFontName;
	m_pParant = pParant;
	m_pComboBigFont = (CComboBigFont *)m_pParant->GetDlgItem(idComboBigFont);

	ResetContent();

	CDC *dc = GetDC();
	::EnumFontFamilies(dc->m_hDC, NULL, (FONTENUMPROC)EnumFontProc, (LPARAM)this);
	ReleaseDC(dc);

	MakeAcadFontList();

	int id = 0;
	if (!csCurFontName.IsEmpty()) {
		id = FindString(-1, (LPCTSTR)csCurFontName);
		if (id == CB_ERR) id = 0;
	}
	SetCurSel(id);

	DWORD dw = GetItemData(id);
	m_idType = (int)dw;
	if (m_idType == ID_TRUEFONT)
		m_pComboBigFont->EnableWindow(FALSE);

	m_First = FALSE;

}

//**************************************************************************
void CComboUniFont::MakeAcadFontList()
{
	TCHAR path[_MAX_PATH];
	TCHAR folder[_MAX_DIR];
	char string[80], ch;	//-- by iknow... 2006.5.9 --//	데이터 파일은 ASCII

	struct resbuf rb;
	CString csPrefix;
	ads_getvar(_T("ACADPREFIX"), &rb);
	csPrefix = rb.resval.rstring;

	TCHAR *buf = csPrefix.GetBuffer(csPrefix.GetLength() + 2);
	_tcscat(buf, _T(";"));

	int id;
	BOOL bOk;
	TCHAR *ps = _tcstok(buf, _T(";"));
	while (ps != NULL) 
	{
		_tcscpy(folder, ps);
		if (folder[_tcslen(folder)-1] != _T('\\')) _tcscat(folder, _T("\\"));

		_tcscpy(path, folder);
		_tcscat(path, _T("*.shx"));

		CFileFind ff;
		bOk = ff.FindFile(path);
		while (bOk) 
		{
			bOk = ff.FindNextFile();
			CString csFilePath = ff.GetFilePath();
			CString csFileName = ff.GetFileName();
			csFileName.MakeLower();

			ifstream fin;
			fin.open(csFilePath);
			if (fin.good()) 
			{
				fin.get(string, 80).get(ch);
				fin.close();
				_strlwr(string);
				if (strstr(string, "unifont") != NULL || strstr(string, "shapes") != NULL) 
				{
					id = AddString(csFileName);
					SetItemData(id, (DWORD_PTR)ID_ACADFONT);	//-- by iknow... 2007.5.2 --// x64 Migration
				}
				else if (strstr(string, "bigfont") != NULL) 
				{
					id = m_pComboBigFont->AddString(csFileName);
					m_pComboBigFont->SetItemData(id, (DWORD_PTR)ID_ACADFONT);	//-- by iknow... 2007.5.2 --// x64 Migration
					//m_pComboBigFont->Invalidate();
				}
			}
		}
		ps = _tcstok(NULL, _T(";"));
	}
}

//**************************************************************************
void CComboUniFont::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) 
{
	CDC		dcContext;
	CRect	rItemRect(lpDrawItemStruct->rcItem);
	CRect	rTextRect(rItemRect);
	CRect	rBlockRect;
	CBrush	brFrameBrush;
	int		iItem = lpDrawItemStruct->itemID;
	int		iAction = lpDrawItemStruct->itemAction;
	int		iState = lpDrawItemStruct->itemState;
	COLORREF crColor = 0;
	COLORREF crNormal = GetSysColor(COLOR_WINDOW);
	COLORREF crSelected = GetSysColor(COLOR_HIGHLIGHT);
	COLORREF crText = GetSysColor(COLOR_WINDOWTEXT);
	
	if(iItem < 0) return;

	CString csString;
	GetLBText(iItem, csString);

	int idType = (int)GetItemData(iItem);
	if (idType == ID_TRUEFONT)
		 m_pComboBigFont->EnableWindow(FALSE);
	else m_pComboBigFont->EnableWindow(TRUE);

	if (!dcContext.Attach(lpDrawItemStruct->hDC)) return;

	brFrameBrush.CreateStockObject(BLACK_BRUSH);
	rTextRect.left = rItemRect.left + 20;

	SIZE size;
	::GetTextExtentPoint32(lpDrawItemStruct->hDC, 
		csString, csString.GetLength(), &size);
	rTextRect.right = rTextRect.left + size.cx + 2;

	if (iState & ODS_SELECTED) { 
		// If Selected
		//Set Inverted Text Color (With Mask)
		dcContext.SetTextColor((0x00FFFFFF & ~(crText)));
		//Set BG To Highlight Color
		dcContext.SetBkColor(crSelected);
		//Erase Item
		dcContext.FillSolidRect(&rTextRect, crSelected);
	}
	else {
		// If Not Selected Set Standard Attributes
		dcContext.SetTextColor(crText); // Set Text Color
		dcContext.SetBkColor(crNormal); // Set BG Color
		// Erase Item
		dcContext.FillSolidRect(&rTextRect, crNormal);
	}

	//-- by iknow... 2006.6.15 --// 2007 비트맵 문제.. 막아둠..
	//// Bitmap output
	//CDC *pDisplayMemDC = new CDC;
	//pDisplayMemDC->CreateCompatibleDC(&dcContext);
	//CBitmap *pOldBitMap;
	//
	//if (idType == ID_TRUEFONT)
	//	 pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBitmapTrueFont);
	//else pOldBitMap = (CBitmap *)pDisplayMemDC->SelectObject(m_pBitmapAcadFont);
	//
	//if (iState & ODS_DISABLED)
	//{
	//	dcContext.BitBlt(rItemRect.left, rItemRect.top, 16, 16, 
	//		pDisplayMemDC, 0, 0, SRCAND);
	//}
	//else
	//{
	//	dcContext.BitBlt(rItemRect.left, rItemRect.top, 16, 16, 
	//		pDisplayMemDC, 0, 0, SRCCOPY);
	//}
	//dcContext.SelectObject(pOldBitMap);
	//delete pDisplayMemDC;

	// Text Output
	if (iState & ODS_DISABLED) {
		crNormal = GetSysColor(COLOR_INACTIVECAPTIONTEXT);
		dcContext.FillSolidRect(&rTextRect, crNormal);
		crColor = GetSysColor(COLOR_WINDOWTEXT);
		dcContext.SetTextColor(crColor);
	}
	else {
		if (iItem != -1) {
			dcContext.SetBkMode(TRANSPARENT);
			dcContext.TextOut(rItemRect.left + 20, rItemRect.top+3, csString);
		}
	}

	if (iState & ODS_FOCUS)	// If Item Has The Focus
		dcContext.DrawFocusRect(&rTextRect);// Draw Focus Rect
	
	dcContext.Detach();	

}


void CComboUniFont::OnSelchange() 
{
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) {
		m_csCurFontName.Empty();
	}
	GetLBText(nIndex, m_csCurFontName);
	DWORD type = GetItemData(nIndex);
	
	m_idType = (int)type;
	if (m_First) return;

	//CString name;
	//name.Empty();
	if (m_idType == ID_TRUEFONT)
	{
		m_pComboBigFont->EnableWindow(FALSE);
		//m_pComboBigFont->m_csCurFontName.Empty();
		//m_pParant->SendMessage(WM_COMBOBIGFONT_SELCHANGE, (WPARAM)m_pComboBigFont,
		//	(LPARAM)name.GetBuffer(name.GetLength())); 
	}
	else {
		m_pComboBigFont->EnableWindow(TRUE);
		//m_pComboBigFont->SetCurSel(0);
		//m_pComboBigFont->GetLBText(0, name);
		//m_pComboBigFont->m_csCurFontName = name;
		//m_pParant->SendMessage(WM_COMBOBIGFONT_SELCHANGE, (WPARAM)m_pComboBigFont,
		//	(LPARAM)name.GetBuffer(name.GetLength()));

	}

	m_pParant->SendMessage(WM_COMBOUNIFONT_SELCHANGE, (WPARAM)this,
		(LPARAM)m_csCurFontName.GetBuffer(m_csCurFontName.GetLength())); 
		

}

int CComboUniFont::CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct) 
{
	// TODO: Add your code to determine the sorting order of the specified items
	// return -1 = item 1 sorts before item 2
	// return 0 = item 1 and item 2 sort the same
	// return 1 = item 1 sorts after item 2
	int id1 = lpCompareItemStruct->itemID1;
	int id2 = lpCompareItemStruct->itemID2;
	int dw1 = (int)lpCompareItemStruct->itemData1;
	int dw2 = (int)lpCompareItemStruct->itemData2;

	CString s1, s2;
	GetLBText(id1, s1);
	GetLBText(id2, s2);
	return(s2.CompareNoCase(s1));

}

int CComboUniFont::IsExistFont(CString csFont)
{
	if (csFont.IsEmpty()) return(-1);

	int id = FindString(-1, (LPCTSTR)csFont);
	if (id == CB_ERR) return(-1);
	return(id);
}