// ImageListCtrl.h : header file
//

#pragma once
#include <afxtempl.h>


#define WM_UPDATELIST_MSG	(WM_USER + 701)

/////////////////////////////////////////////////////////////////////////////
// CImageListCtrl window
//
// DWG 4 Viewer 형태로 수정.......................
//                                           안창근.
//
// 그림 파일에 대한 핸들값이 아닌 해당 파일이 Display 될 때 읽어서 뿌림.
/////////////////////////////////////////////////////////////////////////////

class CImageListCtrl : public CWnd
{
public:
	struct LISTDATA {
		CString ImageName;
		CString ImageTitle; // added by lado
		HBITMAP hBmp;
	};
	void SetBkColor(COLORREF color);
	void Draw();
	
	//////////Virtual DC////////////////////////for double buffering
	CDC m_memDC;
	CBitmap *m_pBitmap, *m_pOldBitmap;
	////////////////////////////////////////////////////////////////

	CRect m_rcClient;
	int m_ox, m_oy; //Offset Information
	COLORREF m_bkColor;
	int IMAGEVSIZE; //Image Vertical Size
	int IMAGEHSIZE; //Image Horizental Size
	int BARWIDTH;
	int TEXTHEIGHT; //text height
	int IMAGEGAP;     //Image gap
	int MARGIN;    //왼쪽과 위쪽의 여백
	int H_ITEMCOUNT; //가로 아이템 수
	int V_ITEMCOUNT; //세로 아이템 수
	long VSCROLLSIZE; //총 이미지 Viewer Size
	int m_startIndex; // 현재 view 내에 있는 upper-left item의 칸수
	int m_selectIndex; // 현재 선택되어 있는 항목의 index
	//CRect m_ItemRect[4];
	CRect* m_ItemRect; // modified by lado

	CList<LISTDATA*,LISTDATA*> m_list;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CImageListCtrl)
	public:
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetScrollBarInfo();
	void Remove(CString ImageName);
	BOOL Select(CString Name);
	void Sort();
	void RemoveAll();
	CString GetFileName(int index);
	CString GetTitleName(int index); // added by lado
	void ChangeSetting(int nHItemCount, int nVItemCount); // added by lado
	void Update();
	int GetSelIndex(); // added by lado
	void Select(int index);
//	CString GetTitleName(CString filename); // blocked by lado
	void Add(CString ImageName, CString ImageTitle, const HBITMAP hBitmap=NULL);

	CImageListCtrl();
	virtual ~CImageListCtrl();

	// Generated message map functions
protected:
	//{{AFX_MSG(CImageListCtrl)
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg LRESULT OnUpdateListMSG(WPARAM wParam, LPARAM lParam);		//-- by iknow... 2003.09.02 --//
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
