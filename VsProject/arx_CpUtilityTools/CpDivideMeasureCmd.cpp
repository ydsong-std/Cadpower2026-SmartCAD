#include "stdafx.h"
#include "CpDivideDlg.h"

#define streq(s,t) (_tcscmp((s),(t))==0) 

void DivideMeasurePost();
void CpInsertEntity(CpDivideDlg& dlg,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr);
void CpInsertBlock(CpDivideDlg& dlg,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr);
void CpInsertObject(CpDivideDlg& dlg,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr);
void CpInsertPoint(AcGePoint3dArray& ptArr);
BOOL CpSelectMode(int& nMode,AcDbObjectId& eid,AcGePoint3d& pt,AcGePoint3d& spt,AcGePoint3d& ept);
BOOL CpGetInfoWithEntity(CpDivideDlg& dlg,AcDbObjectId eid,AcGePoint3d bpt,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr);
BOOL CpGetInfoWithPoint(CpDivideDlg& dlg,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr);
void CpGetDividePointArr(AcDbCurve* pCurve,int nCount,AcGePoint3dArray& ptArr,AcGeVector3dArray& angArr);
void CpGetMeasurePointArr(AcDbCurve* pCurve,AcGePoint3d bpt,double offset,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr);
void CpSplitObject(CpDivideDlg& dlg,AcDbObjectId eid,AcGePoint3dArray ptArr);
AcDbObjectId CpAddEntity(AcDbCurve* pCurve,AcDbCurve* pBaseCurve=NULL);
void CpTransformEntity(AcDbObjectIdArray& idArr,AcGeMatrix3d mat1,AcGeMatrix3d mat2);

void DivideMeasurePost()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpDivideDlg dlg;
	for(;;){

		CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//

		if(dlg.DoModal()!=IDOK) return;

		if(dlg.GetDoneMode()==1){
			AcDbObjectIdArray idArr;
			AcGePoint3d bpt;
			
			if(xacSelectEntList(_T("\n객체선택:"),idArr)) 
			{				
				if(xacGetPoint(_T("\n기준점:"),bpt)==RTNORM){ 
					dlg.AddObjectList(idArr);
					dlg.SetBasePoint(bpt);			
				}				
			}	
			
			continue;
		}
		break;
	}
	
	AcDbObjectId eid;
	AcGePoint3d bpt,spt,ept;
	int nMode;
	AcGePoint3dArray ptArr;
	AcGeVector3dArray vecArr;

	if(!CpSelectMode(nMode,eid,bpt,spt,ept)) return;	
	
	BOOL bRet;
	switch(nMode)
	{
	case 0: bRet = CpGetInfoWithEntity(dlg,eid,bpt,ptArr,vecArr); break;
	case 1: bRet = CpGetInfoWithPoint(dlg,spt,ept,ptArr,vecArr); break;
	}

/*	
	for(int i=0;i<ptArr.length();i++)
	{
		xacCreateCircle(ptArr[i],10);
	}
	
	return;
*/	
	if(!bRet) return;
	
	xacInit();
	
	xacSetVarInt(_T("OSMODE"),XAC_OS_NONE); 

	switch(dlg.GetObjectType())
	{
	case 0:	CpInsertEntity(dlg,ptArr,vecArr); break;
	case 1:	CpInsertBlock(dlg,ptArr,vecArr); break; //블럭		
	case 2:	CpInsertPoint(ptArr);	break;			//점
	case 3:	CpSplitObject(dlg,eid,ptArr); break;
	}

	xacReset();

}


