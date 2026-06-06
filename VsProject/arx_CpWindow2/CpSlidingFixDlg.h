#if !defined(AFX_CpSlidingFixDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpSlidingFixDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSlidingFixDlg.h : header file
//

#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CpSlidingFixDlg dialog

class CpSlidingFixDlg : public CDialog
{
// Construction
public:
	CpSlidingFixDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpSlidingFixDlg();

// Dialog Data
	//{{AFX_DATA(CpSlidingFixDlg)
	enum { IDD = IDD_SFE_DIALOG };	
	CpListCtrlEx	m_ListCtrl;
	//}}AFX_DATA

	int				GetType() const
	{ return m_nType; }
	void			SetType(const int nType)
	{ m_nType = nType; }

	int				GetSlidingPos() const
	{ return m_nSlidingPos; }
	void			SetSlidingPos(const int nPos)
	{ m_nSlidingPos = nPos; }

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

	int				GetSlidingSize() const
	{ return m_nSlidingSize; }
	void			SetSlidingSize(const int nSlidingSize)
	{ m_nSlidingSize = nSlidingSize; }

	int				GetLeftSize() const
	{ return m_nLeftSize; }
	void			SetLeftSize(const int nLeftSize)
	{ m_nLeftSize = nLeftSize; }

	int				GetRightSize() const
	{ return m_nRightSize; }
	void			SetRightSize(const int nRightSize)
	{ m_nRightSize = nRightSize; }


	int				GetFixSize() const
	{ return m_nFixSize; }
	void			SetFixSize(const int nFixSize)
	{ m_nFixSize = nFixSize; }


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
	//{{AFX_VIRTUAL(CpSlidingFixDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CSlideButton	m_btnType;
	CString			m_strRegPath;
	

	int				m_nType;	
	int				m_nSlidingPos;			// 슬라이딩창 위치(0:좌측,1:우측,2:양쪽)
	BOOL			m_bOpenMark;
	BOOL			m_bFrameSpace;
	int				m_nFrameSpace;
	int				m_nFrameSize;

//	int				m_nWinSize;
//	int				m_nWinNum;

	BOOL			m_bOpenWidth;
	int				m_nOpenWidth;
	BOOL			m_bOpenHeight;
	int				m_nOpenHeight;

	int				m_nSlidingSize;			// 슬라이딩 창틀 크기
	int				m_nLeftSize;			// 좌측창 크기
	int				m_nRightSize;			// 우측창 크기
	int				m_nFixSize;				// 고정창 크기

	int				m_nXpos;
	int				m_nYpos;


	CString			m_szDataFile;
	int				m_nListPos;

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
								CString& szWidth, CString& szHeight, CString& szNum,CString& szNum2);
	void			SaveDataFile(const CString szDataFile);	
	void			InitFixSize();
	
	void			SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);


	// Generated message map functions
	//{{AFX_MSG(CpSlidingFixDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSfeTypea();
	afx_msg void OnSfeTypeb();
	afx_msg void OnSfeMark();
	afx_msg void OnSfeFrameSpace();
	afx_msg void OnChangeSfeFrameSpaceValue();
	afx_msg void OnChangeSfeFrameSize();	
	afx_msg void OnSfeOpenh();
	afx_msg void OnChangeSfeOpenWidth();
	afx_msg void OnSfeOpenv();
	afx_msg void OnChangeSfeOpenHeight();
	afx_msg void OnChangeSfeSlidingSize();
	afx_msg void OnChangeSfeLeftSize();
	afx_msg void OnChangeSfeRightSize();
	afx_msg void OnSfeLayer();
	afx_msg void OnItemchangedSfeList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnEndlabeleditSfeList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSfeAppend();
	afx_msg void OnSfeDelete();
	afx_msg void OnSfeFileopen();
	afx_msg void OnSfeFilesave();	
	virtual void OnOK();
	afx_msg void OnSelchangeSfeSpos();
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

#endif // !defined(AFX_CpSlidingFixDlg_H__15D1C4A1_7A69_11D3_B7AE_52544C0A88B5__INCLUDED_)
