#include "stdafx.h"
#include "CpLayerListDlg.h"
#include "CpLayerJoinDlg.h"
#include "CpLayerDivide.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif

#define streq(s,t) (_tcscmp((s),(t))==0)	

extern "C" // added by lado
void LayerJoin();
int  GetWorkMode();
void DoLayerJoin(CStringArray& layerList);
void DoLayerDivide(CStringArray& layerList);
int	 SelectOriginList(const TCHAR* msg,AcDbObjectIdArray& eidArr);	
int  GetWorkJoinMode(CStringArray& selLayerList);
int  SelectEntity(const TCHAR* message,AcDbObjectId& eId);	
void MoveLayer(CStringArray& layerList,CString strLayer,BOOL bDel);
void LayerChange(CStringArray& strLayerList,CString strLayer);
void EraseLayer(CStringArray& layerList);
BOOL SelectDivideList(const TCHAR* msg,AcDbObjectIdArray& eidArr);	
void EntChangeLayer(AcDbObjectIdArray idArr,CString strLayer);

extern void GetLayerList(CStringArray& layerList);
extern void SortStringArray (CStringArray& csa, BOOL bDescending);
extern BOOL ExistList(CString strLayer,CStringArray& layerList);
extern void HilightEntity(AcDbObjectId eid,BOOL mode);

void LayerJoin()
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	int wmode;
	CStringArray layerList;
	
	GetLayerList(layerList);
	SortStringArray(layerList,FALSE);

	wmode=GetWorkMode();
	
	xacInit();
	switch(wmode){
	case 1: DoLayerJoin(layerList); break;				
	case 2: DoLayerDivide(layerList); break;	
	}
	xacReset();

}

int GetWorkMode()
{
	TCHAR kw[10];	
	int rc;

	ads_initget(0, _T("D"));	
	rc = ads_getkword(_T("\n>> 레이어 분할(D)/<레이어 병합>: "), kw);	

    if (rc == RTNONE)		return 1;
	else if(streq(kw, _T("D"))) return 2;		
	
	return 0;
}

int GetWorkJoinMode(CStringArray& selLayerList)
{
	TCHAR kw[10];	
	int rc;
	
	for(;;){
		AcDbObjectId eid;
		
		ads_initget(0, _T("D"));	
		rc=SelectEntity(_T("\n>> 레이어목록(D)/<해당 레이어 객체선택>:"),eid);	
		if(rc==RTNORM){			
			CString strLayer=xacGetLayerName(eid);

			ads_printf(_T("\n\n선택한 레이어명 = \"%s\""),(LPCTSTR)strLayer);	
			if(!ExistList(strLayer,selLayerList)){	
				selLayerList.Add(strLayer);			
			}
		}
		else if(rc==RTKWORD){
			ads_getinput(kw);
			if(streq(kw, _T("D"))) return 2;				
		}
		else if(rc==RTERROR) return 1;
		else return 0;	
	}
	
	return 0;
}

int SelectEntity(const TCHAR* message,AcDbObjectId& eId)	
{
    ads_name en;
    ads_point tpt;	
	    
	int rc=EntSel(message, en, tpt);
	if(rc != RTNORM) return rc;

    acdbGetObjectId(eId, en);
   
	return RTNORM;
}

int SelectOriginList(const TCHAR* msg,AcDbObjectIdArray& eidArr)	
{
	ads_name ename;
	ads_name  ss;
	int rc;
	long  i = 0L;

	ads_printf(msg);	
	rc=ads_ssget(NULL, NULL, NULL, NULL, ss);
	if(rc != RTNORM) return FALSE;

	while(ads_ssname(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk) continue;		

		eidArr.append(objId);

  		i++;
	}
	ads_ssfree(ss);
	return RTNORM;
}


