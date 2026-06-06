#if !defined(AFX_CpSlidingDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpSlidingDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSlidingDlg.h : header file
//

#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CpSlidingDlg dialog

class CpSlidingDlg : public CDialog
{
// Construction
public:
	CpSlidingDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpSlidingDlg();

// Dialog Data
	//{{AFX_DATA(CpSlidingDlg)
	enum { IDD = IDD_SWE_DIALOG };
	int				m_nType;	
	CpListCtrlEx	m_ListCtrl;

	//}}AFX_DATA

	int				GetType() const
	{ return m_nType; }
	void			SetType(const int nType)
	{ m_nType = nType; }

	BOOL			GetIsOpenMark() const
	{ return m_bOpenMark; }
	void			SetIsOpenMark(const BOOL bOpenMark)
	{ m_bOpenMark = bOpenMark; }

	BOOL			GetIsFrameSpace() const
	{ return m_bFrameSpace; }
	void			SetIsFrameSpace(const BOOL bFrameSpace)
	{ m_bFrameSpace = bFrameSpace; }

	int				GetFrameSpace() const
	{ return m_nFrameSpace; }
	void			SetFrameSpace(const int nFrameSpace)
	{ m_nFrameSpace = nFrameSpace; }

	int				GetFrameSize() const
	{ return m_nFrameSize; }
	void			SetFrameSize(const int nFrameSize)
	{ m_nFrameSize = nFrameSize; }

	int				GetWinSize() const
	{ return m_nWinSize; }
	void			SetWinSize(const int nWinSize)
	{ m_nWinSize = nWinSize; }

	int				GetWinNum() const
	{ return m_nWinNum; }
	void			SetWinNum(const int nWinNum)
	{ m_nWinNum = nWinNum; }

	BOOL			GetIsOpenWidth() const
	{ return m_bOpenWidth; }
	void			SetIsOpenWidth(const BOOL bOpenWidth)
	{ m_bOpenWidth = bOpenWidth; }

	int				GetOpenWidth() const
	{ return m_nOpenWidth; }
	void			SetOpenWidth(const int nOpenWidth)
	{ m_nOpenWidth = nOpenWidth; }

	BOOL			GetIsOpenHeight() const
	{ return m_bOpenHeight; }
	void			SetIsOpenHeight(const BOOL bOpenHeight)
	{ m_bOpenHeight = bOpenHeight; }

	int				GetOpenHeight() const
	{ return m_nOpenHeight; }
	void			SetOpenHeight(const int nOpenHeight)
	{ m_nOpenHeight = nOpenHeight; }

	int				GetXpos() const
	{ return m_nXpos;}
	void			SetXpos(const int nPos)
	{ m_nXpos = nPos; }

	int				GetYpos() const
	{ return m_nYpos;}
	void			SetYpos(const int nPos)
	{ m_nYpos = nPos; }

	CString			GetDataFile() const
	{ return m_szDataFile; }
	void			SetDataFile(const CString szDataFile)
	{ m_szDataFile = szDataFile; }

	int				GetListPos() const
	{ return m_nListPos; }
	void			SetListPos(const int nListPos)
	{ m_nListPos = nListPos; }


	CString			GetLayer() const
	{ return m_szLayer; }
	void			SetLayer(const CString szLayer)
	{ m_szLayer = szLayer; }

	int				GetFrameColor() const
	{ return m_nFrameColor; }
	void			SetFrameColor(const int nColor)
	{ m_nFrameColor = nColor; }

	int				GetWinColor() const
	{ return m_nWinColor; }
	void			SetWinColor(const int nColor)
	{ m_nWinColor = nColor; }

	int				GetMarkColor() const
	{ return m_nMarkColor; }
	void			SetMarkColor(const int nColor)
	{ m_nMarkColor = nColor; }

	int				GetCenterColor() const
	{ return m_nCenterColor; }
	void			SetCenterColor(const int nColor)
	{ m_nCenterColor = nColor; }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSlidingDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CSlideButton	m_btnType;	
	CString			m_strRegPath;

	BOOL			m_bOpenMark;
	BOOL			m_bFrameSpace;
	int				m_nFrameSpace;
	int				m_nFrameSize;
	int				m_nWinSize;
	int				m_nWinNum;

	BOOL			m_bOpenWidth;
	int				m_nOpenWidth;
	BOOL			m_bOpenHeight;
	int				m_nOpenHeight;

	CString			m_szDataFile;
	int				m_nListPos;

	int				m_nXpos;
	int				m_nYpos;

	CString			m_szLayer;
	int				m_nFrameColor;
	int				m_nWinColor;
	int				m_nMarkColor;
	int				m_nCenterColor;

	CComboLayer			m_cbLayer;
	CAcadColorButton	m_bcWinColor;
	CAcadColorButton	m_bcFrameColor;
	CAcadColorButton	m_bcMarkColor;
	CAcadColorButton	m_bcCenterColor;


	void			RegRead();
	void			RegWrite();

	BOOL			InitType();
	BOOL			InitFrameOption();
	BOOL			InitWindowOption();
	BOOL			InitDataList();
	void			InitListColumn();
	void			SetDataList(const CString szDataFile);
	void			DataParsing(CString info, CString& szName, 
								CString& szWidth, CString& szHeight, CString& szNum);
	void			SaveDataFile(const CString szDataFile);
	BOOL			InitLayerColor();

	void SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);

	// Generated message map functions
	//{{AFX_MSG(CpSlidingDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSweTypea();
	afx_msg void OnSweTypeb();
	afx_msg void OnSweMark();
	afx_msg void OnSweFrameSpace();
	afx_msg void OnChangeSweFrameSpaceValue();
	afx_msg void OnChangeSweFrameSize();
	afx_msg void OnChangeSweWinSize();
	afx_msg void OnChangeSweWinNum();
	afx_msg void OnSweOpenh();
	afx_msg void OnChangeSweOpenWidth();
	afx_msg void OnSweOpenv();
	afx_msg void OnChangeSweOpenHeight();
	afx_msg void OnSweLayer();
	afx_msg void OnItemchangedSweList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditSweList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSweAppend();
	afx_msg void OnSweDelete();
	afx_msg void OnSweFileopen();
	afx_msg void OnSweFilesave();
	virtual void OnOK();
	afx_msg void OnSweHelp();
	afx_msg void OnButtonWinColor();
	afx_msg void OnButtonFrameColor();
	afx_msg void OnButtonMarkColor();
	afx_msg void OnButtonCenterColor();


	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpSlidingDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
