#if !defined(AFX_BmpButton_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_BmpButton_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// BmpButton.h : header file
//#include "transparent.h"	//투명 처리를 위해서 필요한 헤더
//#include "CexDib.h"			//Shade 처리를 위해 필요한 헤더
//

/////////////////////////////////////////////////////////////////////////////
// CBmpButton window

class CBmpButton : public CButton
{
// Construction
public:
	CBmpButton();
	~CBmpButton();
// Attributes
public:
	CToolTipCtrl m_ToolTip;
	COLORREF m_bkColor;
	COLORREF m_textColor;

	enum	{	SHS_NOISE = 0,
				SHS_DIAGSHADE,
				SHS_HSHADE,
				SHS_VSHADE,
				SHS_HBUMP,
				SHS_VBUMP,
				SHS_SOFTBUMP,
				SHS_HARDBUMP,
				SHS_METAL	};

	void SetShade(UINT shadeID=0,BYTE granularity=8,BYTE highlight=10,BYTE coloring=0,COLORREF color=0);

// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBmpButton)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetToolTip(CString tooltip);
	bool SetBitmap(UINT nID, bool bStretch=false, COLORREF transColor=::GetSysColor(COLOR_BTNFACE));
	bool SetBitmap(CString filename, bool bStretch=false, COLORREF transColor=::GetSysColor(COLOR_BTNFACE));
	bool SetBitmap(CBitmap &BMP, bool bStretch=false, COLORREF transColor=::GetSysColor(COLOR_BTNFACE));
	void SetBkColor(COLORREF color);
	void SetTextColor(COLORREF color);

	// Generated message map functions
protected:
	//{{AFX_MSG(CBmpButton)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BmpButton_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
