// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "BlockModFunc.h"

double dtr (const double degree);
double rtd (double radian);
bool changeBlock(const AcDbObjectId& idBlkRef, int nCode);

void Block_Modify()
{
	ads_name ssname;
	struct resbuf *pRb = ads_newrb(0);
	pRb->resval.rstring = _tcsdup(_T("INSERT")); 
	int rc = ads_ssget(NULL, NULL, NULL, pRb, ssname);
	if (rc != RTNORM) { ads_ssfree(ssname); ads_relrb(pRb); return; }

	Adesk::Int32 lCount;
	ads_name ename;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;
		if (lCount > 1l) ads_printf(_T("\n * %ld번째 객체 *"), i+1); 

		while (1) {
			ads_redraw(ename, 3); // highlight it...
 
			TCHAR buf[132]; 
			TCHAR *prompt; 
			if (i==lCount-1) prompt = _T("\n - 삽입점(I)/각도(R)/축척(S)/<종료(N)> : "); 
			else prompt = _T("\n - 삽입점(I)/각도(R)/축척(S)/<다음 객체(N)> : "); 

			ads_initget(0, _T("I R S N")); 
			rc = ads_getkword(prompt, buf);
			if (rc == RTNONE) { _tcscpy(buf, _T("N")); rc = RTNORM; } 
			else if (rc != RTNORM) break;

			int nCode;
			_tcsupr(buf); 
			switch (buf[0]) {
			case _T('I'): nCode = 1; break; 
			case _T('R'): nCode = 2; break; 
			case _T('S'): nCode = 3; break; 
			case _T('N'): nCode = 0; break; 
			}
			if (nCode == 0) break;

			AcDbObjectId idEnt;
			if (acdbGetObjectId(idEnt, ename) != Acad::eOk) break;
			if (!changeBlock(idEnt, nCode)) ads_printf(_T("\n<*ERROR*> 수정 실패!!")); 
		}

		ads_redraw(ename, 4);
		if (rc != RTNORM) break;
	}

	ads_ssfree(ssname);
	ads_relrb(pRb);
}

// nCode
// 1 : Insert Point
// 2 : Rotate
// 3 : Scale
bool changeBlock(const AcDbObjectId& idBlkRef, int nCode)
{
	if (nCode < 1 || nCode > 3) return false;

	AcDbBlockReference* pBlkRef;
	if (acdbOpenObject(pBlkRef, idBlkRef, AcDb::kForRead) != Acad::eOk) return false;
	AcGePoint3d ptPos = pBlkRef->position();
	double dOldAngle = pBlkRef->rotation();
	AcGeScale3d scale = pBlkRef->scaleFactors();
	pBlkRef->close();

	int rc;
	if (nCode == 1) {
		AcGePoint3d pt1, pt2;
		if (GetPoint(NULL, _T("\n   기준점 : "), asDblArray(pt1)) != RTNORM) 
			return false;
		if (GetPoint(asDblArray(pt1), _T("\n   목표점 : "), asDblArray(pt2)) != RTNORM) 
			return false;

		ptPos += (pt2 - pt1);
		if (acdbOpenObject(pBlkRef, idBlkRef, AcDb::kForWrite) == Acad::eOk) {
			pBlkRef->setPosition(ptPos);
			pBlkRef->close();
		}
	} else if (nCode == 2) {
		TCHAR prompt[32]; 
		double dAngle = -1000.0;

		ads_initget(0, _T(" ")); 
		_stprintf(prompt, _T("\n   각도 <%lf> : "), rtd(dOldAngle)); 
		rc = GetAngle(asDblArray(ptPos), prompt, &dAngle);
		if (rc == RTNONE) dAngle = dOldAngle;
		else if (rc != RTNORM) return false;

		if (acdbOpenObject(pBlkRef, idBlkRef, AcDb::kForWrite) == Acad::eOk) {
			pBlkRef->setRotation(dAngle);
			pBlkRef->close();
		}
	} else if (nCode == 3) {
		TCHAR prompt[32]; 

		ads_initget(0, _T(" ")); 
		_stprintf(prompt, _T("\n   X축 축척 <%lf> : "), scale.sx); 
		rc = ads_getreal(prompt, &scale.sx);
		if (rc != RTNORM) return false;

		ads_initget(0, _T(" ")); 
		_stprintf(prompt, _T("\n   Y축 축척 <%lf> : "), scale.sx); 
		rc = ads_getreal(prompt, &scale.sy);
		if (rc == RTNONE) scale.sy = scale.sx;
		else if (rc != RTNORM) return false;

		ads_initget(0, _T(" ")); 
		_stprintf(prompt, _T("\n   Z축 축척 <%lf> : "), scale.sy); 
		rc = ads_getreal(prompt, &scale.sz);
		if (rc == RTNONE) scale.sz = scale.sy;
		else if (rc != RTNORM) return false;

		if (acdbOpenObject(pBlkRef, idBlkRef, AcDb::kForWrite) == Acad::eOk) {
			pBlkRef->setScaleFactors(scale);
			pBlkRef->close();
		}
	}

	return true;
}

void Block_Explode_Modify_Global(ads_name ssname);
void Block_Explode_Modify_Indivisual(ads_name ssname);

