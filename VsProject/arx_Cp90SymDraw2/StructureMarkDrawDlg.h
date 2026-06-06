#if !defined(AFX_STRUCTUREMARKDRAWDLG_H__92610502_DB89_11D2_9096_0060B0B5648C__INCLUDED_)
#define AFX_STRUCTUREMARKDRAWDLG_H__92610502_DB89_11D2_9096_0060B0B5648C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// StructureMarkDrawDlg.h : header file
//

#include "Resource.h"
//#include "CBButton.h"
//#include "ColorBtn.h"

/////////////////////////////////////////////////////////////////////////////
// CStructureMarkDrawDlg dialog

class CStructureMarkDrawDlg : public CDialog
{
// Construction
public:
	CStructureMarkDrawDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CStructureMarkDrawDlg)
	enum { IDD = IDD_STRUCTURE_MARK_DRAW_DLG };
	int		m_nType;
	int		m_nSubType;
	BOOL	m_bGroup;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CStructureMarkDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL						InitImage();
	BOOL						InitSubImage();
	BOOL						InitStyle();
	BOOL						InitLayerColor();

	// Generated message map functions
	//{{AFX_MSG(CStructureMarkDrawDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeSmsSymLayer();
	afx_msg void OnSmsSymColor();
	afx_msg void OnSelchangeSmsTxtLayer();
	afx_msg void OnSmsTxtColor();
	afx_msg void OnChangeSmsTextHeight();
	afx_msg void OnSelchangeSmsTextStyle();
	virtual void OnOK();
	afx_msg void OnSmsSubSymbol1();
	afx_msg void OnSmsSubSymbol2();
	afx_msg void OnSmsSubSymbol3();
	afx_msg void OnSmsSubSymbol4();
	afx_msg void OnSmsSubSymbol5();
	afx_msg void OnSmsSubSymbol6();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton				 m_Type[6];
	CCBButton				 m_SubType[6];
	CButtonColor			m_SymColor;//-- by iknow... 2006.5.22 --// MFC4.2 충돌로 대체 CColorButton->CButtonColor
	CButtonColor			m_TxtColor;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STRUCTUREMARKDRAWDLG_H__92610502_DB89_11D2_9096_0060B0B5648C__INCLUDED_)
