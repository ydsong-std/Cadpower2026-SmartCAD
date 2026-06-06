//
// ObjectARX defined commands, created by  [2005-08-03], , 

#include "StdAfx.h"
#include "StdArx.h"

#include "LayerManDlg.h"
#include "LayerExchangeDlg.h"
#include "StandardInspectionDlg.h"
#include "LayerSelDlg.h"

#include "SignsMan.h"
#include "ToolsMan.h"
#include "WorkPaletteMan.h"

#include "InspectDlg.h"

//-----------------------------------------------------------------------------

void StdLayerManage()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	LayerManDlg dlg;

	if(dlg.DoModal() != IDOK)
		return;	
}

void StdLayerChange()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	LayerExchangeDlg dlg;

	if(dlg.DoModal() != IDOK)
		return;
}

void StdInspection()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	StandardInspectionDlg dlg;

	if(dlg.DoModal() != IDOK)
		return;
}

void StdLayerMake()
{
	CAcModuleResourceOverride resOverride;

	ads_printf(_T("\n>> 레이어 생성..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	LayerSelDlg dlg(0);
	if(dlg.DoModal() != IDOK)
		return;

	for(int in=0; in<dlg.m_SelLayerList.GetCount(); in++)
	{
		STDLAY* pLay = dlg.m_SelLayerList.GetData(in);
		if(pLay){
			if(rg_CreateLayer(pLay->sLayer, rg_atoi(pLay->sColor), pLay->sLinetype, rg_GetLineWiehgt(pLay->sLweight)))
				ads_printf(_T("\n 레이어 [%s]가 생성 성공."), pLay->sLayer);	
			else
				ads_printf(_T("\n 레이어 [%s]가 생성 실패."), pLay->sLayer);	
		}
	}

	WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
}

void StdLayerEntity()
{
	CAcModuleResourceOverride resOverride;

	ads_printf(_T("\n>> 객체 레이어 변경..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	//객체 선택
	ads_printf(_T("\n대상 객체를 선택하세요"));	
	AcDbObjectIdArray EntIdArr;
	rg_getEntList(EntIdArr, ENT_TYPE);
	if(EntIdArr.length() <= 0)
		return;

	int retVal = 0;
	CString sLayer = _T("");

	acedInitGet(RSG_OTHER, _T("D d "));
	AcDbObjectId baseEntId = rg_getSelectEntity(_T("\n>> 기준 객체 선택 또는 표준 레이어 대화상자[D] : "), &retVal);
	if(retVal==RTKWORD){
		TCHAR szKwd[10] = {0};			
		if (acedGetInput(szKwd)==RTNORM && (szKwd[0]==_T('D') || szKwd[0]==_T('d'))){
			LayerSelDlg dlg(1);
			if(dlg.DoModal() == IDOK){
				STDLAY* pLay = dlg.m_SelLayerList.GetData(0);
				if(pLay){
					rg_CreateLayer(pLay->sLayer, rg_atoi(pLay->sColor), pLay->sLinetype, rg_GetLineWiehgt(pLay->sLweight));
					sLayer = pLay->sLayer;
				}
			}						
		}
	}else if(baseEntId.isValid()){
		sLayer = rg_GetEntLayer(baseEntId);
	}else{
		return;	
	}

	AcDbObjectId layerId = rg_GetSymbolObjectId(_T("LAYER"), sLayer);
	if(!layerId.isValid()) return;

	for(int in=0; in<EntIdArr.length(); in++)
	{
		AcDbEntityPointer Ent(EntIdArr[in], AcDb::kForWrite);
		Ent->setLayer(layerId);
	}

	ads_printf(_T("\n>> %d개 객체 레이어가 %s로 설정되었습니다."), EntIdArr.length(), sLayer);

	WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
}

void StdLayerCurrent()
{
	CAcModuleResourceOverride resOverride;

	ads_printf(_T("\n>> 현재 레이어 변경..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	int retVal = 0;
	CString sLayer = _T("");

	acedInitGet(RSG_OTHER, _T("D d "));
	AcDbObjectId baseEntId = rg_getSelectEntity(_T("\n>> 기준 객체 선택 또는 표준 레이어 대화상자[D] : "), &retVal);
	if(retVal==RTKWORD){
		TCHAR szKwd[10] = {0};			
		if (acedGetInput(szKwd)==RTNORM && (szKwd[0]==_T('D') || szKwd[0]==_T('d'))){
			LayerSelDlg dlg(2);
			if(dlg.DoModal() == IDOK){
				STDLAY* pLay = dlg.m_SelLayerList.GetData(0);
				if(pLay){
					rg_CreateLayer(pLay->sLayer, rg_atoi(pLay->sColor), pLay->sLinetype, rg_GetLineWiehgt(pLay->sLweight));
					sLayer = pLay->sLayer;
				}
			}
		}
	}else if(baseEntId.isValid()){
		sLayer = rg_GetEntLayer(baseEntId);
	}else{
		return;
	}

	AcDbObjectId layerId = rg_GetSymbolObjectId(_T("LAYER"), sLayer);
	if(!layerId.isValid()) return;

	acdbCurDwg()->setClayer(layerId);

	ads_printf(_T("\n>> 현재 레이어가 %s로 설정되었습니다."), sLayer);

	WorkPaletteMan::ModifyLayerToLayerDlg(NULL);
}

void ComPaletteCur()
{
	CString msg = _T("\n현재 레이어를 지정할 객체를 선택 하세요. : ");	
	AcDbObjectId EntID = rg_getSelectEntity(msg);
	if(EntID.isNull())
		return;

	AcDbEntity *pEntity;
	Acad::ErrorStatus es = acdbOpenAcDbEntity(pEntity, EntID, AcDb::kForRead);
	if (es != Acad::eOk) return;

	TCHAR *layerName = pEntity->layer();	
	msg.Format(_T("\n현재 레이어를 [ %s ]로 하였습니다.\n"), layerName);	
	pEntity->close();
	
	rg_SetCLayer(layerName);

	ads_printf(msg);
	
	free(layerName);
}

void ComPaletteOff()
{
	ads_printf(_T("\n>> 레이어 Off를 지정할 객체를 선택 하세요."));	
	AcDbObjectIdArray EntArr;
	rg_getEntList(EntArr, ENT_TYPE);
	if(EntArr.length() < 1)
		return;

	CString msg="";
	RgStringArray appLayerList;
	for(int in1=0; in1<EntArr.length(); in1++)
	{
		AcDbEntity *pEntity;
		Acad::ErrorStatus es = acdbOpenAcDbEntity(pEntity, EntArr[in1], AcDb::kForRead);
		if (es != Acad::eOk) return;

		TCHAR *layerName = pEntity->layer();	
		pEntity->close();
		
		if(appLayerList.Contains(layerName)){
			free(layerName);
			continue;
		}

		if(rg_GetSymbolTableRecordName(acdbCurDwg()->clayer()) == layerName)
		{
			if(IDYES != rg__MessageBox(NULL, _T("현재 도면층 끄기"), _T("현재 도면층입니다 끄려고합니다. 계속하시겠습니까?"), MB_ICONEXCLAMATION|MB_YESNO))
			{
				free(layerName);
				break;
			}
		}

		rg_SetLayerOff(layerName, true);
		appLayerList.Append(layerName);

		CString str;
		str.Format(_T("\n선택한 레이어 [ %s ]를 Off 하였습니다.\n"), layerName);	
		msg += str;

		free(layerName);
	}

	ads_printf(msg);
}

void ComPaletteFreez()
{
	ads_printf(_T("\n>> 레이어 Freeze를 지정할 객체를 선택 하세요."));	
	AcDbObjectIdArray EntArr;
	rg_getEntList(EntArr, ENT_TYPE);
	if(EntArr.length() < 1)
		return;

	CString msg="";
	RgStringArray appLayerList;
	for(int in1=0; in1<EntArr.length(); in1++)
	{
		AcDbEntity *pEntity;
		Acad::ErrorStatus es = acdbOpenAcDbEntity(pEntity, EntArr[in1], AcDb::kForRead);
		if (es != Acad::eOk) return;

		TCHAR *layerName = pEntity->layer();	
		pEntity->close();
		
		if(appLayerList.Contains(layerName)){
			free(layerName);
			continue;
		}

		if(rg_GetSymbolTableRecordName(acdbCurDwg()->clayer()) == layerName)
		{
			rg_MessageBox(NULL, _T("현재 도면층 Freeze"), _T("현재 도면층은 Freeze 할 수 없습니다."));
			free(layerName);
			break;
		}

		rg_SetLayerFreez(layerName, true);
		appLayerList.Append(layerName);

		CString str;
		str.Format(_T("\n선택한 레이어 [ %s ]를 Freeze 하였습니다.\n"), layerName);	
		msg += str;

		free(layerName);
	}

	ads_printf(msg);
}

void ComPaletteLock()
{
	ads_printf(_T("\n>> 레이어 Lock을 지정할 객체를 선택 하세요."));
	AcDbObjectIdArray EntArr;
	rg_getEntList(EntArr, ENT_TYPE);
	if(EntArr.length() < 1)
		return;

	CString msg="";
	RgStringArray appLayerList;
	for(int in1=0; in1<EntArr.length(); in1++)
	{
		AcDbEntity *pEntity;
		Acad::ErrorStatus es = acdbOpenAcDbEntity(pEntity, EntArr[in1], AcDb::kForRead);
		if (es != Acad::eOk) return;

		TCHAR *layerName = pEntity->layer();	
		pEntity->close();
		
		if(appLayerList.Contains(layerName)){
			free(layerName);
			continue;
		}

		rg_SetLayerLock(layerName, true);
		appLayerList.Append(layerName);

		CString str;
		str.Format(_T("\n선택한 레이어 [ %s ]를 Lock 하였습니다.\n"), layerName);	
		msg += str;

		free(layerName);
	}

	resbuf prelaylock, laylock;
	acedGetVar(_T("LAYLOCKFADECTL"), &prelaylock);
	laylock = prelaylock;
	laylock.resval.rint = 0;
	acedSetVar(_T("LAYLOCKFADECTL"), &laylock);
	acedSetVar(_T("LAYLOCKFADECTL"), &prelaylock);

	ads_printf(msg);
}

void SignNameDwg()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	SignMan SM;
	SM.DrawSignNameDwg();
}
	
void SignRoomName()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	SignMan SM;
	SM.DrawSignRoomName();
}
	
void SignSpread()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	SignMan SM;
	SM.DrawSignSpread();
}
	
void SignWindow()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	SignMan SM;
	SM.DrawSignWindow();
}

void DrawCloudeBox()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	


	ToolsMan TM;
	TM.DrawCloude();
}

void ChangeFromSpLineToPLine()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	ToolsMan TM;
	TM.ChangeSplineToPline();
}

