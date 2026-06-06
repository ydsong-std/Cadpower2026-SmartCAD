#include "stdafx.h"
#include "LegalityManager.h"
#include "LayerDisabler.h"
#include "LegalDrawMaster.h"

CLegalityManager::CLegalityManager() : m_pOption(NULL)
{
	m_strMessageCheck = _T("\n>> 확인을 종료하시려면 Enter키나 ESC키를 눌러주세요...");
	m_strMessageNone = _T("\n>> %s 으로 작성된 레이어가 없습니다.");
}

CLegalityManager::CLegalityManager(CStdSheetData* pOption)
{
	m_pOption = pOption;
}

CLegalityManager::~CLegalityManager()
{

}

void CLegalityManager::CreateSheet()
{
	double  dScale       = m_pOption->m_dScale;
	CString strFullPath  = _T("");
	CString strBlkName   = _T("");
	CString strPaperSize = _T("");
	CString strSheetDir  = _T("");
	CString strExtraCode = _T("EAIS");

	if( m_pOption->m_iPaper == 0 )      strPaperSize = _T("A0");
	else if( m_pOption->m_iPaper == 1 ) strPaperSize = _T("A1");
	else if( m_pOption->m_iPaper == 2 ) strPaperSize = _T("A2");
	else if( m_pOption->m_iPaper == 3 ) strPaperSize = _T("A3");
	else return;
	
	if( m_pOption->m_sheetDir == 0 ) 
		strSheetDir = _T("V");
	else
		strSheetDir = _T("H");
	// 시트 도면 패스 얻음
	strBlkName.Format(_T("CXBLK%s-%s-%s"),strPaperSize,strSheetDir,strExtraCode);
	strFullPath.Format(_T("%s\\LibNew\\C기호-9도면 및 조명기호\\도면폼\\%s.dwg"),acpxLocation(0),strBlkName);

	AcDbObjectId objectID = rg_MakeBlock(strFullPath,strBlkName,AcGePoint3d(0,0,0),0.0,dScale,dScale,CLegalLayerName::SheetName());
	AcDbObject* pObjSheet = rg_OpenObject(objectID, false);

	if(pObjSheet)
	{
		AcDbExtents ext;
		AcDbBlockReference* pSheetBR = (AcDbBlockReference*)pObjSheet;
		
		if(Acad::eOk == pSheetBR->getGeomExtents(ext))
		{
			AcGePoint3d ptMin, ptMax, ptCen;
			ptMin = ext.minPoint();
			ptMax = ext.maxPoint();
			ptCen = rg_dividePoint(ptMin, ptMax);

			ads_point adsPT = {ptCen.x, ptCen.y, ptCen.z};

			rg_SetZoomView(adsPT, fabs(ptMax.x-ptMin.x), fabs(ptMax.y-ptMin.y));
		}

		pObjSheet->close();
	}

	if(objectID==NULL || !objectID.isValid()) return;
	AttributesSetter(objectID);
}

void CLegalityManager::ModifySheet(AcDbObjectId sheetID)
{
	if(sheetID == NULL) return;
	AttributesSetter(sheetID);
}

void CLegalityManager::AttributesSetter(AcDbObjectId sheetID)
{
	RgBlockAttr blkAttr(sheetID, true);

	blkAttr.SetData(_T("212"), m_pOption->m_prjName);    // 프로젝트 명
	blkAttr.SetData(_T("211"), m_pOption->m_prjCode);	 // 프로젝트 코드
	blkAttr.SetData(_T("215"), m_pOption->m_subject);	 // 전문분야
	blkAttr.SetData(_T("214"), m_pOption->m_phase);		 // 설계단계
	blkAttr.SetData(_T("201"), m_pOption->m_client);	 // 건축주
	blkAttr.SetData(_T("202"), m_pOption->m_office);	 // 설계사무소
	blkAttr.SetData(_T("309"), m_pOption->m_appClient);	 // 건축주 승인
	blkAttr.SetData(_T("306"), m_pOption->m_approved);	 // 승인
	blkAttr.SetData(_T("302"), m_pOption->m_appDate);	 // 최종 승인 날짜
	blkAttr.SetData(_T("304"), m_pOption->m_chk1);		 // 검토-1
	blkAttr.SetData(_T("305"), m_pOption->m_chk2);		 // 검토-2
	blkAttr.SetData(_T("303"), m_pOption->m_drawn);		 // 작성
	blkAttr.SetData(_T("308"), m_pOption->m_consultant); // 협력업체
	blkAttr.SetData(_T("222"), m_pOption->m_dwgTitle);	 // 도면명
	blkAttr.SetData(_T("223"), m_pOption->m_scale);		 // 축척 (도면상 축척)
	blkAttr.SetData(_T("226"), m_pOption->m_sheetNum);	 // 편철번호
	blkAttr.SetData(_T("221"), m_pOption->m_dwgNum);	 // 도면번호
}

