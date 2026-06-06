#ifndef _TABLE_FUNC_H_
#define _TABLE_FUNC_H_

#include "afxtempl.h"
#include "aced.h"

//-- by iknow... 2007.5.2 --// CpMacro.h 사용..
//#define	PI	3.14159265358979323846
//#define	RTD(x)	(((x) * 180.0) / 3.14159265358979323846)
//#define	DTR(x)	(3.14159265358979323846 * ((x) / 180.0))

#define	CP_TABLE_APPID	_T("CP_TABLE_DATA") 

#define	kDxfXdCpTable	1042 // 이 숫자값이 무진장 중요하다...

struct ladoCell {
	CString strData;
	struct resbuf* pRbXData;

	AcDbObjectId idStyle;
	double dHeight;
	int nHAlign; // 0 : left, 1 : center, 2 : right
	int nVAlign; // 0 : base, 1 : bottom, 2 : vertmid, 3 : top
	CString strLayer;
	int nColor;
};

typedef CTypedPtrArray<CPtrArray, ladoCell*> ladoRecord;

typedef CTypedPtrArray<CPtrArray, ladoRecord*> ladoTable;

BOOL DrawTable(ladoTable& table
			   , double dHMargin, double dVMargin
			   , int nDLineIndex = 0
			   , const TCHAR* lpszLayer = NULL // for table line 
			   , int nColor = -1 // for table line
			   , const TCHAR* lpszLType = NULL // for table line 
			   );

BOOL ExtractTable(const AcDbObjectIdArray& idArr, ladoTable& table);

#endif // _TABLE_FUNC_H_