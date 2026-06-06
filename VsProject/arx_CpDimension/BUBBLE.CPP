#include "stdafx.h"
#include "bubbledlg.h"


/*	- blocked by iknow
#include "stdafx.h"
#include "math.h"
#include "AcExtensionModule.h"
#include "swlock.h"
#include "IsActiveCmd.h"
#include "cvar.h"
#include "extDxfLib.h"
#include "layer.h"
#include "cp8layer.h"
#include "dimplist.h"

#include "default.h"
#include "bubble.h"
#include "bubbledlg.h"
#include "drslayerdlg.h"
#include "drsdlg.h"
*/


void _bubbleDraw(CBubbleDlg& _BD);
void _bubbleDrawWin(CBubbleDlg& _BD);
void perpendicular(ads_point spt, ads_point ept, ads_point& rpt);	//added by iknow


void BubbleDraw()
{
	ads_printf(_T("\n>> 풍선 그리기.."));	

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

	CTemporaryResourceOverride thisResource;
	AcDbObjectId oldlayerid;
	int osmode, ortho;

//	oldlayerid = getcurrentlayer(); //현재 레이어 기억....
	oldlayerid = acdbCurDwg()->clayer();

	VarGetShort(_T("OSMODE"), osmode);	
	VarGetShort(_T("ORTHOMODE"), ortho);	

	CBubbleDlg _BD(CWnd::FromHandle(adsw_acadMainWnd()));


	if (_BD.DoModal() != IDOK) {
//		setlayer(oldlayerid); //이전 레이어 복원...
		acdbCurDwg()->setClayer(oldlayerid);
		VarSetShort(_T("OSMODE"), osmode);	
		VarSetShort(_T("ORTHOMODE"), ortho);	
		return;
	}
//	AcadCmdView(FALSE);
	VarSetShort(_T("cmdecho"), 0);	
	

	TCHAR kwd[10]=_T("W\0");	
	ads_initget(0, _T("W S"));	
	int status = ads_getkword(_T("\n선택(S)/<영역지정(W)>: "), kwd);	
	if (status != RTCAN && status != RTNORM) {
		status = RTNORM;
		_tcscpy(kwd, _T("W"));	
	}
	if (status == RTNORM) {
		if (_totupper(kwd[0] == _T('W')))	
			_bubbleDrawWin(_BD);
		else _bubbleDraw(_BD);
	}

//	AcadCmdView(TRUE);
	VarSetShort(_T("cmdecho"), 1);	

//	setlayer(oldlayerid); //이전 레이어 복원...
	acdbCurDwg()->setClayer(oldlayerid);
	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);	
}

bool _getInputText(TCHAR inputText[], TCHAR Alpha[], TCHAR Digit[], int& _num)	
{
	TCHAR nText[256];	
	nText[0] = _T('\0');	
	int status = ads_getstring(0, _T("\n기입할 문자 : "), nText);	
	if (status == RTCAN) return false;
	if (status != RTNORM) return true;//Space or Enter면 기존 문자로..
	if (!nText[0]) return true;
	_tcscpy(inputText, nText);	
	int len = _tcslen(inputText);	

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=len-1; i>=0; i--) {
		if (inputText[i] < _T('0') || inputText[i] > _T('9')) break;	
	}
	Alpha[0] = Digit[0] = _T('\0');	
	if (i<0) {
		_tcscpy(Digit, inputText);	
	} else {
		int j, k;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (j=i+1, k=0; j<len; j++, k++)
			Digit[k] = inputText[j];
		Digit[k] = _T('\0');	
		for (j=0; j<=i; j++)
			Alpha[j] = inputText[j];
		Alpha[j] = _T('\0');	
	}
	_num = _ttoi(Digit);	
	return true;
}

