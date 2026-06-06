#if !defined(AFX_DIRCOMBOBOX_H__1B83F101_49AC_11D2_8A3D_0000C0B28FD8__INCLUDED_)
#define AFX_DIRCOMBOBOX_H__1B83F101_49AC_11D2_8A3D_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// DirComboBox.h : header file
//

#include "NodeList.hpp"

typedef struct t_DirName {
	int iType;
	int iOffset;
	TCHAR sPath[_MAX_PATH];	
	TCHAR sName[_MAX_FNAME];	
} tDIRNAME;


/////////////////////////////////////////////////////////////////////////////
// CDirComboBox window

class CDirComboBox : public CComboBox
{
// Construction
public:
	CDirComboBox();

// Attributes
private:
	bool m_bInitialized; // Control Initialized?
	CBitmap *m_pBmHardDisk;
	CBitmap *m_pBmFolderClose;
	CBitmap *m_pBmFolderOpen;
	
	tNODELIST<tDIRNAME> m_DirList;
	CString m_sCurDir;

// Operations
public:
	void Initialize (TCHAR *SourcePath);	
	void GetSelectedDir (TCHAR *sDirectory);	
	bool RemoveItemAll (void);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDirComboBox)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIStruct);
	protected:
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDirComboBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CDirComboBox)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DIRCOMBOBOX_H__1B83F101_49AC_11D2_8A3D_0000C0B28FD8__INCLUDED_)
