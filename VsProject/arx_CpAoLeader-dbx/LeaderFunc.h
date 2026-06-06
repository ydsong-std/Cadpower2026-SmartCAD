#ifndef __LEADER_FUNC_H
#define	__LEADER_FUNC_H


		

int					split(const CString str, const CString delim, CStringArray &strarray);
Adesk::Boolean		intersPt(const AcGePoint3d spt1,
							 const AcGePoint3d ept1,
							 const AcGePoint3d spt2,
							 const AcGePoint3d ept2,
							 AcGePoint3d& ipt);

bool				externPt1(const AcGePoint3d pt1,
							  const AcGePoint3d pt2,
							  const AcGePoint3d pt3);	
Acad::ErrorStatus	ptOffset(const AcGePoint3d& opt,
							 const AcGeVector3d& off,
							 const int num,
							 AcGePoint3dArray& nArr);

Acad::ErrorStatus symbolIdToName(const AcDbObjectId& symbolId, CString& name);




#endif// __LEADER_FUNC_H