void _bubbleDraw(CBubbleDlg& _BD)
{
//	CString _cenlayer = _getLayerName("C01");
	TCHAR strbuf[50];	
	Check_Layer(_T("C01"), strbuf);	
	CString _cenlayer = strbuf;

	int status;
	ads_name ename;
	BOOL FIRST = TRUE;
	//중심선 개체를 선택하여 풍선이 생길 정보를 획득한다.
	//풍선 각도 및 풍선 초기 위치
	AcDbObjectId objId;
	AcDbEntity *pEnt;
	AcDbLine *pLine;
	ads_point spt, ept;

	//Bubble Dialog 값 셋팅
	double scale, _rad, _txth, _len, _dist;
//	VarGetReal("LTSCALE", scale);
//	VarGetReal("DIMSCALE", scale);	// modified by lado
	scale = getCpScale();			//-- by iknow... 2003.06.02 --//

	_len = _BD.m_symlen * scale;
	_rad = _BD.m_symdia/2 * scale;
	_txth = _BD.m_symtxtheight * scale;
	TCHAR _txtstyle[50];	
	_stprintf(_txtstyle, _T("%s"), _BD.m_textstyle);	
	_dist = _BD.m_pos;

	CString _symstyle = _BD.m_textstyle;
	//레이어 와 레이어 색상 셋팅

	CDrsDlg _LD;		//	modified by iknow
//	CDrsLayerDlg _LD;
	_LD.LoadProfile();
	CString __txtlayer = _LD.m_txtlayer;
	CString __symlayer = _LD.m_symlayer;
	int __txtcolor = _LD.m_txtcolor;
	int __symcolor = _LD.m_symcolor;
//	if (!_isExistLayerName(__txtlayer))
//		__txtlayer = _getLayerName("C22");
//	if (!_isExistLayerName(__symlayer))
//		__symlayer = _getLayerName("C21");
	if (!isLayerExist(__txtlayer)) {
		Check_Layer(_T("C22"), strbuf);	
		__txtlayer = strbuf;
	}
	if (!isLayerExist(__symlayer)) {
		Check_Layer(_T("C21"), strbuf);	
		__symlayer = strbuf;
	}
	ads_point cpt, ncpt;
	double dist1, dist2, angle, txtangle;
	TCHAR inputText[256]; //사용자가 입력한 버블 텍스트 공간	
	TCHAR Alpha[256], Digit[256];//입력 문자중 끝부분의 숫자와 나머지 문자 공간	
	TCHAR kwd[10];	
	ads_point pt1, pt2, lpt;
	int _num = 0;
	BOOL FIX = _BD.m_poschk;

	while (1) {
		if (FIRST) {
			status = EntSel(_T("\n중심선을 선택 : "), ename, pt1);	
		} else {
			ads_initget(RSG_OTHER, _T("T D"));	
			status = EntSel(_T("\n문자(T)/거리(D)/<중심선을 선택>: "), ename, pt1);	
		}
		switch (status) {
		case RTNONE:	return;
		case RTERROR :	return;		//-- by iknow... 2004.04.26 --//
		case RTCAN :	return;
		case RTKWORD : status = ads_getinput(kwd);
			if (status != RTNORM) continue;
			if (_tcsicmp(kwd, _T("T")) == 0) {	
				if (!_getInputText(inputText, Alpha, Digit, _num)) return;
			} else if (_tcsicmp(kwd, _T("D")) == 0) {	
				ads_point dpt1, dpt2;
				status = GetPoint(NULL, _T("\n시작점: "), dpt1);	
				if (status == RTNORM) {
					status = GetPoint(dpt1, _T("\n끝점: "), dpt2);	
					if (status == RTNORM) 
						_dist = ads_distance(dpt1, dpt2);
				}
			} 
			continue;
		case RTNORM : break;
		default :
			ads_printf(_T("        ???\n"));	
			continue;
		}
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return;
		}
		if (!pEnt->isKindOf(AcDbLine::desc())) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> 중심선을 선택해 주십시요."));	
			continue;
		}
		if (_cenlayer.CompareNoCase(pEnt->layer())) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> 중심선 레이어[%s] - 현개체 레이어[%s]"),	
				_cenlayer.GetBuffer(_cenlayer.GetLength()), pEnt->layer());
			continue;
		}
		pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
		if (!pLine) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> AcDbLine으로 변환하지 못했습니다."));	
			return;
		}
		AcGePoint3d spt3d, ept3d;
		spt3d = pLine->startPoint();
		ept3d = pLine->endPoint();
		pLine->close();
		spt[X] = spt3d.x; spt[Y] = spt3d.y; spt[Z] = spt3d.z;
		ept[X] = ept3d.x; ept[Y] = ept3d.y; ept[Z] = ept3d.z;
		
		dist1 = ads_distance(spt, pt1);
		dist2 = ads_distance(ept, pt1);
		if (dist1 < dist2) {
			angle = ads_angle(ept, spt);//생성각도
			ads_point_set(spt, pt1);//기준점
		} else {
			angle = ads_angle(spt, ept);
			ads_point_set(ept, pt1);
		}

		if (FIRST && !FIX) {
			int ortho;
			VarGetShort(_T("ORTHOMODE"), ortho);	
			VarSetShort(_T("ORTHOMODE"), 1);	
			status = GetPoint(pt1, _T("\n위치<기준점>: "), pt2);	
			VarSetShort(_T("ORTHOMODE"), ortho);	
			if (status == RTCAN) return;
			if (status != RTNORM) 
				ads_point_set(pt1, pt2);
			perpendicular(pt1, pt2, angle, 2);
			_dist = ads_distance(pt1, pt2);
		} 
		//기입할 문자를 받아들이고 문자에 대한 정보를 생성한다.
		//문자+숫자라면 숫자만 증가됨.
		//숫자뿐이라면 숫자 증가됨.
		//문자뿐이고 한문자라면 문자증가됨.
		//문자열뿐인경우 해당 문자열 연속.
		if (FIRST) {
			_getInputText(inputText, Alpha, Digit, _num);
		}