void CLegalityManager::DrawLandBorder()
{
	Draw(true, CLegalLayerName::LandBorderName(),2);
}

void CLegalityManager::DrawRealLandBorder()
{
	Draw(true, CLegalLayerName::RealLandAreaName(),5);
}

void CLegalityManager::DrawExceptedArea()
{
	Draw(false, CLegalLayerName::ExceptedAreaName(),6);
}

void CLegalityManager::DrawRoad()
{
	Draw(false, CLegalLayerName::RoadName(),3);
}

void CLegalityManager::DrawCenterRoad()
{
	Draw(false, CLegalLayerName::CenterRoadName(),1);
}

void CLegalityManager::DrawArch()
{
	Draw(false, CLegalLayerName::ArchName(),4);
}

void CLegalityManager::DrawCenterOutline()
{
	Draw(true, CLegalLayerName::CenterOutlineName(), 1);
}

void CLegalityManager::DrawOutline()
{
	Draw(false, CLegalLayerName::OutlineName(), 2);
}

void CLegalityManager::DrawPublicArea()
{
	Draw(true, CLegalLayerName::PublicAreaName(), 4);
}

void CLegalityManager::DrawDistToArch()
{
	bool bSelectionBreak = true;
	AcDbObjectId archObjID;
	// 건축선 선택
	while(bSelectionBreak)
	{
		archObjID = rg_getSelectEntity(_T("\n>> 건축선 객체를 선택하세요: "));
		if(!archObjID.isNull() && archObjID.isValid())
		{
			AcDbEntity* pEnt = rg_OpenEntity(archObjID,TRUE);

			if(pEnt->isKindOf(AcDbPolyline::desc()))
			{
				TCHAR* pLayerName = pEnt->layer();

				if(_tcsicmp(pLayerName,CLegalLayerName::ArchName()) == 0)
					bSelectionBreak = false;
				else
					ads_printf(_T("\n선택하신 객체는 건축선이 아닙니다."));

				acutDelString(pLayerName);
			}
			else
				ads_printf(_T("\n선택하신 객체는 건축선이 아닙니다."));

			pEnt->close();
		}
		else
			return;
	}
	bSelectionBreak = true;
	AcDbObjectId outObjID;
	while(bSelectionBreak)
	{
		outObjID = rg_getSelectEntity(_T("\n>> 건물 외곽선 객체를 선택하세요: "));
		if(!outObjID.isNull() && outObjID.isValid())
		{
			AcDbEntity* pEnt = rg_OpenEntity(outObjID, TRUE);

			if(pEnt->isKindOf(AcDbPolyline::desc()))
			{
				TCHAR* pLayerName = pEnt->layer();

				if(_tcsicmp(pLayerName, CLegalLayerName::OutlineName()) == 0)
					bSelectionBreak = false;
				else
					ads_printf(_T("\n선택하신 객체는 건축선이 아닙니다."));

				acutDelString(pLayerName);
			}
			else
				ads_printf(_T("\n선택하신 객체는 건축선이 아닙니다."));

			pEnt->close();
		}
		else
			return;
	}
	// TaskForce 팀은 전달된 두 라인의 아이디를 가지고 두 라인간에 서로 가장 가까운 포인트를
	// 폴리선으로 연결해주는 역할을 수행함
	CLegalDrawMaster DM;
	DM.TaskForce(archObjID,outObjID, CLegalLayerName::DistToArchName(), 6);
}

