// pDbHeader.h: interface for the CpDbHeader class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PDBHEADER_H__2D79A374_8B7F_4437_8AC5_D21113FAECA1__INCLUDED_)
#define AFX_PDBHEADER_H__2D79A374_8B7F_4437_8AC5_D21113FAECA1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum CPDB_KIND
{
	DB_ENTITY = 1,
	DB_POINT = 2,
	DB_LINE = 3,
	DB_TEXT = 4,

	DB_BEAM = 99,
	DB_HBEAM = 100,
	DB_IBEAM = 101,
	DB_LHBEAM = 102
};

//typedef Point2d Point2d;
//#include "CpDbEntity.h"
//#include "CpGePoint2d.h"
//template CList<CpGePoint2d, CpGePoint2d&> CpGePoint2dList;
//template CList<int> CpGePoint2dList;
//template CArray<CpGePoint2d*> CpGePoint2dList;
class CpDbHeader  
{
public:
	CpDbHeader();
	virtual ~CpDbHeader();

};

#endif // !defined(AFX_PDBHEADER_H__2D79A374_8B7F_4437_8AC5_D21113FAECA1__INCLUDED_)
