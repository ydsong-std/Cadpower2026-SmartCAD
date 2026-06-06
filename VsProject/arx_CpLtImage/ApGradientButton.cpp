#include "stdafx.h"
#include "ApGradientButton.h"
//#include "ApMemDC.h"	//-- by iknow... 2006.5.22 --//


#define HLSMAX		240		// H,L, and S vary over 0-HLSMAX
#define RGBMAX		255		// R,G, and B vary over 0-RGBMAX
							// HLSMAX BEST IF DIVISIBLE BY 6
							// RGBMAX, HLSMAX must each fit in a byte.
#define UNDEFINED (HLSMAX * 2 / 3)

// CImagePrieviewStatic
IMPLEMENT_DYNAMIC(CGradientButton, CButton)

CGradientButton::CGradientButton() : CButton()
{
	//m_pGrad=NULL;

#if !defined (_ACR19) && !defined (_ACR23)
	m_pGrad=createGradientThumbnailEngine();
#endif

	m_colStart = RGB(0,0,255);
	m_colEnd = RGB(255,255,255);
	m_nType=0;
	m_nColors=0;
	m_bCenter=TRUE;
	m_bCheck=FALSE;
}

CGradientButton::~CGradientButton()
{
	//if(m_pGrad!=NULL) delete m_pGrad;

}


BEGIN_MESSAGE_MAP(CGradientButton, CButton)
END_MESSAGE_MAP()


void CGradientButton::DrawItem(LPDRAWITEMSTRUCT	lpDIS)
{
	CDC* pDC = CDC::FromHandle(lpDIS->hDC);
	
	CMyMemDC memDC(pDC);

	CRect btnRect;	
	btnRect.CopyRect(&lpDIS->rcItem); 

//#if !defined (_ACR19)
#if !(defined(_ACR19)||defined(_ACR23))
	if(m_pGrad!=NULL){
		m_pGrad->gradientThumbnailsSetStartColor(ConvertToACEC(m_colStart));
		
		if(m_nColors==1)	m_pGrad->gradientThumbnailsSetStopColor(ConvertToACEC(m_colEnd));
		else{
			BYTE hue,lum,sat;

			RGBtoHLS(m_colStart,&hue,&lum,&sat);
			COLORREF tcol=HLStoRGB(hue,m_nLum,sat);
			m_colEnd=tcol;
			m_pGrad->gradientThumbnailsSetStopColor(ConvertToACEC(tcol));

		}
		m_pGrad->gradientThumbnailsSetRotation(m_nAng);	
		
		if(m_bCenter) m_pGrad->gradientThumbnailsSetShift(false);
		else m_pGrad->gradientThumbnailsSetShift(true);
		
		m_pGrad->gradientThumbnailsRender();
		//m_pGrad->gradientThumbnailsDrawBitmap(m_nType,lpDIS->hDC,3,3); 
		m_pGrad->gradientThumbnailsDrawBitmap(m_nType,memDC.m_hDC ,3,3); 		

		memDC.Draw3dRect(3,3,55,55,RGB(0,0,0),RGB(0,0,0));
		
		if(m_bCheck){
			memDC.Draw3dRect(0,0,61,61,RGB(255,255,255),RGB(255,255,255));
			memDC.Draw3dRect(1,1,59,59,RGB(255,255,255),RGB(255,255,255));
			
			memDC.Draw3dRect(5,5,51,51,RGB(255,255,255),RGB(255,255,255));

		}
	}	
#endif

}

COLORREF  CGradientButton::ConvHLStoRGB(COLORREF col,int nLum)
{
	BYTE hue,lum,sat;

	RGBtoHLS(col,&hue,&lum,&sat);
	COLORREF tcol=HLStoRGB(hue,nLum,sat);
	return tcol;
}

AcCmEntityColor CGradientButton::ConvertToACEC(COLORREF col)
{
	AcCmEntityColor rcol;
	rcol.setRGB(GetRValue(col), GetGValue(col), GetBValue(col));
	/*rcol.setRed(GetRValue(col));
	rcol.setGreen(GetGValue(col));
	rcol.setBlue(GetBValue(col));*/

	return rcol;
}

