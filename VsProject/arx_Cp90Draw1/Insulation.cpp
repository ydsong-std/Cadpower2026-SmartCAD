/////////////////////////////////////////////////////////////////////////////
//
//	Insulation.cpp
//		- LT용 Insulation 그리기...
//		- made by lado
//

#include "stdafx.h"
#include <aced.h>
#include <dbsymtb.h>
#include <dbents.h>

//#include "GetAppPath.h"                              
#include "insulation.h"
#include "BlockFunc.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h" // modified by lado - 2002/04/10
//#include "postToDb.h"	// 버그수정후 별도파일로 분리.
//#include "CpCoVariable.h"
//#include "swLock.h"
                         

/*
char oldLt[128] = "";

void loadLinetype(const char * ltname, ads_name ename)
{
	char File[_MAX_PATH] = "\0";
	CpCoVariable varLineTypeFile("StartUp\\LineTypeFile");
	if (!varLineTypeFile.Type()) {
		ads_printf("\n<*ERROR*> 선유형 파일 이름이 유효하지 않습니다");
		return;
	}
	sprintf(File, "%s\\%s.LIN", acpxDataLocation(4), (const char*)varLineTypeFile);

	if(acdbTblSearch("LTYPE", ltname, 0)==NULL) {
		if(acdbLoadLineTypeFile(ltname, File, 
			acdbHostApplicationServices()->workingDatabase()) != Acad::eOk) {
			ads_printf("\n<*ERROR*> Linetype을 올리지 못했습니다.(%s)", File);
			return;
		}
	}

	int rc = acdbTblObjName("LTYPE", ltname, ename);

//	struct resbuf rb;
//	acedGetVar("CELTYPE", &rb);
//	strcpy(oldLt, rb.resval.rstring);
//	strcpy(rb.resval.rstring, ltname);
//	acedSetVar("CELTYPE", &rb);
}
*/


//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리... postToDb 로 대체...
//Acad::ErrorStatus PostToDb(AcDbEntity *pEnt)
//{
//	AcDbBlockTable *pBlockTable;
//	acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	AcDbBlockTableRecord *pBlockTableRecord;
//	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
//	pBlockTable->close();
//	AcDbObjectId eId;
//	pBlockTableRecord->appendAcDbEntity(eId, pEnt);
//	pBlockTableRecord->close();
//	return Acad::eOk;
//}