void MultipleDistance()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	ToolsMan TM;
	TM.MultiDist();
}


void InversSelection()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	ToolsMan TM;
	TM.InversSelection();	
}

void WorkHistoryPalette()
{
	CAcModuleResourceOverride resOverride;
	
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	
	
	WorkPaletteMan::Show(0);
}

void SelectToolPalette()
{
	CAcModuleResourceOverride resOverride;
	
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	
	
	WorkPaletteMan::Show(1);
}

void LayerMgrPalette()
{
	CAcModuleResourceOverride resOverride;
	
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	
	
	WorkPaletteMan::Show(2);
}

void WorkPaletteMgr()
{
	CAcModuleResourceOverride resOverride;
	
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	
	
	WorkPaletteMan::Show();
}

void UnitPlanDraw()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	ToolsMan TM;
	TM.DrawUnitPlanDraw();
}

void test()
{
	CAcModuleResourceOverride resOverride;

	rg_LoadLineType(_T("PHANTOM"));
}

void CreateStdSheet()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.CreateSheet();
}

void ModifyStdSheet()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.ModifySheet();
}

void DrawLandBorder()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::LandBorderName());
}

void DrawRealLandBorder()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::RealLandAreaName());
}

void DrawExceptedArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::ExceptedAreaName());
}

