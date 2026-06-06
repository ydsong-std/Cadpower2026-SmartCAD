// made by lado

#include "stdafx.h"
#include "dbsymtb.h"
#include "dbents.h"
#include "TextUtil.h"
//#include "postToDb.h"

#define PI 3.14159265358979323846


AcDbObjectId getTextStyleId(ads_name ename)
{
	AcDbObjectId eId, tsId;
	AcDbObject* pObject;
	Acad::ErrorStatus es;
	
	es = acdbGetObjectId(eId, ename);
	if (es != Acad::eOk) 
		return AcDbObjectId::kNull;

	es = acdbOpenObject(pObject, eId, AcDb::kForRead);
	if (es != Acad::eOk) 
		return AcDbObjectId::kNull; 

	if (pObject->isKindOf(AcDbText::desc())) 
	{
		AcDbText* pText = AcDbText::cast(pObject);
		tsId = pText->textStyle();
	} 
	/*else if(pObject->isKindOf(AcDbMText::desc())) 
	{
		AcDbMText* pMText = AcDbMText::cast(pObject);
		tsId = pMText->textStyle();
	}*/

	pObject->close();
	
	return tsId;
}

AcDbObjectId getTextStyleId(CString textstyle)
{
	Acad::ErrorStatus      es;
	AcDbTextStyleTable *pTable;
	AcDbTextStyleTableIterator *pIter;
	AcDbTextStyleTableRecord *pRecord;

	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForWrite);
	if (es != Acad::eOk) return AcDbObjectId::kNull;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return AcDbObjectId::kNull;	
	}

	CString strTemp;
	AcDbObjectId objId = AcDbObjectId::kNull;
	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForWrite);
		if (es != Acad::eOk) break;

		TCHAR *str=NULL; 
		pRecord->getName(str);
		strTemp = str;
		free(str);
		
		if (!textstyle.CompareNoCase(strTemp)) {
			objId = pRecord->objectId();
			pRecord->close();
			break;
		}
		pRecord->close();
	}
	delete pIter;
	pTable->close();

	return objId;
}

//-- by iknow... 2004.02.17 --//	postToDb.h 수정본 사용...
//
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
//
//Acad::ErrorStatus PostToDb(AcDbEntity *pEnt, AcDbObjectId &eId)
//{
//	AcDbBlockTable *pBlockTable;
//	acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	AcDbBlockTableRecord *pBlockTableRecord;
//	pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
//	pBlockTable->close();
//	pBlockTableRecord->appendAcDbEntity(eId, pEnt);
//	pBlockTableRecord->close();
//	return Acad::eOk;
//}


BOOL GetDwgText(CString & text)
{
/*	ads_name ename;
	int status;
	ads_point pt;
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	char *str=NULL;

	while (1) {
		status = ads_entsel("\n문자 선택: ", ename, pt);
		if (status == RTCAN) return FALSE;
		if (status != RTNORM) continue;
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf("\n<*ERROR*> : ObjectID를 획득하지 못했습니다.");
			return FALSE;
		}
		if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf("\n<*ERROR*> : Entity를 획득하지 못했습니다.");
			return FALSE;
		}
		if (pEnt->isKindOf(AcDbText::desc())) break;
		if (pEnt->isKindOf(AcDbMText::desc())) break;
		pEnt->close();
	}

	if (pEnt->isKindOf(AcDbText::desc())) { //Text
		pText = (AcDbText *)AcDbEntity::cast(pEnt);
		if (pText == NULL) {
			pEnt->close();
			ads_printf("\n<*ERROR*> : Casting fail.(AcDbText)");
			return FALSE;
		}
		str = pText->textString();
		pEnt->close();
		//_removeTextSpecialCode(str);
	} else { //MText
		ads_printf("\n<*INFOMATION*> MText의 특수 코드들은 삭제되었습니다.");
		pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
		if (pMText == NULL) {
			pEnt->close();
			ads_printf("\n<*ERROR*> : Casting fail.(AcDbMText)");
			return FALSE;
		}
		str = pMText->contents();
		pEnt->close();
		_removeMTextSpecialCode(str);
	}
	if (*str) {
		text.Format("%s", str);
		free(str);
	} else text.Empty();
*/
	return TRUE;
}