/*
ads_real oldThick = 50.0;

void InsulationDraw()
{
	if (!LOCK_OK())
	{
		ads_printf("\n<*ERROR*> 캐드파워 권한 정보를 찾을수 없습니다.");
		return;
	}

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf("\n도면 [%s]에서 이미 사용중입니다.", DwgName);
		return;
	}

	struct resbuf rb;//, rb2;
	acedGetVar("LTSCALE", &rb);
	ads_real rLtscale = rb.resval.rreal;

	ads_printf("\n>> Insulation Draw");

	ads_name ename;
	AcDbObjectId eId;
//	loadLinetype("BATTINB", ename);
//	acdbGetObjectId(eId, ename);

	ads_point pt1, pt2;
	ads_real rThick;
	acutPrintf("\n단열재 두께 <%.2lf>: ", oldThick);
	int rc = acedGetReal(NULL, &rThick);
	if(rc==RTNONE) rThick = oldThick;
	else if(rc==RTNORM) oldThick = rThick;
	else return;

	acedInitGet(0, "m t");
	rc = acedGetPoint(NULL, "\n아래점 기준 시작점 또는 [가운데점(m), 윗점(t)]: ", pt1);
	switch(rc) {
	case RTKWORD:
		char temp[10];
		acedGetInput(temp);
		if(strcmpi(temp,"m")==0) {
			int rc2 = acedGetPoint(NULL, "\n가운데점 기준 시작점: ", pt1);
			loadLinetype("BATTINM", ename);
		}
		else if(strcmpi(temp, "t")==0) {
			int rc2 = acedGetPoint(NULL, "\n윗점 기준 시작점: ", pt1);
			loadLinetype("BATTINT", ename);
		}
		break;
	case RTNORM:
		loadLinetype(_T("BATTINB"), ename);  
		break;
	default:
		return;
	}
	acdbGetObjectId(eId, ename);

//	rc = acedGetPoint(pt1, "\n다음점: ", pt2);
//	if(rc!=RTNORM) return;

	AcGePoint3dArray ptArray(1,1);
//	ptArray.append(asPnt3d(pt1));
	while(1) {
		acedInitGet(0, _T("u"));    
		rc = acedGetPoint(pt1, _T("\n다음점 또는 [취소(u)]: "), pt2);      
		if(rc==RTKWORD) {
			if(ptArray.length()<1) break;
			AcGePoint3d temp = ptArray.last();
			acedCommand(RTSTR, _T("undo"), RTSTR, _T("1"), RTNONE);     
			acdbPointSet(asDblArray(temp), pt1);
			ptArray.removeLast();
			continue;
		}
		else if(rc!=RTNORM) break;

		ptArray.append(asPnt3d(pt1));
		ptArray.setGrowLength(1);

		acedCommand(RTSTR, _T("undo"), RTSTR, _T("begin"), RTNONE);      
		AcDbLine *pLine = new AcDbLine(asPnt3d(pt1), asPnt3d(pt2));
		pLine->setLinetype(eId);
		ads_real tempscale = 50.0*rThick / rLtscale;
		pLine->setLinetypeScale(tempscale);
		PostToDb(pLine);
		pLine->close();
		acdbPointSet(pt2, pt1);
		acedCommand(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);         
	}
	
	TCHAR kword[5];     
	acedInitGet(0, _T("Yes No"));    
	rc = acedGetKword(_T("\nREGEN 하시겠습니까? <Yes>/No: "), kword);   
	if (rc!=RTNORM) return;
	if (_tcsicmp(kword, _T(""))==0 || _tcsicmp(kword, _T("Yes"))==0)     
		acedCommand(RTSTR, _T("REGEN"), RTNONE);   

//	rb.resval.rreal = ltscale;
//	acedSetVar("LTSCALE", &rb);

//	rb2.restype = RTSTR;
//	rb2.resval.rstring = new char[20];
//	strcpy(rb2.resval.rstring, oldLt);
//	acedSetVar("CELTYPE", &rb2);
//	delete [] rb2.resval.rstring;
}

void InsulationRegen()
{
	if (!LOCK_OK())
	{
		ads_printf(_T("\n<*ERROR*> 캐드파워 권한 정보를 찾을수 없습니다."));
		return;
	}

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);     
		return;
	}

	acutPrintf(_T("\n>> Insulation Regen"));       

	struct resbuf rb;//, rb2;
	acedGetVar(_T("LTSCALE"), &rb);         
	ads_real rLtscale = rb.resval.rreal;

	ads_real scale;
	int rc = acedGetReal(_T("\n변경 후에 대한 변경 전의 축척 비율: "), &scale);        
	if (rc!=RTNORM) return;
	//if(rc==RTNONE) rThick = oldThick;
	//else if(rc==RTNORM) oldThick = rThick;
	//else return;

	//acutPrint("\n선택(s)/<모두 바꾸기>: ");
	TCHAR kword[5];      
	acedInitGet(0, _T("s"));      
	rc = acedGetKword(_T("\n선택(s)/<모두 바꾸기>: "), kword);         
	if (rc==RTCAN || rc==RTERROR) return;
	if (rc==RTNONE) regenAll(scale);
	else {
		ads_name ssname, ename;
		int rc2 = acedSSGet(NULL,NULL,NULL,NULL,ssname);
		long length;
		ads_real tempscale;
		AcDbObjectId eId;
		AcDbObject* pObj;
		AcDbLine* pLine;
		acedSSLength(ssname, &length);
		for(int i=0; i<length; i++) {
			acedSSName(ssname, i, ename);
			acdbGetObjectId(eId, ename);
			acdbOpenObject(pObj, eId, AcDb::kForWrite);
			pLine = AcDbLine::cast(pObj);
			if(pLine==NULL) {
				acutPrintf(_T("\n선택한 객체 중 %d번째는 단열제 객체가 아닙니다."), i+1);         
				pObj->close(); 
				continue;
			}
			CString ltype = pLine->linetype();
			if (ltype.Find(_T("BATTIN"))<0) {    
				acutPrintf(_T("\n선택한 객체 중 %d번째는 단열제 객체가 아닙니다."), i+1);           
				pObj->close();
				continue;
			}
			tempscale = pLine->linetypeScale() * scale;
			pLine->setLinetypeScale(tempscale);
			pLine->close();
		}
	}

	//char kword[5];
	acedInitGet(0, _T("Yes No"));          
	rc = acedGetKword(_T("\nREGEN 하시겠습니까? <Yes>/No: "), kword);         
	if (rc==RTCAN || rc==RTERROR) return;
	if (rc==RTNONE || _tcsicmp(kword, _T("Yes"))==0)        
		acedCommand(RTSTR, _T("REGEN"), RTNONE);    
}

void regenAll(ads_real scale)
{
	AcDbBlockTable* pTable;
	AcDbBlockTableRecord* pRecord;
	AcDbBlockTableRecordIterator *pIterator;
	if(acdbHostApplicationServices()->workingDatabase()->getSymbolTable(pTable, AcDb::kForRead)
		!= Acad::eOk) {
		//pDictionary->close();
		return;
	}
	if(pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite) != Acad::eOk) {
		//pDictionary->close();
		pTable->close();
		return;
	}
	pRecord->newIterator(pIterator);
	ads_real tempscale;// = (50.0*rThick) / rLtscale;
	for(;!pIterator->done(); pIterator->step()) {
		AcDbEntity* pTemp;
		pIterator->getEntity(pTemp, AcDb::kForWrite);
		AcDbLine* pLine = AcDbLine::cast(pTemp);
		if (pLine == NULL) {
			pTemp->close();
			continue;
		}
		CString ltype = pLine->linetype();
		if (ltype.Find(_T("BATTIN"))<0) {         
			pTemp->close();
			continue;
		}
		tempscale = pLine->linetypeScale() * scale;
		//tempscale = (50.0*50.0) / rLtscale;
		pLine->setLinetypeScale(tempscale);
		pLine->close();
	}
//	pIterator->close();
	pRecord->close();
	pTable->close();
}
*/
bool ladoMInsert(const TCHAR* file, const AcGePoint3d& ptPos, double dScale, double dAngle       
				 , int nRows, double dRowSpacing, int nColumns, double dColumnSpacing)
{
	AcDbObjectId idBlkDef;
	ImportDwgAsBlock(file, _T(""), idBlkDef);   
	AcDbMInsertBlock* pMInsert
		= new AcDbMInsertBlock(ptPos, idBlkDef, nColumns, nRows, dColumnSpacing, dRowSpacing);
	AcGeScale3d scale(dScale, dScale, 1.0);
	pMInsert->setScaleFactors(scale);
	pMInsert->setRotation(dAngle);
//	if (PostToDb(pMInsert) != Acad::eOk) {		//-- by iknow... 2004.03.02 --// postToDb 로 대체...
	if (postToDb(pMInsert) != Acad::eOk) {
		delete pMInsert;
		return false;
	}
	pMInsert->close();

	return true;
}