BOOL CpGetInfoWithEntity(CpDivideDlg& dlg,AcDbObjectId eid,AcGePoint3d bpt,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr)
{
	AcDbEntity* pEnt=NULL;

	if(acdbOpenObject(pEnt,eid,AcDb::kForRead)!=Acad::eOk) return FALSE;
	if(pEnt==NULL) return FALSE;

	//-- by iknow... 2007.5.4 --// AcDbCurve 아닐경우 중단..
	AcDbCurve* pCurve = AcDbCurve::cast(pEnt);
	if(pCurve==NULL) return FALSE;

	if(dlg.GetType()==0){ // 등분
		CpGetDividePointArr(pCurve,dlg.GetCount(),ptArr,vecArr);	
	}
	else{	// 분할
		CpGetMeasurePointArr(pCurve,bpt,(double)dlg.GetOffset(),ptArr,vecArr);
	}
	
	pEnt->close();

	return TRUE;
}

void CpGetDividePointArr(AcDbCurve* pCurve,int nCount,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr)
{
	AcGePoint3d spt,ept,tpt;
	double param,dist;
	
	pCurve->getEndParam(param);
	pCurve->getDistAtParam(param,dist);

	for(int i=1;i<nCount;i++){	
		pCurve->getPointAtDist(i*dist/nCount,tpt);
		ptArr.append(tpt);

		AcGeVector3d vec;
		pCurve->getFirstDeriv(tpt,vec);
		vecArr.append(vec);
		
	}

	pCurve->getStartPoint(spt);
	pCurve->getEndPoint(ept);

	if(spt == ept){
		ptArr.append(spt);

		AcGeVector3d vec;
		pCurve->getFirstDeriv(spt,vec);
		vecArr.append(vec);
	}
}

void CpGetMeasurePointArr(AcDbCurve* pCurve,AcGePoint3d bpt,double offset,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr)
{
	AcGePoint3d spt,ept,tpt;
	double param,dist;
	double dsum;

	pCurve->getStartPoint(spt);
	pCurve->getEndPoint(ept);

	pCurve->getEndParam(param);
	pCurve->getDistAtParam(param,dist);

	if(bpt.distanceTo(spt)<bpt.distanceTo(ept)){	// 시작점에 가까울때

		dsum = offset;
		while(dsum<dist){
			pCurve->getPointAtDist(dsum,tpt);
			ptArr.append(tpt);

			AcGeVector3d vec;
			pCurve->getFirstDeriv(tpt,vec);
			vecArr.append(vec);

			dsum+=offset;
		}
	}
	else{  // 끝점에 가까울때
		dsum = dist-offset; 
		while(dsum>0){
			pCurve->getPointAtDist(dsum,tpt);
			ptArr.append(tpt);

			AcGeVector3d vec;
			pCurve->getFirstDeriv(tpt,vec);
			vecArr.append(vec);

			dsum-=offset;
		}
	}
}


BOOL CpGetInfoWithPoint(CpDivideDlg& dlg,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr)
{
	AcDbLine* pLine = new AcDbLine(spt,ept);

	if(dlg.GetType()==0){ // 등분
		CpGetDividePointArr((AcDbCurve*)pLine,dlg.GetCount(),ptArr,vecArr);	
	}
	else{	// 분할
		CpGetMeasurePointArr((AcDbCurve*)pLine,spt,(double)dlg.GetOffset(),ptArr,vecArr);
	}
	
	delete pLine;

	return TRUE;
}

BOOL CpSelectMode(int& nMode,AcDbObjectId& eid,AcGePoint3d& pt,AcGePoint3d& spt,AcGePoint3d& ept)
{
	short ret;	

	for(;;){
		ads_initget(0,_T("P")); 
		xacSelectEntity(_T("\n등분,분할할 객체선택/두점지정(P):"),eid,pt,ret); 
	
		if(ret == RTKWORD){
			nMode =1;
			break;
		}
		else if(ret == RTNORM){
			nMode =0;
			return TRUE;
		}
		else if(ret==RTCAN) return FALSE;
	}

	
	if(xacGetPoint(_T("\n등분, 분할 시작점 지정:"),spt)!=RTNORM) return FALSE; 
	if(xacGetPoint(spt,_T("\n등분, 분할 끝점 지정:"),ept)!=RTNORM) return FALSE; 

	return TRUE;
}

