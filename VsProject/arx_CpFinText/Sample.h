#if !defined(AFX_SAMPLE_H__8F1BC5E3_6D7C_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_SAMPLE_H__8F1BC5E3_6D7C_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Sample.h : header file
//

#include "FileList.hpp"
#include "TextDlg.h"
#include "ListCtrlEx.h"


typedef struct t_samplehead {
	int code[IDM_REMARK + 1];
} tSAMPLEHEAD;


//-- by iknow... 2006.6.16 --//  unicode 지원으로 수정해야 하나. 하위버전 호환을 위해.. MBCS 유지..
typedef struct t_samplerecord {
	char Text[LIMIT_MATERIAL+1];
	int  code;
	int  prev;
	int  next;
	BOOL deleted;
} tSAMPLERECORD;

/////////////////////////////////////////////////////////////////////////////
// CSample dialog

class CSample : public CDialog
{
private:
	TCHAR		m_Path[_MAX_PATH];	
	CString		m_Text;
	int			m_Part;
	int			m_CurId;
	BOOL		m_AddMode;
	CImageList  *m_ImageList;


	void InitDataListBox();

// Construction
public:
	CSample(CWnd* pParent = NULL);   // standard constructor

	void		InitializeSample(const int Part, const TCHAR* Title);	
	CString		getText() const { return m_Text; };

	tSAMPLEHEAD				   *m_SampleHead;
	tFILELIST<tSAMPLERECORD>	m_SampleList;

// Dialog Data
	//{{AFX_DATA(CSample)
	enum { IDD = IDD_DIALOG_SAMPLE };
	CListCtrlEx		m_ListCtrl;
	CString	m_Title;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSample)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSample)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnButtonAdd();
	afx_msg void OnEndlabeleditList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnButtonDelete();
	afx_msg void OnClickList(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SAMPLE_H__8F1BC5E3_6D7C_11D2_8A3E_0000C0B28FD8__INCLUDED_)
