#if !defined(AFX_MODATTDLG_H__F212D6F2_A1A3_4E49_8ACB_DAF62F0834EF__INCLUDED_)
#define AFX_MODATTDLG_H__F212D6F2_A1A3_4E49_8ACB_DAF62F0834EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ModAttDlg.h : header file
//

//#include "ComboStyle.h"
#include "ComboLayer.h"
//#include "AcadColorButton.h"

/////////////////////////////////////////////////////////////////////////////
// CModAttDlg dialog

class CModAttDlg : public CDialog
{
// Construction
public:
	CModAttDlg(CWnd* pParent = NULL);   // standard constructor

	void SetColor();
//	BOOL ExtractJustify(AcDb::TextHorzMode nHMode, AcDb::TextVertMode nVMode);

// Dialog Data
	//{{AFX_DATA(CModAttDlg)
	enum { IDD = IDD_DIALOG_ATTR };
	CComboStyle	m_cbStyle;
	CComboLayer	m_cbLayer;
	CAcadColorButton	m_btColor;
	CString	m_strString;
	double	m_dHeight;
	CString	m_strJustify;
	double	m_dOblique;
	double	m_dRotation;
	double	m_dWidthFactor;
	//}}AFX_DATA

	AcDbObjectId m_idStyle;
	CString m_strLayer;
	int m_nColor;
	int m_nBlockColor;
	BOOL m_bMText;

	CString m_strTitle;		//-- by iknow... 2006.7.5 --//

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CModAttDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CModAttDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnButtonColor();
	//}}AFX_MSG
	afx_msg LRESULT OnStyleSelChanged(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

bool ExtractJustify(const TCHAR* strJustify, enum AcDb::TextHorzMode &eHorzMode, enum AcDb::TextVertMode &eVertMode); 
bool GenJustify(enum AcDb::TextHorzMode eHorzMode, enum AcDb::TextVertMode eVertMode, TCHAR* strJustify); 
bool ExtractJustifyM(const TCHAR* strJustify, enum AcDbMText::AttachmentPoint &eAttach); 
bool GenJustifyM(enum AcDbMText::AttachmentPoint eAttach, TCHAR* strJustify); 

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MODATTDLG_H__F212D6F2_A1A3_4E49_8ACB_DAF62F0834EF__INCLUDED_)
