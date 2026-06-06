#include "stdafx.h"
#include "AcadColor.h"
#include "stdlib.h"
#include "string.h"

struct r_g_b{                        
   double Red;
   double Green;
   double Blue;
};

#ifdef min
#undef  min
#endif
#define min(a,b)    ((a)<(b) ? (a) : (b))
#ifdef max
#undef  max
#endif
#define max(a,b)    ((a)>(b) ? (a) : (b))

#define         ACAD_BLOCK           0
#define         ACAD_RED             1
#define         ACAD_YELLOW          2
#define         ACAD_GREEN           3
#define         ACAD_CYAN            4
#define         ACAD_BLUE            5
#define         ACAD_MAGENTA         6
#define         ACAD_WHITE           7

#define         SAT             1.0

//-------------------------------------------------GetRValue, GetGValue, GetBValue 재정의(2014.11.28-gslee)
#undef GetRValue
#undef GetGValue
#undef GetBValue

int GetRValue( COLORREF rgb )
{
    int nRed = rgb & 0x0000ff;
    return nRed;
}
int GetGValue( COLORREF rgb )
{
    int nGreen = ( rgb & 0x00ff00 ) >> 8;
    return nGreen;
}
int GetBValue( COLORREF rgb )
{
    int nBlue = ( rgb & 0xff0000 ) >> 16;
    return nBlue;
}
//--------------------------------------------------------------------------------------------

static void rgb_hsv(double r, double g, double b, 
		double *h, double *s, double *v)
{
    double imax = max(r, max(g, b)),
             imin = min(r, min(g, b)),
             rc, gc, bc;

    *v = imax;
    if (imax != 0)
        *s = (imax - imin) / imax;
    else
        *s = 0;

    if (*s == 0) {
        *h = -1;
    } else {
        rc = (imax - r) / (imax - imin);
        gc = (imax - g) / (imax - imin);
        bc = (imax - b) / (imax - imin);
        if (r == imax)
            *h = bc - gc;
        else if (g == imax)
            *h = 2.0 + rc - bc;
        else
            *h = 4.0 + gc - rc;
        *h *= 60.0;
        if (*h < 0.0)
            *h += 360.0;
    }
}

static void acadrgb(int hsv, struct r_g_b *rgp)
{
    static double brightfac[5] = {  /* Brightness levels */
       1.0, 0.65, 0.5, 0.3, 0.15
      }, halfsat = .5;                /* Halfway saturation */
    int ih, vs;
    double h, s, f, value;

    // assert(hsv > 0 || hsv < 256);

    switch (hsv) {
    case ACAD_BLOCK:
        rgp->Red   = 0.0;
        rgp->Blue  = 0.0;
        rgp->Green = 0.0;
        value = 0.0;
        break;

    case ACAD_RED:
        rgp->Red   = SAT;
        rgp->Green = 0.0;
        rgp->Blue  = 0.0;
        value = 1.0;
        break;

    case ACAD_YELLOW:
        rgp->Red   = SAT;
        rgp->Green = SAT;
        rgp->Blue  = 0.0;
        value = 1.0;
        break;

    case ACAD_GREEN:
        rgp->Red   = 0.0;
        rgp->Green = SAT;
        rgp->Blue  = 0.0;
        value = 1.0;
        break;

    case ACAD_CYAN:
        rgp->Red   = 0.0;
        rgp->Green = SAT;
        rgp->Blue  = SAT;
        value = 1.0;
        break;

    case ACAD_BLUE:
        rgp->Red   = 0.0;
        rgp->Green = 0.0;
        rgp->Blue  = SAT;
        value = 1.0;
        break;

    case ACAD_MAGENTA:
        rgp->Red   = SAT;
        rgp->Green = 0.0;
        rgp->Blue  = SAT;
        value = 1.0;
        break;

    case ACAD_WHITE:
		rgp->Red   = SAT;
        rgp->Green = SAT;
        rgp->Blue  = SAT;
        value = 1.0;
        break;
    case 8: //128 / 255 = 0.5
		rgp->Red = rgp->Green = rgp->Blue = 0.5;
		value = 1.0;
		break;
    case 9: //192 / 255 = 0.75
		rgp->Red = rgp->Green = rgp->Blue = 0.75;
		value = 1.0;
		break;

    default:
        if (hsv > 9 && hsv < 250) {

            ih = (hsv - 10) / 10;     /* Integer hue value. */
            if (ih >= 24)             /* Range is 0-23. */
                ih -= 24;
            vs = hsv % 10;            /* Encoded value and saturation */
            h = ih / 4.;              /* Map into range [0.0,6.0) */
            ih = (int)h;              /* The integer part. */
            f = h - ih;               /* Fractional part. */
            value = brightfac[vs >> 1]; /* Value in [0,1] */
            s = vs & 1 ? halfsat : 1.0; /* Saturation */

            switch (ih) {
            case 0:
                rgp->Red   = 1.0;
                rgp->Green = (double) (1.0 - s * (1.0 - f));
                rgp->Blue  = (double) (1.0 - s);
                break;

            case 1:
                rgp->Red   = (double) (1.0 - s * f);
                rgp->Green = 1.0;
                rgp->Blue  = (double) (1 - s);
                break;

            case 2:
                rgp->Red   = (double) (1.0 - s);
                rgp->Green = 1.0;
                rgp->Blue  = (double) (1.0 - s *(1.0 - f));
                break;

            case 3:
                rgp->Red   = (double) (1.0 - s);
                rgp->Green = (double) (1.0 - s * f);
                rgp->Blue  = 1.0;
                break;

            case 4:
                rgp->Red   = (double) (1.0 - s * (1.0 - f));
                rgp->Green = (double) (1.0 - s);
                rgp->Blue  = 1.0;
                break;

            case 5:
                rgp->Red   = 1.0;
                rgp->Green = (double) (1.0 - s);
                rgp->Blue  = (double) (1.0 - s * f);
                break;
            }
        } else {
            /* Define some extra colours from dark grey to ACAD_WHITE
               in the 250 to 255 slots */
            value = 0.33 + (hsv - 250) * 0.134;
            rgp->Red   = 1.0;
            rgp->Green = 1.0;
            rgp->Blue  = 1.0;
        }
        break;                        /* Default */
    }
    rgp->Red   *= value;              /* Apply lightness scale factor */
    rgp->Green *= value;              /* to components resulting from */
    rgp->Blue  *= value;              /* hue and saturation. */
}

