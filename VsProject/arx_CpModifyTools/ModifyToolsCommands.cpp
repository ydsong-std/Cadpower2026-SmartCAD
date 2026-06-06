//
// ObjectARX defined commands

#include "StdAfx.h"
#include "dbidmap.h"

// added by iknow
#include "maMB.h"
//#include "maCHY.h"
#include "maMB2.h"
#include "maMBO.h"
#include "maMBO2.h"
#include "maCE.h"
#include "maCEO.h"
#include "maCSN.h"
#include "maCSF.h"
#include "maBE.h"
#include "maBCT.h"
#include "maBCH.h"
#include "maMC.h"
#include "maLE.h"
#include "maMBI.h"
#include "maMM.h"
#include "maMO.h"
#include "maMS.h"
#include "maLMC.h"
#include "maLMM.h"
#include "ladoMulti.h"
#include "HatchTrim.h"
#include "ChamferCorner.h"

//#include "swLock.h"



double oldDist = 0.0;
double oldAngle = 0.0;
double oldScale = 0.0;

	

void CheckCmdEcho(BOOL bOn)
{
	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = (short)bOn;
	if (ads_setvar(_T("cmdecho"), &rb) != RTNORM) { ads_printf(_T("Error!")); return; }	
}

Acad::ErrorStatus PostToDb(AcDbEntity *pEnt)
{
	AcDbBlockTable *pBlockTable;
	acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
	AcDbBlockTableRecord *pBlockTableRecord;
	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
	pBlockTable->close();
	AcDbObjectId eId;
	pBlockTableRecord->appendAcDbEntity(eId, pEnt);
	pBlockTableRecord->close();
	return Acad::eOk;
}

//-- by iknow... 2004.10.12 --//
bool isCmdTrans(CString& strCmd)
{
	struct resbuf rb;
	if (ads_getvar(_T("CMDNAMES"), &rb) != RTNORM)	return false;	

	strCmd = rb.resval.rstring;
	bool ret = false;
	if (_tcsrchr(rb.resval.rstring, _T('\''))) ret = true;	
	free(rb.resval.rstring);

	return ret;
}

bool isCmdTrans()
{
	struct resbuf rb;
	if (ads_getvar(_T("CMDNAMES"), &rb) != RTNORM) return false;	
	
	bool ret = false;
	if (_tcsrchr(rb.resval.rstring, _T('\''))) ret = true;	
	free(rb.resval.rstring);

	return ret;
}

BOOL haha()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return FALSE;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return FALSE;
	}

	return TRUE;
}

// This is command 'RELPOINT'
void RelPoint()
{
	// TODO: Implement the command
	ads_point pt1, pt2;
	int rc = GetPoint(NULL, _T("\n기준점: "), pt1);	
	if(rc != RTNORM) return;
	rc = GetPoint(pt1, _T("\n상대 좌표 [@x,y / @dist<angle]: "), pt2);	
	if(rc != RTNORM) return;
//	ads_printf("\n( %lf, %lf, %lf )", pt2[X], pt2[Y], pt2[Z]);

//-- by iknow... 2004.10.12 --//	요청사항.. mirror 등 명령중에는 2D점을 요구하므로. 에러발생..
	CString point;
	TCHAR buf[24] = _T("\0"), *pos = NULL;	
	struct resbuf rb;
	if (ads_getvar(_T("CMDNAMES"), &rb) == RTNORM) {	
		_tcscpy(buf, rb.resval.rstring);	
		if(pos=_tcschr(buf, _T('\''))) {	
			*pos=_T('\0');	
			if (!_tcsnicmp(buf, _T("MIRROR"), 24) || !_tcsnicmp(buf, _T("RECTANGLE"), 24))	
				point.Format(_T("%lf,%lf "), pt2[X], pt2[Y]);	
			else
				point.Format(_T("%lf,%lf,%lf "), pt2[X], pt2[Y], pt2[Z]);	
			icedPostCommand(point);
		}		
	}
	else
		ads_printf(_T("\n>> 결과 : %s\n투명 명령으로 사용하시기 바랍니다."), point);	
	free(rb.resval.rstring);
//	CString point;
//	point.Format("%lf,%lf,%lf ", pt2[X], pt2[Y], pt2[Z]);
//	if (isCmdTrans()) icedPostCommand(point);
//	else ads_printf("\n>> 결과 : %s\n투명 명령으로 사용하시기 바랍니다.", point);
}

