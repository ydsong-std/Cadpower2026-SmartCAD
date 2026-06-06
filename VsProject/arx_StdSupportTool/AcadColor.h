#ifndef __ACADCOLOR_H_2000
#define __ACADCOLOR_H_2000

#pragma once

int RgbAcad(COLORREF color);
COLORREF AcadRgb(int hsv);

COLORREF CompleRgb(COLORREF color);

CString AcadColorText(int colorvalue, BOOL BYBLOCK);

#endif