#include "stdafx.h"
#include "CpDrawOrderDlg.h"
#include "CpDrawOrderManager.h"
#include <imgdef.h>
#include <imgent.h>
#include <dbmline.h>

void DraworderUtility();
void CpResetOrderByColor(CpDrawOrderDlg& dlg);
void CpResetOrderByLayer(CpDrawOrderDlg& dlg);
void CpResetOrderByType(CpDrawOrderDlg& dlg);
BOOL CpGetBaseEntity(AcDbObjectId& eid);
int GetLayerColor(AcDbObjectId layerId);
void CpGetObjectByColor(AcDbObjectIdArray& idArr,int nColor,AcDbObjectIdArray& tidArr);
void CpGetObjectByLayer(AcDbObjectIdArray& idArr,CString strLayer,AcDbObjectIdArray& tidArr);
void CpSetDrawOrder(AcDbObjectIdArray& idArr,AcDbObjectId bid,int nType);
BOOL CpGetEntityTypeText(AcDbEntity* pEnt,CString& strType);
void CpGetObjectByType(AcDbObjectIdArray& idArr,CString strType,AcDbObjectIdArray& tidArr);

void DraworderUtility()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	AcDbObjectIdArray idArr;
	if(!xacSelectEntList(_T("\n표시순서를 조정할 객체를 선택하세요:"),idArr)) return; 
		
	CpDrawOrderDlg dlg;
	
	dlg.SetObjectList(idArr);
	
	for(;;){

		CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
		if(dlg.DoModal()!=IDOK) return;

		if(dlg.GetMode()==1){
			AcDbObjectIdArray idArr1;

			if(xacSelectEntList(_T("\n표시순서를 조정할 객체를 선택하세요:"),idArr1)) 
			{
				dlg.AddObjectList(idArr1);
			}	
			continue;
		}
		break;
	}
	
	switch(dlg.GetType())
	{
	case 0:	// 색상순
		CpResetOrderByColor(dlg);
		break;
	case 1:	// 레이어순
		CpResetOrderByLayer(dlg);
		break;
	case 2: // 객체유형
		CpResetOrderByType(dlg);
		break;
	}

	ads_command(RTSTR,_T("REGEN"),RTNONE); 
}

BOOL CpGetBaseEntity(AcDbObjectId& eid)
{
	AcGePoint3d pt;	

	for(;;){
		short ret;
		if(xacSelectEntity(_T("\n참조객체 선택:"),eid,pt,ret)) break; 
		else{
			if(ret==RTCAN) return FALSE;
		}
	}
	
	return TRUE;
}


void CpResetOrderByColor(CpDrawOrderDlg& dlg)
{
	AcGeIntArray colorList;
	AcDbObjectId eid;
	AcDbObjectIdArray bidArr,idArr;
	int nOrderType = dlg.GetOrderType();

	if(nOrderType>1){
		if(!CpGetBaseEntity(eid)) return;;
	}	

	dlg.GetColorList(colorList);
	dlg.GetObjectList(bidArr);

	for(int i=0;i<colorList.length();i++)
	{
		int color;
		
		if(nOrderType==1)
			color = colorList[colorList.length()-i-1];
		else
			color=colorList[i];	

		CpGetObjectByColor(bidArr,color,idArr);	
		CpSetDrawOrder(idArr,eid,nOrderType);
	}
}

void CpSetDrawOrder(AcDbObjectIdArray& idArr,AcDbObjectId bid,int nType)
{	
	if(idArr.length()==0) return;
	
	CpDrawOrderManager dom;
	dom.Init();
	
	switch(nType)
	{
	case 0:  //0: 맨앞으로		
		dom.MoveToTop(idArr);
		break;
	case 1:  //1:맨뒤로
		dom.MoveToBottom(idArr);
		break;
	case 2:  //2:객체위로
		dom.MoveAbove(idArr,bid);
		break;
	case 3:	 //3:객체 아래로)
		dom.MoveBelow(idArr,bid);
		break;
	}
}

void CpGetObjectByColor(AcDbObjectIdArray& idArr,int nColor,AcDbObjectIdArray& tidArr)
{
	int color;

	for(int i=0;i<idArr.length();i++)
	{
		AcDbEntity *pEnt=NULL;
		acdbOpenObject(pEnt, idArr[i],AcDb::kForRead);

		if(pEnt==NULL) return;
	
		color = pEnt->colorIndex();
		if(color == 256){
			color = GetLayerColor(pEnt->layerId());
		}
		
		if(color == nColor) tidArr.append(idArr[i]);
		pEnt->close();		
	}
}

void CpGetObjectByLayer(AcDbObjectIdArray& idArr,CString strLayer,AcDbObjectIdArray& tidArr)
{
	for(int i=0;i<idArr.length();i++)
	{
		AcDbEntity *pEnt=NULL;
		acdbOpenObject(pEnt, idArr[i],AcDb::kForRead);

		if(pEnt==NULL) return;

		CString tempStr;
	
		tempStr = pEnt->layer(); // x64...
		if(strLayer.CompareNoCase(tempStr)==0)tidArr.append(idArr[i]);

		pEnt->close();		
	}
}


