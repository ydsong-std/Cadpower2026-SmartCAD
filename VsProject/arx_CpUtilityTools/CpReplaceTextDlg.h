#if !defined(AFX_CPREPLACETEXTDLG_H__7866D888_0BFB_4A95_8B2A_FE65FBDE4CFD__INCLUDED_)
#define AFX_CPREPLACETEXTDLG_H__7866D888_0BFB_4A95_8B2A_FE65FBDE4CFD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpReplaceTextDlg.h : header file
//
#include "resource.h"
#include "ReportCtrl.h"
//#include "CpImageButton.h"
/////////////////////////////////////////////////////////////////////////////
// CpReplaceTextDlg dialog
#pragma warning (disable : 4786)
#include <map>


typedef struct{
	AcDbObjectId eid;
	CString		 strText;
	CString		 strNewText;
	BOOL		 bMtext;
	BOOL		 bBlock;
	AcGePoint3d  bpt;
	AcDbExtents  ext;
	CString		 strBaseText;	
	CStringArray strArr;
	CStringArray strNewArr;	
}CPTEXTINFO;

typedef struct
{
	CString		szName;
	CString		szTextDef;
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

//typedef std::map<long, CPTEXTINFO*> CpTextList;
//typedef CpTextList::iterator		CpTextListIterator;

class CpReplaceTextDlg : public CDialog
{
// Construction
public:
	CpReplaceTextDlg(CWnd* pParent = NULL);   // standard constructor

	void	SetObjectList(AcDbObjectIdArray& idArr){ m_idArr = idArr;};
	void	AddObjectList(AcDbObjectIdArray& idArr);
	void	GetObjectList(AcDbObjectIdArray& idArr){ idArr = m_idArr;};
	int		GetMode(){ return m_nDoneMode;};

	CButtonST m_btnSelect;
	
// Dialog Data
	//{{AFX_DATA(CpReplaceTextDlg)
	enum { IDD = IDD_RTEXT_DLG };
	CReportCtrl	m_textList;
	CButton	m_btnMenu;
	CComboBox	m_cbDigit;
	CComboBox	m_cbIncNum;
	CComboBox	m_cbStartNum;
	CComboBox	m_cbFind;
	CComboBox	m_cbReplace;
	CComboBox	m_cbSetting;
	CComboBox	m_cbText;
	BOOL	m_bCase;
	BOOL	m_bAutoDigit;
	BOOL	m_bInBlock;
	int		m_nAlignMode;
	//}}AFX_DATA

	

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpReplaceTextDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	AcDbObjectIdArray m_idArr;
	AcDbVoidPtrArray  m_dataList;
	CImageList		  m_ImageList;
	int				  m_nDoneMode;
	CString			  m_strVarFile;
	CString			  m_strSetFile;
	BOOL			  m_bReport;
	CpRenameList	  m_renList;

	int m_nStart, m_nEnd, m_nStartTmp, m_nEndTmp;
	BOOL m_bDetect;
	
	void		ClearDataList();
	void		InitTextList();
	void		ShowTextData();
	void		SortTextList();
	BOOL		CheckAsAlphabet(CPTEXTINFO* pInfo1,CPTEXTINFO* pInfo2,int mode);
	BOOL		CheckAsCoord(CPTEXTINFO* pInfo1,CPTEXTINFO* pInfo2,int mode);
	void		RenameTextString();
	CString		ReplaceString(CString strOld,CString strFind, CString strReplace,BOOL bCase);
	CString		ReplaceNameExpr(CString strBase,CString strExpr,int nStartNum,int nIncNum, BOOL bAutoDigit,int nDigit,int index);
	CString		EvalExpr(CString strBase,CString strExpr);
	CString		GetSubString(CString strText,int nPos,int nCount);
	void		OnDeleteTextList();
	void		AddComboString(CComboBox* pCombo);
	void		GetComboString(CComboBox* pCombo,CString& strLine);
	void		SetComboBox(CComboBox* pCombo,CString strData);
	void		SaveVar();
	BOOL		ReadVar();
	void		ReadSetting();
	CPRENDATA*	GetSettingData();
	void		ShowData(CPRENDATA* pData);
	void		SaveReport(CStringArray& repList);
	void		InsertTag(LPCTSTR lpszTag);

	
	// Generated message map functions
	//{{AFX_MSG(CpReplaceTextDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCpSeltext();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeCpAlignmode();
	afx_msg void OnCpInblock();
	afx_msg void OnCpSelobj();
	afx_msg void OnCpDown();
	afx_msg void OnCpUp();
	afx_msg void OnCpEdit();
	afx_msg void OnMenuString();
	afx_msg void OnMemuFname();
	afx_msg void OnMenuFsub();
	afx_msg void OnMenuDate();
	afx_msg void OnMenuTime();
	afx_msg void OnMenuAutonum();
	afx_msg void OnEditchangeCpText();
	afx_msg void OnSelchangeCpText();
	afx_msg void OnEditchangeCpFind();
	afx_msg void OnSelchangeCpFind();
	afx_msg void OnEditchangeCpReplace();
	afx_msg void OnSelchangeCpReplace();
	afx_msg void OnEditchangeCpStartnum();
	afx_msg void OnSelchangeCpStartnum();
	afx_msg void OnEditchangeCpIncnum();
	afx_msg void OnSelchangeCpIncnum();
	afx_msg void OnEditchangeCpDigit();
	afx_msg void OnSelchangeCpDigit();
	afx_msg void OnCpAutodigit();
	virtual void OnCancel();
	afx_msg void OnCpSave();
	afx_msg void OnSelchangeCpSetlist();
	afx_msg void OnCpChange();
	afx_msg void OnCpUndo();
	afx_msg void OnCpReport();
	afx_msg void OnSetfocusCpText();
	afx_msg void OnKillfocusCpText();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPREPLACETEXTDLG_H__7866D888_0BFB_4A95_8B2A_FE65FBDE4CFD__INCLUDED_)
