#ifndef CAP_NEWCOLOR_H
#define CAP_NEWCOLOR_H

// CApNewColorDlg 대화 상자입니다.
#include "resource.h"
#include "ApColorButton.h"

class CApNewColorDlg : public CDialog
{
	DECLARE_DYNAMIC(CApNewColorDlg)

public:
	CApNewColorDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CApNewColorDlg();

	int m_nMode;
// 대화 상자 데이터입니다.
	enum { IDD = IDD_AP_NCOL_DLG2 };

public:
	inline CString	GetText(){ return m_strText;};
	inline COLORREF	GetColor(){ return m_nColor;};
	inline void		SetText(CString strText){ m_strText = strText;};
	inline void		SetColor(COLORREF color){ m_nColor = color;};
	inline void		SetMultiMode(BOOL bMode){ m_bMultiMode = bMode;};
private:
	ApColorButton	m_btnColor;
	COLORREF		m_nColor;
	CString			m_strText;
	BOOL			m_bMultiMode;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedApScolor();
	afx_msg void OnBnClickedOk();
};


#endif
