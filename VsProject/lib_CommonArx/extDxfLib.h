#ifndef _EXTDXFLIB_H
#define _EXTDXFLIB_H


#define BLACK     0
#define RED       1
#define YELLOW    2
#define GREEN     3
#define CYAN      4
#define BLUE      5
#define MAGENTA   6
#define WHITE     7
#define BYBLOCK 255
#define BYLAYER 256

#define	SAT		1.0

struct r_g_b {                        /* RGB colour description */
        ads_real red, green, blue;
};


struct resbuf *dxf(struct resbuf *rchain, int code);
struct resbuf *dxftail(struct resbuf *rb);
int	ads_isverticalfont (const TCHAR *fontname);
int IsHangul (const TCHAR *String);
void ads_textstyle (const TCHAR *stylename, const TCHAR *engfont, const TCHAR *hanfont,
                    ads_real templateheight, ads_real widthfactor);

int	rgbacad(ads_real r, ads_real g, ads_real b);
int	RgbAcad(COLORREF color);
void	acadrgb(int hsv, struct r_g_b *rgp);
COLORREF	AcadRgb(int hsv);

void col_numtostr(short ns_col, TCHAR* str);

//CString AcadColorText(int colorvalue, BOOL allow); // added by lado
void AcadColorText(int colorvalue, BOOL allow, TCHAR* str);

//-- by iknow... 2006.12.7 --// Ãß°¡..
int AcadColorNum(LPCTSTR lpszColor);


void perpendicular(ads_point pt1, ads_point& pt2, double angle, int mode);
double alpha90(ads_point pt1, ads_point pt2, ads_point pt3, int mode);

//Acad::ErrorStatus getLayerColor(CString layer, int& color); // pRecord->color().colorIndex()
Acad::ErrorStatus getLayerColor(LPCTSTR layer, int& color); // pRecord->color().colorIndex()

//COLORREF colorFromAcadString(CString layer, CString str);
COLORREF colorFromAcadString(LPCTSTR layer, LPCTSTR str);


inline CString AcadColorText(int colorvalue, BOOL allow)
{
	CString strRet;
	AcadColorText(colorvalue, allow, strRet.GetBuffer(32));
	strRet.ReleaseBuffer();
	return strRet;
}


#endif  