void CpInsertEntity(CpDivideDlg& dlg,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr)
{
	AcDbObjectIdArray idArr;
	AcGePoint3d bpt;

	dlg.GetObjectList(idArr);
	bpt = dlg.GetBasePoint();

	for(int i=0;i<ptArr.length();i++)
	{
		double angle =0.0;
		AcGeMatrix3d mat,mat1,mat2;
		AcGeVector3d vec;		
		
		if(dlg.IsAlignment()){		
			AcGePoint3d tpt= ptArr[i]+vecArr[i];
			angle = xacAngle(ptArr[i],tpt);
		}

		vec = ptArr[i] - bpt;

		mat1.setToTranslation(vec);
		mat2.setToRotation(angle,AcGeVector3d(0,0,1.0),ptArr[i]);
		
		//mat = mat1*mat2;

		CpTransformEntity(idArr,mat1,mat2);
		
	}
}

void CpTransformEntity(AcDbObjectIdArray& idArr,AcGeMatrix3d mat1,AcGeMatrix3d mat2)
{
	AcDbVoidPtrArray entArr;

	for(int i=0;i<idArr.length();i++){
		AcDbCurve* pCurve;	
		if(acdbOpenObject(pCurve,idArr[i],AcDb::kForRead)!=Acad::eOk) return ;
		if(pCurve==NULL) return ;

		AcDbCurve *pNewCurve;
		pNewCurve = AcDbCurve::cast(pCurve->clone());
		
		pNewCurve->transformBy(mat1);
		pNewCurve->transformBy(mat2);
		CpAddEntity(pNewCurve);
		
		pNewCurve->close();
		pCurve->close();
	}
}

void CpInsertBlock(CpDivideDlg& dlg,AcGePoint3dArray& ptArr,AcGeVector3dArray& vecArr)
{
	CString strBlockName;

	strBlockName = dlg.GetBlockName();

	for(int i=0;i<ptArr.length();i++)
	{
		double angle =0.0;

		if(dlg.IsAlignment()){		
			AcGePoint3d tpt= ptArr[i]+vecArr[i];
			angle = xacAngle(ptArr[i],tpt);
		}
	
		xacInsertBlock(strBlockName,ptArr[i],1.0,1.0,angle,FALSE,TRUE);
	}
}

void CpInsertPoint(AcGePoint3dArray& ptArr)
{
	for(int i=0;i<ptArr.length();i++)
		xacCreatePoint(ptArr[i],TRUE);
}

void CpSplitObject(CpDivideDlg& dlg,AcDbObjectId eid,AcGePoint3dArray ptArr)
{
	AcDbVoidPtrArray curveSegs;
	AcDbCurve* tmpCurve;
	AcDbCurve* pCurve;

	
	if(acdbOpenObject(pCurve,eid,AcDb::kForWrite)!=Acad::eOk) return ;
	if(pCurve==NULL) return ;

	

	if(pCurve->getSplitCurves(ptArr, curveSegs)!=Acad::eOk){
		return;
		pCurve->close();
	}
	

    for (int i=0; i<curveSegs.length(); i++) {
		tmpCurve=NULL;
		tmpCurve = static_cast<AcDbCurve*>(curveSegs[i]);
		if(tmpCurve==NULL) continue;
		
		CpAddEntity(tmpCurve,pCurve);
		
		tmpCurve->close();		
	}        
	pCurve->erase();	
	pCurve->close();
}


AcDbObjectId CpAddEntity(AcDbCurve* pCurve,AcDbCurve* pBaseCurve)
{
	AcDbBlockTable *pBlockTable;
	acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

	AcDbBlockTableRecord *pBlockTableRecord;
	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
	pBlockTable->close();

	AcDbObjectId eId;
	
	if(pBaseCurve!=NULL){
		pCurve->setLayer(pBaseCurve->layer());
		pCurve->setColorIndex(pBaseCurve->colorIndex());
		pCurve->setLinetype(pBaseCurve->linetype());
	}

	pBlockTableRecord->appendAcDbEntity(eId, pCurve);
	pBlockTableRecord->close();

	return eId;
}