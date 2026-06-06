#ifndef __RG_APPLICATION_H__
#define __RG_APPLICATION_H__

CString				rg_getCurDwgFile();
CString				rg_getCurDwgName();
CString				rg_getProductName();
void				rg_acadInvalidate();
void				rg_SetCommandString(LPCTSTR lpCommand, BOOL bRedraw);

AcDb::LineWeight	rg_GetLineWiehgt(CString str);
CString				rg_GetLineWiehgt(AcDb::LineWeight acLW);
void				rg_GetRGB(int color, int& R, int& G, int& B);
COLORREF			rg_GetRGB(int color);
int					rg_GetAcadColor(short defcolor, short bylayColor);

void				rg_Agp2Ap(AcGePoint3d pt, ads_point& adsPt);
void				rg_Ap2Agp(ads_point adsPt, AcGePoint3d& pt);

void                rg_SetZoomView(ads_point pt, double width, double height);

#endif
