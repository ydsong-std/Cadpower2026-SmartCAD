#if !defined(AFX_CPDOORSECTDRAWDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_)
#define AFX_CPDOORSECTDRAWDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_

#include "Resource.h"
#include "CpDoorSectDraw.h"

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// CpDoorSectDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CpDoorSectDlg dialog

class CpDoorSectDlg : public CDialog
{
// Construction
public:
	CpDoorSectDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpDoorSectDlg();
	
	void GetDoorInfo(CpDoorSectData& doorData);
	//void GetDoorInfo(CpDoorElevData& doorData);
private:	

// Dialog Data
	//{{AFX_DATA(CpDoorSectDlg)
	enum { IDD = IDD_DSD_DLG};
	//}}AFX_DATA

	int     m_nOffset;          // 떨어진거리
	int     m_nSize;            // 문크기
	int     m_nCapDist;         // Cap 간격
	int     m_nFrameWidth;      // 문틀폭
	int     m_nFrameThk;        // 문틀두께
	int     m_nFrameExt;        // 돌출길이
	int     m_nFrameAlign;      // 문틀정렬
	BOOL	m_bBottomFrame;		// 바닥 문틀 그리기
	BOOL	m_bSill;			// Sill그리기
    BOOL    m_bWallBreak;       // 벽체선 정리
	int     m_nSelect;          // 선택방법(0:1점, 1:3점)
	BOOL    m_bCenter;          // 중심선 제외
	CString m_strCenLayer;      // 중심선 레이어
	BOOL    m_bHand;            // 손잡이 그리기(TRUE/FALSE)(단면문)
	int     m_nHandPos;         // 손잡이 위치(단면문)	
	BOOL	m_bFix;				// 고정창 그리기
	int		m_nFixHeight;		// 고정창 높이
	int     m_nWallType;        // 벽체정리 형태
	int     m_nFrameType;       // 문틀 형태	
	CString m_strDoorLayer;     // 문 레이어
	int     m_nDoorColor;       // 문색상
	int     m_nFrameColor;      // 문틀 색상
	int     m_nSillColor;       // Sill 색상

	CComboLayer			m_cbLayer;
	CAcadColorButton	m_bcDoorColor;
	CAcadColorButton	m_bcFrameColor;
	CAcadColorButton	m_bcSillColor;


	CSlideButton	m_btnType;
	CSlideButton	m_btnWallType[4];	
	CSlideButton	m_btnFrameType[4];	

	CString			m_strRegPath;

	void    RegRead();
	void	RegWrite();
	void	InitDoorType();
	void	InitWallType();
	void	InitFrameType();
	void	SetDoorDataOnOff();
	void	SetOffsetOnOff();
	void	SetFrameDataOnOff();
	void	SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpDoorSectDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	
	// Generated message map functions
	//{{AFX_MSG(CpDoorSectDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnCancel();	
	virtual void OnOK();
	afx_msg void OnClickDodTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelWallType(UINT nID);
	afx_msg void OnSelFrameType(UINT nID);
	afx_msg void OnChangeSelect(UINT nID);	
	afx_msg void OnSelchangeDsdCenLayer();
	afx_msg void OnDsdWallBreak();
	afx_msg void OnDsdHand();
	afx_msg void OnDsdCenOff();
	afx_msg void OnDsdFix();
	afx_msg void OnSelchangeDsdFrameAlign();
	afx_msg void OnSelchangeDsdLayer();
	afx_msg void OnButtonDoorColor();
	afx_msg void OnButtonFrameColor();
	afx_msg void OnButtonSillColor();


	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CPDOORELEVDRAWDLG_H__BB282F44_EEBB_11D1_BA29_0040440603B0__INCLUDED_)
