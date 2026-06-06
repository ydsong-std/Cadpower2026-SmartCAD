#if !defined(AFX_CpCurtainWallDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpCurtainWallDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpCurtainWallDlg.h : header file
//

#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CpCurtainWallDlg dialog

class CpCurtainWallDlg : public CDialog
{
// Construction
public:
	CpCurtainWallDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpCurtainWallDlg();

// Dialog Data
	//{{AFX_DATA(CpCurtainWallDlg)
	enum { IDD = IDD_CWE_DIALOG };	
	CpListCtrlEx	m_ListCtrl;
	//}}AFX_DATA

	int				GetType() const
	{ return m_nType; }
	void			SetType(const int nType)
	{ m_nType = nType; }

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

	int				GetHorFrameSize() const
	{ return m_nHorFrameSize; }
	void			SetHorFrameSize(const int nFrameSize)
	{ m_nHorFrameSize = nFrameSize; }

	int				GetVerFrameSize() const
	{ return m_nVerFrameSize; }
	void			SetVerFrameSize(const int nFrameSize)
	{ m_nVerFrameSize = nFrameSize; }

	int				GetHorWinNum() const
	{ return m_nHorWinNum; }
	void			SetHorWinNum(const int nWinNum)
	{ m_nHorWinNum = nWinNum; }

	int				GetVerWinNum() const
	{ return m_nVerWinNum; }
	void			SetVerWinNum(const int nWinNum)
	{ m_nVerWinNum = nWinNum; }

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

	int				GetHorWinColor() const
	{ return m_nHorWinColor; }
	void			SetHorWinColor(const int nColor)
	{ m_nHorWinColor = nColor; }

	int				GetVerWinColor() const
	{ return m_nVerWinColor; }
	void			SetVerWinColor(const int nColor)
	{ m_nVerWinColor = nColor; }

	
	int				GetCenterColor() const
	{ return m_nCenterColor; }
	void			SetCenterColor(const int nColor)
	{ m_nCenterColor = nColor; }

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpCurtainWallDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CSlideButton	m_btnType;
	CString			m_strRegPath;	

	int				m_nType;	
	BOOL			m_bFrameSpace;
	int				m_nFrameSpace;
	int				m_nFrameSize;
	int				m_nHorFrameSize;
	int				m_nVerFrameSize;
	int				m_nHorWinNum;
	int				m_nVerWinNum;

	BOOL			m_bOpenWidth;
	int				m_nOpenWidth;
	BOOL			m_bOpenHeight;
	int				m_nOpenHeight;
	
	int				m_nXpos;
	int				m_nYpos;


	CString			m_szDataFile;
	int				m_nListPos;

	CString			m_szLayer;
	int				m_nFrameColor;
	int				m_nHorWinColor;
	int				m_nVerWinColor;
	int				m_nCenterColor;

	CComboLayer			m_cbLayer;	
	CAcadColorButton	m_bcFrameColor;
	CAcadColorButton	m_bcHorWinColor;
	CAcadColorButton	m_bcVerWinColor;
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
								CString& szWidth, CString& szHeight, CString& szNum,CString& szNum2);
	void			SaveDataFile(const CString szDataFile);
	
	void			SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);


	// Generated message map functions
	//{{AFX_MSG(CpCurtainWallDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnWinOption(UINT nID);
	afx_msg void OnCweTypeb();
	afx_msg void OnCweTypec();	
	afx_msg void OnCweFrameSpace();
	afx_msg void OnChangeCweFrameSpaceValue();
	afx_msg void OnChangeCweFrameSize();
	afx_msg void OnChangeCweHorFrameSize();
	afx_msg void OnChangeCweVerFrameSize();	
	afx_msg void OnChangeCweHorWinNum();
	afx_msg void OnChangeCweVerWinNum();
	afx_msg void OnCweOpenh();
	afx_msg void OnChangeCweOpenWidth();
	afx_msg void OnCweOpenv();
	afx_msg void OnChangeCweOpenHeight();	
	afx_msg void OnCweLayer();
	afx_msg void OnItemchangedCweList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditCweList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCweAppend();
	afx_msg void OnCweDelete();
	afx_msg void OnCweFileopen();
	afx_msg void OnCweFilesave();	
	virtual void OnOK();
	afx_msg void OnCweHelp();
	afx_msg void OnButtonHorWinColor();
	afx_msg void OnButtonFrameColor();
	afx_msg void OnButtonVerWinColor();
	afx_msg void OnButtonCenterColor();	

	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpCurtainWallDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