//		_makeCurLayer(__symlayer);
//		_setColor(__symcolor);
		setLayer(__symlayer);
		set_color(__symcolor);

		int osmode;
		VarGetShort(_T("OSMODE"), osmode);	
		VarSetShort(_T("OSMODE"), 0);	
		ads_polar(pt1, angle, _dist, spt);//위치
		ads_polar(spt, angle, _len, ept);
		
		if (FIRST) {
			ads_command(RTSTR, _T("line"), RTPOINT, spt, RTPOINT, ept, RTSTR, _T(""), 0);	
			FIRST = FALSE;
		} else {
			ads_polar(ept, angle, _rad, ncpt);
			dist1 = ads_distance(cpt, ncpt);
			if (dist1 < _rad*2) { ///간격이 좁을경우 풍선이 밀려나야 하는데.....
				//이전점과 현점과의 각도를 기준으로....
				//꺽여지는 방향을 결정한다.
				double pang, tang;
				pang = RTD(ads_angle(lpt, pt1));
				tang = RTD(angle);
				tang = pang - tang;
				if (tang < 0) tang += 360;
				if (tang > 180) { 
					pang = RTD(angle) - 90; 
					if (pang < 0) pang += 360;
				} else {
					pang = RTD(angle) + 90;
					if (pang > 360) pang -= 360;
				}
				pang = DTR(pang);
				//꺽어진 PolyLine 점을 생성한다.
				ads_point expt1, expt2;
				ads_polar(spt, angle, _len/2, expt1);
				if (dist1 < _rad) //반지름보다도 짧을 경우 더 밀려나야 한다.
					ads_polar(expt1, pang, _rad+(_rad-dist1), expt2);
				else ads_polar(expt1, pang, _rad, expt2);
				ads_polar(expt2, angle, _len/2, ept);
				ads_command(RTSTR,_T("pline"),RTPOINT,spt,	
							RTSTR, _T("w"), RTREAL, 0.0, RTREAL, 0.0,	
                                RTPOINT,expt1,
                                RTPOINT,expt2,
                                RTPOINT,ept,
                                RTSTR,_T(""),0);	
			} else ads_command(RTSTR, _T("line"), RTPOINT, spt, RTPOINT, ept, RTSTR, _T(""), 0);	
		}
		ads_point_set(pt1, lpt);
		ads_polar(ept, angle, _rad, cpt);
		ads_command(RTSTR,_T("circle"), RTPOINT, cpt, RTREAL, _rad, 0);	
