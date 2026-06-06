// AcUiArrowCombo.h: interface for the AcUiArrowCombo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ACUIARROWCOMBO_H__046E18DB_B61C_44F5_8A65_E58372E814F8__INCLUDED_)
#define AFX_ACUIARROWCOMBO_H__046E18DB_B61C_44F5_8A65_E58372E814F8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

///////////////////////////////////////////////////////////////////////

#define WM_UIARROW_COMBO_SELCHANGE			WM_USER+382

///////////////////////////////////////////////////////////////////////

extern CString	m_strBlock;	// cpp

class AcUiArrowCombo : public CAcUiArrowHeadComboBox  
{
public:
	AcUiArrowCombo();
	virtual ~AcUiArrowCombo();

	CString	getCurSelArrow()	{ return m_strBlock; }
	bool	setCurSelArrow(LPCTSTR lpName);
	bool	addUserBlock(CString& strBlk, int& cargo);

public:
//	CString			m_strBlock;		// 처리가 멤버 접근 처리가 달라져.. cpp global 처리
	int				m_nPreUse;

protected:
	//{{AFX_MSG(SymbolTableCombo)
	afx_msg void OnSelchange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_ACUIARROWCOMBO_H__046E18DB_B61C_44F5_8A65_E58372E814F8__INCLUDED_)