//-- by iknow... 2007.5.3 --//  CommonArx AcSelection.h 사용..
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection)
//{
//	long length;
//	ads_sslength(selection, &length);
//	if(length == 0)	{
//		//ads_ssfree(selection);	//-- by iknow... 2007.5.3 --//
//		return Acad::eInvalidInput;
//	}
//	ads_name entName;
//	AcDbObjectId oId;
//	AcDbEntity* pEnt;
//	Acad::ErrorStatus es;
//	long rejected = 0;
//	for(long i=0; i<length; i++) {
//		ads_ssname(selection, i, entName);
//		acdbGetObjectId(oId, entName);
//		es = acdbOpenAcDbEntity(pEnt, oId, AcDb::kForRead);
//		if(es != Acad::eOk) {
//			//ads_ssfree(selection);	//-- by iknow... 2007.5.3 --//
//			return es;
//		}
//		if(pEnt->isKindOf(AcDbText::desc()) || pEnt->isKindOf(AcDbMText::desc()))
//			idArray.append(oId);
//		else
//			rejected++;
//		pEnt->close();
//	}
//	if(rejected > 0)
//		ads_printf(_T("%d 개의 객체가 필터처리 되었습니다!\n"), rejected); 
//	//ads_ssfree(selection);	//-- by iknow... 2007.5.3 --//
//	if(idArray.length() == 0)
//		return Acad::eInvalidInput;
//	return Acad::eOk;
//}
//
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray)
//{
//	//-- by iknow... 2007.5.3 --//
//	Acad::ErrorStatus es;
//	ads_name selection;
//	int rc = ads_ssget(NULL, NULL, NULL, NULL, selection);
//	if(rc != RTNORM)
//		es = Acad::eInvalidInput;
//	else
//		es = SelectEntity(idArray, selection);
//	if (selection)
//		ads_ssfree(selection);
//	return es;
//}
//
//Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray)
//{
//	ads_name ss;
//	int ret = ads_ssget(_T("_I"), NULL, NULL, NULL, ss);  
//	Acad::ErrorStatus es;
//	if(ret != RTNORM) {
//		es = SelectEntity(idArray);
//		if(es == Acad::eInvalidInput) {
//			ads_printf(_T("객체가 선택되지 않았습니다!\n")); 
//			return es;
//		}
//		if(es != Acad::eOk)
//			return es;
//	}
//	else {
//		es = SelectEntity(idArray, ss);
//		if(es == Acad::eInvalidInput) {
//			ads_printf(_T("객체가 선택되지 않았습니다!\n")); 
//			return es;
//		}			
//		if(es != Acad::eOk)
//			return es;
//	}
//	return Acad::eOk;
//}



bool GetTextString(AcDbObjectId objId, CString& rStr)
{
	AcDbEntity	*pEnt;
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead)!= Acad::eOk)		return false;
	bool ok = GetTextString(pEnt, rStr);
	pEnt->close();
	return ok;
}

bool GetTextString(const AcDbEntity* pEnt, CString& rStr)	//????
{
	if(!pEnt || !pEnt->isReadEnabled())		return false;

	int nStart, nEnd;
	TCHAR *pszBuf=NULL; 
	if (pEnt->isKindOf(AcDbText::desc()))  {
		AcDbText* pText = AcDbText::cast(pEnt);
		pszBuf = pText->textString();
		if (pszBuf) {
			rStr = pszBuf;
			free(pszBuf);
		}
	} else if(pEnt->isKindOf(AcDbMText::desc())) {
		AcDbMText* pMText = AcDbMText::cast(pEnt);
		pszBuf = pMText->contents();
		if (pszBuf) {
			rStr = pszBuf;
			free(pszBuf);
			if ((nStart=rStr.Find(_T(';')))!=-1) 
				rStr = rStr.Mid(nStart+1);
			if ((nEnd=rStr.Find(_T("\\f")))!=-1) 
				rStr = rStr.Mid(0, nEnd);
			if ((nEnd=rStr.Find(_T('}')))!=-1) 
				rStr = rStr.Mid(0, nEnd);
		}
	}
	else
		return false;
	return true;
}

bool SetTextString(AcDbObjectId objId, const TCHAR* pszStr) 
{
	if(!pszStr)		return false;

	AcDbEntity	*pEnt;
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)!= Acad::eOk)		return false;
	bool ok = SetTextString(pEnt, pszStr);
	pEnt->close();
	return ok;
}

