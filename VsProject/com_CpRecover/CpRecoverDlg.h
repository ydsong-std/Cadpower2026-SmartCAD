// CpRecoverDlg.h : header file
//

#if !defined(AFX_CPRECOVERDLG_H__440CE5A1_EA78_4CC7_9E26_A157492F2900__INCLUDED_)
#define AFX_CPRECOVERDLG_H__440CE5A1_EA78_4CC7_9E26_A157492F2900__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CCpRecoverDlg dialog

class CCpRecoverDlg : public CDialog
{
// Construction
public:
	CCpRecoverDlg(CWnd* pParent = NULL);	// standard constructor
	CString GetSelectedString()	{ return m_keyArray[m_selectItem]; }

// Dialog Data
	//{{AFX_DATA(CCpRecoverDlg)
	enum { IDD = IDD_CPRECOVER_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpRecoverDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

private:
	HICON GetIcon(const CpAcInfo& rAc);
	void AddButton(CDC &dc, CString productName, int count, HICON icon);
	DWORD SetFontAndColor(CDC &dc, CFont &font, CFont *oldfont, CGdiObject * oldobj);
	void ReleaseFontAndColor(CDC &dc, CFont &font, CFont *oldfont, CGdiObject * oldobj);


	CStringArray m_keyArray;
	CString m_strSel;

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CCpRecoverDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CSize m_buttonSize;
	int leftMargin;
	int rightMargin;
	int topMargin;
	int bottomMargin;
	int iconGab;
	int iconToTextGab;
	int xGab, yGab;

public:
	int m_selectItem;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPRECOVERDLG_H__440CE5A1_EA78_4CC7_9E26_A157492F2900__INCLUDED_)
