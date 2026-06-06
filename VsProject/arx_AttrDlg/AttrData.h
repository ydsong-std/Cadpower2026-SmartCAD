#ifndef _ATTR_DATA_H_
#define _ATTR_DATA_H_

typedef struct tagAttrData {
	TCHAR pszValue[256];   
	AcDbObjectId idTextStyle;
	double dTextSize;
	AcDbObjectId idLayer;
	int nColor;
} ATTRDATA;

typedef CTypedPtrMap<CMapStringToPtr, CString, ATTRDATA*> CMapStringToAttrData;

#endif // _ATTR_DATA_H_