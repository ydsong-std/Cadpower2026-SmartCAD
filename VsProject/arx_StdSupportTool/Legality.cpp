#include "stdafx.h"
#include "LegalSheetDlg.h"
#include "LegalityManager.h"
#include "LegalSheetProp.h"
#include "LegalSheetPage1.h"
#include "LegalSheetPage2.h"

CLegality::CLegality(void)
{

}

CLegality::~CLegality(void)
{

}

void CLegality::CreateSheet()
{
	CStdSheetData sData;
	sData.Load();

	CLegalSheetDlg dlg(&sData);

	if(dlg.DoModal() == IDOK)
	{
		CLegalSheetProp  SP(_T("시트 속성"));
		CLegalSheetPage1 page1(&sData);
		CLegalSheetPage2 page2(&sData);

		SP.AddPage(&page1);
		SP.AddPage(&page2);
		SP.SetWizardMode();

		if(SP.DoModal() == ID_WIZFINISH)
		{
			CLegalityManager DM(&sData);
			
			DM.CreateSheet();
			sData.Save();
		}
	}
}

void CLegality::ModifySheet()
{
	AcDbObjectId objID = rg_getSelectEntity(_T("\n>> 수정할 시트를 선택하세요"));

	if(objID == NULL) return;
	
	CStdSheetData    sData(objID);
	CLegalSheetProp  SP(_T("표제 수정"));
	CLegalSheetPage1 page1(&sData);
	CLegalSheetPage2 page2(&sData);

	SP.AddPage(&page1);
	SP.AddPage(&page2);
	SP.SetWizardMode();	

	if(SP.DoModal() == ID_WIZFINISH)
	{
		CLegalityManager LM(&sData);
		LM.ModifySheet(objID);
	}
}

bool CLegality::Draw(CString layerName)
{
	CLegalityManager LM;

	if(_tcsicmp(layerName, CLegalLayerName::LandBorderName()) == 0 ) // 대지경계선
	{
		LM.DrawLandBorder();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::RealLandAreaName()) == 0 ) // 실사용 대지면적
	{
		LM.DrawRealLandBorder();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::ExceptedAreaName()) == 0 ) // 제외면적선
	{
		LM.DrawExceptedArea();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::RoadName()) == 0 ) // 도로선
	{
		LM.DrawRoad();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::CenterRoadName()) == 0 ) // 도로 중심선
	{
		LM.DrawCenterRoad();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::ArchName()) == 0 ) // 건축선
	{
		LM.DrawArch();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::CenterOutlineName()) == 0 ) // 건물외곽 중심선
	{
		LM.DrawCenterOutline();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::OutlineName()) == 0 ) // 건물외곽선
	{
		LM.DrawOutline();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::PublicAreaName()) == 0 ) // 공개공지면적
	{
		LM.DrawPublicArea();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::DistToArchName()) == 0 ) // 건축선과의 이격거리
	{
		LM.DrawDistToArch();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::DistToLandBorderName()) == 0 ) // 인접 대지 경계선과 거리
	{
		LM.DrawDistToLandBorder();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::LandscapeAreaName()) == 0 ) // 조경면적
	{
		LM.DrawLandscapeArea();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::FloorName()) == 0 ) // 층별(바닥) 면적
	{
		LM.DrawFloorArea();
	}
	else
		return false;

	return true;
}

bool CLegality::Check(CString layerName)
{
	CLegalityManager LM;

	if(_tcsicmp(layerName, CLegalLayerName::LandBorderName()) == 0 ) // 대지경계선
	{
		LM.CheckLandBorder();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::RealLandAreaName()) == 0 ) // 실사용 대지면적
	{
		LM.CheckRealLandArea();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::ExceptedAreaName()) == 0 ) // 제외면적선
	{
		LM.CheckExceptedArea();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::RoadName()) == 0 ) // 도로선
	{
		LM.CheckRoad();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::CenterRoadName()) == 0 ) // 도로 중심선
	{
		LM.CheckCenterRoad();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::ArchName()) == 0 ) // 건축선
	{
		LM.CheckArch();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::CenterOutlineName()) == 0 ) // 건물외곽 중심선
	{
		LM.CheckCenterOutline();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::OutlineName()) == 0 ) // 건물외곽선
	{
		LM.CheckOutline();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::PublicAreaName()) == 0 ) // 공개공지면적
	{
		LM.CheckPublicArea();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::DistToArchName()) == 0 ) // 건축선과의 이격거리
	{
		LM.CheckDistToArch();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::DistToLandBorderName()) == 0 ) // 인접 대지 경계선과 거리
	{
		LM.CheckDistToLandBorder();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::LandscapeAreaName()) == 0 ) // 조경면적
	{
		LM.CheckLandscape();
	}
	else if(_tcsicmp(layerName, CLegalLayerName::FloorName()) == 0 ) // 층별(바닥) 면적
	{
		LM.CheckFloorArea();
	}
	else
		return false;

	return true;
}

bool CLegality::RemoveAttribute()
{
	CLegalityManager LM;
	return LM.RemoveAtt();
}