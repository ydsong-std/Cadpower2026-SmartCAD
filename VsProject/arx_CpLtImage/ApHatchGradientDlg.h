#ifndef CAP_HATCHGRADIENTDLG_H
#define CAP_HATCHGRADIENTDLG_H

#include "resource.h"
//#include "ApTabPage.h"	//-- by iknow... 2006.6.9 --// Common의 TabPageSSL.h 로 통합..

#if !defined (_ACR15)
	#include "ApGradientButton.h"
#endif//_ACR15

#include "ApColorButton.h"

// CApHatchGradientDlg 대화 상자입니다.

class CApHatchGradientDlg : public CTabPageSSL
{
	DECLARE_DYNAMIC(CApHatchGradientDlg)

public:
	CApHatchGradientDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CApHatchGradientDlg();

	inline COLORREF		GetStartColor(){ return m_colStart;};
	inline COLORREF		GetEndColor(){ return m_nColor==1?m_colEnd:m_colStart;}; 
	inline int			GetAngle(){ return m_nAng;};
	inline BOOL			GetIsCenter(){ return m_bCenter;};
	inline int			GetGradNumber(){ return m_nType;};
	inline int			GetHueValue(){ return m_nHue;};

	inline  void	 SetStartColor(COLORREF col){ m_colStart=col;};
	inline  void	 SetEndColor(COLORREF col){ m_colEnd=col;};
	inline  void	 SetAngle(int ang) { m_nAng=ang;};
	inline  void	 SetIsCenter(BOOL bCenter){ m_bCenter=bCenter;};
	inline  void	 SetGradNumber(int nNum){ m_nType=nNum;};
	inline  void	 SetHueValue(int val){ m_nHue=val;};

	void	RegWrite();
// 대화 상자 데이터입니다.
	enum { IDD = IDD_AP_GRADENT2 };

private:	
	CComboBox		m_cbAngle;
	ApColorButton	m_btnStartColor;
	ApColorButton    m_btnEndColor;
	CScrollBar		m_ScrollBar;
	CGradientButton	m_btnHatch[9];
	int				m_nColor;  // 0: 한색,1:두색
	int				m_nType;
	int				m_nOldType;
	COLORREF		m_colStart;
	COLORREF		m_colEnd;
	int				m_nAng;
	BOOL			m_bCenter;
	int				m_nHue;

	CString			m_strRegPath;

	void InitGradType();
	void InitAngle();
	void InitType(BOOL bFirst);
	void InitGradientButton(CGradientButton& button,int nId,int nType,BOOL bFirst);	
	void CheckButton(int nType);
	void InitColors();
	void RegRead();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	
	afx_msg void OnBnClickedApHatch1();
	afx_msg void OnBnClickedApHatch2();
	afx_msg void OnBnClickedApHatch3();
	afx_msg void OnBnClickedApHatch4();
	afx_msg void OnBnClickedApHatch5();
	afx_msg void OnBnClickedApHatch6();
	afx_msg void OnBnClickedApHatch7();
	afx_msg void OnBnClickedApHatch8();
	afx_msg void OnBnClickedApHatch9();
	afx_msg void OnBnClickedApScolor();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBnClickedApOnecolor();
	afx_msg void OnBnClickedApTwocolor();
	afx_msg void OnBnClickedApEcolor();
	afx_msg void OnBnClickedApCenter();
	afx_msg void OnCbnSelchangeApAngle();
	afx_msg void OnCbnEditchangeApAngle();
};

#endif
