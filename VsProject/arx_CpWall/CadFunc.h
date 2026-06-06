#ifndef __CADFUNC_H_2000
#define __CADFUNC_H_2000

Acad::ErrorStatus getLayerIdFromString(const TCHAR* pStr, AcDbObjectId& id); 
BOOL ptOnLine(AcGePoint3d pt, AcGePoint3d spt, AcGePoint3d ept);

#endif