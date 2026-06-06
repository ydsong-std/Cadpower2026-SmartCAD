#ifndef CAP_GRADIENT_DLG
#define CAP_GRADIENT_DLG

#include "resource.h"
#include "ApImageButton.h"
//#include "ApTabCtrl.h"	//-- by iknow... 2006.6.9 --// Common의 TabCtrlSS.h 로 통합..
#include "ApImageGradientDlg.h"

#if !defined (_ACR15)
	#include "ApHatchGradientDlg.h"
#endif//_ACR15

#include "ApColorButton.h"

class CApGradientDlg : public CDialog
{
DECLARE_DYNCREATE(CApGradientDlg)

public:
	CApGradientDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CApGradientDlg();
	
	inline  int		GetGradType(){ return m_nGradType;};
	inline	void	SetGradType(int nType){ m_nGradType=nType;};
	inline  BOOL	GetApplyOpacity(){ return m_bOpacity;};
	inline  void	SetApplyOpacity(BOOL bApply){ m_bOpacity=bApply;};
	inline	int		GetType(){ return m_nCurType;};
	inline	int		GetOpacity(){ return m_nOpacity;};
	inline  void    SetOpacity(int nOpacity){ m_nOpacity=nOpacity;};
	inline  CString	GetImageFile(){ return m_imagePage.GetImageFile();};
	inline  void	SetImageFile(CString strFile){ m_imagePage.SetImageFile(strFile);};

#if !defined (_ACR15)

	inline	COLORREF GetStartColor(){return m_hatchPage.GetStartColor();};
	inline  void	 SetStartColor(COLORREF col){ m_hatchPage.SetStartColor(col);};

	inline  COLORREF GetEndColor(){ return m_hatchPage.GetEndColor();}; 
	inline  void	 SetEndColor(COLORREF col){ m_hatchPage.SetEndColor(col);};

	inline  int		 GetAngle(){ return m_hatchPage.GetAngle();};
	inline  void	 SetAngle(int ang) { m_hatchPage.SetAngle(ang);};

	inline  BOOL	 GetIsCenter(){ return m_hatchPage.GetIsCenter();};
	inline  void	 SetIsCenter(BOOL bCenter){ m_hatchPage.SetIsCenter(bCenter);};

	inline  int		 GetGradNumber(){ return m_hatchPage.GetGradNumber();};
	inline  void	 SetGradNumber(int nNum){ m_hatchPage.SetGradNumber(nNum);};

	inline  int		 GetHueValue(){ return m_hatchPage.GetHueValue();};
	inline  void	 SetHueValue(int val){ m_hatchPage.SetHueValue(val);};

#endif//_ACR15


// 대화 상자 데이터입니다.
	enum { IDD = IDD_AP_GRADIENT};

private:	
	CScrollBar			m_ScrollBar;
	CTabCtrlSSL			m_tabCtrl;
	CApImageGradientDlg	m_imagePage;

#if !defined (_ACR15)
	CApHatchGradientDlg	m_hatchPage;
#endif//_ACR15

	BOOL				m_bOpacity;

	CString				m_strRegPath;	
	int					m_nOpacity;
	int					m_nGradType; // 0: 이미지, 1:해치
	int					m_nCurType;  // 0: 내부점, 1:사각형,2:다각형,3:객체선택
	CImageButton		m_btnType[4];

	void	RegRead();
	void	RegWrite();

	void	InitType(CImageButton& button,int nId,int nBitmap);
	void	InitTypeText();
	void	InitOpacity();

	
	
	
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();
	afx_msg void OnTypeButton1();
	afx_msg void OnTypeButton2();
	afx_msg void OnTypeButton3();
	afx_msg void OnTypeButton4();

	DECLARE_MESSAGE_MAP()	
public:
	afx_msg void OnNMClickApGralist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedApAopacity();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnEnChangeOpacity();
};

#endif