// This is command 'PICKMID'
void PickMid()
{
	// TODO: Implement the command
	ads_point pt1, pt2;
	int rc = GetPoint(NULL, _T("\n첫번째 점: "), pt1);	
	if(rc!=RTNORM) return;
	rc = GetPoint(pt1, _T("\n두번째 점: "), pt2);	
	if(rc!=RTNORM) return;
	
//-- by iknow... 2004.10.12 --//	요청사항.. mirror 등 명령중에는 2D점을 요구하므로. 에러발생..
	CString point;
	TCHAR buf[24] = _T("\0"), *pos = NULL;	
	struct resbuf rb;
	if (ads_getvar(_T("CMDNAMES"), &rb) == RTNORM) {	
		_tcscpy(buf, rb.resval.rstring);	
		if(pos=_tcschr(buf, _T('\''))) {	
			*pos=_T('\0');	
			if (!_tcsnicmp(buf, _T("MIRROR"), 24) || !_tcsnicmp(buf, _T("RECTANGLE"), 24))	
				point.Format(_T("%lf,%lf "), 0.5*(pt1[X]+pt2[X]), 0.5*(pt1[Y]+pt2[Y]));	
			else
				point.Format(_T("%lf,%lf,%lf "), 0.5*(pt1[X]+pt2[X]), 0.5*(pt1[Y]+pt2[Y]), 0.5*(pt1[Z]+pt2[Z]));
			icedPostCommand(point);	
		}		
	}
	else
		ads_printf(_T("\n>> 결과 : %s\n투명 명령으로 사용하시기 바랍니다."), point);	
	free(rb.resval.rstring);
//	CString point;
//	if (isCmdTrans())	icedPostCommand(point);
//	else	ads_printf("\n>> 결과 : %f, %f, %f\n투명 명령으로 사용하시기 바랍니다.", tpt[0], tpt[1], tpt[2]);
//	point.Format("%lf,%lf,%lf ", 0.5*(pt1[X]+pt2[X]), 0.5*(pt1[Y]+pt2[Y]), 0.5*(pt1[Z]+pt2[Z]));
//	if (isCmdTrans()) icedPostCommand(point);
//	else ads_printf("\n>> 결과 : %s\n투명 명령으로 사용하시기 바랍니다.", point);
}

bool ladoDeepClone(const AcDbObjectId& idOld, AcDbObjectId& idNew)
{
	Acad::ErrorStatus es;
	AcDbObjectId idBTR;
	AcDbBlockTable* pTable;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return false;
	pTable->getAt(ACDB_MODEL_SPACE, idBTR);
	pTable->close();
	if (es != Acad::eOk) return false;

	AcDbObjectIdArray idArr;
	idArr.append(idOld);
	AcDbIdMapping idMap;
	es = acdbCurDwg()->deepCloneObjects(idArr, idBTR, idMap);
	if (es != Acad::eOk) return false;

	AcDbIdPair idPair(idOld, AcDbObjectId::kNull, true, false, true);
	if (idMap.compute(idPair)) idNew = idPair.value();

	return true;
}