bool SetTextString(AcDbEntity* pEnt, const TCHAR* pszStr) 
{
	if(!pEnt || !pEnt->isWriteEnabled() || !pszStr)		return false;

	CString strBuf;
	TCHAR *pszBuf=NULL; 
	if (pEnt->isKindOf(AcDbText::desc()))  {
		AcDbText* pText = AcDbText::cast(pEnt);
		pText->setTextString(pszStr);
	} else if(pEnt->isKindOf(AcDbMText::desc())) {
		AcDbMText* pMText = AcDbMText::cast(pEnt);
		pszBuf = pMText->contents();
		if(pszBuf) {
			strBuf = pszBuf;
			free(pszBuf);
			int nStart = strBuf.Find(_T(';')); 
			if (nStart)
				strBuf = strBuf.Left(nStart+1);
			strBuf = strBuf + pszStr + _T("}"); 
			pMText->setContents(strBuf);
		}
	}
	else
		return false;
	return true;
}

AcDbObjectId MakeTextBox(AcDbObjectId idText, int nClr)
{
	ads_point p, pt1, pt2, pt3, pt4;
	double height, width, ang1, ang2, ang3, ang4;

	AcDbObjectId idBox;
	AcDbEntity	*pEnt;
	if (acdbOpenObject(pEnt, idText, AcDb::kForWrite)!= Acad::eOk)	return idBox;
	if (pEnt->isKindOf(AcDbText::desc()))  {

		AcDbText* pText = AcDbText::cast(pEnt);
		if(pText==NULL)		return idBox;

		AcGePoint3d bpt = pText->position();
		ang1 = pText->rotation(); 
		pEnt->close();
		
		struct resbuf *rb=NULL;
		ads_name ename;
		acdbGetAdsName(ename, idText);
		rb = ads_entget(ename);
		ads_textbox(rb, pt1, pt2);
		ads_relrb(rb);		

		height = pt2[Y];
		width = pt2[X];
		ads_point_set(asDblArray(bpt), p);
		ang2 = ang1 + PI / 2;
		ang3 = ang1 - PI / 2;
		ang4 = ang1 + PI;
		
		ads_polar(p, ang3, height*0.4, pt2);
		ads_polar(pt2, ang4, height*0.4, pt1);
		width = width + height * 0.8;
		height = height + height * 0.8;
		ads_polar(pt1, ang1, width, pt2);
		ads_polar(pt1, ang2, height, pt4);
		ads_polar(pt2, ang2, height, pt3);

		AcDbPolyline *pPoly = new AcDbPolyline;
		pPoly->addVertexAt(0, asPnt2d(pt1));
		pPoly->addVertexAt(1, asPnt2d(pt2));
		pPoly->addVertexAt(2, asPnt2d(pt3));
		pPoly->addVertexAt(3, asPnt2d(pt4));
		pPoly->setClosed(Adesk::kTrue);
		pPoly->setThickness(0);
		pPoly->setColorIndex(nClr);
		postToDb(pPoly, idBox);
		return idBox;

	} else if(pEnt->isKindOf(AcDbMText::desc())) {
		AcDbMText* pMText = AcDbMText::cast(pEnt);
		if(pMText==NULL)		return idBox;

		height = pMText->actualHeight();
		width = pMText->actualWidth();
		ang1 = pMText->rotation();		
		AcGePoint3dArray Grip;
		pMText->getBoundingPoints(Grip);
		AcDbMText::AttachmentPoint attach = pMText->attachment();
		pEnt->close();

		switch (attach) {
		case AcDbMText::kTopLeft :
		case AcDbMText::kMiddleLeft :
		case AcDbMText::kBottomLeft :
			ads_point_set(asDblArray(Grip[0]), p);
			break;
		case AcDbMText::kTopCenter :
		case AcDbMText::kMiddleCenter :
		case AcDbMText::kBottomCenter :
			ads_point_set(asDblArray(Grip[0]), p);
			ads_polar(p, ang1, (Grip[0].distanceTo(Grip[1]) - width)/2, p);
			break;
		case AcDbMText::kTopRight :
		case AcDbMText::kMiddleRight :
		case AcDbMText::kBottomRight :
			ads_point_set(asDblArray(Grip[1]), p);
			ads_polar(p, ang1-PI, width, p);
			break;
		}
		ang2 = ang1 - PI / 2;
		ang3 = ang1 + PI / 2;
		ang4 = ang1 + PI;		
		ads_polar(p, ang3, height*0.1, pt2);
		ads_polar(pt2, ang4, height*0.1, pt1);
		width = width + height * 0.2;
		height = height + height * 0.2;
		ads_polar(pt1, ang1, width, pt2);
		ads_polar(pt1, ang2, height, pt4);
		ads_polar(pt2, ang2, height, pt3);
		
		AcDbPolyline *pPoly = new AcDbPolyline;
		pPoly->addVertexAt(0, asPnt2d(pt1));
		pPoly->addVertexAt(1, asPnt2d(pt2));
		pPoly->addVertexAt(2, asPnt2d(pt3));
		pPoly->addVertexAt(3, asPnt2d(pt4));
		pPoly->setClosed(Adesk::kTrue);
		pPoly->setThickness(0);
		pPoly->setColorIndex(nClr);
		postToDb(pPoly, idBox);
		return idBox;
	}else {
		pEnt->close();
		return idBox;
	}
}

