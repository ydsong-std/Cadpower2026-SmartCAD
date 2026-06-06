#pragma once

class CLegalSheetProp : public CPropertySheet
{
	DECLARE_DYNAMIC(CLegalSheetProp)
public:
	CLegalSheetProp(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CLegalSheetProp();

private:
	CString          m_title;

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};