void CGradientButton::RGBtoHLS(COLORREF lRGBColor, BYTE* H, BYTE* L, BYTE* S)
{
	WORD R, G, B;					// input RGB values
	BYTE cMax, cMin;				// max and min RGB values
	WORD Rdelta, Gdelta, Bdelta;	// intermediate value: % of spread from max

	// get R, G, and B out of DWORD
	R = GetRValue(lRGBColor);
	G = GetGValue(lRGBColor);
	B = GetBValue(lRGBColor);

	// calculate lightness 
	cMax = (BYTE)max(max(R, G), B);
	cMin = (BYTE)min(min(R, G), B);
	*L = (((cMax + cMin) * HLSMAX) + RGBMAX) / (2 * RGBMAX);

	if(cMax == cMin)				// r = g = b --> achromatic case 
	{
		*S = 0;						// saturation
		*H = UNDEFINED;				// hue
	}
	else
	{								// chromatic case
		// saturation
		if(*L <= (HLSMAX / 2))
		*S = (((cMax - cMin) * HLSMAX) + ((cMax + cMin) / 2)) / (cMax + cMin);
		else
		*S = (((cMax - cMin) * HLSMAX) + ((2 * RGBMAX - cMax - cMin) / 2))
			/ (2 * RGBMAX - cMax - cMin);

		// hue 
		Rdelta = (((cMax - R) * (HLSMAX / 6)) + ((cMax - cMin) / 2)) / (cMax - cMin);
		Gdelta = (((cMax - G) * (HLSMAX / 6)) + ((cMax - cMin) / 2)) / (cMax - cMin);
		Bdelta = (((cMax - B) * (HLSMAX / 6)) + ((cMax - cMin) / 2)) / (cMax - cMin);

		if(R == cMax)
		*H = Bdelta - Gdelta;
		else if(G == cMax)
		*H = (HLSMAX / 3) + Rdelta - Bdelta;
		else /* B == cMax */ 
		*H = ((2 * HLSMAX) / 3) + Gdelta - Rdelta;

		if(*H < 0)
		*H += HLSMAX;
		if(*H > HLSMAX)
		*H -= HLSMAX;
	}
}

DWORD CGradientButton::HLStoRGB(WORD hue, WORD lum, WORD sat)
{
    WORD R, G, B;				// RGB component values
    WORD Magic1, Magic2;		// calculated magic numbers (really!)

    if(sat == 0)				// achromatic case
	{
        R = G = B = (lum * RGBMAX) / HLSMAX;
        if(hue != UNDEFINED) {
        /* ERROR */ 
        }
    }
    else						// chromatic case
	{
		// set up magic numbers
		if (lum <= (HLSMAX / 2))
		Magic2 = (lum * (HLSMAX + sat) + (HLSMAX / 2)) / HLSMAX;
		else
		Magic2 = lum + sat - ((lum * sat) + (HLSMAX / 2)) / HLSMAX;
		Magic1 = 2 * lum - Magic2;

		// get RGB, change units from HLSMAX to RGBMAX 
		R = (HueToRGB(Magic1, Magic2, hue + (HLSMAX / 3)) * RGBMAX + (HLSMAX / 2)) / HLSMAX;
		G = (HueToRGB(Magic1, Magic2, hue) * RGBMAX + (HLSMAX / 2)) / HLSMAX;
		B = (HueToRGB(Magic1, Magic2, hue - (HLSMAX / 3)) * RGBMAX + (HLSMAX / 2)) / HLSMAX;
    }
    return(RGB(R, G, B));
}

WORD CGradientButton::HueToRGB(WORD n1, WORD n2, WORD hue)
{
	// range check: note values passed add/subtract thirds of range
	if(hue < 0)
		hue += HLSMAX;

	if(hue > HLSMAX)
		hue -= HLSMAX;

	// return r,g, or b value from this tridrant
	if(hue < (HLSMAX / 6))
		return (n1 + (((n2 - n1) * hue + (HLSMAX / 12)) / (HLSMAX / 6)));
	if(hue < (HLSMAX / 2))
		return (n2);
	if(hue < ((HLSMAX * 2) / 3))
		return (n1 + (((n2 - n1) * (((HLSMAX * 2) / 3) - hue) + (HLSMAX / 12)) / (HLSMAX / 6)));
	else
		return n1;
}

