// AcUiColorCombo.h: interface for the AcUiColorCombo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ACUICOLORCOMBO_H__97BD74D3_72C9_42B9_8D88_AAAEA8C68D84__INCLUDED_)
#define AFX_ACUICOLORCOMBO_H__97BD74D3_72C9_42B9_8D88_AAAEA8C68D84__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

///////////////////////////////////////////////////////////////////////

#define WM_UICOLOR_COMBO_SELCHANGE			WM_USER+382

///////////////////////////////////////////////////////////////////////


class AcUiColorCombo : public CAcUiColorComboBox  
{
public:
	AcUiColorCombo();
	virtual ~AcUiColorCombo();

	AcCmColor		getCurAcCmColor();
	Adesk::UInt16	getCurColor()	{ return m_nSelClr; }
	void			setCurColor(Adesk::UInt16 Clr);
//	Adesk::UInt16	getCurColor(Adesk::UInt16 layClr, Adesk::UInt16 blkClr);
//	void setCurColor(Adesk::UInt16 Clr, Adesk::UInt16 layClr, Adesk::UInt16 blkClr);

public:
	Adesk::UInt16	m_nSelClr;

protected:
	//{{AFX_MSG(SymbolTableCombo)
	afx_msg void OnSelchange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif // !defined(AFX_ACUICOLORCOMBO_H__97BD74D3_72C9_42B9_8D88_AAAEA8C68D84__INCLUDED_)
