// ElevationRemove.h: interface for the ElevationRemove class.
//
//////////////////////////////////////////////////////////////////////
#if !defined(AFX_ELEVATIONREMOVE_H__B9BF4D76_D56E_46A1_88B2_59B0CD117EB3__INCLUDED_)
#define AFX_ELEVATIONREMOVE_H__B9BF4D76_D56E_46A1_88B2_59B0CD117EB3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



extern "C" void ElevRemove();

class ElevationRemove  
{
public:
	void Run();

	ElevationRemove();
	virtual ~ElevationRemove();

	void elevRem(AcDbLine* pObj);
	void elevRem(AcDbPolyline* pObj);
	void elevRem(AcDb2dPolyline* pObj);
	void elevRem(AcDb3dPolyline* pObj);
	void elevRem(AcDbSpline* pObj);
	void elevRem(AcDbArc* pObj);
	void elevRem(AcDbCircle* pObj);
	void elevRem(AcDbEllipse* pObj);
	void elevRem(AcDbHatch* pObj);
	void elevRem(AcDbPoint* pObj);
	void elevRem(AcDbBlockReference* pObj);
	void elevRem(AcDbRasterImage* pObj);
	void elevRem(AcDbText* pObj);
	void elevRem(AcDbMText* pObj);

};

#endif // !defined(AFX_ELEVATIONREMOVE_H__B9BF4D76_D56E_46A1_88B2_59B0CD117EB3__INCLUDED_)