void DrawRoad()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::RoadName());
}

void DrawCenterRoad()
{
	CLegality LE;
	LE.Draw(CLegalLayerName::CenterRoadName());
}

void DrawArch()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::ArchName());
}

void DrawCenterOutline()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::CenterOutlineName());
}

void DrawOutline()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::OutlineName());
}

void DrawPublicArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::PublicAreaName());
}

void DrawDistToArch()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::DistToArchName());
}

void DrawDistToLandBorder()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::DistToLandBorderName());
}

void DrawLandscapeArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::LandscapeAreaName());
}

void DrawFloorArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	CLegality LE;
	LE.Draw(CLegalLayerName::FloorName());
}

void CheckLandBorder()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::LandBorderName());

	rg_LockDisable();
}

void CheckRealLandArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::RealLandAreaName());

	rg_LockDisable();
}

void CheckExceptedArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::ExceptedAreaName());

	rg_LockDisable();
}

void CheckRoad()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::RoadName());

	rg_LockDisable();
}

void CheckCenterRoad()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::CenterRoadName());

	rg_LockDisable();
}

void CheckArch()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::ArchName());

	rg_LockDisable();
}

void CheckCenterOutline()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::CenterOutlineName());

	rg_LockDisable();
}

void CheckOutline()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::OutlineName());

	rg_LockDisable();
}

void CheckPublicArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::PublicAreaName());

	rg_LockDisable();
}

void CheckDistToArch()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::DistToArchName());

	rg_LockDisable();
}

void CheckDistToLandBorder()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::DistToLandBorderName());

	rg_LockDisable();
}

void CheckLandscape()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::LandscapeAreaName());

	rg_LockDisable();
}

void CheckFloorArea()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.Check(CLegalLayerName::FloorName());

	rg_LockDisable();
}

void RemoveAttribute()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CLegality LE;
	LE.RemoveAttribute();

	rg_LockDisable();
}

void InspectLegalDWG()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	rg_LockEnable();

	CInspectDlg INS;
	INS.DoModal();
	
	rg_LockDisable();
}

void StdLegalityPalette()
{
	CAcModuleResourceOverride resOverride;

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	WorkPaletteMan::Show(3);
}