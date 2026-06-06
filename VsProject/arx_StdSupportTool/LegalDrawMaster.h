#pragma once

class CLegalDrawMaster
{
public:
	CLegalDrawMaster();
	~CLegalDrawMaster();

	bool ExecuteClosed(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr);
	bool ExecuteOpened(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr);
	bool ExecuteLandscapeArea(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr, CString& levelCode);
	bool ExecuteFloorArea(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr, CLegalityAreaOption& AO);
	bool IsClosed(AcGePoint3dArray& ptr);
	void MakeZeroZAxis(AcGePoint3dArray& ptr);
	void TaskForce(AcDbObjectId objID1,AcDbObjectId objID2, CString layerName, int layerColor);

private:
	bool ExecuteByPoint(AcGePoint3dArray& ptr);
	bool ExecuteBy2Point(AcGePoint3dArray& ptr);
	bool ExecuteBy3Point(AcGePoint3dArray& ptr);
	bool ExecuteByPolygon(AcGePoint3dArray& ptr);
	bool ExecuteBySelect(AcDbObjectIdArray& objIDArr);
	void TF_NormalProcess(AcGeLineSeg3d& line, AcDbPolyline* pLine, AcGePoint3dArray& ptr, double& minLength);
	void TF_ArcCenterProcess(AcGeCircArc3d& arc, AcDbPolyline* pLine, AcGePoint3dArray& ptr, double& minLength);
};
