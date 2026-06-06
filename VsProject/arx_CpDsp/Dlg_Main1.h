#if !defined(AFX_DLG_MAIN1_H__6421E3B2_66E2_4B11_8333_AEFD3F2A1292__INCLUDED_)
#define AFX_DLG_MAIN1_H__6421E3B2_66E2_4B11_8333_AEFD3F2A1292__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxpriv.h>

#ifndef _countof
#define _countof(array) (sizeof(array)/sizeof(array[0]))
#endif

/////////////////////////////////////////////////////////////////////////////////
// 1. 레이어를 바꾸면 color button과 color text가 바뀐다.
//		color button	--> SetColorButton()
//		color text	--> PrintColorText()
// 2. Color만 바꾸면 color text만 바뀐다.// 1. 레이어를 바꾸면 color button과 color text가 마뀐다.
//		color button	--> SetColorButton()
//		color text	--> PrintColorText()
// 3. 결국 아래의 순서로 불리어 지게 된다.
//		OnInitDialog()
//			-> SetColorButton()
//				-> PrintColorText()


#include "resource.h"
//#include "GridCtrl.h"
/////////////////////////////////////////////////////////////////////////////
// Dlg_Main dialog
#include "PreviewCtrl.h"
//#include "SymbolTableCombo.h"	//-- by iknow... 2006.5.15 --//

//#include "ColorBtn.h"

#include "LayerComboBox.h"
#include "ListCtrlEx.h"
class Dlg_Main : public CDialog
{
// Construction
public:
	Dlg_Main(CWnd* pParent = NULL);		// standard constructor
	
	// list & preview 
	void InitHeader();					
	void InitListCtrl();
	void UpdateList();
	void AddListItem(int nPos, double x, double y);
	void ListToPreview();

	// control setting
	void SetColorBtn();
	void GetLayers();
	void PrintColorText();
	void EnableText(bool bMode=true);

	// profile
	void loadProfile();
	void saveProfile();
	COLORREF GetRGBColor(int acadcolor, CString LAYER);
// Dialog Data
	//{{AFX_DATA(Dlg_Main)
	//}}AFX_DATA
	enum { IDD = IDC_DSP };
	CLayerComboBox	mc4_textLayer;
	CLayerComboBox	mc4_symbolLayer;
	CString	m4_sTextLayer;
	CString	m4_sSymbolLayer;

	CButtonColor	mc3_SymbolColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor	mc3_TextColor;
	CString	m3_sSymbolColorName;
	CString	m3_sTextColorName;

	CButton	mc3_SymbolSel;
	CButton	mc3_TextSel;
	CListCtrlEx	mc1_pointList;
	PreviewCtrl	mc1_preview;
	SymbolTableCombo	mc2_textStyle;
	BOOL	m1_bPointMark;
	BOOL	m1_bPointNumber;
	UINT	m2_nTextHeight;
	int		m4_nObjectType;


	// Layer Color.
	// - Color Button에 Color값을 저장하는 변수.
	int m_symcolor;
	int m_txtcolor;

	CToolBar	m_wndToolBar;
	CSize m_OldSize;
	CImageList m_ImageList;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(Dlg_Main)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(Dlg_Main)
	afx_msg void OnEndlabeleditListBuilding(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnDsp3TextSel();
	afx_msg void OnDsp3SymbolSel();
	afx_msg void OnDsp3SymbolColor();
	afx_msg void OnDsp3TextColor();
	afx_msg void OnDspVwZoomin();
	afx_msg void OnDspVwZoomout();
	afx_msg void OnDspVwZoomext();
	afx_msg void OnDspVwZoomprev();
	afx_msg void OnDspVwZoomwin();
	afx_msg void OnDsp1Open();
	afx_msg void OnDsp1Save();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnDsp1PointNumber();
	afx_msg void OnDsp1PointMark();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnDsp1Delall();
	afx_msg void OnSelchangeDsp4SymbolLayer();
	afx_msg void OnSelchangeDsp4TextLayer();
	//}}AFX_MSG
    afx_msg BOOL OnToolTipNotify(UINT id, NMHDR *pNMHDR,LRESULT *pResult);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLG_MAIN1_H__6421E3B2_66E2_4B11_8333_AEFD3F2A1292__INCLUDED_)
