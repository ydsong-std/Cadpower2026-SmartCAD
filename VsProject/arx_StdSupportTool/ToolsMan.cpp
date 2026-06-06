#include "StdAfx.h"
#include "ToolsMan.h"
#include "ToolsDraw.h"
#include "CloudeDlg.h"
#include "AreaScheduleKindRoomDlg.h"

ToolsMan::ToolsMan()
{

}

ToolsMan::~ToolsMan()
{

}

void ToolsMan::DrawCloude()
{
	CloudeData cData;
	cData.Load();

	CloudeDlg dlg(&cData);

	if(dlg.DoModal() == IDOK)
	{
		ToolsDraw sDraw;

		sDraw.m_pCLD = &cData;
		sDraw.DrawCloudeMain();

		cData.Save();
	}
}

void ToolsMan::ChangeSplineToPline()
{
	StpData sData;
	sData.Load();

	ToolsDraw sDraw;
	sDraw.m_pSD = &sData;

	sDraw.ChangeSpToPMain();

	sData.Save();
}

void ToolsMan::MultiDist()
{
	ToolsDraw sDraw;

	sDraw.MultiDistance();
}

void ToolsMan::InversSelection()
{
	ads_printf(_T("\n>> 객체 선택 반전..."));
	
	Acad::ErrorStatus es;
	AcDbObjectIdArray EntIdArr;
	
	 rg_getCSSEntity(EntIdArr, ENT_TYPE);
	if(EntIdArr.length() <= 0){
		ads_printf(_T("\n선택된 객체가 없습니다."));
		return;
	}

    AcDbBlockTable*        pBlockTable;
    AcDbBlockTableRecord*  pSpaceRecord;
    AcDbBlockTableRecordIterator* pIter;
	if ((es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead)) != Acad::eOk) 
	    return;
    if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, pSpaceRecord, AcDb::kForWrite)) != Acad::eOk) 
		return;
    if ((es = pBlockTable->close()) != Acad::eOk) 
		return;
	if ((es = pSpaceRecord->newIterator(pIter)) != Acad::eOk) {
		pSpaceRecord->close();
		return;
	}

	Adesk::Int32 newsslen=0;
	ads_name newSS;
	newSS[0] = newSS[1] = 0L;
	acedSSAdd(NULL, NULL, newSS);

	AcDbObjectId objID;
	for (; !pIter->done(); pIter->step()){
		if((es = pIter->getEntityId(objID)) != Acad::eOk)
			continue;
		
		bool bSel = false;
		for(int in=0; in<EntIdArr.length(); in++){
			if(objID == EntIdArr[in]){
				bSel = true; break;
			}
		}

		if(!bSel){
			ads_name entName;
			entName[0] = entName[1] = 0L;
			if(acdbGetAdsName(entName, objID) == Acad::eOk)
			acedSSAdd(entName, newSS, newSS);
		}
	}

	delete pIter;
	pSpaceRecord->close(); 

	acedSSSetFirst( newSS, NULL );
	
	if(acedSSLength(newSS,&newsslen) != RTNORM) 
		return;

	ads_printf(_T("\n %ld 개의 객체가 선택되었습니다."), newsslen);

	acedSSFree(newSS);	
}

void ToolsMan::DrawUnitPlanDraw()
{	
	UpdData uData;
	uData.Load();

	AreaScheduleKindRoomDlg dlg(&uData);
	int dRet = dlg.DoModal();
	
	while(dRet==100)
	{
		double area = Get_Area();
		
		if(area > 0){
			uData.m_AS_Area1 = area / 1000000.0 ;
			uData.m_AS_Area2 = uData.m_AS_Area1 / 3.3058;
		}
		dRet = dlg.DoModal();
	}
	
	if(dRet != IDOK) return;

	uData.Save();

	ToolsDraw uDraw;
	uDraw.m_pUD = &uData;
	
	uDraw.DrawUnitPlanDraw();
}

double ToolsMan::Get_Area()
{
      AcGePoint3d pt1,pt2;
	  int i, rc;
	  double dArea=0.0;

	  TCHAR kw[20];
	  acedInitGet(0,_T("Point Boundary"));
	  rc = acedGetKword(_T("\n좌표 입력(P)/<경계선 추출(B)>: "),kw);
	  if(rc == RTNONE){
		  _tcscpy(kw,_T("Boundary"));
		  rc = RTNORM;
	  }
	  if(rc != RTNORM) return -1;

	  if(_tcsicmp(kw,_T("Point")) == 0)
	  {     
		  rg_VarSetShort(_T("BLIPMODE"), 1);
		  rg_VarSetShort(_T("OSMODE"),33);
		
		  AcGePoint3dArray ptr;
				
		  if (-1 != rg_getPoint(pt1,_T("\n시작점: "))) 
			  return -1;
		  ptr.append(pt1);

		  while(-1 == rg_getPoint(pt2,_T("\n다음점: "))){
			  ptr.append(pt2);
		  }

		  rg_VarSetShort(_T("OSMODE"),0);
		  ads_command(RTSTR, _T("area"),RTNONE);
		  for(i=0;i<ptr.length();i++)
		  {
			  ads_point tpt;
			  rg_Agp2Ap(ptr[i], tpt);
			  ads_command (RTPOINT, tpt, RTNONE);
		  }
	
		  ads_command(RTSTR, _T(""),RTNONE);
	  }
	  else if(_tcsicmp(kw,_T("Boundary")) == 0)
	  {
		  if (-1 != rg_getPoint(pt1,_T("\n내부점 입력: ")))
			  return -1;

		  ads_point tpt;
		  rg_Agp2Ap(pt1, tpt);
		  ads_command(RTSTR,_T("-boundary"),RTPOINT,tpt,RTSTR,_T(""),0);
		  ads_command(RTSTR,_T("area"),RTSTR,_T("o"),RTSTR,_T("l"),0);
		  ads_command(RTSTR,_T("erase"),RTSTR,_T("l"),RTSTR,_T(""),0);
	  }

      rg_VarSetReal(_T("AREA"), dArea);

      return dArea;
}

void ToolsMan::NomalizeVertex()
{
	ToolsDraw sDraw;

	sDraw.NomalizeVertex();
}