void CpGetObjectByType(AcDbObjectIdArray& idArr,CString strType,AcDbObjectIdArray& tidArr)
{
	for(int i=0;i<idArr.length();i++)
	{
		AcDbEntity *pEnt=NULL;
		acdbOpenObject(pEnt, idArr[i],AcDb::kForRead);

		if(pEnt==NULL) return;

		CString tempStr;
	
		CpGetEntityTypeText(pEnt,tempStr);
		
		if(strType.CompareNoCase(tempStr)==0)tidArr.append(idArr[i]);

		pEnt->close();		
	}
}

int GetLayerColor(AcDbObjectId layerId)
{
	int nColor;

	AcDbLayerTableRecord* pRecord=NULL;

	if(acdbOpenObject(pRecord, layerId, AcDb::kForRead)!= Acad::eOk) return Adesk::kFalse;
	
	nColor = pRecord->color().colorIndex();
	pRecord->close();

	return nColor;
}

void CpResetOrderByLayer(CpDrawOrderDlg& dlg)
{
	CStringList layerList;
	AcDbObjectId eid;
	AcDbObjectIdArray bidArr,idArr;
	int nOrderType = dlg.GetOrderType();

	if(nOrderType>1){
		if(!CpGetBaseEntity(eid)) return;;
	}	

	dlg.GetLayerList(layerList);
	dlg.GetObjectList(bidArr);
	
	for(int i=0;i<layerList.GetCount();i++)
	{
		CString strLayer;
		
		POSITION pos;
		
		if(nOrderType==1)
			pos = layerList.FindIndex(layerList.GetCount()-i-1);
		else
			pos = layerList.FindIndex(i);

		strLayer = layerList.GetAt(pos);
		CpGetObjectByLayer(bidArr,strLayer,idArr);
		CpSetDrawOrder(idArr,eid,nOrderType);
	
	}

}

void CpResetOrderByType(CpDrawOrderDlg& dlg)
{
	CStringList typeList;
	AcDbObjectId eid;
	AcDbObjectIdArray bidArr,idArr;
	int nOrderType = dlg.GetOrderType();

	if(nOrderType>1){
		if(!CpGetBaseEntity(eid)) return;;
	}	

	dlg.GetTypeList(typeList);
	dlg.GetObjectList(bidArr);
	
	for(int i=0;i<typeList.GetCount();i++)
	{
		CString strType;
		
		POSITION pos;
		
		if(nOrderType==1)
			pos = typeList.FindIndex(typeList.GetCount()-i-1);
		else
			pos = typeList.FindIndex(i);

		strType = typeList.GetAt(pos);

		CpGetObjectByType(bidArr,strType,idArr);
		CpSetDrawOrder(idArr,eid,nOrderType);
	
	}
}


BOOL CpGetEntityTypeText(AcDbEntity* pEnt,CString& strType)
{
	if(pEnt==NULL) return FALSE;

	strType = _T(""); 

	if (pEnt->isKindOf(AcDbPoint::desc()))					strType = _T("점");  
	else if (pEnt->isKindOf(AcDbLine::desc()))				strType = _T("선"); 
	else if (pEnt->isKindOf(AcDbCircle::desc()))			strType = _T("원"); 
	else if (pEnt->isKindOf(AcDbArc::desc()))				strType = _T("호"); 
	else if (pEnt->isKindOf(AcDbPolyline::desc()))			strType = _T("폴리선"); 
	else if (pEnt->isKindOf(AcDb2dPolyline::desc()))		strType = _T("폴리선"); 
	else if (pEnt->isKindOf(AcDb3dPolyline::desc()))		strType = _T("폴리선"); 
	else if (pEnt->isKindOf(AcDbSpline::desc()))			strType = _T("스플라인"); 
	else if (pEnt->isKindOf(AcDbHatch::desc()))				strType = _T("해치"); 
	else if (pEnt->isKindOf(AcDbText::desc()))				strType = _T("문자"); 
	else if (pEnt->isKindOf(AcDbDimension::desc()))			strType = _T("치수"); 
	else if (pEnt->isKindOf(AcDbBlockReference::desc()))	strType = _T("블럭"); 
	else if (pEnt->isKindOf(AcDbRasterImage::desc()))		strType = _T("이미지"); 
	else if (pEnt->isKindOf(AcDbMline::desc()))				strType = _T("다중선"); 
	else if (pEnt->isKindOf(AcDbTrace::desc()))				strType = _T("솔리드"); 
	else if (pEnt->isKindOf(AcDbSolid::desc()))				strType = _T("솔리드"); 
	
	return TRUE;
}