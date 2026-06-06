#if !defined(AFX_TEXTDLG_H__AC2EE282_4954_11D2_8DD1_0000C05171EC__INCLUDED_)
#define AFX_TEXTDLG_H__AC2EE282_4954_11D2_8DD1_0000C05171EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TextDlg.h : header file
#include "resource.h"
#include "editctrlex.h"
//#include "colorbtn.h"
//#include "cbbutton.h"
//

/////////////////////////////////////////////////////////////////////////////
// CTextDlg dialog

class CTextDlg : public CDialog
{
// Construction
public:
	void InitBmpBtn();
	void ModButtonStatus();
	void ButtonStatus();
	COLORREF GetRGBColor(int nColor);
	void PaintBtnColor();
	void DisplayLineCount();
	void Init_RichEdit();
	void SetOption(int option);
	void Set_Color();
	void Init_Layer();
	void Init_Style();
	void SetParaFormat(WORD para);
	void InvalidateID(int nID);
	CTextDlg(CWnd* pParent = NULL);   // standard constructor
	~CTextDlg();

	CEditCtrlEx m_richedit;
	CCBButton m_JUSTBTN[6], m_INFOBTN[2], m_ETCBTN[5];
	int m_option; //0 : 새로운 입력, 1 : 여러줄 수정, 2 : 한줄 수정 및 추가 가능
	COLORREF m_color;
	CString m_style;
	CString m_layer;
	CButtonColor m_colorbtn;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor

// Dialog Data
	//{{AFX_DATA(CTextDlg)
	enum { IDD = IDD_TEXT_DLG };
	CComboBox	m_layercombo;
	CComboBox	m_stylecombo;
	double	m_linespace;
	double	m_angle;
	double	m_height;
	double	m_width;
	double	m_winheight;
	double	m_winwidth;
	int		m_set_space;
	BOOL	m_anglechk;
	BOOL	m_colorchk;
	BOOL	m_heightchk;
	BOOL	m_layerchk;
	BOOL	m_stylechk;
	BOOL	m_verchk;
	BOOL	m_widthchk;
	BOOL	m_horchk;
	int		m_vjustify;
	int		m_hjustify;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTextDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTextDlg)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnHtPickB();
	afx_msg void OnWinPickB();
	afx_msg void OnSpaceRadio1();
	afx_msg void OnSpaceRadio2();
	afx_msg void OnColorB();
	afx_msg void OnSelchangeRichedit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnFileOpen();
	afx_msg void OnFileSave();
	afx_msg void OnSelchangeLayerCombo();
	afx_msg void OnAllOff();
	afx_msg void OnAllOn();
	afx_msg void OnButtonUpdate();
	afx_msg void OnClearedit();
	afx_msg void OnUpdateRichedit();
	afx_msg void OnChangeRichedit();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEXTDLG_H__AC2EE282_4954_11D2_8DD1_0000C05171EC__INCLUDED_)