// This is command 'ROTATE_COPY'
void RotateCopy()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 회전하여 복사하기 (Rotate Copy)... "));	
	if(!haha()) return;
	
	ads_name ssname, ename;
	ads_real angle;
	ads_point Pt1, Pt2;
	AcGeVector3d Zaxis(0.0, 0.0, 1.0);
	AcGeMatrix3d matRotate, matTranslate;

	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if(rc != RTNORM) {ads_ssfree(ssname); return;}
	rc = GetPoint(NULL, _T("\n기준점: "), Pt1);	
	if(rc != RTNORM) {ads_ssfree(ssname); return;}
	ads_printf(_T("\n각도 <%.2lf>: "), oldAngle);	
	rc = GetAngle(Pt1, NULL, &angle);
	if(rc == RTCAN) {ads_ssfree(ssname); return;}
	if(rc != RTNORM) angle = oldAngle;
	rc = GetPoint(Pt1, _T("\n이동점: "), Pt2);	
	if(rc != RTNORM) {ads_ssfree(ssname); return;}
	oldAngle = angle;

	matRotate.setToRotation(angle, Zaxis, asPnt3d(Pt1));
	AcGeVector3d vector(Pt2[X]-Pt1[X], Pt2[Y]-Pt1[Y], 0.0);
	matTranslate.setToTranslation(vector);

	AcDbObjectId eId, newId;
	AcDbEntity *pEnt;//, *pObj;
	long length;
	ads_sslength(ssname, (Adesk::Int32*)&length);
	for(int i=0; i<length; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(eId, ename) != Acad::eOk) continue;

	//	if (acdbOpenObject(pObj, eId, AcDb::kForRead) != Acad::eOk) continue;
	//	pEnt = AcDbEntity::cast(pObj->clone());
	//	pObj->close();
	//	if(pEnt==NULL) break;
		if (!ladoDeepClone(eId, newId)) continue;
		if (acdbOpenObject(pEnt, newId, AcDb::kForWrite) != Acad::eOk) continue;
		pEnt->transformBy(matRotate);
		pEnt->transformBy(matTranslate);
	//	PostToDb(pEnt);
		pEnt->close();
	}
	ads_ssfree(ssname);
}

// This is command 'OFFSET_MOVE'
void OffsetMove()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 간격 띄워 이동하기 (Offset Move)... "));	
	if(!haha()) return;
	
	ads_name ename;//, ssname;
	ads_real dist;
	ads_point pt1, pt2;
//	AcDbObjectId eId;
//	AcDbEntity *pObj;
//	AcGeMatrix3d matTranslate;

	CheckCmdEcho(FALSE);

//	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
//	if(rc == RTCAN) return;
	ads_printf(_T("\n띄울 거리 <%.2lf>: "), oldDist);	
	int rc = ads_getreal(NULL, &dist);
	if(rc == RTCAN) return;
	if(rc != RTNORM) dist = oldDist;
	if(dist==0.0) return;	//-- by iknow... 2003.05.22 --//
	oldDist = dist;
	while(1) {
		rc = EntSel(_T("\n이동할 객체 선택: "), ename, pt1);	
		if(rc != RTNORM) break;
		rc = GetPoint(pt1, _T("\n방향: "), pt2);	
		if(rc != RTNORM) break;

		ads_command(RTSTR, _T("offset"), RTREAL, dist, RTENAME, ename, RTPOINT, pt2, RTSTR, _T(""), RTNONE);	
		ads_command(RTSTR, _T("erase"), RTENAME, ename, RTSTR, _T(""), RTNONE);	
/*		Acad::ErrorStatus es = acdbGetObjectId(eId, ename);
		acdbOpenObject(pObj, eId, AcDb::kForWrite);
		AcGeVector3d vector = ;
		pObj->transformBy(matTranslate);
		PostToDb(pObj);
		pObj->close();
*/	}
}

