#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "extDxfLib.h"
//#include "cvar.h"
//#include "swlock.h"
//#include "CpMacro.h" // added by lado

//#include "postToDb.h"
#include "TextFunc.h" // added by lado


extern double _HMAR, _VMAR;
extern int _getReal(TCHAR msg[], double& _VAL);

void _TextBoxDraw(ads_name& ssname, long count);

void TextBoxDraw()
{
	ads_printf(_T("\n>> Text Box Draw..")); 

	if(!CheckFunction()) return;		//-- by iknow... 2004.02.17 --//

	ads_name ssname;
	int status;
	struct resbuf *filter;
	TCHAR msg[256];  

	_stprintf(msg, _T("\n수평여백<%.3lf>: "), _HMAR); 
	status = _getReal(msg, _HMAR);
	if (!status) return;
	_stprintf(msg, _T("\n수직여백<%.3lf>: "), _VMAR); 
	status = _getReal(msg, _VMAR);
	if (!status) return;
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
	//AcadCmdView(FALSE);
	CmdEchoOnOff(0); // modified by lado
	VarGetReal(_T("PLINEWID"), plinewid); 
	_TextBoxDraw(ssname, count);
	ads_ssfree(ssname);
	VarSetReal(_T("PLINEWID"), plinewid); 
	//AcadCmdView(TRUE);
	CmdEchoOnOff(1); // modified by lado

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);		//-- by iknow... 2004.08.23 --//
}

void _TextBoxDraw(ads_name& ssname, long count)
{
	AcDbText *pText=NULL;
	AcDbMText *pMText = NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	BOOL ISMTEXT;
	ads_name ename;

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
			ads_point p, pt1, pt2, pt3, pt4;

			pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
			if (pMText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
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
			//Box Draw
			
			ang2 = ang1 - PI / 2;
			ang3 = ang1 + PI / 2;
			ang4 = ang1 + PI;

			ads_polar(p, ang3, _VMAR, pt2);
			ads_polar(pt2, ang4, _HMAR, pt1);
			width = width + _HMAR * 2;
			height = height + _VMAR * 2;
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
		} else {
			pText = (AcDbText *)AcDbEntity::cast(pEnt);
			if (pText == NULL) {
				pEnt->close();
				ads_printf(_T("\n<*ERROR*> : Casting fail.")); 
				return;
			}
			pEnt->close();

			//Box Draw
			struct resbuf *rb, *ls;
			ads_point p, pt1, pt2, pt3, pt4;
			rb = ads_entget(ename);
			
			ads_textbox(rb, pt1, pt2);
			double height, width, ang1, ang2, ang3, ang4;
			height = pt2[Y];
			width = pt2[X];
			ls = dxf(rb, 10);
			ads_point_set(ls->resval.rpoint, p);
			ls = dxf(rb, 50);
			ang1 = ls->resval.rreal;
			ang2 = ang1 + PI / 2;
			ang3 = ang1 - PI / 2;
			ang4 = ang1 + PI;

			ads_polar(p, ang3, _VMAR, pt2);
			ads_polar(pt2, ang4, _HMAR, pt1);
			width = width + _HMAR * 2;
			height = height + _VMAR * 2;
			ads_polar(pt1, ang1, width, pt2);
			ads_polar(pt1, ang2, height, pt4);
			ads_polar(pt2, ang2, height, pt3);
			//ads_command(RTSTR, "pline", RTPOINT, pt1, RTPOINT, pt2, 
			//	RTPOINT, pt3, RTPOINT, pt4, RTSTR, "c", 0);
			ads_relrb(rb);
			AcDbPolyline *pPoly = new AcDbPolyline;
			pPoly->addVertexAt(0, asPnt2d(pt1));
			pPoly->addVertexAt(1, asPnt2d(pt2));
			pPoly->addVertexAt(2, asPnt2d(pt3));
			pPoly->addVertexAt(3, asPnt2d(pt4));
			pPoly->setClosed(Adesk::kTrue);
			pPoly->setThickness(0);
			postToDb(pPoly);
		}
	}
}