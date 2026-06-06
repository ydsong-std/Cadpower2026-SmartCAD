#include "stdafx.h"
#include "LeaderFunc.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


int split(const CString str, const CString delim, CStringArray &strarray)
{	
	CString result;
	int startpos=0;
	int endpos;
	while ((endpos = str.Find(delim,startpos)) != -1){
		result = str.Mid(startpos,endpos-startpos);
		strarray.Add(result);
		startpos = endpos+delim.GetLength();
	};
	result = str.Mid(startpos,str.GetLength()-startpos);
	strarray.Add(result);
	return strarray.GetSize();
}

Adesk::Boolean intersPt(const AcGePoint3d spt1, const AcGePoint3d ept1,
						const AcGePoint3d spt2, const AcGePoint3d ept2,
						AcGePoint3d& ipt) 
{
	AcGeLine3d line1, line2;
	line1.set(spt1, ept1);
	line2.set(spt2, ept2);
	return line1.intersectWith(line2, ipt);
}


// 점1 점2 ... 주어진 점이 점1.2선상 1방향 밖에 있는지.
bool externPt1(const AcGePoint3d pt1, const AcGePoint3d pt2,
							   const AcGePoint3d pt3)
{
	AcGeVector3d Vec1 = AcGeVector3d(pt3 - pt1);
	AcGeVector3d Vec2 = AcGeVector3d(pt3 - pt2);
	if (Vec1.length() < Vec2.length() && Vec1.normalize() == Vec2.normalize())
		return true;
	return false;
}


Acad::ErrorStatus symbolIdToName(const AcDbObjectId& symbolId, CString& name)
{
    AcDbSymbolTableRecord* tblRec;
    Acad::ErrorStatus es;
    es = acdbOpenObject(tblRec, symbolId, AcDb::kForRead);
    if (es == Acad::eOk) {
        const TCHAR* locName; 
        tblRec->getName(locName);
        name = locName;
        tblRec->close();
    }
    else
        es = Acad::eInvalidInput;
    return es;
}

