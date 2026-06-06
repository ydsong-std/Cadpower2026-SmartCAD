#ifndef CGRADIENTBUTTON_H
#define CGRADIENTBUTTON_H

#include "AcGradThumbEng.h"


class CGradientButton :	public CButton
{
	DECLARE_DYNAMIC(CGradientButton)

public:
	CGradientButton();
	~CGradientButton();
	
	inline void		SetCheck(BOOL state){ m_bCheck = state;};
	inline void		SetStartColor(COLORREF scol){ m_colStart=scol;};
	inline void		SetEndColor(COLORREF ecol){ m_colEnd = ecol;};
	inline void		SetType(int nType){ m_nType=nType;};
	inline void		SetAngle(double ang){ m_nAng=ang;};
	inline void		SetCenter(BOOL bCenter){ m_bCenter=bCenter;};
	inline void		SetLum(int val){ m_nLum=val;};
	inline void		SetColors(int nColor){ m_nColors=nColor;};
	inline void		Redraw(){ Invalidate(FALSE);};
	inline COLORREF GetEndColor(){ return m_colEnd;};

	static COLORREF ConvHLStoRGB(COLORREF col,int nLum);
	static void		RGBtoHLS(COLORREF lRGBColor, BYTE* H, BYTE* L, BYTE* S);
	static DWORD	HLStoRGB(WORD hue, WORD lum, WORD sat);
	static WORD		HueToRGB(WORD n1, WORD n2, WORD hue);

	virtual	void	DrawItem(LPDRAWITEMSTRUCT lpDIS);

	//void			SetStartColor(COLORREF col);
	//void			SetEndColor(COLORREF col);

protected:		
	//CAcGradientThumbnailEngine* m_pGrad;
	COLORREF		m_colStart;
	COLORREF	    m_colEnd;
	int				m_nType;	
	int				m_nColors; //0:한색,1:두색
	double			m_nAng; //radian
	BOOL			m_bCenter;
	BOOL			m_bCheck;
	int				m_nLum; // 0-240

	AcCmEntityColor	ConvertToACEC(COLORREF col);
	
	DECLARE_MESSAGE_MAP()
};

#endif

