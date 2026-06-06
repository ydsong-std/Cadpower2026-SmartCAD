#if !defined(AFX_WALLDRAWSETTINGDLG_H__2E7D65A2_9A8A_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WALLDRAWSETTINGDLG_H__2E7D65A2_9A8A_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallDrawSettingDlg.h : header file
//

#include "Resource.h"
#include "ListCtrlEx.h"
//#include "CBButton.h"
//#include "SXButton.h"


#define	WALL_DATA_FILE_HEADER	"//CADPOWER v9.0 Wall Data File.\n"

/////////////////////////////////////////////////////////////////////////////
// CWallDrawSettingDlg dialog

class CWallDrawSettingDlg : public CDialog
{
// Construction
public:
	CWallDrawSettingDlg(CWnd* pParent = NULL);   // standard constructor

	int					getMethod() const
	{ return m_nMethod; }
	int					getListPos() const
	{ return m_nPos; }

// Dialog Data
	//{{AFX_DATA(CWallDrawSettingDlg)
	enum { IDD = IDD_WALL_SETTING_DLG };
	//CSXButton	m_WallType;
	CCBButton	m_WallType;
	CListCtrlEx	m_WallList;
	int		m_nMethod;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallDrawSettingDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int					m_nPos;

	BOOL				InitWallType();
	BOOL				InitColumnList();
	BOOL				InitWallList();
	BOOL				InitDrawMethod();

	int					getPos() const
	{ return m_nPos; }
	void				setPos(const int nPos)
	{ m_nPos = nPos; }

	// 벽체 데이터 파일을 읽어 파싱한다.
	void				DataParsing(CString info, 
		CString& szName, CString& szThk, 
		CString& szOutThk, CString& szSpcThk, CString& szInThk);
	// 벽체 두께를 다시 설정한다.
	void				SetWallThick(int nIndex);

	// 정상적인 벽체인지를 체크한다.
	BOOL			 ValidWallListCheck(int& nPos);

	// Generated message map functions
	//{{AFX_MSG(CWallDrawSettingDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnWallConfigAdd();
	afx_msg void OnWallConfigDel();
	afx_msg void OnEndlabeleditWallConfigList(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	afx_msg void OnItemchangingWallConfigList(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	CCBButton			m_MethodButton[4];
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLDRAWSETTINGDLG_H__2E7D65A2_9A8A_11D2_8B60_0000C01271EC__INCLUDED_)
