#if !defined(AFX_CPLAYERJOINDLG_H__CF1AA4BA_6645_4B52_8EE6_B038B5A90F20__INCLUDED_)
#define AFX_CPLAYERJOINDLG_H__CF1AA4BA_6645_4B52_8EE6_B038B5A90F20__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpLayerJoinDlg.h : header file
//

#include "resource.h"
/////////////////////////////////////////////////////////////////////////////
// CLayerJoinDlg dialog

class CLayerJoinDlg : public CDialog
{
// Construction
public:
	CLayerJoinDlg(CWnd* pParent = NULL);   // standard constructor

	int				m_nMode;
	void			AddLayerList(CStringArray& layerList);
	void			AddJoinLayerList(CStringArray& layerList);
	inline void		GetJoinLayerList(CStringArray& joinLayerList){ joinLayerList.Append(m_joinLayerList);};
	inline CString	GetMoveToLayer(){ return m_strLayer;};
	inline BOOL	    GetDelLayerMode(){ return m_bCheck;};
// Dialog Data
	//{{AFX_DATA(CLayerJoinDlg)
	enum { IDD = IDD_LJD_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

private:
	BOOL		    m_bCheck;
	CListBox		m_listBox;
	CComboBox		m_comboBox;

	CStringArray    m_joinLayerList;
	CStringArray    m_layerList;
	CString			m_strLayer;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLayerJoinDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CLayerJoinDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnLjdDel();
	afx_msg void OnLjdAdd();
	virtual void OnOK();
	afx_msg void OnLjdNew();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPLAYERJOINDLG_H__CF1AA4BA_6645_4B52_8EE6_B038B5A90F20__INCLUDED_)
