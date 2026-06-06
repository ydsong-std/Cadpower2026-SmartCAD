#if !defined(AFX_CpCeilFrameDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
#define AFX_CpCeilFrameDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CpCeilFrameDlg.h : header file
//

#include "resource.h"
#include "CpCeilFrameDraw.h"
/////////////////////////////////////////////////////////////////////////////
// CpCeilFrameDlg dialog

class CpCeilFrameDlg : public CDialog
{
// Construction
public:
	CpCeilFrameDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CpCeilFrameDlg();


	void GetCeilFrameInfo(CpCeilFrameData& ceilData);
	//void GetGlassInfo(CpCeilFrameData& ceilData);
// Dialog Data
	//{{AFX_DATA(CpCeilFrameDlg)
	enum { IDD = IDD_CFD_DLG };
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpCeilFrameDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:	
	int				m_nType;		// 0:목재, 1:철재
	int				m_nDalDist;		// 달대 시작거리
	int				m_nDalOffset;	// 달대 간격
	int				m_nDalThick;	// 두께
	int				m_nDalPos;		// 달대받이 위치(0:왼쪽,1:오른쪽)
	int				m_nDalSize;		// 달대받이 크기
	BOOL			m_bCurLeft;		// 커튼박스 왼쪽 그리기
	BOOL			m_bCurRight;    // 커튼박스 오른쪽 그리기
	int				m_nCurHor;		// 커튼박스 가로
	int				m_nCurVer;		// 커튼박스 세로
	BOOL			m_bCurThick;	// 커튼박스 두께 여부
	int				m_nCurThick;	// 커튼박스 두께
	int				m_nBanPos;		// 반자틀 위치(0:왼쪽,1:오른쪽)
	int				m_nBanSize1;	// 반자틀 크기1
	int				m_nBanSize2;	// 반자틀 크기2
	int				m_nFinThick;	// 마감두께
	
	CString			m_strLayer;     // 레이어
	int				m_nColor;		// 색상

	CSlideButton		m_btnType;
	CComboLayer			m_cbLayer;	
	CAcadColorButton	m_bcColor;


	CString			m_strRegPath;

	void			RegRead();
	void			RegWrite();
	void			InitImage();
	void			ResetTypeMode();	
	void			SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);		

	// Generated message map functions
	//{{AFX_MSG(CpCeilFrameDlg)
	virtual BOOL OnInitDialog();	
	virtual void OnOK();	
	afx_msg void OnButtonColor();
	afx_msg void OnButtonCurThick();
	//}}AFX_MSG
//-- by iknow... 2004.01.28 --//	라디오 버튼 오작동으로 수정..
	afx_msg void OnRadioClicked();
//	afx_msg void OnChangeType(UINT nID);
//	afx_msg void OnChangeDalPos(UINT nID);
//	afx_msg void OnChangeBanPos(UINT nID);
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpCeilFrameDlg_H__6DC09381_7CAD_11D3_B7AE_52544C0A88B5__INCLUDED_)
