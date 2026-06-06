#ifndef _ACADCOLORTEXTMAKE_H_9902
#define _ACADCOLORTEXTMAKE_H_9902

CString acadColorTextMake(int colorvalue, BOOL allow);
COLORREF colorFromAcadString(CString layer, CString str);
COLORREF AcadRgb(int hsv);
int RgbAcad(COLORREF color);
Acad::ErrorStatus getLayerColor(CString layer, int& color);

#endif