//		_makeCurLayer(__txtlayer);
//		_setColor(__txtcolor);
		setLayer(__txtlayer);
		set_color(__txtcolor);

		//txtangle = RTD(angle)-90;
		//if (txtangle < 0) txtangle += 360;
		//위의 텍스트 각도는 생성 방향쪽이 하단이라 생각한 형태이고
		//아래의 텍스트 각도는 도면상에서 하단방향을 설정하여 보기좋게 각도를 조절.
		txtangle = RTD(angle);
		int iTA;
		TCHAR cDigit[10];	
		_stprintf(cDigit, _T("%.0lf"), txtangle);	
		iTA = _ttoi(cDigit);	
		if (iTA > 0 && iTA <= 180) {
			txtangle -= 90;
			if (txtangle < 0) txtangle += 360;
		} else {
			txtangle += 90;
			if (txtangle > 360) txtangle -= 360;
		}

		//기입할 문자를 생성
		TCHAR outputText[256];	
		if (Digit[0] && Alpha[0]) {
			_stprintf(outputText, _T("%s%d"), Alpha, _num);	
			_num++;
		} else if (Digit[0] && !Alpha[0]) { //숫자만 있을경우
			_stprintf(outputText, _T("%d"), _num);	
			_num++;
		} else { //문자만 있을경우
			_stprintf(outputText, _T("%s"), Alpha);	
			if (Alpha[1] == _T('\0')) Alpha[0] = Alpha[0] + 1;//한문자라면 증가	
		}
		ads_command(RTSTR, _T("text"), RTSTR, _T("s"), RTSTR, _symstyle,	
				RTSTR, _T("j"),  RTSTR,_T("m"),  RTPOINT, cpt,	
                RTREAL, _txth, RTREAL, txtangle, RTSTR, outputText, 0);
		ads_printf(_T("......OK!!!\n"));	
		VarSetShort(_T("OSMODE"), osmode);	
	}
}

bool extractfunc(ads_name& sname, long& count)
{
	TCHAR strbuf[50];	
	Check_Layer(_T("C01"), strbuf);	
	CString _cenlayer = strbuf;
//	CString _cenlayer = _getLayerName("C01");
	AcDbObjectId objId;
	AcDbEntity *pEnt;
	ads_name ename;

	for (int i=0; i<count; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		if (_cenlayer.CompareNoCase(pEnt->layer())) {
			pEnt->close();
			ads_ssdel(ename, sname);
			i--;
			count--;
		} else pEnt->close();
	}
	return true;
}