// This is command 'REF_SCALE_CHANGE'
void RefScaleChange()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 객체 축척 참조 변경 (Referenced Scale Change)... "));	
	if(!haha()) return;

	CheckCmdEcho(FALSE);

	ads_name ssname;//,ename;
	ads_point pt1;
	ads_real rel1, rel2;

	while(1) {
		int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
		if(rc != RTNORM) {ads_ssfree(ssname); break;}
		rc = GetPoint(NULL, _T("\n기준점: "), pt1);	
		if(rc != RTNORM) {ads_ssfree(ssname); break;}
		rc = GetDist(pt1, _T("\n참조 기준 길이: "), &rel1);	
		if(rc != RTNORM) {ads_ssfree(ssname); break;}
		rc = GetDist(pt1, _T("\n참조 축척 길이: "), &rel2); 
		if(rc != RTNORM) {ads_ssfree(ssname); break;}
//		if(rc == RTNORM) scale = oldScale;
//		oldScale = scale;
		ads_command(RTSTR, _T("scale"), RTPICKS, ssname, RTSTR, _T(""), RTPOINT, pt1, RTSTR, _T("r"),	
			RTREAL, rel1, RTREAL, rel2, RTNONE);
		ads_ssfree(ssname);
	}
}

// This is command 'SCALE_CHANGE'
void ScaleChange()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 객체 축척 변경 (Scale Change)... "));	
	if(!haha()) return;

	CheckCmdEcho(FALSE);

	ads_name ssname;//,ename;
	ads_point pt1;
	ads_real scale;
//	long length;

	while(1) {
		int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
		if(rc != RTNORM) {ads_ssfree(ssname); break;}
		rc = GetPoint(NULL, _T("\n기준점: "), pt1);	
		if(rc != RTNORM) {ads_ssfree(ssname); break;}
		ads_printf(_T("\n새 축척 <%.2lf>: "), oldScale);	
		rc = ads_getreal(NULL, &scale);
		if(rc == RTCAN) {ads_ssfree(ssname); break;}
		if(rc != RTNORM) scale = oldScale;
		oldScale = scale;
		ads_command(RTSTR, _T("scale"), RTPICKS, ssname, RTSTR, _T(""), RTPOINT, pt1,	
			RTREAL, scale, RTNONE);
	/*	ads_sslength(ssname, (Adesk::Int32*)&Length);
		for(int i=0; i<length; i++) {
			ads_ssname(ssname, i, ename);
			ads_command(RTSTR, "scale", RTENAME, ename, RTPOINT, pt1, RTREAL, scale, RTNONE);
		}*/
		ads_ssfree(ssname);
	}
}

// This is command 'OVERTURN_COPY'
void OverturnCopy()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 중첩 순서대로 복사 (Overturn Copy)..."));	
	if(!haha()) return;

	ads_name ssname;
	ads_point pt1, pt2;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ssname), rc2;
	if(rc!=RTNORM) return;

	TCHAR buf[16];				//-- by iknow... 2003.05.22 --//
	bool loop = false;			
	ads_initget(0, _T("Multi"));	

	rc = GetPoint(NULL, _T("\n<기준점>/다중(M): "), pt1);	
	switch(rc) {
	case RTKWORD:
		ads_getinput(buf);			//-- by iknow... 2003.05.22 --// 
		if (_tcsicmp(buf, _T("Multi")))		
		{
			ads_ssfree(ssname);
			return;
		}
		rc2 = GetPoint(NULL, _T("\n기준점: "), pt1);	
		loop = true;
	case RTNORM:
		rc2 = GetPoint(pt1, _T("\n다음점: "), pt2);		
		break;
	default:
		ads_ssfree(ssname);
		return;
	}

	do		//-- by iknow... 2003.05.22 --// 다중 복사 구현이 안돼 있어 수정...
	{		
		ads_name ename;
		AcDbObjectId eId, newId;
//		AcDbObject *pObj;
		AcDbEntity *pEnt;
		AcGeVector3d vector(pt2[X]-pt1[X], pt2[Y]-pt1[Y], pt2[Z]-pt1[Z]);
		long length;
		ads_sslength(ssname, (Adesk::Int32*)&length);
		for (int i=0; i<length; i++) {
			ads_ssname(ssname, length-i-1, ename);
			if (acdbGetObjectId(eId, ename) != Acad::eOk) continue;
			
			//	if (acdbOpenObject(pObj, eId, AcDb::kForRead) != Acad::eOk) continue;
			//	pEnt = AcDbEntity::cast(pObj->clone());
			//	pObj->close();
			//	if(pEnt==NULL) break;
			if (!ladoDeepClone(eId, newId)) continue;
			if (acdbOpenObject(pEnt, newId, AcDb::kForWrite) != Acad::eOk) continue;
			pEnt->transformBy(AcGeMatrix3d::translation(vector));
			//	PostToDb(pEnt);
			pEnt->close();
		}
	}	//-- by iknow... 2003.05.22 --//

	while (loop && GetPoint(pt1, _T("\n다음점: "), pt2)!=RTCAN);

	ads_ssfree(ssname);
}

