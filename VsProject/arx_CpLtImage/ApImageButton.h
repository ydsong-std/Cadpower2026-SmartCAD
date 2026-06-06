#ifndef __IMAGEBUTTON_H__
#define __IMAGEBUTTON_H__

class CImageButton : public CButton
{
	DECLARE_DYNAMIC(CImageButton)

public:
	CImageButton(); 
	virtual ~CImageButton(); 

	void SetImage(UINT nBitmapId);
	void SetSelectType(COLORREF borderColor,int bevel=2);
	void SetCheck(BOOL state);
	
protected:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);	
	void		 DrawSelMark(CDC *pDC, int xPos,int yPos,int nWidth,int nHeight,COLORREF color,int nOpacity);
private:
	CBitmap		m_bmImage;
	int			m_nWidth;
	int			m_nHeight;
	BOOL		m_bChecked;	
	int			m_nBevelThickness;
	COLORREF	m_crBorderColor;

};
#endif 
