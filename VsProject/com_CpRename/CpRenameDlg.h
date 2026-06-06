// CpRenameDlg.h : header file
//

#if !defined(AFX_CPRENAMEDLG_H__46515005_DCB6_44A4_ADB6_4C5D9C2A93D0__INCLUDED_)
#define AFX_CPRENAMEDLG_H__46515005_DCB6_44A4_ADB6_4C5D9C2A93D0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ReportCtrl.h"
/////////////////////////////////////////////////////////////////////////////
// CCpRenameDlg dialog

#pragma warning (disable : 4786)
#include <map>


typedef struct
{
	CString		szName;
	CString		szFileName;
	CString		szFind;
	CString		szReplace;
	CString		szStartNum;
	CString		szIncNum;
	CString		szDigit;
	BOOL	    bCase;
	BOOL		bAutoDigit;
}CPRENDATA;

typedef std::map<CString, CPRENDATA*> CpRenameList;
typedef CpRenameList::iterator	CpRenameIterator;


class CCpRenameDlg : public CDialog
{
// Construction
public:
	CCpRenameDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CCpRenameDlg)
	enum { IDD = IDD_CPRENAME_DIALOG };
	CButton	m_btnMenu;
	CComboBox	m_cbDigit;
	CComboBox	m_cbIncNum;
	CComboBox	m_cbStartNum;
	CComboBox	m_cbReplace;
	CComboBox	m_cbFind;
	CComboBox	m_cbFileName;
	CComboBox	m_cbSetting;
	BOOL		m_bCase;
	BOOL		m_bAutoDigit;
	CString		m_strTime;
	BOOL		m_bFolder;
	//}}AFX_DATA

	int m_nStart, m_nEnd, m_nStartTmp, m_nEndTmp;
	BOOL m_bDetect;

	CReportCtrl		m_fileList;
	void SetPath(CString strPath){ m_strPath = strPath;};
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCpRenameDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;
	
	CImageList*		m_pImageList;
	CStringArray	m_idList;
	CString			m_strPath;
	CString			m_strVarFile;
	CString			m_strSetFile;
	CStringArray	m_report;
	CStringArray	m_fromList;
	CStringArray    m_toList;

	CpRenameList	m_renList;
	
	void		InitFileList();
	HICON		GetExtIcon(CString szExt);
	int			FindIconID(CString szID);
	int			AddExtIcon(CString szExt);
	int			AddIcon(HICON hIcon, CString szID);
	HICON		GetDllExeIcon(CString szExeDll = _T("shell32.dll"), int iIconIndex = 0); 
	CString		GetFileExtension(CString strFile);
	void		AddNewFile(CString strFileName);
	BOOL		SelFolder(CString &strSelFolder);
	void		FindAllFile(CString strCurPath,int& nCount);
	void		RenameFileNameString();
	CString		ReplaceString(CString strOld,CString strFind, CString strReplace,BOOL bCase);
	CString		ReplaceNameExpr(CString strBase,CString strExpr,int nStartNum,int nIncNum, BOOL bAutoDigit,int nDigit,int index);
	CString		EvalExpr(CString strBase,CString strExpr);
	CString		GetSubString(CString strText,int nPos,int nCount);
	void		SwapListItem(int index1,int index2);
	void		AddNewFolder(CString strFolder);
	BOOL		RenameFile(LPCTSTR szFrom,LPCTSTR szTo);
	void		SaveVar();
	BOOL		ReadVar();
	void		AddComboString(CComboBox* pCombo);
	void		SetComboBox(CComboBox* pCombo,CString strData);
	void		GetComboString(CComboBox* pCombo,CString& strLine);
	CPRENDATA*	GetSettingData();
	void		ReadSetting();
	void		ShowData(CPRENDATA* pData);
	void		OnDeleteFileList();
	void		SaveReport();
	void		InsertTag(LPCTSTR lpszTag);

	
	// Generated message map functions
	//{{AFX_MSG(CCpRenameDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnCpSelfname();
	afx_msg void OnFilename();
	afx_msg void OnFilenameAutonum();
	afx_msg void OnFilenameDate();
	afx_msg void OnFilenameRange();
	afx_msg void OnFilenameTime();
	afx_msg void OnCpAddfile();
	afx_msg void OnCpAddfolder();
	afx_msg void OnEditchangeCpFindstr();
	afx_msg void OnEditchangeCpReplacestr();
	afx_msg void OnEditchangeCpFilename();
	afx_msg void OnEditchangeCpSnum();
	afx_msg void OnSelchangeCpSnum();
	afx_msg void OnSelchangeCpFilename();
	afx_msg void OnSelchangeCpFindstr();
	afx_msg void OnSelchangeCpReplacestr();
	afx_msg void OnEditchangeCpIncnum();
	afx_msg void OnSelchangeCpIncnum();
	afx_msg void OnEditchangeCpDigit();
	afx_msg void OnSelchangeCpDigit();
	afx_msg void OnCpAutonum();
	afx_msg void OnCpDown();
	afx_msg void OnCpUp();
	afx_msg void OnCpEdit();
	afx_msg void OnCpRename();
	afx_msg void OnCpUndo();
	afx_msg void OnCpReport();
	afx_msg void OnDone();
	afx_msg void OnCpSave();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeCpSetlist();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnKillfocusCpFilename();
	afx_msg void OnCbnSetfocusCpFilename();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPRENAMEDLG_H__46515005_DCB6_44A4_ADB6_4C5D9C2A93D0__INCLUDED_)