static int rgbacad(double r, double g, double b)
{
    int i, low, ccol;
    double closest = 1000.0;
    struct r_g_b rc;

    ccol = low = (r == g && r == b) ? 250 : 1;

    for (i = low; i < 256; i++) {
        double cdist;

        acadrgb(i, &rc);
        rc.Red -= r;
        rc.Green -= g;
        rc.Blue -= b;
        cdist = rc.Red * rc.Red + rc.Green * rc.Green +
                rc.Blue * rc.Blue;
        if (cdist < closest) {
            ccol = i;
            if ((closest = cdist) == 0.0)
                break;
        }
    }
    if (ccol == 255)                  /* If synonym for ACAD_WHITE... */
        ccol = 7;                     /* ...make simple ACAD_WHITE. */
    return ccol;
}

int RgbAcad(COLORREF color)
{
	double r, g, b;


    
	r = (double)GetRValue(color) / 255.0;
	g = (double)GetGValue(color) / 255.0;
	b = (double)GetBValue(color) / 255.0;

	return rgbacad(r, g, b);
}



COLORREF AcadRgb(int hsv)
{
	struct r_g_b rgb;

	acadrgb(hsv, &rgb);
	return (RGB((int)(rgb.Red*255), (int)(rgb.Green*255), (int)(rgb.Blue*255)));
}

CString AcadColorText(int colorvalue, BOOL BYBLOCK)
{
	CString text;

	switch (colorvalue) {
	case 0 : //Black or ByBlock
		if (BYBLOCK) text.Format(_T("ByBlock"));  
		else text.Format(_T("검정색")); 
		break;
	case 1 : //Red
		text.Format(_T("빨간색"));//Format("RED"); 
		break;
	case 2 : //Yellow
		text.Format(_T("노란색"));//Format("YELLOW"); 
		break;
	case 3 : //Green
		text.Format(_T("초록색"));//Format("GREEN"); 
		break;
	case 4 : //Cyan
		text.Format(_T("하늘색"));//Format("CYAN"); 
		break;
	case 5 : //Blue
		text.Format(_T("파란색"));//Format("BLUE"); 
		break;
	case 6 : //Magenta
		text.Format(_T("선홍색"));//Format("MAGENTA"); 
		break;
	case 7 : //White
		text.Format(_T("흰색"));//Format("WHITE"); 
		break;
	case 256 : text.Format(_T("ByLayer")); break; 
	default : text.Format(_T("%d"), colorvalue); break; 
	}
	return text;
}


COLORREF CompleRgb(COLORREF color)
{	
	DWORD r = GetRValue(color), g = GetGValue(color), b = GetBValue(color);

	r = 255-r;
	g = 255-g;
	b = 255-b;

	//if(color < 0x808080)
	//	return 0xFFFFFF;

	//return ~(color&0x00FFFFFF);
	return (color == 0x808080) ? RGB(255,255,255) : RGB(r,g,b);
}