void CLegalityManager::DrawDistToLandBorder()
{
	bool bSelectionBreak = true;
	AcDbObjectId archObjID;
	// 건축선 선택
	while(bSelectionBreak)
	{
		archObjID = rg_getSelectEntity(_T("\n>> 건물 외곽선 객체를 선택하세요: "));

		if(!archObjID.isNull() && archObjID.isValid())
		{
			AcDbEntity* pEnt = rg_OpenEntity(archObjID,TRUE);

			if(pEnt->isKindOf(AcDbPolyline::desc()))
			{
				TCHAR* pLayerName = pEnt->layer();

				if(_tcsicmp(pLayerName,CLegalLayerName::OutlineName()) == 0)
					bSelectionBreak = false;
				else
					ads_printf(_T("\n선택하신 객체는 건물 외곽선이 아닙니다."));

				acutDelString(pLayerName);
			}
			else
				ads_printf(_T("\n선택하신 객체는 건물 외곽선이 아닙니다."));

			pEnt->close();
		}
		else
			return;
	}
	bSelectionBreak = true;
	AcDbObjectId landObjID;
	while(bSelectionBreak)
	{
		landObjID = rg_getSelectEntity(_T("\n>> 대지 경계선 객체를 선택하세요: "));
		if(!landObjID.isNull() && landObjID.isValid())
		{
			AcDbEntity* pEnt = rg_OpenEntity(landObjID, TRUE);

			if(pEnt->isKindOf(AcDbPolyline::desc()))
			{
				TCHAR* pLayerName = pEnt->layer();

				if(_tcsicmp(pLayerName, CLegalLayerName::LandBorderName()) == 0)
					bSelectionBreak = false;
				else
					ads_printf(_T("\n선택하신 객체는 대지 경계선이 아닙니다."));

				acutDelString(pLayerName);
			}
			else
				ads_printf(_T("\n선택하신 객체는 대지 경계선이 아닙니다."));

			pEnt->close();
		}
		else
			return;
	}
	CLegalDrawMaster DM;
	DM.TaskForce(archObjID,landObjID, CLegalLayerName::DistToLandBorderName(), 6);
}

void CLegalityManager::DrawLandscapeArea()
{
	CString           levelCode = _T("");
	CLegalDrawMaster  DM;
	AcDbObjectIdArray objIDArr;
	AcGePoint3dArray  ptr;

	if(DM.ExecuteLandscapeArea(ptr, objIDArr, levelCode))
	{
		if( objIDArr.isEmpty() )
		{
			AcDbObjectId objID = rg_MakePLine(ptr,true,0.00,CLegalLayerName::LandscapeAreaName());
			objIDArr.append(objID);
		}
		
		int idLen = objIDArr.length();

		for(int i=0; i < idLen; i++)
		{
			RgXdata xdata(objIDArr[i],_T("UAIS_INFO"),true);
			xdata.Clear();
			xdata.SetIntTagData(1010, levelCode);
		}
	}
}

void CLegalityManager::DrawFloorArea()
{
	CLegalityAreaOption AO;
	CLegalDrawMaster    DM;
	AcDbObjectIdArray   objIDArr;
	AcGePoint3dArray    ptr;
	
	if(DM.ExecuteFloorArea(ptr, objIDArr, AO))
	{
		if( objIDArr.isEmpty() )
		{
			AcDbObjectId objID = rg_MakePLine(ptr,true,0.00,CLegalLayerName::FloorName());
			objIDArr.append(objID);
		}

		int idLen = objIDArr.length();

		for(int i=0; i < idLen; i++)
		{
			RgXdata xdata(objIDArr[i],_T("UAIS_INFO"),true);
			xdata.Clear();
			xdata.SetIntTagData(1000, AO.m_buildStart);
			xdata.SetIntTagData(1001, AO.m_buildEnd);
			xdata.SetIntTagData(1002, AO.m_levelStartFloor);
			xdata.SetIntTagData(1003, AO.m_levelEndFloor);
			xdata.SetIntTagData(1004, AO.m_levelStartCode);
			xdata.SetIntTagData(1005, AO.m_levelEndCode);
			xdata.SetIntTagData(1006, AO.m_floorCode);
		}
	}
}

void CLegalityManager::Draw(bool bClosed, CString layerName, int nLayerColor)
{
	bool bRet = false;
	CLegalDrawMaster DM;
	AcGePoint3dArray ptr;
	AcDbObjectIdArray objIDArr;

	if(bClosed)
		bRet = DM.ExecuteClosed(ptr, objIDArr);
	else
		bRet = DM.ExecuteOpened(ptr,objIDArr);

	if(bRet)
	{
		rg_CreateLayer(layerName,nLayerColor);

		if( objIDArr.isEmpty() )
		{
			rg_MakePLine(ptr,bClosed,0.0,layerName);
		}
		else
		{
			int idLen = objIDArr.length();
			AcDbEntity* pEnt = NULL;

			for(int i=0; i < idLen; i++)
			{
				pEnt = (AcDbEntity*)rg_OpenObject(objIDArr[i],true);

				if(pEnt != NULL)
					pEnt->setLayer(layerName);

				pEnt->close();
				pEnt = NULL;
			}
		}
	}
}