void Line_To_Pline();

// This is command 'CPLINETOPLINE'
void LineToPline()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> 선을 폴리선으로 (Line To Pline).."));	
	if (!haha()) return;

	CheckCmdEcho(TRUE);		//-- by iknow... 2004.02.18 --//	에러메시지 숨김..

	struct resbuf rb;
	if (ads_getvar(_T("FILLETRAD"), &rb) != RTNORM) return; 	
	ads_real dOldRad = rb.resval.rreal;
	rb.resval.rreal = 0.0;
	if (ads_setvar(_T("FILLETRAD"), &rb) != RTNORM) return;		

	Line_To_Pline();

	CheckCmdEcho(FALSE);	//-- by iknow... 2004.02.18 --//

	rb.resval.rreal = dOldRad;
	if (ads_setvar(_T("FILLETRAD"), &rb) != RTNORM) return;		
}


//-- by iknow... 2004.02.18 --//	renewal...
//
void Line_To_Pline()
{
	ads_name ename, ssname;
	while(true) {
		ads_printf(_T("\nPline으로 연결할 선 객체 선택..."));	
		if(ads_ssget(NULL, NULL, NULL, NULL, ssname)!=RTNORM)	return;
		if(ads_ssname(ssname, 0, ename)==RTNORM) {
			ads_command(RTSTR, _T("PEDIT"),		
				RTENAME, ename, 
				RTSTR, _T("Y"), RTSTR, _T("J"),		
				RTPICKS, ssname,
				RTSTR, _T(""), RTSTR, _T(""),	
				RTNONE);
		}
		ads_ssfree(ssname);
	}
}
//
//void Line_To_Pline()
//{
//	ads_point pt;
//	ads_name ename1, ename2;
//
//-- by iknow... 2003.05.22 --// 기존 다중선택방식 사용가능하도록 추가.
//	char buf[16];
//	ads_initget(0, "Multi");	
//	int ret = ads_entsel("\n처음 객체 선택 / 다중(M): ", ename1, pt);
//	if (ret==RTKWORD &&	ads_getinput(buf)==RTNORM && !stricmp(buf, "Multi"))
//	{
//		ads_name ssname;
//		ads_printf("\nPline으로 연결할 선객체 선택..");
//		if (ads_ssget(NULL, NULL, NULL, NULL, ssname)==RTNORM)
//		{
//			if (ads_ssname(ssname, 0, ename1)==RTNORM)
//			{
//				ads_command(RTSTR, "PEDIT", 
//							RTENAME, ename1, 
//							RTSTR, "Y", RTSTR, "J", 
//							RTPICKS, ssname, 
//							RTSTR, "", RTSTR, "",
//							RTNONE);
//			}
//			ads_ssfree(ssname);
//		}
//		return;
//	}
//	else	if(ret!=RTNORM)	return;
//
//	if (ads_entsel("\n 처음 객체 선택 : ", ename1, pt) != RTNORM) return;
//	ads_command(RTSTR, "_.undo", RTSTR, "begin", RTNONE);
//
//	int rc;
//	rc = ads_command(RTSTR, "pedit", RTENAME, ename1, RTSTR, "y", RTSTR, "", RTNONE);
//	if (rc != RTNORM) return;
//
//	rc = ads_entlast(ename1);
//	if (rc != RTNORM) return;
//
//	ads_command(RTSTR, "_.undo", RTSTR, "end", RTNONE);
//
//	struct resbuf *pRbChain = ads_buildlist(RTPOINT, pt, RTNONE);
//
//	bool bFirst = true;
//	while (1) {
//		ads_initget(0, "U");
//		rc = ads_entsel("\n <다음 객체 선택>/취소(U) : ", ename2, pt);
//		if (rc == RTKWORD) {
//			ads_command(RTSTR, "_.undo", RTSTR, "1", RTNONE);
//			if (pRbChain->rbnext) {
//				struct resbuf *pRb = pRbChain;
//				pRbChain = pRb->rbnext;
//				pRb->rbnext = NULL;
//				ads_relrb(pRb);
//				continue;
//			} else break;
//		} else if (rc != RTNORM) break;
//
//		ads_command(RTSTR, "_.undo", RTSTR, "begin", RTNONE);
//
//		ads_point ptTemp;
//		ads_point_set(pRbChain->resval.rpoint, ptTemp);
//
//		rc = ads_command(RTSTR, "fillet", RTPOINT, ptTemp, RTENAME, ename2, RTNONE);
//		if (rc != RTNORM) break;
//
//		// 아래꺼 안해도 된다. fillet/champer의 놀라운 기능!!!
//		rc = ads_command(RTSTR, "pedit", RTENAME, ename1, RTSTR, "j",
//						RTENAME, ename2, RTSTR, "", RTSTR, "", RTNONE);
//		if (rc != RTNORM) break;
//
//		ads_command(RTSTR, "_.undo", RTSTR, "end", RTNONE);
//
//		// 방금전에 찍은 점을 rb chain의 맨 앞에 넣는다!!!
//		struct resbuf* pRbTemp = ads_newrb(RTPOINT);
//		ads_point_set(pt, pRbTemp->resval.rpoint);
//		pRbTemp->rbnext = pRbChain;
//		pRbChain = pRbTemp;
//	}
//
//	ads_relrb(pRbChain);
//}