void DoLayerJoin(CStringArray& layerList)
{
	CLayerJoinDlg dlg;
	CStringArray objLayerList;
	int wmode;
	
	dlg.AddLayerList(layerList);
	
	for(;;){
		wmode=GetWorkJoinMode(objLayerList);
		if(wmode==2){
			CLayerListDlg layerDlg;	
	
			layerDlg.SetText(_T("병합하고자 하는 레이어들을 선택하세요."));	
			layerDlg.AddLayerList(layerList);

			if(layerDlg.DoModal()!=IDOK) return;

			layerDlg.GetSelectedList(objLayerList);
	
		}

		dlg.AddJoinLayerList(objLayerList);

		CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//
		if(dlg.DoModal()!=IDOK) return;
		
		if(dlg.m_nMode==1){
			objLayerList.RemoveAll();
			dlg.GetJoinLayerList(objLayerList);
		}
		else{
			CString strLayer;
			BOOL bMode;

			objLayerList.RemoveAll();
			dlg.GetJoinLayerList(objLayerList);			
			strLayer=dlg.GetMoveToLayer();  //이동할 레이어
			bMode=dlg.GetDelLayerMode();    //레이어 삭제 여부

			MoveLayer(objLayerList,strLayer,bMode);
			return;
		}
	}
}

void MoveLayer(CStringArray& layerList,CString strLayer,BOOL bDel)
{
	LayerChange(layerList,strLayer);
	if(bDel) EraseLayer(layerList);	
}


void LayerChange(CStringArray& strLayerList,CString strLayer)
{
	AcDbDatabase *pDb = acdbCurDwg();    

    AcDbBlockTable *pBlkTbl;
    pDb->getBlockTable(pBlkTbl, AcDb::kForRead);

    AcDbBlockTableRecord *pBlkTblRcd;
    pBlkTbl->getAt(ACDB_MODEL_SPACE, pBlkTblRcd, AcDb::kForRead);
    pBlkTbl->close();

    AcDbBlockTableRecordIterator *pBlkTblRcdItr;
    pBlkTblRcd->newIterator(pBlkTblRcdItr);    
	
    for (pBlkTblRcdItr->start(); !pBlkTblRcdItr->done(); pBlkTblRcdItr->step())
    {
		AcDbEntity *pEnt=NULL;
        pBlkTblRcdItr->getEntity(pEnt,AcDb::kForWrite);
		if(pEnt!=NULL){			
			CString entLayer;
			entLayer = pEnt->layer();	// x64...

			if(ExistList(entLayer,strLayerList)){
				pEnt->setLayer((LPCTSTR)strLayer);
			}

			pEnt->close();
		}
        
    }	

    pBlkTblRcd->close();
    delete pBlkTblRcdItr;
}

void EraseLayer(CStringArray& layerList)
{
	for(int i=0;i<layerList.GetSize();i++){
		ads_command(RTSTR,_T("-PURGE"),RTSTR,_T("LA"),RTSTR,(LPCTSTR)layerList.GetAt(i),RTSTR,_T("N"),RTNONE);	
	}	
}

//void GetJoinLayerList(
void DoLayerDivide(CStringArray& layerList)
{
	AcDbObjectIdArray idArr;
		
	if(SelectDivideList(_T("\n>> 해당 레이어 객체선택:"),idArr)){	
		CLayerDivideDlg dlg;

		dlg.AddLayerList(layerList);
		if(dlg.DoModal()==IDOK){
			CString strLayer;

			strLayer=dlg.GetMoveToLayer();  //이동할 레이어
			EntChangeLayer(idArr,strLayer);
		}
	}
	
}

BOOL SelectDivideList(const TCHAR* msg,AcDbObjectIdArray& eidArr)	
{
	ads_name ename;
	ads_name  ss;
	long  i = 0L;

	ads_printf(msg);	
	if(ads_ssget(NULL, NULL, NULL, NULL, ss) != RTNORM) return FALSE;

	while(ads_ssname(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}

		eidArr.append(objId);		
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}

void EntChangeLayer(AcDbObjectIdArray idArr,CString strLayer)
{
	for(int i=0;i<idArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, idArr[i], AcDb::kForWrite)!=Acad::eOk) continue;
		if(pEnt==NULL)	continue;		
				
		pEnt->setLayer((LPCTSTR)strLayer);		
		pEnt->close();
	}
}