// 구차너서 그냥 ADS function으로 짰다... --;
void Block_Explode_Modify()
{
	ads_name ssname;
	struct resbuf *pRb = ads_newrb(0);
	pRb->resval.rstring = _tcsdup(_T("INSERT")); 
	int rc = ads_ssget(NULL, NULL, NULL, pRb, ssname);
	ads_relrb(pRb);
	if (rc != RTNORM) { ads_ssfree(ssname); return; }

	bool bGlobal = true;
	Adesk::Int32 lCount;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);
	if (lCount > 1) {
		TCHAR buf[8]; 
		ads_initget(0, _T("I G")); 
		rc = ads_getkword(_T("\n 개별(I)/<전체(G)> : "), buf); 
		if (rc == RTNONE) bGlobal = true;
		else if (rc == RTNORM) {
			_tcsupr(buf); 
			if (buf[0] == _T('I')) bGlobal = false; 
			else bGlobal = true;
		} else {
			ads_ssfree(ssname);
			return;
		}
	}

	if (bGlobal) Block_Explode_Modify_Global(ssname);
	else Block_Explode_Modify_Indivisual(ssname);

	ads_ssfree(ssname);
}

void Block_Explode_Modify_Global(ads_name ssname)
{
	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	ads_setvar(_T("CMDECHO"), &rb); 

	TCHAR buf[8]; 
	ads_initget(0, _T("A C LA LT N")); 
	int rc = ads_getkword(_T("\n 모두(A)/색상(C)/도면층(LA)/선종류(LT)/<기본값으로(N)> : "), buf); 
	if (rc == RTNONE) _tcscpy(buf, _T("N")); 
	else if (rc != RTNORM) return;

	ads_name eLast, eTemp, ssGroup;
	ads_entlast(eLast);
	ads_ssadd(NULL, NULL, ssGroup);

	//ads_command(RTSTR, "explode", RTPICKS, ssname, RTNONE); // 이거 안된다. -_-
	Adesk::Int32 lCount;
	ads_name ename;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;
		ads_command(RTSTR, _T("explode"), RTENAME, ename, RTNONE); 
	}
	
	while (ads_entnext(eLast, eTemp) == RTNORM) {
		ads_ssadd(eTemp, ssGroup, ssGroup);
		ads_name_set(eTemp, eLast);
	}

	rb.resval.rint = 1;
	ads_setvar(_T("CMDECHO"), &rb); 

	if (_tcsicmp(buf, _T("A")) == 0) 
		ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
					RTSTR, _T("C"), RTSTR, PAUSE, 
					RTSTR, _T("LA"), RTSTR, PAUSE,  
					RTSTR, _T("LT"), RTSTR, PAUSE, 
					RTSTR, _T(""), RTNONE); 
	else if (_tcsicmp(buf, _T("C")) == 0) 
		ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
					RTSTR, _T("C"), RTSTR, PAUSE, 
					RTSTR, _T(""), RTNONE); 
	else if (_tcsicmp(buf, _T("LA")) == 0) 
		ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
					RTSTR, _T("LA"), RTSTR, PAUSE, 
					RTSTR, _T(""), RTNONE); 
	else if (_tcsicmp(buf, _T("LT")) == 0) 
		ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
					RTSTR, _T("LT"), RTSTR, PAUSE, 
					RTSTR, _T(""), RTNONE); 

	ads_ssfree(ssGroup);
}

void Block_Explode_Modify_Indivisual(ads_name ssname)
{
	Adesk::Int32 lCount;
	ads_name ename;
	ads_sslength(ssname, (Adesk::Int32*)&lCount);

	int rc;
	TCHAR buf[8]; 
	struct resbuf rb;
	rb.restype = RTSHORT;
	for (long i=0l; i<lCount; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) continue;

		rb.resval.rint = 0;
		ads_setvar(_T("CMDECHO"), &rb); 

		ads_printf(_T("\n * %ld번째 객체 *"), i+1); 
		ads_redraw(ename, 3); // highlight it...

		ads_initget(0, _T("A C LA LT N")); 
		rc = ads_getkword(_T("\n 모두(A)/색상(C)/도면층(LA)/선종류(LT)/<기본값으로(N)> : "), buf); 
		if (rc == RTNONE) _tcscpy(buf, _T("N")); 
		else if (rc != RTNORM) break;

		ads_name eLast, eTemp, ssGroup;
		ads_entlast(eLast);
		ads_ssadd(NULL, NULL, ssGroup);
		ads_command(RTSTR, _T("explode"), RTENAME, ename, RTNONE); 
		while (ads_entnext(eLast, eTemp) == RTNORM) {
			ads_ssadd(eTemp, ssGroup, ssGroup);
			ads_name_set(eTemp, eLast);
		}

		rb.resval.rint = 1;
		ads_setvar(_T("CMDECHO"), &rb); 

		if (_tcsicmp(buf, _T("A")) == 0) 
			ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
						RTSTR, _T("C"), RTSTR, PAUSE, 
						RTSTR, _T("LA"), RTSTR, PAUSE,  
						RTSTR, _T("LT"), RTSTR, PAUSE, 
						RTSTR, _T(""), RTNONE); 
		else if (_tcsicmp(buf, _T("C")) == 0) 
			ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
						RTSTR, _T("C"), RTSTR, PAUSE, 
						RTSTR, _T(""), RTNONE); 
		else if (_tcsicmp(buf, _T("LA")) == 0) 
			ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
						RTSTR, _T("LA"), RTSTR, PAUSE, 
						RTSTR, _T(""), RTNONE); 
		else if (_tcsicmp(buf, _T("LT")) == 0) 
			ads_command(RTSTR, _T("chprop"), RTPICKS, ssGroup, RTSTR, _T(""), 
						RTSTR, _T("LT"), RTSTR, PAUSE, 
						RTSTR, _T(""), RTNONE); 

		ads_ssfree(ssGroup);

	//	ads_redraw(ename, 4);
	}
}
