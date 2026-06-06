#if !defined(AFX_CpSpiralStairDlg_H__B98FEF61_DA67_11D1_9D44_0040440600F0__INCLUDED_)
#define AFX_CpSpiralStairDlg_H__B98FEF61_DA67_11D1_9D44_0040440600F0__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

// CpSpiralStairDlg.h : header file
//

#include "Resource.h"

#include "CpSpiralStairDraw.h"
/////////////////////////////////////////////////////////////////////////////
// CpSpiralStairDlg dialog

class CpSpiralStairDlg : public CDialog
{
// Construction
public:
	CpSpiralStairDlg(CWnd* pParent = NULL);   // standard constructor
	~CpSpiralStairDlg();

	void		GetStairInfo(CpSpiralStairData& stairData);
// Dialog Data
	//{{AFX_DATA(CpSpiralStairDlg)
	enum { IDD = IDD_DRS_DLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

private:
	int			m_nStairNum;		// 계단 단수
	int			m_nStairWidth;		// 계단 너비
	int			m_nStairDir;		// 계단 방향
	int			m_nNonsThk;			// 논스립 두께
	int			m_nNonsDist;		// 논스립 거리
	double		m_dArrowSize;		// 화살표 크기
	double		m_dDotSize;			// 도트크기
	BOOL		m_bCut;				// 계단 절단하기
	BOOL	    m_bNumText;			// 계단 번호 표시
	BOOL		m_bAlign;			// 기울여 쓰기
	int			m_nTextHeight;		// 문자 크기
	CString		m_strTextStyle;		// 문자유형
	int			m_nNonsType;        // 논스립유형                       
	int			m_nCutType;			// 절단유형                         
	int			m_nArrowType;		// 화살표유형                       
	int			m_nDotType;			// 도트유형                         
	int			m_nHandPos;         // 손잡이위치
	CString		m_strStairLayer;    // 계단레이어                     
	CString		m_strSymLayer;      // 기호레이어                     
	CString		m_strTxtLayer;      // 문자레이어                      
	int			m_nStairColor;      // 계단색상                       
	int			m_nSymColor;        // 기호색상                       
	int			m_nTxtColor;        // 문자색상       
	

	CSlideButton	m_btnNonsType;
	CSlideButton	m_btnCutType;
	CSlideButton	m_btnArrowType;
	CSlideButton	m_btnDotType;

	CString			m_strRegPath;

	CComboLayer			m_cbStairLayer;
	CComboLayer			m_cbSymLayer;
	CComboLayer			m_cbTxtLayer;

	CAcadColorButton	m_bcStairColor;
	CAcadColorButton	m_bcSymColor;
	CAcadColorButton	m_bcTxtColor;

	void SetNonsType(void);
	void SetCutType(void);
	void SetArrowType(void);
	void SetDotType(void);
	void OpenData(void);
	void SaveData(void);
	void RegRead();
	void RegWrite();
	void SetColor(CComboLayer& cbLayer,CAcadColorButton& bcColor,int nColor);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CpSpiralStairDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CpSpiralStairDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDrsNonsImage();
	afx_msg void OnDrsCuttImage();
	afx_msg void OnDrsArrowImage();
	afx_msg void OnDrsDotImage();
	afx_msg void OnDrsStairLayer();
	afx_msg void OnDrsSymLayer();
	afx_msg void OnDrsTxtLayer();
	afx_msg void OnEditchangeDrsTextStyle();
	afx_msg void OnEditchangeDrsHandle();
	afx_msg void OnDrsHelp();
	afx_msg void OnButtonStairColor();
	afx_msg void OnButtonSymbolColor();
	afx_msg void OnButtonTextColor();	
	virtual void OnOK();	
	//}}AFX_MSG
//	afx_msg void OnChangeStairDir(UINT nID);	//-- by iknow... 2005.12.21 --//
	afx_msg LRESULT OnLayerSelChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnRadioClicked();	//-- by iknow... 2005.12.21 --//라디오 버튼 오작동으로 수정..
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CpSpiralStairDlg_H__B98FEF61_DA67_11D1_9D44_0040440600F0__INCLUDED_)
