#if !defined(AFX_PREVIEWFILEDLG_H__524741C1_E560_4311_BF50_F2343F07EE34__INCLUDED_)
#define AFX_PREVIEWFILEDLG_H__524741C1_E560_4311_BF50_F2343F07EE34__INCLUDED_

#include "DwgButton.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PreviewFileDlg.h : header file
//

#include "BlockIconListCtrl.h"

/////////////////////////////////////////////////////////////////////////////
// CPreviewFileDlg dialog

class CPreviewFileDlg : public CFileDialog
{
	DECLARE_DYNAMIC(CPreviewFileDlg)

public:
	CPreviewFileDlg(BOOL bOpenFileDialog, // TRUE for FileOpen, FALSE for FileSaveAs
		LPCTSTR lpszDefExt = NULL,
		LPCTSTR lpszFileName = NULL,
		DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
		LPCTSTR lpszFilter = NULL,
		CWnd* pParentWnd = NULL);

public:
	CDwgButton m_bcPreview;
	CBlockIconListCtrl m_lcFileBlock;

	CStringList m_strBlockList;
	CString m_strBlock;
	CString m_strToName;

	BOOL m_bMultiBlockSelect;

protected:
	//{{AFX_MSG(CPreviewFileDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
//	virtual void OnOK();
	virtual void OnFileNameChange();
	virtual void OnFolderChange();
	afx_msg void OnItemchangedListBlock(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeEditToName();

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PREVIEWFILEDLG_H__524741C1_E560_4311_BF50_F2343F07EE34__INCLUDED_)
