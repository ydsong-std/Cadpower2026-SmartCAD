#if !defined(AFX_CDWGBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_CDWGBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CDwgButton.h : header file
//
#define WM_DWGBTN_RBUTTONDOWN WM_USER+122
/////////////////////////////////////////////////////////////////////////////
// CDwgButton window


//-- by iknow... 2003.12.24 --//
//	CDwgButton - 반복 동작에서 GDI 미해제로 인해 잦은 다운 문제 발생.
//	GDI 해제에 주의를 기울이기를.


class CDwgButton : public CButton
{
// Construction
public:
	CDwgButton();
	~CDwgButton();
// Attributes
public:
	CBitmap m_bitmap;
	CToolTipCtrl *m_ToolTip;
	UINT m_ID;

	//Bitmap Information
	LPBYTE m_lpDib; //-- by iknow... 2006.6.11 --//
	long m_nWidthX; //bmp의 가로 크기
	long m_nWidthY; //bmp의 세로 크기
	WORD m_Planes;
	WORD m_BitCount;
	LPBITMAPINFOHEADER m_bmpinfoheader;
	LPBITMAPCOREHEADER m_bmcinfoheader;
	LPBITMAPINFO m_bmpinfo;
	LPBITMAPCOREINFO m_bmcinfo;
	HANDLE m_szDib;
	int m_nColorNums;
	int m_nDibStyle;
	unsigned int m_imgsize;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDwgButton)
	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
public:
	void NotBitmapSet();
	COLORREF m_bkcolor;
	void SetBkColor(COLORREF color);
	void SaveImage(LPTSTR filename);
	int SetSystemPalette(CDC *pDC);
	WORD PaletteSize();
	LPBYTE FindDib();	//-- by iknow... 2006.6.11 --//
	int GetColorNums();
	BOOL CreatePalette(CPalette& Pal);
	bool ErrorMsg(CFileException& e);
	void UpdateToolTip(CString tooltip);
	void SetToolTip(CString tooltip);
	void DeleteObject();
	bool SetInfo(UINT btnID, CWnd * pParent, CString filename, bool stretch);
	bool Attach(UINT btnID, CWnd *pParent);
	bool LoadDwgBitmap(CString filename, bool stretch);

	// Generated message map functions
protected:
	//{{AFX_MSG(CDwgButton)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CBBUTTON_H__08351C43_6280_11D2_8DD1_0000C05171EC__INCLUDED_)