//

void AllErase()
{
	ads_printf(_T("\n>> 모두 삭제 (All Erase).."));	
	if (!haha()) return;

	CheckCmdEcho(FALSE);

	TCHAR kwd[8];	
	ads_initget(0, _T("Yes No"));	
	int rc = ads_getkword(_T("\n현재 도면의 모든 객체를 삭제하시겠습니까 ? <Yes>/No : "), kwd);	
	if (rc == RTNONE) _tcscpy(kwd, _T("Yes"));	
	else if (rc != RTNORM) return;

	if (_tcsicmp(kwd, _T("Yes")) == 0) ads_command(RTSTR, _T("erase"), RTSTR, _T("all"), RTSTR, _T(""), RTNONE);	
}

/////////////////////////////////////////////////////////////////////////////
// from... CpMaBaseFunc

void ColorExceptOff()
{
	if(!haha()) return;
	maCEO	ma;
	ma.Run();
}

void ColorSelectOff()
{
	if(!haha()) return;
	maCSF	ma;
	ma.Run();
}

void ColorSelectOn()
{
	if(!haha()) return;
	maCSN	ma;
	ma.Run();
}

void ColorErase()
{
	if(!haha()) return;
	maCE	ma;
	ma.Run();
}

void LayerErase()
{
	if(!haha()) return;
	maLE	ma;
	ma.Run();
}

void BlockErase()
{
	if(!haha()) return;
	maBE	ma;
	ma.Run();
}

void BlockCount()
{
	if(!haha()) return;
	maBCT	ma;
	ma.Run();
}

void BlockChange()
{
	if(!haha()) return;
	maBCH	ma;
	ma.Run();
}

void MultiBreak()
{
	if(!haha()) return;
	maMB	ma;
	ma.Run();
}

void MultiBreak2()
{
	if(!haha()) return;
	maMB2	ma;
	ma.Run();
}

void MultiCopy()
{
	if(!haha()) return;
	maMC	ma;
	ma.Run();
}

void MultiBlockInsert()
{
	if(!haha()) return;
	maMBI	ma;
	ma.Run();
}

void MultiMove()
{
	if(!haha()) return;
	maMM	ma;
	ma.Run();
}

