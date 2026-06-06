#if !defined(AFX_PROJECT_H__83BD54E1_709F_11D2_8A3E_0000C0B28FD8__INCLUDED_)
#define AFX_PROJECT_H__83BD54E1_709F_11D2_8A3E_0000C0B28FD8__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Project.h : header file
//


/////////////////////////////////////////////////////////////////////////////
// CProject dialog

class CProject : public CDialog
{
private:
	CString			m_Project;
	CString			m_Building;
	CImageList*		m_ImageList;
	char			m_CpFinTexPath[_MAX_PATH];
	int				m_ProjectId;
	int				m_BuildingId;

	BOOL MakeProjectList();
	BOOL MakeBuildingList();
	BOOL MakeWorkDir(const char *workpath);
	BOOL IsExistDir(const char *Direcory);

// Construction
public:
	CProject(CWnd* pParent = NULL);   // standard constructor

	CString		getProject() { return m_Project; };
	CString		getBuilding() { return m_Building; };
	void		setProject(const CString Project) { m_Prject = Project; };
	void		setBuilding(const CString Building) { m_Building = Building; };

// Dialog Data
	//{{AFX_DATA(CProject)
	enum { IDD = IDD_DIALOG_PROJ };
	CListCtrlEx		m_ListCtrlBuilding;
	CListCtrlEx		m_ListCtrlProject;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProject)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CProject)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnProjAdd();
	afx_msg void OnBtnProjDelete();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROJECT_H__83BD54E1_709F_11D2_8A3E_0000C0B28FD8__INCLUDED_)
