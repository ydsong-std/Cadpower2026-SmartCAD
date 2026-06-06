#include "stdafx.h"
#include "AcExtensionModule.h"
#include "tleDlg.h"
//#include "extDxfLib.h"
//#include "postToDb.h"
#include "textstyle.h"
#include "dbpl.h"
//#include "swlock.h"
//#include "isActiveCmd.h"
//#include "CVar.h"


void Make(CTLEDlg& dlg);

#define PI 3.14159265358979323846 // added by lado

//void CallTLE()
extern "C" void TextLibrary2()
{
	ads_printf(_T("\n>> TextLibrary2...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	
	
	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}
	CAcModuleResourceOverride thisResource;

	CTLEDlg dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	
	if (dlg.DoModal()==IDOK) {
		//AcadCmdView(FALSE);
		CmdEchoOnOff(0); // modified by lado
		Make(dlg);
		//AcadCmdView(TRUE);
		CmdEchoOnOff(1); // modified by lado
	}
}

void Make(CTLEDlg& dlg)
{
	//Get Dialog Data
	double height = dlg.m_height;
	BOOL boxchk = dlg.m_boxchk;
	double hmar = dlg.m_HMAR, vmar = dlg.m_VMAR;
	int halign = dlg.m_halign, valign = dlg.m_valign;
	CString textstyle = dlg.m_textstyle;
	CString text = dlg.m_text;

	struct resbuf scale;
	ads_getvar(_T("LTSCALE"), &scale); 
	height = height * scale.resval.rreal;

	ads_point pt;
	int status;
	double angle = 0;
	TCHAR msg[256]; 
	AcDbText *pText=NULL;
	while (1) {
		status = GetPoint(NULL, _T("\n위치: "), pt); 
		if (status != RTNORM) return;
		_stprintf(msg, _T("\n각도<%.2lf>: "), angle); 
		double rang;
		status = GetAngle(pt, msg, &rang);
		if (status == RTCAN) return;
		if (status == RTNORM) angle = rang;
		AcDbObjectId objId;
		objId = getTextStyleId(textstyle);
		pText = new AcDbText(asPnt3d(pt),
						text.GetBuffer(text.GetLength()),
						objId,
						height,
						angle);
		switch (halign) {
		case 0 : pText->setHorizontalMode(AcDb::kTextLeft); break;
		case 1 : pText->setHorizontalMode(AcDb::kTextCenter); break;
		case 2 : pText->setHorizontalMode(AcDb::kTextRight); break;
		}
		switch (valign) {
		case 0 : pText->setVerticalMode(AcDb::kTextBase); break;
		case 1 : pText->setVerticalMode(AcDb::kTextVertMid); break;
		case 2 : pText->setVerticalMode(AcDb::kTextTop); break;
		}
		pText->setAlignmentPoint(asPnt3d(pt));
		//	AcDb::kTextBase
		postToDb(pText, objId);
		if (boxchk) {
			ads_point p, pt1, pt2, pt3, pt4;
			ads_point_set(asDblArray(pText->position()), p);
			ads_name ename;
			Acad::ErrorStatus es;
			es = acdbGetAdsName(ename, objId);
			if (es != Acad::eOk) {
				ads_printf(_T("\n<*ERROR*> 개체ID로 부터 EName을 추출하지 못했음.")); 
				return; 
			}
			struct resbuf *rb=NULL;
			rb = ads_entget(ename);
			ads_textbox(rb, pt1, pt2);
			ads_relrb(rb);
			double th, tw, ang1, ang2, ang3, ang4;
			th = pt2[Y];
			tw = pt2[X];
			//각도 설정
			ang1 = angle;
			ang2 = ang1 + PI / 2;
			ang3 = ang1 - PI / 2;
			ang4 = ang1 + PI;
			tw = tw + hmar * 2;
			th = th + vmar * 2;
			//박스 네점 생성
			ads_polar(p, ang3, vmar, pt2);
			ads_polar(pt2, ang4, hmar, pt1);
			ads_polar(pt1, ang1, tw, pt2);
			ads_polar(pt1, ang2, th, pt4);
			ads_polar(pt2, ang2, th, pt3);

			//polyline box 생성
			AcDbPolyline *pPoly = new AcDbPolyline;
			pPoly->addVertexAt(0, asPnt2d(pt1));
			pPoly->addVertexAt(1, asPnt2d(pt2));
			pPoly->addVertexAt(2, asPnt2d(pt3));
			pPoly->addVertexAt(3, asPnt2d(pt4));
			pPoly->setClosed(Adesk::kTrue);
			pPoly->setThickness(0);
			postToDb(pPoly);
			pPoly->close();
		}//end if(boxchk)
		pText->close();
	}
}

