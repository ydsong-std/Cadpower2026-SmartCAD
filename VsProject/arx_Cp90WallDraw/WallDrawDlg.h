#if !defined(AFX_WALLDRAWDLG_H__14AE5CA1_99B4_11D2_8B60_0000C01271EC__INCLUDED_)
#define AFX_WALLDRAWDLG_H__14AE5CA1_99B4_11D2_8B60_0000C01271EC__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// WallDrawDlg.h : header file
//

#include "resource.h"
#include "JComboBox.h"
#include "ComboBoxExt.h"
//#include "SXButton.h"
//#include "CBButton.h"

void
WallDrawProc(void);

/*Adesk::Boolean
startWallDrawDlg(void);
Adesk::Boolean
endWallDrawDlg(void);*/

/*typedef enum {
	kPointDraw = 0,
	kCenterSelect,
	kTwoPointDraw,
	kColumnWall
} WallDrawMethod;

typedef enum {
	kWallMiddle = 0,
	kWallTop,
	kWallBottom,
	kUserDefine
} CenterLocation;*/

/////////////////////////////////////////////////////////////////////////////
// CWallDrawDlg dialog

class CWallDrawDlg : public CDialog
{
// Construction
public:
	CWallDrawDlg(CWnd* pParent = NULL);   // standard constructor
	//BOOL				Create(CWnd* pParent = NULL);

// Dialog Data
	//{{AFX_DATA(CWallDrawDlg)
	enum { IDD = IDD_WALL_DLG };
	//CSXButton	m_WallType;
	CCBButton	m_WallType;
	CComboBoxExt	m_CenLocValue;
	CComboBoxExt	m_BotFin;
	CComboBoxExt	m_TopFin;
	CJComboBox	m_WallList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWallDrawDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// 벽체 유형 이미지를 초기화한다.
	BOOL				InitWallType();
	// 벽체 유형 리스트를 초기화한다.
	BOOL				InitWallList();
	void				   SetWallList();
	// 마감선 두께를 초기화한다.
	BOOL				InitFinishWidth();
	void				   SetOutFinList();
	void				   SetInFinList();	
	// 중심선 위치를 초기화한다.
	BOOL				InitCenterLoc();
	void				   SetCenterLoc(int nListPos, BOOL First);
	// 그리기 방법을 초기화한다.
	BOOL				InitDrawMethod();
	// 옵션을 초기화한다.
	BOOL				InitOption();

	// 벽체 데이터 파일을 읽어 파싱한다.
	void				DataParsing(CString info, 
		CString& szName, CString& szThk, 
		CString& szOutThk, CString& szSpcThk, CString& szInThk);
	BOOL				CheckString(CString& str);

	void				SaveOutFinList();
	void				SaveInFinList();

	// Generated message map functions
	//{{AFX_MSG(CWallDrawDlg)
	virtual void OnOK();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnWallSetting();
	afx_msg void OnWallLayer();
	afx_msg void OnWallUndo();
	afx_msg void OnWallHelp();
	afx_msg void OnSelchangeWallCenloc();
	afx_msg void OnSelchangeWallDrawMethod();
	afx_msg void OnWallAutobreak();
	afx_msg void OnWallMessageOnoff();
	afx_msg void OnSelchangeWallList();
	afx_msg void OnSelchangeWallTopFinish();
	afx_msg void OnSelchangeWallBotFinish();
	afx_msg void OnSelchangeWallCenlocValue();
	//}}AFX_MSG
	//afx_msg LONG onAcadKeepFocus(UINT, LONG);

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_WALLDRAWDLG_H__14AE5CA1_99B4_11D2_8B60_0000C01271EC__INCLUDED_)