void MultiOffset()
{
	if(!haha()) return;
	maMO	ma;
	ma.Run();
}

void MultiStretch()
{
	if(!haha()) return;
	maMS	ma;
	ma.Run();
}

void MultiTrim()
{
	multi_trim();
}

void MultiFillet()
{
	multi_fillet();
}

void MultiExtend()
{
	multi_extend();
}

void MultiStretch2()
{
	multi_stretch2();
}

void LayerCopy()
{
	if(!haha()) return;
	maLMC func;
	func.Run();
}

void LayerMove()
{
	if(!haha()) return;
	maLMM func;
	func.Run();
}

void Hatch2Boundary()
{
	ads_printf(_T("\n>> 해치에서 경계 생성..."));
	
	if(!haha()) return;

	AcDbObjectIdArray HatIdArray;
	acutPrintf(_T("\n해치 객체를 선택하세요 : "));

	AcRxClass* pDesc[] = { AcDbHatch::desc() };
	if (GetEntitySelection(HatIdArray, pDesc, 1) != Acad::eOk)	return;

	AcDbObjectIdArray BoundArray;;
	int nLen = HatIdArray.length();
	for(int i=0;i<nLen;i++)
		CHatchTrim::Hatch2Boundary(HatIdArray[i], BoundArray);
}

void HatchTrim()
{
	ads_printf(_T("\n>> 해치 트림..."));
	
	if(!haha()) return;

	// 설정.
	VarSetShort(_T("CMDECHO"), 0);

	CHatchTrim func;
	func.Run();

	// 복원..
	VarSetShort(_T("CMDECHO"), 1);
}

void ChamferCorner()
{
	ads_printf(_T("\n>> 가각 정리...\n"));	// Unicode 2006.05
	
	if(!haha()) return;

	double dChamferA, dChamferB, dChamferC, dChamferD;
	int nChamMode, nTrimMode, nOsmode;
	VarGetReal(_T("CHAMFERA"), dChamferA); // 첫번재 모따기 거리 : 모따기 모드 0일때 사용
	VarGetReal(_T("CHAMFERB"), dChamferB); // 두번재 모따기 거리 : 모따기 모드 0일때 사용
	VarGetReal(_T("CHAMFERC"), dChamferC); // 모따기 길이 : 모따기 모드 1일때 사용
	VarGetReal(_T("CHAMFERD"), dChamferD); // 모따기 각도 : 모따기 모드 1일때 사용
	VarGetShort(_T("CHAMMODE"), nChamMode);// 모따기를 작성하는 입력 방법 : 0이면 두개의 모따기 거리, 1이면 모따기 길이와 각도
	VarGetShort(_T("TRIMMODE"), nTrimMode);// 모따기와 모깎기에 대해 선택된 모서리를 자를지 여부를 조정한다. 
	VarGetShort(_T("OSMODE"), nOsmode);    

	VarSetShort(_T("CMDECHO"), 0);
	VarSetShort(_T("CHAMMODE"), 0); //두 거리 입력 방식
	VarSetShort(_T("TRIMMODE"), 1); //자름
	VarSetShort(_T("OSMODE"), 512);
	
	CChamferCorner func;
	func.Run();

	VarSetReal(_T("CHAMFERA"), dChamferA);
	VarSetReal(_T("CHAMFERB"), dChamferB);
	VarSetReal(_T("CHAMFERC"), dChamferC);
	VarSetReal(_T("CHAMFERD"), dChamferD);
	VarSetShort(_T("CHAMMODE"), nChamMode);
	VarSetShort(_T("TRIMMODE"), nTrimMode);
	VarSetShort(_T("OSMODE"), nOsmode);	

	VarSetShort(_T("CMDECHO"), 1);
}

void MultiBreakOne()
{
	if(!haha()) return;
	maMBO	ma;
	ma.Run();
}

void MultiBreakOne2()
{
	if(!haha()) return;
	maMBO2	ma;
	ma.Run();
}





