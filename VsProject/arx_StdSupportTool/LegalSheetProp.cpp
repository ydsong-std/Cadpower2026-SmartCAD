#include "stdafx.h"
#include "LegalSheetProp.h"

IMPLEMENT_DYNAMIC(CLegalSheetProp, CPropertySheet)

CLegalSheetProp::CLegalSheetProp(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage) : 
				 m_title(pszCaption)
{
	m_psh.dwFlags &= ~PSH_HASHELP;
}

CLegalSheetProp::~CLegalSheetProp()
{

}

BEGIN_MESSAGE_MAP(CLegalSheetProp, CPropertySheet)
END_MESSAGE_MAP()

BOOL CLegalSheetProp::OnInitDialog()
{
	BOOL bResult = CPropertySheet::OnInitDialog();

	SetTitle(m_title);

	return bResult;
}
