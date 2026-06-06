

//-- by iknow... 2006.5.22 --//	ApColorButton 중복되어 이름 변경..
#pragma once

class ApColorButton :	public CButton
{
	DECLARE_DYNAMIC(ApColorButton)

public:
	ApColorButton();
	~ApColorButton();	
	
	void SetColor(COLORREF col);	
	virtual	void	DrawItem(LPDRAWITEMSTRUCT lpDIS);

	
protected:		
	COLORREF		m_color;	

	DECLARE_MESSAGE_MAP()
};


