#pragma once

#include "ToolsMan.h"

class ToolsDraw
{
public:
	CloudeData* m_pCLD;
	StpData* m_pSD;
	UpdData* m_pUD;

public:
	ToolsDraw(void);
	
	void DrawCloudeMain();
	void DrawRectangCloude(AcGePoint3d pt1, AcGePoint3d pt2);
	void DrawCircleCloude(AcGePoint3d pt1, AcGePoint3d pt2);
	void DrawCloudeNumber();
	void DrawCloudeHold();
	
	void MultiDistance();

	void ChangeSpToPMain();
	BOOL ChangeSpToP(AcDbSpline* pSpline, AcGePoint3dArray& ptr, double DetVal);
	BOOL ChangeSpToP(AcDbSpline* pSpline, double DistGap, double DetVal);
	BOOL reflexiveSpToP(AcDbSpline* pSpline, double Sdist, double Edist, double DetVal,
		AcGePoint3dArray& ptr, RgDoubleArray& bulgeArr);

	void	DrawUnitPlanDraw();
	void	DrawTempAreaSchedule(AcGePoint3d pt, RgStringArray& AreaList);
	void	DrawAreaSchedule(AcGePoint3d pt, RgStringArray& AreaList);
	void	DrawTempRoomName(AcGePoint3d pt);
	void	DrawRoomName(AcGePoint3d pt, double area);

	void    NomalizeVertex();
	void    ReCalcVertex(AcDbPolyline* pOutPLine, AcDbPolyline* pInPLine, 
					AcGePoint3dArray* RetOutArr, AcGePoint3dArray* RetInArr);

};