struct ANG_LIST {
		CString strang;
		int count;
};
//선택된 개체들 중에서 특정 각이 많은 쪽으로만 선택을 하도록 한다.
//특정 각과 다른 각을 지니는 개체들은 선택리스트에서 제외된다.
bool arrayPoint(ads_point& pt1, ads_name& sname, long& count, double& angle)
{
	ads_name ename;
	PDE_LIST *PDEL=NULL;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	AcDbLine *pLine=NULL;
	PTL.RemoveAll(); //Initialize
	double dimdist, dist1, dist2;
	ads_point lpt, ppt;
	struct ANG_LIST* AL=NULL;	
	CList<struct ANG_LIST*, struct ANG_LIST*> ANGLIST;
	CString strang, baseAng;
	POSITION POS;

	if (count < 1) return true;
	//1.Step 각을 추출한다. 같은 각이 있다면 각의 카운트 계수를 증가시킨다.

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
		if (!pLine) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> AcDbLine으로 변환하지 못했습니다."));	
			return false;
		}

		dist1 = ads_distance(pt1, asDblArray(pLine->startPoint()));
		dist2 = ads_distance(pt1, asDblArray(pLine->endPoint()));
		
		if (dist1 < dist2) {
		   ads_point_set(asDblArray(pLine->startPoint()), lpt);
		   strang.Format(_T("%.0lf"), RTD(ads_angle(asDblArray(pLine->endPoint()),	
						asDblArray(pLine->startPoint()))));
		} else {
		   ads_point_set(asDblArray(pLine->endPoint()), lpt);
		   strang.Format(_T("%.0lf"), RTD(ads_angle(asDblArray(pLine->startPoint()),	
						asDblArray(pLine->endPoint()))));
		}
		pEnt->close();
		POS = ANGLIST.GetHeadPosition();
		while (POS) {
			AL = ANGLIST.GetNext(POS);
			if (strang.Compare(AL->strang) == 0) { //각이 일치하면..
				AL->count++;
				break;
			}
		}
		if (!POS) { //각이 일치하는게 없다면...
			AL = new(ANG_LIST);
			AL->strang = strang;
			AL->count = 1;
			ANGLIST.AddTail(AL);
		}
	}
	//2.Step 등록된 각중 카운트계수가 많은걸 선택한다.
	POS = ANGLIST.GetHeadPosition();
	int number=0;
	baseAng.Empty();
	while (POS) {
		AL = ANGLIST.GetNext(POS);
		if (AL->count > number) {
			number = AL->count;
			baseAng = AL->strang;
		}
	}
	//3.Step 기본각으로 선택된 각과 틀린 각을 나타내는 선분들을 제거한다.
	for(i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
		if (!pLine) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> AcDbLine으로 변환하지 못했습니다."));	
			return false;
		}

		dist1 = ads_distance(pt1, asDblArray(pLine->startPoint()));
		dist2 = ads_distance(pt1, asDblArray(pLine->endPoint()));
		
		if (dist1 < dist2) {
		   ads_point_set(asDblArray(pLine->startPoint()), lpt);
		   dimdist = dist1;
		   strang.Format(_T("%.0lf"), RTD(ads_angle(asDblArray(pLine->endPoint()),	
						asDblArray(pLine->startPoint()))));
		} else {
		   ads_point_set(asDblArray(pLine->endPoint()), lpt);
		   dimdist = dist2;
		   strang.Format(_T("%.0lf"), RTD(ads_angle(asDblArray(pLine->startPoint()),	
						asDblArray(pLine->endPoint()))));
		}
		pEnt->close();
		if (baseAng.Compare(strang)) { //각이 틀리다면...
			ads_ssdel(ename, sname);
			i--;
			count--;
		}
	}

	//4.Step 점들을 추출하여 목록에 기록한다.
	for(i = 0; i < count ; i++) {
		ads_ssname(sname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체에 대한 Object ID를 얻지 못했습니다."));	
			return false;
		}
		if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk) {
			ads_printf(_T("\n<*ERROR*> 해당 개체 정보를 열지 못했습니다."));	
			return false;
		}
		pLine = (AcDbLine *)AcDbEntity::cast(pEnt);
		if (!pLine) {
			pEnt->close();
			ads_printf(_T("\n<*ERROR*> AcDbLine으로 변환하지 못했습니다."));	
			return false;
		}
		AcGePoint3d spt, ept;
		spt = pLine->startPoint();
		ept = pLine->endPoint();
		dist1 = ads_distance(pt1, asDblArray(spt));
		dist2 = ads_distance(pt1, asDblArray(ept));
		pEnt->close();
		
		if (dist1 < dist2) {
		   ads_point_set(asDblArray(spt), lpt);
		   if (i==0) //위치를 잡기 위한 초기 각도를 설정한다.
			angle = ads_angle(asDblArray(ept), asDblArray(spt));
		} else {
		   ads_point_set(asDblArray(ept), lpt);
		   if (i==0) //위치를 잡기 위한 초기 각도를 설정한다.
			angle = ads_angle(asDblArray(spt), asDblArray(ept));
		}
		ads_point_set(pt1, ppt);
		perpendicular(asDblArray(spt), asDblArray(ept), ppt);
		dimdist = ads_distance(pt1, ppt);
		
		//Add List Information///////////////////////
		PDEL = new(PDE_LIST);
		ads_point_set(lpt, PDEL->pt);
		PDEL->dist = dimdist;
		PTL.AddTail(PDEL);
		////////////////////////////////////////////
	}
	//5.Step 점들을 정렬한다.
	if (count>0) SortList();//점들을 정렬
	return true;
}

