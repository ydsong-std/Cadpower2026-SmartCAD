#if !defined(AFX_NSIMAGELISTCTRL_H__74403798_FC74_4EE6_BFF1_31D7A3B9BCC8__INCLUDED_)
#define AFX_NSIMAGELISTCTRL_H__74403798_FC74_4EE6_BFF1_31D7A3B9BCC8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NsImageListCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// NsImageListCtrl window

class  RgImageListCtrl : public CListCtrl
{
// Construction
public:
	RgImageListCtrl();

// Attributes
public:
	COLORREF		m_BackColor;
	int				m_defColor;
	int				m_imgszX;
	int				m_imgszY;
	int				m_imgType;
	BOOL			m_drawPtMode;    //--- 원점을 그릴지 여부	

	CBitmap			m_bmp;
	CDC				m_dcMem;
	CImageList		m_imageList;

// Operations
public:
	void SetSize(int imgszX, int imgszY);
	void AddImageListCtrl(LPCTSTR lpsFile, COLORREF defcol);
	void SetImageListCtrl(int imgType, RgStringArray& sNameList);
	void SetImageListCtrl(int imgType, CImageList* pImageList, RgStringArray& sNameList);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(RgImageListCtrl)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~RgImageListCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(RgImageListCtrl)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NSIMAGELISTCTRL_H__74403798_FC74_4EE6_BFF1_31D7A3B9BCC8__INCLUDED_)
