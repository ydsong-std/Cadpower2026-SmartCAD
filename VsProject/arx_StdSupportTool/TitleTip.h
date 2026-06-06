#pragma once


// CTitleTip
class CTitleTip : public CWnd
{
	DECLARE_DYNAMIC(CTitleTip)

public:
	CTitleTip();
	virtual ~CTitleTip();

public:
	void Show(CRect rectTitle, LPCTSTR lpszTitleText, int xoffset = 0);
	virtual BOOL Create(CWnd* pParentWnd);	
	virtual BOOL PreTranslateMessage(MSG* pMsg);

protected:
	CWnd* m_pParentWnd;
	CRect m_rectTilte;

protected:
	DECLARE_MESSAGE_MAP()

	afx_msg void OnMouseMove(UINT nFlags, CPoint point);    
};


