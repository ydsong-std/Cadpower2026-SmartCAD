#ifndef _CAP_SHADEDLG_H_
#define _CAP_SHADEDLG_H_

#include "resource.h"
#include "ApImageButton.h"
#include "ApColorButton.h"
#include "ApColorListCtrl.h"

// CApShadeDlg 대화 상자입니다.

class CApShadeDlg : public CDialog
{
	DECLARE_DYNAMIC(CApShadeDlg)

public:
	CApShadeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CApShadeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_AP_SHADE };

	inline  BOOL	GetApplyOpacity(){ return m_bOpacity;};
	inline  void	SetApplyOpacity(BOOL bApply){ m_bOpacity=bApply;};
	inline	int		GetType(){ return m_nCurType;};
	inline	int		GetOpacity(){ return m_nOpacity;};
	inline  void    SetOpacity(int nOpacity){ m_nOpacity=nOpacity;};
	
	inline	COLORREF GetColor(){return m_nColor;};
	inline  void	 SetColor(COLORREF col){ m_nColor=col;};

private:
	ApColorButton		m_btnColor;
	CScrollBar			m_ScrollBar;	
	BOOL				m_bOpacity;
	BOOL				m_bUserColor;
	COLORREF			m_nColor;
	CString				m_strRegPath;	
	int					m_nOpacity;	
	int					m_nCurType;  // 0: 내부점, 1:사각형,2:다각형,3:객체선택
	CImageButton		m_btnType[4];

	CColorListCtrl		m_colorList;	
	COLORREF			m_nCurColor;

	void	RegRead();
	void	RegWrite();

	void	InitType(CImageButton& button,int nId,int nBitmap);
	void	InitTypeText();
	void	InitOpacity();


	void	InitListData();
	void	AddNewColor(CString strText,COLORREF newColor);
	void	ChangeColor(int index,CString strText,COLORREF newColor);
	CString GetColorText(COLORREF color);
	void	SaveUserColor();
	BOOL	ReadUserColor();
	BOOL	GetToken(TCHAR* str,CString& strText,CString& strColor);	

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedApScolor();
	afx_msg void OnTypeButton1();
	afx_msg void OnTypeButton2();
	afx_msg void OnTypeButton3();
	afx_msg void OnTypeButton4();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedApAopacity();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBnClickedApUser();
	afx_msg void OnBnClickedApAdd();
	afx_msg void OnBnClickedApModify();
	afx_msg void OnBnClickedApDelete();
	afx_msg void OnNMDblclkApUlist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeOpacity();
};

#endif