void _bubbleDrawWin(CBubbleDlg& _BD)
{
	int status;
	ads_name sname;
	BOOL FIRST = TRUE;
	ads_point spt, ept;
	//중심선 개체를 선택하여 풍선이 생길 정보를 획득한다.
	//풍선 각도 및 풍선 초기 위치

	//Bubble Dialog 값 셋팅
	double scale, _rad, _txth, _len, _dist;
//	VarGetReal("LTSCALE", scale);
//	VarGetReal("DIMSCALE", scale);	// modified by lado
	scale = getCpScale();			//-- by iknow... 2003.06.02 --//

	_len = _BD.m_symlen * scale;
	_rad = _BD.m_symdia/2 * scale;
	_txth = _BD.m_symtxtheight * scale;
	TCHAR _txtstyle[50];	
	_stprintf(_txtstyle, _T("%s"), _BD.m_textstyle);	
	_dist = _BD.m_pos;

	CString _symstyle = _BD.m_textstyle;
	//레이어 와 레이어 색상 셋팅
		
	CDrsDlg _LD;		//	modified by iknow
//	CDrsLayerDlg _LD;
	_LD.LoadProfile();
	CString __txtlayer = _LD.m_txtlayer;
	CString __symlayer = _LD.m_symlayer;
	int __txtcolor = _LD.m_txtcolor;
	int __symcolor = _LD.m_symcolor;

//	if (!_isExistLayerName(__txtlayer))
//		__txtlayer = _getLayerName("C22");
//	if (!_isExistLayerName(__symlayer))
//		__symlayer = _getLayerName("C21");
	TCHAR strbuf[50];	
	if (!isLayerExist(__txtlayer)) {
		Check_Layer(_T("C22"), strbuf);	
		__txtlayer = strbuf;
	}
	if (!isLayerExist(__symlayer)) {
		Check_Layer(_T("C21"), strbuf);	
		__symlayer = strbuf;
	}

	ads_point cpt, ncpt;
	double dist1, angle, txtangle;
	TCHAR inputText[256]; //사용자가 입력한 버블 텍스트 공간	
	TCHAR Alpha[256], Digit[256];//입력 문자중 끝부분의 숫자와 나머지 문자 공간	
	TCHAR kwd[10];	
	ads_point pt1, pt2, lpt;
	int _num = 0;
	BOOL FIX = _BD.m_poschk;
	long count;

	while (1) {
		VarSetShort(_T("OSMODE"), 0);	
		//1.Step 영역을 받아서 개체를 선택한다.
		if (FIRST) {
			status = GetPoint(NULL, _T("\n영역 첫번째점: "), pt1);		 
		} else {
			ads_initget(RSG_OTHER, _T("T D"));	
			status = GetPoint(NULL, _T("\n문자(T)/거리(D)/<영역 첫번째점>: "), pt1);	 
		}
		//기타 키워드 처리///////////////////////////////////////////
		switch (status) { 
		case RTCAN : return;
		case RTKWORD : status = ads_getinput(kwd);
			if (status != RTNORM) continue;
			if (_tcsicmp(kwd, _T("T")) == 0) {	
				if (!_getInputText(inputText, Alpha, Digit, _num)) return;
			} else if (_tcsicmp(kwd, _T("D")) == 0) {	
				double ndist;
				ads_printf(_T("\n띄울 거리(%.0lf): "), _dist);	
				status = GetDist(pt1, NULL, &ndist);
				if (status == RTNORM) 
					_dist = ndist;
				else if (status == RTCAN) return;
			} 
			continue;
		case RTNORM : break;
		default : return;
		}
		////////////////////////////////////////////////////////
		status = GetCorner(pt1, _T("\n영역 두번째점: "), pt2);	
		if (status != RTNORM) return;

		struct resbuf *filter;
		filter = ads_buildlist(RTDXF0, _T("LINE"), NULL);	
		if (!filter) {
			ads_fail(_T(" Create to filter.\n"));	
			return;
		}
        ads_ssget(_T("C"), pt1, pt2, filter, sname);	
		ads_relrb(filter);
		if (ads_sslength(sname, (Adesk::Int32*)&count)!=RTNORM) continue;
		if (count < 1) continue;
		//2.Step 중심선 레이어를 제외한 나머지는 제외한다.
		if (!extractfunc(sname, count)) {
			ads_ssfree(sname);
			return;
		}
		if (count < 1) continue;
		//3.Step 선별된 중심선들에게서 한점을 추출한후 정렬한다.
		if (!arrayPoint(pt1, sname, count, angle)) {
			ads_ssfree(sname);
			return;
		}
		if (count < 1) continue;
		//4.Step 정렬된 점을 기초로 하여 버블을 그려나감.
		PDE_LIST *PDEL=NULL;
		POSITION POS;
		POS = PTL.GetHeadPosition();
		while (POS) {
			PDEL = PTL.GetNext(POS);
			ads_point_set(PDEL->pt, pt1);
			if (FIRST && !FIX) {
				int ortho;
				VarGetShort(_T("ORTHOMODE"), ortho);	
				VarSetShort(_T("ORTHOMODE"), 1);	
				status = GetPoint(pt1, _T("\n위치<기준점>: "), pt2);	
				VarSetShort(_T("ORTHOMODE"), ortho);	
				if (status == RTCAN) {
					ads_ssfree(sname);
					return;
				}
				if (status != RTNORM) 
					ads_point_set(pt1, pt2);
				perpendicular(pt1, pt2, angle, 2);
				_dist = ads_distance(pt1, pt2);
			} 
			//기입할 문자를 받아들이고 문자에 대한 정보를 생성한다.
			//문자+숫자라면 숫자만 증가됨.
			//숫자뿐이라면 숫자 증가됨.
			//문자뿐이고 한문자라면 문자증가됨.
			//문자열뿐인경우 해당 문자열 연속.
			if (FIRST) {
				_getInputText(inputText, Alpha, Digit, _num);
			}
//			_makeCurLayer(__symlayer);
//			_setColor(__symcolor);
			setLayer(__symlayer);
			set_color(__symcolor);

			int osmode;
			VarGetShort(_T("OSMODE"), osmode);	
			VarSetShort(_T("OSMODE"), 0);	
			ads_polar(pt1, angle, _dist, spt);//위치
			ads_polar(spt, angle, _len, ept);
		
			if (FIRST) {
				ads_command(RTSTR, _T("line"), RTPOINT, spt, RTPOINT, ept, RTSTR, _T(""), 0);	
				FIRST = FALSE;
			} else {
				ads_polar(ept, angle, _rad, ncpt);
				dist1 = ads_distance(cpt, ncpt);
				if (dist1 < _rad*2) { ///간격이 좁을경우 풍선이 밀려나야 하는데.....
					//이전점과 현점과의 각도를 기준으로....
					//꺽여지는 방향을 결정한다.
					double pang, tang;
					pang = RTD(ads_angle(lpt, pt1));
					tang = RTD(angle);
					tang = pang - tang;
					if (tang < 0) tang += 360;
					if (tang > 180) { 
						pang = RTD(angle) - 90; 
						if (pang < 0) pang += 360;
					} else {
						pang = RTD(angle) + 90;
						if (pang > 360) pang -= 360;
					}
					pang = DTR(pang);
					//꺽어진 PolyLine 점을 생성한다.
					ads_point expt1, expt2;
					ads_polar(spt, angle, _len/2, expt1);
					if (dist1 < _rad) //반지름보다도 짧을 경우 더 밀려나야 한다.
						ads_polar(expt1, pang, _rad+(_rad-dist1), expt2);
					else ads_polar(expt1, pang, _rad, expt2);
					ads_polar(expt2, angle, _len/2, ept);
					ads_command(RTSTR,_T("pline"),RTPOINT,spt,	
								RTSTR, _T("w"), RTREAL, 0.0, RTREAL, 0.0,	
									RTPOINT,expt1,
									RTPOINT,expt2,
									RTPOINT,ept,
									RTSTR,_T(""),0);	
				} else ads_command(RTSTR, _T("line"), RTPOINT, spt, RTPOINT, ept, RTSTR, _T(""), 0);	
			}
			ads_point_set(pt1, lpt);
			ads_polar(ept, angle, _rad, cpt);
			ads_command(RTSTR,_T("circle"), RTPOINT, cpt, RTREAL, _rad, 0);	
//			_makeCurLayer(__txtlayer);
//			_setColor(__txtcolor);
			setLayer(__txtlayer);
			set_color(__txtcolor);

			//txtangle = RTD(angle)-90;
			//if (txtangle < 0) txtangle += 360;
			//위의 텍스트 각도는 생성 방향쪽이 하단이라 생각한 형태이고
			//아래의 텍스트 각도는 도면상에서 하단방향을 설정하여 보기좋게 각도를 조절.
			txtangle = RTD(angle);
			int iTA;
			TCHAR cDigit[10];	
			_stprintf(cDigit, _T("%.0lf"), txtangle);	
			iTA = _ttoi(cDigit);	
			if (iTA > 0 && iTA <= 180) {
				txtangle -= 90;
				if (txtangle < 0) txtangle += 360;
			} else {
				txtangle += 90;
				if (txtangle > 360) txtangle -= 360;
			}

			//기입할 문자를 생성
			TCHAR outputText[256];	
			if (Digit[0] && Alpha[0]) {
				_stprintf(outputText, _T("%s%d"), Alpha, _num);	
				_num++;
			} else if (Digit[0] && !Alpha[0]) { //숫자만 있을경우
				_stprintf(outputText, _T("%d"), _num);	
				_num++;
			} else { //문자만 있을경우
				_stprintf(outputText, _T("%s"), Alpha);	
				if (Alpha[1] == _T('\0')) Alpha[0] = Alpha[0] + 1;//한문자라면 증가	
			}
			ads_command(RTSTR, _T("text"), RTSTR, _T("s"), RTSTR, _symstyle,	
					RTSTR, _T("j"),  RTSTR,_T("m"),  RTPOINT, cpt,	
					RTREAL, _txth, RTREAL, txtangle, RTSTR, outputText, 0);
			VarSetShort(_T("OSMODE"), osmode);	
		}
		ads_printf(_T("......OK!!!\n"));	
	}
}

void perpendicular(ads_point spt, ads_point ept, ads_point& rpt)
{
	ads_point tmppt;
	ads_real radian = ads_angle(spt, ept);
	radian += PI/2; //+90도
	ads_polar(rpt, radian, 1000, tmppt);
	ads_inters(spt, ept, rpt, tmppt, 0, rpt);
}