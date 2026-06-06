#include "stdafx.h"
#include "CpSelectLayerDlg.h"
#include "CpLayerListDlg.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif


#define streq(s,t) (_tcscmp((s),(t))==0)	


extern "C" // added by lado
void LayerCheck();
int  GetCheckMode();
int  GetNextMode();
void GetLayerList(CStringArray& layerList);
void CheckLayerStepMode(CStringArray& layerList);
void CheckLayerDlgMode(CStringArray& layerList);
void CheckObjectMode(CStringArray& layerList);
int	 CompareDescending(const void *a, const void *b);
int	 CompareAscending(const void *a, const void *b);
void SortStringArray (CStringArray& csa, BOOL bDescending);
void SetLayerExceptOff(CString strLayer);
void SetAllLayerOn();
BOOL SelectObjectList(const TCHAR* msg,AcDbObjectIdArray& eidArr);	
void ChangeLayer(AcDbObjectIdArray& idArr,CString strLayer);
BOOL ExistList(CString strLayer,CStringArray& layerList);
void SetLayerListExceptOff(CStringArray& strLayerList);
int  GetListNextMode();
void GetObjectLayerList(AcDbObjectIdArray idArr,CStringArray& layerList);

void LayerCheck()
{
	CAcModuleResourceOverride resOverride; //[20120710]JGKang

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	int wmode;
	CStringArray layerList;
	
	GetLayerList(layerList);
	SortStringArray(layerList,FALSE);
	
	xacInit();

	wmode=GetCheckMode();

	switch(wmode){
	case 1: CheckLayerStepMode(layerList); break;				
	case 2: CheckLayerDlgMode(layerList); break;
	case 3: CheckObjectMode(layerList); break;
	}
	SetAllLayerOn();

	xacReset();
}

int GetCheckMode()
{
	TCHAR kw[10];	
	int rc;

	ads_initget(0, _T("O D"));	
	rc = ads_getkword(_T("\n>> 객체로 선택(O)/레이어 목록(D)/<레이어 단계적 체크>: "), kw);	

    if (rc == RTNONE)		return 1;
	else if(streq(kw, _T("D"))) return 2;	
	else if(streq(kw, _T("O"))) return 3;  
	
	return 0;
}

int GetNextMode()
{
	TCHAR kw[10];	
	int rc;

	ads_initget(0, _T("C X"));		
	rc = ads_getkword(_T("\n>> 레이어 변경(C)/종료(X)/<다음 레이어>: "), kw);	

    if (rc == RTNONE)		return 1;
	else if(streq(kw, _T("C"))) return 2;  
	else if(streq(kw, _T(" "))) return 1;  
	else if(streq(kw, _T("X"))) return 0;  
	
	return 0;

}

int GetListNextMode()
{
	TCHAR kw[10];	
	int rc;

	ads_initget(0, _T("C X"));	
	rc = ads_getkword(_T("\n>> 레이어 변경(C)/종료(X)/<레이어 목록>: "), kw);	

    if (rc == RTNONE)		return 1;
	else if(streq(kw, _T("C"))) return 2;  
	else if(streq(kw, _T(" "))) return 1;  
	else if(streq(kw, _T("X"))) return 0;  
	
	return 0;

}


void CheckLayerStepMode(CStringArray& layerList)
{
	CAcModuleResourceOverride resOverride; //[20120710]JGKang

	int nmode;
	CString curLayer;
	CSelectLayerDlg dlg;

	dlg.AddLayerList(layerList);

	for(int i=0;i<layerList.GetSize();i++){
		curLayer=layerList.GetAt(i);
		ads_printf(_T("\n현재 레이어 =\"%s\""),curLayer);	
		SetLayerExceptOff(curLayer);

		nmode=GetNextMode();
		if(nmode==1) continue;			
		if(nmode==2){
			AcDbObjectIdArray idArr;
			if(SelectObjectList(_T("\n>> 레이어를 변경할 객체선택:"),idArr)){	
				dlg.SetCurLayer(curLayer);
			
				if(dlg.DoModal()==IDOK){
					if(curLayer!=dlg.GetCurLayer()){
						ChangeLayer(idArr,dlg.GetCurLayer());					
					}
					i--;					
				}
			}

		}
		else return;
	}
}

void CheckLayerDlgMode(CStringArray& layerList)
{
	CString curLayer;
	CLayerListDlg dlg;
	CSelectLayerDlg selDlg;
	
	dlg.SetText(_T("점검하고자 하는 레이어들을 선택하세요."));	
	dlg.AddLayerList(layerList);
	selDlg.AddLayerList(layerList);
	
	for(;;){
		CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.19 --//

		if(dlg.DoModal()!=IDOK) return;
		
		CStringArray selList;
		dlg.GetSelectedList(selList);	

		SetLayerListExceptOff(selList);
				
		for(;;){
			int nmode=GetListNextMode();
			if(nmode==1) break;
			if(nmode==0) return;
			if(nmode==2){
				AcDbObjectIdArray idArr;
				if(SelectObjectList(_T("\n>> 레이어를 변경할 객체선택:"),idArr)){	
					//selDlg.SetCurLayer(curLayer);
				
					if(selDlg.DoModal()==IDOK){
						curLayer=selDlg.GetCurLayer();
						if(curLayer.GetLength()>0){
							ChangeLayer(idArr,curLayer);					
						}					
					}
				}
			}
		}
	}
}

