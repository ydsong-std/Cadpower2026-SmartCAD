#if !defined(AFX_TEXTCONVDLG_H__30FEFDC1_AF8E_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_TEXTCONVDLG_H__30FEFDC1_AF8E_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TextConvDlg.h : header file
//

#include "ListCtrlEx.h"
#include "ComboUniFont.h"
#include "ComboBigFont.h"
//#include "DoubleLinkList.hpp"		//-- by iknow... 2006.5.22 --//
#include <dbid.h>
#include <adslib.h>



typedef struct t_style {
	CString name;
	CString unifont;
	CString bigfont;
	int  hancode;
	double textSize;
	double xScale;

	CString newname;
	CString newunifont;
	CString newbigfont;
	int  newhancode;
	bool exist;
	AcDbObjectId recordId;
} tSTYLE;



/////////////////////////////////////////////////////////////////////////////
// CTextConvDlg dialog

class CTextConvDlg : public CDialog
{
// Construction
public:
	CTextConvDlg(CWnd* pParent = NULL);   // standard constructor

	void MakeTextStyleList(int bCheck);
	void PutDataListItem(const int index, tSTYLE *pStyle, const bool bInsert);
	int  GetBigFontCode(const TCHAR *Hfont); 
	void TextEntityConvert(const tSTYLE *pStyle);
	BOOL ModifyTextEntity(const tSTYLE *pStyle, AcDbEntity *pEntity);
	bool ModifyStyle(tSTYLE *pStyle);
	void PutStringOnCtrl(CString String);
	void BlockItemModifyText(const AcDbObjectId blockId, const tSTYLE *pStyle);

	void ChangeDBStyleName(tSTYLE *pStyle);
	void ChangeDBStyleNameBlockItem(const AcDbObjectId blockId, 
								  const tSTYLE *pStyle,
								  const AcDbObjectId orgStyleId,
								  const AcDbObjectId newStyleId);

// Dialog Data
	//{{AFX_DATA(CTextConvDlg)
	enum { IDD = IDD_DIALOG1 };
	CButton	m_CheckAll;
	CStatic	m_StaticMsg;
	CComboBigFont	m_ComboBigFont;
	CComboUniFont	m_ComboUniFont;
	CListCtrlEx			m_ListCtrl;
	CButton				m_BtnConvert;
	BOOL				m_bCheckName;
	//}}AFX_DATA
	CImageList*			m_ImageList;
	tDoubleLinkList<tSTYLE>	m_StyleList;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTextConvDlg)
	public:
	virtual BOOL Create(CWnd* pParent = NULL);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CTextConvDlg)
	afx_msg void OnClose();
	afx_msg inline LRESULT onAcadKeepFocus(UINT_PTR, LONG_PTR) { return TRUE; } 	//-- by iknow... 2007.5.3 --//	x64 Migration
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	virtual BOOL OnInitDialog();
	afx_msg void OnItemchangedList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonConvert();
	virtual void OnOK();
	afx_msg void OnCheckAll();
	//}}AFX_MSG
	afx_msg LRESULT OnBigFontSelChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnUniFontSelChange(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TEXTCONVDLG_H__30FEFDC1_AF8E_11D2_8A3E_0000C0B28FD8__INCLUDED_)
