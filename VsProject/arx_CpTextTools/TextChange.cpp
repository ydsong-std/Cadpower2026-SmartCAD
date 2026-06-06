#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "CpMacro.h" // added by lado


//#include "postToDb.h"


#include "DlgTC.h"



void _TextChange(ads_name& ssname, long count);


//-- by iknow... 2006.9.5 --// 
// 대화상자 기반 수정됨....
void TextChange()
{
	ads_printf(_T("\n>> 문자 내용 편집 (Text Change) ..."));  

	if(!CheckFunction())	return;

	ads_name ssname;
	int status;
	struct resbuf *filter;

	ads_printf(_T("\n>> Text Change.."));  
	filter = ads_buildlist(-4, _T("<or"), 
		RTDXF0, _T("TEXT"), 
		RTDXF0, _T("MTEXT"), 
		-4, _T("or>"), 
		NULL);
	if (!filter)
	{
		ads_printf(_T("\n필터 초기화 실패...")); 
		return;
	}
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);

	long count;
	if ( status != RTNORM || ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM )
	{
		ads_ssfree(ssname);
		return;
	}
	if (count == 0) 
	{
		ads_printf(_T("\n선택된 문자 객체가 없습니다..."));
		return;
	}

	VarSetShort(_T("CMDECHO"), 0);

	DlgTC dlg;
	dlg.SetSSname(ssname);
	dlg.DoModal();

	VarSetShort(_T("CMDECHO"), 1); 

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
}



//-- by iknow... 2005.12.7 --// 명령행 기반 이전 명령. 추후 삭제 예정...
void TextChange_()
{
	ads_printf(_T("\n>> Text Change..")); 

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	int status;
	struct resbuf *filter;

	filter = ads_buildlist(-4, _T("<or"), 
		RTDXF0, _T("TEXT"), 
		RTDXF0, _T("MTEXT"), 
		-4, _T("or>"), 
		NULL);
	if (!filter) {
		ads_fail(_T(" 필터 초기화 실패...\n")); 
		return;
	}
	status = ads_ssget(NULL, NULL, NULL, filter, ssname);
	ads_relrb(filter);
	long count;
	if (status != RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) {
		ads_ssfree(ssname);
		return;
	}
	if (count == 0) return;

	double plinewid;
	AcCmColor cm;
	cm = acdbCurDwg()->cecolor();
	//AcadCmdView(FALSE);
	CmdEchoOnOff(0); // modified by lado
	VarGetReal(_T("PLINEWID"), plinewid); 
	_TextChange(ssname, count);
	ads_ssfree(ssname);
	VarSetReal(_T("PLINEWID"), plinewid); 
	//AcadCmdView(TRUE);
	CmdEchoOnOff(1); // modified by lado
	acdbCurDwg()->setCecolor(cm);

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);		//-- by iknow... 2004.08.23 --//
}

