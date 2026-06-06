#ifndef __SLIDE_BUTTON_H__
#define __SLIDE_BUTTON_H__


class CSlideButton : public CButton
{
DECLARE_DYNAMIC(CSlideButton)
public:
	CSlideButton(); 
	virtual ~CSlideButton(); 

	void SetSlide(CString szSlideFileName);
	void SetBackColor(COLORREF crBack);
	void SetSelectType(COLORREF borderColor,int bevel=2);
	void SetCheck(BOOL state);
	
protected:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);	
private:
	CString		m_strSlideFileName;
	BOOL		m_bChecked;	
	int			m_nBevelThickness;
	COLORREF	m_crBorderColor;
	COLORREF	m_crBackColor;
	BOOL		m_bSlide;

	void DrawLine(CDC* pDC,int nXVectStart, int nYVectStart, int nXVectEnd, int nYVectEnd, int nColor); 
	void DrawPolygon(CDC* pDC,POINT *points,int nColor,short vertices);
	bool DrawSlideFile(CDC* pDC,const TCHAR *szSlideFileName, RECT *pRect );


};
#endif 
