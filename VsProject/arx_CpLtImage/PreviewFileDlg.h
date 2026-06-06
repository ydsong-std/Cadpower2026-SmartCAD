#if !defined(AFX_PREVIEWFILEDLG_H__B71EEE34_4E73_4C14_83BA_54922EE988C8__INCLUDED_)
#define AFX_PREVIEWFILEDLG_H__B71EEE34_4E73_4C14_83BA_54922EE988C8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PreviewFileDlg.h : header file
//

//#include "preview.h"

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

protected:
//	CPreview m_ctrlPreview;

	//{{AFX_MSG(CPreviewFileDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnFileNameChange();
	virtual void OnFolderChange();
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PREVIEWFILEDLG_H__B71EEE34_4E73_4C14_83BA_54922EE988C8__INCLUDED_)