void _TextChange(ads_name& ssname, long count)
{
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	BOOL ISMTEXT;
	ads_name ename, lname;
	TCHAR *str, newstr[256]; 
	int status;

	AcCmColor cm;
	cm.setColorIndex(1);
	acdbCurDwg()->setCecolor(cm);
	VarSetReal(_T("PLINEWID"), 0); 
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);

		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : ObjectID를 획득하지 못했습니다.")); 
			return;
		}
		if (acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> : Entity를 획득하지 못했습니다.")); 
			return;
		}
		if (pEnt->isKindOf(AcDbText::desc())) ISMTEXT = FALSE;
		else ISMTEXT = TRUE;

		if (ISMTEXT) {
			double height, width, ang1, ang2, ang3, ang4;
			struct resbuf *rb=NULL, *ls=NULL;
			ads_point p, pt1, pt2, pt3, pt4;

			pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
			if (pMText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
			str = pMText->contents();
			height = pMText->actualHeight();
			width = pMText->actualWidth();
			ang1 = pMText->rotation();
			//ads_point_set(asDblArray(pMText->location()), p);
			AcGePoint3dArray Grip;
			AcDbMText::AttachmentPoint attach = pMText->attachment();
			pMText->getBoundingPoints(Grip);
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
			pEnt->close();
			//Virtual Box Draw
			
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
			//ads_command(RTSTR, "pline", RTPOINT, pt1, RTPOINT, pt2, 
			//	RTPOINT, pt3, RTPOINT, pt4, RTSTR, "c", 0);
			AcDbPolyline *pPoly = new AcDbPolyline;
			pPoly->addVertexAt(0, asPnt2d(pt1));
			pPoly->addVertexAt(1, asPnt2d(pt2));
			pPoly->addVertexAt(2, asPnt2d(pt3));
			pPoly->addVertexAt(3, asPnt2d(pt4));
			pPoly->setClosed(Adesk::kTrue);
			pPoly->setThickness(0);
			postToDb(pPoly);
			ads_entlast(lname);
			///////////////////////////////////////////////////
			ads_printf(_T("\nMTEXT New Line Code : \\P")); 
			ads_printf(_T("\n현재의 문자열: %s"), str); 
			free(str); 
			newstr[0] = _T('\0'); 
			status = ads_getstring(1, _T("\n새로운 문자열: "), newstr); 
			ads_entdel(lname);

			if (status == RTCAN) return;
			if (!_tcscmp(newstr, _T("")))	continue;	//-- by iknow... 2003.05.23 --// 

			if (status != RTNORM) continue;
			if (!newstr[0]) ads_entdel(ename);
			else {
				acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite);
				pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
				pMText->setContents(newstr);
				pEnt->close();
			}
		} else {
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (pText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
			str = pText->textString();
			pEnt->close();

			//Virtual Box Draw
			struct resbuf *rb=NULL;
			ads_point p, pt1, pt2, pt3, pt4;
			rb = ads_entget(ename);
			ads_textbox(rb, pt1, pt2);
			ads_relrb(rb);

			acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite);
			pText = (AcDbText *)AcDbEntity::cast(pEnt);

			double height, width, ang1, ang2, ang3, ang4;
			height = pt2[Y];
			width = pt2[X];
			ads_point_set(asDblArray(pText->position()), p);
			ang1 = pText->rotation(); 
			ang2 = ang1 + PI / 2;
			ang3 = ang1 - PI / 2;
			ang4 = ang1 + PI;
			pEnt->close();

			ads_polar(p, ang3, height*0.4, pt2);
			ads_polar(pt2, ang4, height*0.4, pt1);
			width = width + height * 0.8;
			height = height + height * 0.8;
			ads_polar(pt1, ang1, width, pt2);
			ads_polar(pt1, ang2, height, pt4);
			ads_polar(pt2, ang2, height, pt3);
			//ads_command(RTSTR, "pline", RTPOINT, pt1, RTPOINT, pt2, 
			//	RTPOINT, pt3, RTPOINT, pt4, RTSTR, "c", 0);
			AcDbPolyline *pPoly = new AcDbPolyline;
			pPoly->addVertexAt(0, asPnt2d(pt1));
			pPoly->addVertexAt(1, asPnt2d(pt2));
			pPoly->addVertexAt(2, asPnt2d(pt3));
			pPoly->addVertexAt(3, asPnt2d(pt4));
			pPoly->setClosed(Adesk::kTrue);
			pPoly->setThickness(0);
			postToDb(pPoly);
			ads_entlast(lname);
			////////////////////////////////////////////////////////

			ads_printf(_T("\n현재의 문자열: %s"), str); 
			free(str);
			newstr[0] = _T('\0'); 
			status = ads_getstring(1, _T("\n새로운 문자열: "), newstr); 
			ads_entdel(lname);

			if (status == RTCAN)	return;
			if (!_tcscmp(newstr, _T("")))	continue;	//-- by iknow... 2003.05.23 --//   
			if (status != RTNORM) continue;
			if (!newstr[0]) ads_entdel(ename);
			else {
				acdbOpenAcDbEntity(pEnt, objId, AcDb::kForWrite);
				pText = (AcDbText *)AcDbEntity::cast(pEnt);
				pText->setTextString(newstr);
				pEnt->close();
			}
		}
	}
}


