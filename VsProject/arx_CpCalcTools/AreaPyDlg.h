#if !defined(AFX_AREAPYDLG_H__3599A6A1_120B_11D5_8EA5_0050BF4268DF__INCLUDED_)
#define AFX_AREAPYDLG_H__3599A6A1_120B_11D5_8EA5_0050BF4268DF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AreaPyDlg.h : header file
//
//#include "AcadColor.h"

//#include "AcadColorButton.h"	//-- by iknow... 2006.5.4 --//

/////////////////////////////////////////////////////////////////////////////
// CAreaPyDlg dialog

class CAreaPyDlg : public CDialog
{
// Construction
public:
	void SetColor();
	void GetLayerColor(int& byLayer, int& byBlock);
	~CAreaPyDlg();
	void CalcArea();
	void SetPrecision(UINT Precision);

//-- by iknow... 2003.11.12 --//
	void LoadProfile();
	void SaveProfile();
	void SetValue(double AREA, double PERI);
	CRect m_Rect, m_RectEx;
//
	CAreaPyDlg(CWnd* pParent = NULL);   // standard constructor
	UINT m_Precision;//AutoCAD Precision
	UINT m_TextColorIndex;
// Dialog Data
	//{{AFX_DATA(CAreaPyDlg)
	enum { IDD = IDD_AREAPY_DLG };
	CComboBox	m_ctrlTextLayer;
	CComboBox	m_ctrlTextStyle;
	CAcadColorButton	m_btnTextColor;
	double	m_dTextHeight;
	CString	m_strTextLayer;
	CString	m_strTextStyle;
	CString	m_Area;
	CString	m_Peri;			//-- by iknow... 2003.04.21 --//
	BOOL	m_PYCheck;		//-- by iknow... 2003.04.21 --//
	CString	m_Title_Py;
	CString	m_Py_Value;
	UINT	m_Py_Precision;
	BOOL	m_M2Check;		//-- by iknow... 2003.04.21 --//
	CString	m_Title_M2;
	CString	m_M2_Value;
	UINT	m_M2_Precision;
	BOOL	m_M1Check;		//-- by iknow... 2003.04.21 --//
	CString	m_Title_M1;		//-- by iknow... 2003.04.21 --//
	CString	m_M1_Value;		//-- by iknow... 2003.04.21 --//
	UINT	m_M1_Precision;	//-- by iknow... 2003.04.21 --//
	int		m_nFactor;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAreaPyDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CAreaPyDlg)
	afx_msg void OnSelectPoint();
	afx_msg void OnSelectPolyline();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnColorText();
	afx_msg void OnSelchangeComboLayerText();
	afx_msg void OnResetControl();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_AREAPYDLG_H__3599A6A1_120B_11D5_8EA5_0050BF4268DF__INCLUDED_)
