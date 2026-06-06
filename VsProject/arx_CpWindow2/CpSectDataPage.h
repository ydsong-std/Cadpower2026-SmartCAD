#if !defined(AFX_CpSectDataPage_H__7019BCCF_BB7D_4A43_BBE2_D18170E209AC__INCLUDED_)
#define AFX_CpSectDataPage_H__7019BCCF_BB7D_4A43_BBE2_D18170E209AC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpSectDataPage.h : header file
//
#include "Resource.h"

/////////////////////////////////////////////////////////////////////////////
// CpSectDataPage dialog

#define WOOD_ONLY  0
#define STEEL_ONLY 1
#define BOTH_ON    2
#define BOTH_OFF   3

class CpSectDataPage : public CTabPageSSL
{
// Construction
public:
	CpSectDataPage(CWnd* pParent = NULL);   // standard constructor

	int		m_nType;			// 창문종류(0-5)
	int		m_nFrameType;		// 문틀종류(1:wood,1:steel)
	BOOL	m_bSill;			// Sill그리기(On/Off)
	BOOL	m_bWallBreak;		// 벽체선정리
	BOOL    m_bDetail;			// 유리창 표시여부
	int		m_nOffset;		    // 떨어진거리
	int		m_nSize;			// 창문크기
	int		m_nCapDist;			// Cap간격	
	int		m_nFrameWidth1;		// 문틀폭(WOOD)
	int     m_nFrameWidth2;     // 문틀폭(STEEL)
	int     m_nFrameThk;        // 문틀두께
	int     m_nFrameExt;        // 돌출길이
	int     m_nFrameAlign;      // 문틀정렬(0:자동,1:안쪽,2:바깥쪽,3:가운데)
	int     m_nSelect;          // 선택방법(0:단순선택, 1:구체적선택)
	BOOL    m_bCenter;          // 중심선 제외
	CString m_strCenLayer;      // 중심선 레이어
	int     m_nWallType;        // 벽체정리 형태(0-3)
	CString m_strWindowLayer;   // 창문레이어
	int     m_nWindowColor;     // 창문 색상
	int     m_nFrameColor;      // 문틀 색상
	int     m_nSillColor;       // Sill 색상

// Dialog Data
	//{{AFX_DATA(CpSectDataPage)
	enum { IDD = IDD_DSW_DATA_PAGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSectDataPage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

public:
	//CString			m_strSldPath;
	CString			m_strRegPath;

	CComboLayer			m_cbLayer;
	CAcadColorButton	m_bcWindowColor;
	CAcadColorButton	m_bcFrameColor;
	CAcadColorButton	m_bcSillColor;

	void InitWindowType();
	void InitWallType();
	void SetFrameTypeOnOff();
	void SetWindowDataOnOff();
	void SetFrameDataOnOff();
	void SetOffsetOnOff();
	void SetFrameWidthOnOff(int mode);
	
	void RegRead();
	void RegWrite();

private:
	CSlideButton	m_btnType;
	CSlideButton	m_btnWallType[4];	

	CString			m_strSlidePath;
	
	void SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);
	
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpSectDataPage)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeDswFrameAlign();
	afx_msg void OnSelchangeDswCenLayer();
	afx_msg void OnDswWallBreak();
	afx_msg void OnDswCenOff();
	afx_msg void OnButtonWallType(UINT nID);
	afx_msg void OnButtonFrameType(UINT nID);
	afx_msg void OnButtonSelect(UINT nID);
	afx_msg void OnSelWallType(UINT nID);
	afx_msg void OnSelchangeDswLayer();
	afx_msg void OnButtonWindowColor();
	afx_msg void OnButtonFrameColor();
	afx_msg void OnButtonSillColor();
	//}}AFX_MSG
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpSectDataPage_H__7019BCCF_BB7D_4A43_BBE2_D18170E209AC__INCLUDED_)
