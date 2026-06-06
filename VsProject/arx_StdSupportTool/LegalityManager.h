#pragma once
#include "LegalityData.h"

class CLegalityManager
{
public:
	CLegalityManager();
	CLegalityManager(CStdSheetData* pOption);
	~CLegalityManager();

	void           CreateSheet();
	void           ModifySheet(AcDbObjectId sheetID);
	// 표준도면 레이어 작도
	void           DrawLandBorder();
	void           DrawRealLandBorder();
	void           DrawExceptedArea();
	void           DrawRoad();
	void           DrawCenterRoad();
	void           DrawArch();
	void           DrawCenterOutline();
	void           DrawOutline();
	void           DrawPublicArea();
	void           DrawDistToArch();
	void           DrawDistToLandBorder();
	void           DrawLandscapeArea();
	void           DrawFloorArea();

	// 도면요소 확인
	void           CheckLandBorder();
	void           CheckRealLandArea();
	void           CheckExceptedArea();
	void           CheckRoad();
	void           CheckCenterRoad();
	void           CheckArch();
	void           CheckCenterOutline();
	void           CheckOutline();
	void           CheckPublicArea();
	void           CheckDistToArch();
	void           CheckDistToLandBorder();
	void           CheckLandscape();
	void           CheckFloorArea();

	bool           RemoveAtt();

private:
	bool           LayerExist(CString sLayerName);
	void           Draw(bool bClosed, CString layerName, int nLayerColor);
	void           Check(CString layerName,CString strMsg);
	void           AttributesSetter(AcDbObjectId sheetID);
	void           TurnOffObjects(CString excepting);
	void           RestoreObjects();

	CString        m_strMessageCheck;
	CString        m_strMessageNone;
	CStdSheetData* m_pOption;
};
