#if !defined(AFX_PREVIEWCTRL_H__A86BD6FD_B6AE_40B3_8098_5E6035641CD5__INCLUDED_)
#define AFX_PREVIEWCTRL_H__A86BD6FD_B6AE_40B3_8098_5E6035641CD5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PreviewCtrl.h : header file
// 040717, mania,
// [목적] 
// 미리보기 화면을 위해서 만듬
// [작업 이력]
// 040719, 세세한 기능을 가능 불가능 조절할 수 있게 변경함.
// EN_ALL, EN_ZOOMIN, EN_ZOOMOUT, EN_ZOOMWIN, EN_ZOOMEXT, ENZOOMPREV

/////////////////////////////////////////////////////////////////////////////
// PreviewCtrl window
#include "AfxTempl.h"
#include "canvas.h"
#include "XBitmap.h"
// CpDb
#include "CpDbList.h"
#include "CpDbPoint.h"
#include "CpGePoint2d.h"
#include "ZoomStack.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define	GLWND_ZOOMMIN 0.0001
#define GLWND_ZOOMMAX 50

class Pole
{
public:
	Pole() : x(0), y(0) {}
	Pole(int x, int y) : x(x), y(y){}
	int x;
	int y;
};

class Zero
{
public:
	Zero() : x(0), y(0) {}
	Zero(int x, int y) : x(x), y(y){}
	int x;
	int y;
};

class PreviewCtrl : public CCanvas
{
// Construction
public:
	PreviewCtrl();
	enum DISP_CFG {DISP_NONE=0, DISP_POINTNUMBER=1, DISP_POINTMARK=2};
	enum EN_OPTION{
		EN_NONE=0,
		EN_ZOOMIN=1,
		EN_ZOOMOUT=2,
		EN_ZOOMWIN=4,
		EN_ZOOMEXT=8,
		EN_ZOOMPREV = 16,
		EN_PAN=32
	};
// Attributes
private:
	enum MENU_ID { IDCM_ZOOM_EXTENTS=60000, IDCM_ZOOM_ALL, IDCM_ZOOM_WINDOW, IDCM_ZOOM_PREVIOUS, IDCM_ZOOM_IN,
		IDCM_ZOOM_OUT, IDCM_PAN, IDCM_BACKGROUND_COLOR, IDCM_VIEW_AXIS };

	MENU_ID		m_mnuID;		//현재 진행중인 메뉴의 기능을 표기한다.
	DISP_CFG	m_dispCFG;
	EN_OPTION m_enOption;

	CpDbList	m_list;
	CpGePoint2d m_ptPan;
	double		m_dZoom;
	double		m_dZoomTolerance;
	int m_CX;	// 현재 환면의 DX
	int m_CY;	// 현재 화면의 DY;

	CPoint		m_mousePt[2];
	BOOL		m_bZoom;		//마우스 기능을 이용한 Zoom 여부
	BOOL		m_bPan;
	float		m_fBkColor[3];
	CZoomStack	m_ZoomStack;

	// 화면 color
	COLORREF m_colBackground;
	COLORREF m_colEntity;
	COLORREF m_colMarkText;

public:
	CArray<Pole, Pole&> poles;
	CArray<Zero, Zero&> zeros;
	bool selected;
	int pole;
	int mouseX, mouseY;

	bool init_done;

	int m_border;

	CXBitmap nico;
	BITMAPINFOHEADER m_bitmap_info;
	HBITMAP hBmp;

	CBitmap cur;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PreviewCtrl)
	//}}AFX_VIRTUAL
	virtual void PreSubclassWindow();

// Implementation
public:
	void DrawBaseMark(CDC *pDC);
	DWORD GetEnableOption();
	void SetEnableOption(EN_OPTION enOption);
	void SetMarkTextColor(COLORREF colMarkText);
	void SetEntityColor(COLORREF colEnt);
	void DisplayInfo(CpGePoint2d pt);
	DWORD GetDispCfg();
	void SetDispCfg(DWORD dwCfg);
	void Extents(CpGePoint2d &minPoint, CpGePoint2d &maxPoint);
	void InitializeView(int cx, int cy);
	void CoodToDC(CpGePoint2d ptCood, CpGePoint2d &ptDC);
	void GLToScreen(float x, float y, float z, int& xscr, int& yscr);
	void ScreenToGL(int xscr, int yscr, float &x, float &y, float &z);
	void Circle(CDC *dc, int x, int y, int radius);
	void DrawTransparent(CDC*pDC, int x, int y, CBitmap& orgBMP, COLORREF crColor);
	void DrawObject(CDC *pDC);
	CpDbList* GetObjList();

	void ZoomExt();
	void ZoomOut();
	void ZoomIn();
	void ZoomWindow(float x1, float y1, float x2, float y2);
	void ZoomPrevious();
	void PushZoom();
	void ClearZoomInfo();

	void Clear();

	void MouseWheel(short zDelta);

	void dcDrawRectangle(CPoint spt, CPoint ept);
	void ProcessEnd();
	void ProcessStart(CPoint pt);

	virtual ~PreviewCtrl();
	// Main Paint method
	virtual void Paint(CDC* dc);

	// Generated message map functions
protected:
	//{{AFX_MSG(PreviewCtrl)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PREVIEWCTRL_H__A86BD6FD_B6AE_40B3_8098_5E6035641CD5__INCLUDED_)