void CheckObjectMode(CStringArray& layerList)
{
	CAcModuleResourceOverride resOverride; //[20120710]JGKang

	CString curLayer;
	CSelectLayerDlg dlg;

	dlg.AddLayerList(layerList);

	AcDbObjectIdArray idArr;
	if(SelectObjectList(_T("\n>> 해당레이어 객체들 선택:"),idArr)){	
		CStringArray objLayerList;

		GetObjectLayerList(idArr,objLayerList);
		SetLayerListExceptOff(objLayerList);

		AcDbObjectIdArray idArr1;
		if(SelectObjectList(_T("\n>> 레이어를 변경할 객체선택:"),idArr1)){			
		
			if(dlg.DoModal()==IDOK){
				curLayer=dlg.GetCurLayer();
				if(curLayer.GetLength()>0){
					ChangeLayer(idArr1,curLayer);					
				}					
			}
		}

	}
}

void GetObjectLayerList(AcDbObjectIdArray idArr,CStringArray& layerList)
{
	for(int i=0;i<idArr.length();i++){
		AcDbEntity* pEnt=NULL;
		if(acdbOpenObject(pEnt, idArr[i], AcDb::kForRead)!=Acad::eOk) continue;
		if(pEnt==NULL) continue;	
		
		CString strLayer;
		strLayer = pEnt->layer();	// x64...
		
		if(!ExistList(strLayer,layerList)){
			layerList.Add(strLayer);
		}
		pEnt->close();
	}
}

void GetLayerList(CStringArray& layerList)
{
	AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
    AcDbLayerTableRecord *pLayerTableRecord;
    TCHAR *pLayerName;	
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForRead);
        pLayerTableRecord->getName(pLayerName);

		CString strLayer;
		strLayer = pLayerName;	// x64...

		layerList.Add(strLayer);
        pLayerTableRecord->close();
		
        free(pLayerName);
    }
    delete pIterator;
    pLayerTable->close();	
}


int CompareAscending(const void *a, const void *b)
{
  CString *pA = (CString*)a;
  CString *pB = (CString*)b;
  return (pA->Compare(*pB));
}


int CompareDescending(const void *a, const void *b)
{
  CString *pA = (CString*)a;
  CString *pB = (CString*)b;
  return (-1 * (pA->Compare(*pB)));
}


void SortStringArray (CStringArray& csa, BOOL bDescending)
{
  int iArraySize = csa.GetSize();
  if (iArraySize <= 0)
     return;

  int iCSSize = sizeof (CString*);
  void* pArrayStart = (void *)&csa[0];

  if (bDescending)
     qsort (pArrayStart, iArraySize, iCSSize, CompareDescending);
  else
     qsort (pArrayStart, iArraySize, iCSSize, CompareAscending);
}

void SetLayerExceptOff(CString strLayer)
{
	AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
	AcDbObjectId curLayerId;
    AcDbLayerTableRecord *pLayerTableRecord;
    TCHAR *pLayerName;	
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForWrite);
        pLayerTableRecord->getName(pLayerName);

		CString strTemp;
		strTemp = pLayerName;	// x64...
	
		if(strTemp.CompareNoCase(strLayer)==0){
			curLayerId=pLayerTableRecord->objectId();
			pLayerTableRecord->setIsOff(false);
		}
		else{
			pLayerTableRecord->setIsOff(true);
		}
		
        pLayerTableRecord->close();
		
        free(pLayerName);
    }
    delete pIterator;
    pLayerTable->close();	

	//xacSetVarStr("CLAYER",(LPCTSTR)strLayer);
	acdbCurDwg()->setClayer(curLayerId);
	applyCurDwgLayerTableChanges();
}

void SetLayerListExceptOff(CStringArray& strLayerList)
{
	AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
	AcDbObjectId curLayerId;
    AcDbLayerTableRecord *pLayerTableRecord;
    TCHAR *pLayerName;
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForWrite);
        pLayerTableRecord->getName(pLayerName);

		CString strTemp;
		strTemp = pLayerName;	// x64...
	
		if(ExistList(strTemp,strLayerList)){	
			curLayerId=pLayerTableRecord->objectId();
			pLayerTableRecord->setIsOff(false);
		}
		else{
			pLayerTableRecord->setIsOff(true);
		}
		
        pLayerTableRecord->close();
		
        free(pLayerName);
    }
    delete pIterator;
    pLayerTable->close();	

	//xacSetVarStr("CLAYER",(LPCTSTR)strLayer);
	acdbCurDwg()->setClayer(curLayerId);
	applyCurDwgLayerTableChanges();
}


BOOL ExistList(CString strLayer,CStringArray& layerList)
{
	for(int i=0;i<layerList.GetSize();i++){
		if(strLayer.CompareNoCase(layerList.GetAt(i))==0) return TRUE;		
	}
	return FALSE;
}

void SetAllLayerOn()
{
	AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
    
    AcDbLayerTableIterator *pIterator;
    pLayerTable->newIterator(pIterator);
    
	AcDbLayerTableRecord *pLayerTableRecord;
    TCHAR *pLayerName;	
    for (; !pIterator->done(); pIterator->step()) {
        pIterator->getRecord(pLayerTableRecord, AcDb::kForWrite);
        pLayerTableRecord->getName(pLayerName);

		CString strTemp;
		strTemp = pLayerName;	// x64...
	
		pLayerTableRecord->setIsOff(false);		
		
        pLayerTableRecord->close();
		
        free(pLayerName);
    }
    delete pIterator;
    pLayerTable->close();	
}

BOOL SelectObjectList(const TCHAR* msg,AcDbObjectIdArray& eidArr)	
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


void ChangeLayer(AcDbObjectIdArray& idArr,CString strLayer)
{
	if(strLayer.GetLength()==0) return;

	for(int i=0;i<idArr.length();i++) xacChangeLayer(idArr[i],strLayer);
}