void CLegalityManager::CheckLandBorder()
{
	CString layerName = CLegalLayerName::LandBorderName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckRealLandArea()
{
	CString layerName = CLegalLayerName::RealLandAreaName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckExceptedArea()
{
	CString layerName = CLegalLayerName::ExceptedAreaName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckRoad()
{
	CString layerName = CLegalLayerName::RoadName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckCenterRoad()
{
	CString layerName = CLegalLayerName::CenterRoadName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckArch()
{
	CString layerName = CLegalLayerName::ArchName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckCenterOutline()
{
	CString layerName = CLegalLayerName::CenterOutlineName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckOutline()
{
	CString layerName = CLegalLayerName::OutlineName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckPublicArea()
{
	CString layerName = CLegalLayerName::PublicAreaName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckDistToArch()
{
	CString layerName = CLegalLayerName::DistToArchName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckDistToLandBorder()
{
	CString layerName = CLegalLayerName::DistToLandBorderName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckLandscape()
{
	CString layerName = CLegalLayerName::LandscapeAreaName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::CheckFloorArea()
{
	CString layerName = CLegalLayerName::FloorName();
	Check(layerName, CLegalLayerName::GetStdLayerDesc(layerName));
}

void CLegalityManager::Check(CString layerName,CString strMsg)
{
	CString keyword = _T("");

	if(LayerExist(layerName))
	{
		CLayerDisabler CD;
		CD.SetGrayColorIndex(251);
		CD.AddExceptLayer(layerName);
		CD.DoApplyArchitectureColor();

		rg_getKeyWord(keyword, _T(""), m_strMessageCheck); // 키 입력 기다림
		
		CD.UnDoApplyArchitectureColor();
	}
	else
		ads_printf(m_strMessageNone, strMsg);
}

bool CLegalityManager::LayerExist(CString sLayerName)
{
	AcDbLayerTable* pLayerTable = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), true);

	if(pLayerTable == NULL)
		return false;
	
	bool bExist = pLayerTable->has(sLayerName);
	pLayerTable->close();

	return bExist;
}

//void CLegalityManager::TurnOffObjects(CString excepting)
//{
//	CLayerDisabler CD;
//	CD.SetGrayColorIndex(251);
//	CD.AddExceptLayer(excepting);
//	CD.DoApplyArchitectureColor();
//}
//
//void CLegalityManager::RestoreObjects()
//{
//	CLayerDisabler CD;
//	CD.UnDoApplyArchitectureColor();
//}

bool CLegalityManager::RemoveAtt()
{
    CString strMsg1 = _T("\n>> 적법성 객체 속성 제거");
	AcDbObjectIdArray idArr;

	BOOL bRet = rg_getEntList(idArr, PLW_TYPE);
	if(!bRet) return false;

	CString strKey = _T("");
	CString strMsg2 = _T("\n>> 0번 레이어로 변경됩니다. 계속 하시겠습니까?(Y/N)[Y]: ");
	bool bContinue = false;
	
	bRet = rg_getKeyWord(strKey,_T("Y N"),strMsg2);
	if(!bRet) return false;

	if(strKey.CompareNoCase(_T("Y")) == 0 || strKey.IsEmpty() )
		bContinue = true;
	else
		bContinue = false;

	if(  bContinue )
	{
		int idLen = idArr.length();
		AcDbEntity* pEnt = NULL;

		for(int i=0; i < idLen; i++)
		{
			pEnt = rg_OpenEntity(idArr[i],TRUE);
			if( pEnt != NULL )
			{
				pEnt->setLayer(_T("0"));

				RgXdata xdata(pEnt, _T("UAIS_INFO"), true);
				if(xdata.IsExistXdata()) xdata.Clear();
				xdata.Close();

				pEnt->close();
				pEnt = NULL;
			}
		}
	}
	else
		return false;

	return true;
}