#if !defined(AFX_LAYERCODECOMBO_H__90CEC793_1602_4AE6_8053_57F056781644__INCLUDED_)
#define AFX_LAYERCODECOMBO_H__90CEC793_1602_4AE6_8053_57F056781644__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

///////////////////////////////////////////////////////////////////////

#define WM_LAYERCODE_COMBO_SELCHANGE		WM_USER+391

/////////////////////////////////////////////////////////////////////////////
// LayerCodeCombo window

class LayerCodeCombo : public CComboBox
{
// Construction
public:
	LayerCodeCombo();
	virtual ~LayerCodeCombo();

	void Init(LPCTSTR lpszSectionCode, UINT nMode, LPCTSTR lpszCode = NULL);
	void CleanUp();

	int SetCurSelCode(LPCTSTR lpszCode);
	CString GetCurSelCode();


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(LayerCodeCombo)
	//}}AFX_VIRTUAL
	virtual void DrawItem( LPDRAWITEMSTRUCT lpDrawItemStruct );

	// Generated message map functions
protected:
	//{{AFX_MSG(LayerCodeCombo)
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LAYERCODECOMBO_H__90CEC793_1602_4AE6_8053_57F056781644__INCLUDED_)