//-- by iknow... 2004.07.28 --//
void MakeTextstyle(const TCHAR* lpszStyle, const TCHAR* lpszFont, const TCHAR* lpszBigFont) 
{
	Acad::ErrorStatus es;
	AcDbTextStyleTable	*pTbl = NULL;
	AcDbTextStyleTableRecord *pRec = NULL;

	es = acdbCurDwg()->getTextStyleTable(pTbl, AcDb::kForWrite);
	if (es != Acad::eOk)		return;
	if (!pTbl->has(lpszStyle)) {
		pRec = new AcDbTextStyleTableRecord;
		pRec->setName(lpszStyle);
		pRec->setTextSize(0);
		pRec->setXScale(1.0);
		pRec->setIsVertical(Adesk::kFalse);
		pRec->setObliquingAngle(0);
		pRec->setFileName(lpszFont);
		pRec->setBigFontFileName(lpszBigFont);		 
		if (pTbl->add(pRec)!=Acad::eOk) {
			delete pRec;
			pTbl->close();
			return;
		}
		pRec->close();	// 필수..
	}
	pTbl->close();
}


void DansunText()
{
	ads_printf(_T("\n>> 단선체로 쓰기")); 
//-- by iknow... 2006.6.8 --//	2007 부터 폰트파일 입력해야 함...
	MakeTextstyle(_T("whgtxt"), _T("txt.shx"), _T("whgtxt"));	
	//MakeTextstyle(_T("whgtxt"), _T(""), _T("whgtxt"));	
//
	ads_command(RTSTR, _T("dtext"), RTSTR, _T("s"), RTSTR, _T("whgtxt"), RTNONE); 
}
 
void BoksunText()
{
	ads_printf(_T("\n>> 복선체로 쓰기")); 
//-- by iknow... 2006.6.8 --//	2007 부터 폰트파일 입력해야 함...
	MakeTextstyle(_T("whgdtxt"), _T("romand.shx"), _T("whgdtxt")); 
	//MakeTextstyle(_T("whgdtxt"), _T(""), _T("whgdtxt")); 
//
	ads_command(RTSTR, _T("dtext"), RTSTR, _T("s"), RTSTR, _T("whgdtxt"), RTNONE); 
}

void BatangText()
{	
	ads_printf(_T("\n>> 바탕체로 쓰기")); 
	MakeTextstyle(_T("바탕체"), _T("바탕체"), _T("")); 
	ads_command(RTSTR, _T("dtext"), RTSTR, _T("s"), RTSTR, _T("바탕체"), RTNONE); 
}

void DodumText()
{
	ads_printf(_T("\n>> 돋움체로 쓰기")); 
	MakeTextstyle(_T("돋움체"), _T("돋움체"), _T("")); 
	ads_command(RTSTR, _T("dtext"), RTSTR, _T("s"), RTSTR, _T("돋움체"), RTNONE); 
}

void GulimText()
{
	ads_printf(_T("\n>> 굴림체로 쓰기")); 
	MakeTextstyle(_T("굴림체"), _T("굴림체"), _T("")); 
	ads_command(RTSTR, _T("dtext"), RTSTR, _T("s"), RTSTR, _T("굴림체"), RTNONE); 
}

