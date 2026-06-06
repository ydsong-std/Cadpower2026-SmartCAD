// InsBaseRotateScale.h: interface for the InsertionBaseScale class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INSBASEROTATESCALE_H__69EED89D_EBA1_4A02_BB2B_3D8CB8F8CBE9__INCLUDED_)
#define AFX_INSBASEROTATESCALE_H__69EED89D_EBA1_4A02_BB2B_3D8CB8F8CBE9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



extern "C" void BaseScale();
extern "C" void BaseRotate();


class InsBaseRotateScale  
{
public:
	InsBaseRotateScale();
	virtual ~InsBaseRotateScale();

	BOOL InitCheck();
	void BaseScale();
	void BaseRotate();
	Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray);

	void getPoint(AcDbEntity* pEnt, AcGePoint3d& ipt);
	void getPoint(AcDbLine* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbPolyline* pObj, AcGePoint3d& ipt);
	void getPoint(AcDb2dPolyline* pObj, AcGePoint3d& ipt);
	void getPoint(AcDb3dPolyline* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbSpline* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbArc* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbCircle* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbEllipse* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbHatch* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbPoint* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbBlockReference* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbRasterImage* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbText* pObj, AcGePoint3d& ipt);
	void getPoint(AcDbMText* pObj, AcGePoint3d& ipt);
};

#endif // !defined(AFX_INSBASEROTATESCALE_H__69EED89D_EBA1_4A02_BB2B_3D8CB8F8CBE9__INCLUDED_)
