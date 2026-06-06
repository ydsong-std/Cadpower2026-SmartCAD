#ifndef CAP_USERCOLORDLG_H
#define CAP_USERCOLORDLG_H

#include "resource.h"
#include "ApColorListCtrl.h"
// CApUserColorDlg 대화 상자입니다.

class CApUserColorDlg : public CDialog
{
	DECLARE_DYNAMIC(CApUserColorDlg)

public:
	CApUserColorDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CApUserColorDlg();

	inline COLORREF GetSelectedColor(){ return m_nColor;};
// 대화 상자 데이터입니다.
	enum { IDD = IDD_AP_UCOLOR };

private:
	CColorListCtrl	m_colorList;
	COLORREF		m_nColor;
	COLORREF		m_nCurColor;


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
	afx_msg void OnBnClickedApAdd();
	afx_msg void OnBnClickedApModify();
	afx_msg void OnBnClickedApDelete();
	afx_msg void OnBnClickedApUapply();
	afx_msg void OnNMDblclkApUlist(NMHDR *pNMHDR, LRESULT *pResult);
};


#endif