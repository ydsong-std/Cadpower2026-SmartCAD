// CallMMD.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"


/*	- blocked by iknow
#include "extDxfLib.h"
#include "cvar.h"
#include "layer.h"
#include "cp8layer.h"
#include "swlock.h"
#include "DimMainDlg.h"
#include "AcExtensionModule.h"
#include "isActiveCmd.h"
*/


//선형 치수선만 남기고 나머지는 버린다.  ==> DimMod에서 얻어온것.
extern bool dimpurify1(ads_name& ssname, long& count);
extern CDimMainDlg _DimMainDlg;	// added by iknow

/////////////////////////////////////////////////////////

void StartModuleMake(ads_name& ssname, double diameter, double length, 
					 bool First, double D);
int ModulePorcess(ads_name& ename, double length, double diameter, double &D, bool& First);
void resetent();

void ModuleDraw()
{
	ads_printf(_T("\n>> Module Draw.."));	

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
	CModuleSetupDlg _ModuleSetupDlg(CWnd::FromHandle(adsw_acadMainWnd()));

	AcDbObjectId oldlayerid;
	int osmode, ortho;

//	oldlayerid = getcurrentlayer(); //현재 레이어 기억....
	oldlayerid = acdbCurDwg()->clayer();
	VarGetShort(_T("OSMODE"), osmode);	
	VarGetShort(_T("ORTHOMODE"), ortho);	


	if (_ModuleSetupDlg.DoModal() != IDOK) {
//		setlayer(oldlayerid); //이전 레이어 복원...
		acdbCurDwg()->setClayer(oldlayerid);
		VarSetShort(_T("OSMODE"), osmode);	
		VarSetShort(_T("ORTHOMODE"), ortho);	
		return;
	}

	//Making Block or Update Block
	_ModuleSetupDlg.MakeModuleBlock();

	struct resbuf *filter;
	ads_name ssname;
	int success;

	filter = ads_buildlist(RTDXF0, _T("DIMENSION"), NULL);	
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));	
		return;
	}
	VarSetShort(_T("OSMODE"), 0);	
	success = ads_ssget(NULL, NULL, NULL, filter, ssname);
	if (success == RTCAN) return;
	bool First;
	if (_ModuleSetupDlg.m_fix) First = false;
	else First = true;
	double D = _ModuleSetupDlg.m_pos;

//	AcadCmdView(false);
	VarSetShort(_T("cmdecho"), 0);	
	
	StartModuleMake(ssname, _ModuleSetupDlg.m_diameter, _ModuleSetupDlg.m_length, 
						First, D);

//	AcadCmdView(true);
	VarSetShort(_T("cmdecho"), 1);	

	if (!ads_name_nil(ssname)) ads_ssfree(ssname);
	
//	setlayer(oldlayerid); //이전 레이어 복원...
	acdbCurDwg()->setClayer(oldlayerid);
	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);	
	////////////////////////////Make Module Entity///////////////////////////
}

void StartModuleMake(ads_name& ssname, double diameter, double length, 
					 bool First, double D)
{
	long count;
	ads_name ename;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)!=RTNORM) 
		return;
	dimpurify1(ssname, count);//선형 치수선만 남긴다.
	if (!count) return;
	
	resetent();
	int success;
	for (int i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);//치수선 하나를 얻어온다.

		//Module에 대한 작업을 진행한다.
		success = ModulePorcess(ename, length, diameter, D, First);
		if (success == 0) break;
	}
}

void resetent()
{
	struct resbuf *filter;
	filter = ads_buildlist(RTDXF0, _T("INSERT"), NULL);	
	if (!filter) return;
	ads_name ssname;
	VarSetShort(_T("OSMODE"), 0);	
	ads_ssget(_T("X"), NULL, NULL, filter, ssname);	
	ads_relrb(filter);
	Adesk::Int32 count;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)==RTNORM) {
		ads_name en;
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, en);
			ads_entupd(en);
		}
	}
	ads_ssfree(ssname);
}

//선형 치수선만 남기고 나머지는 버린다.
/*bool dimpurify1(ads_name& ssname, long& count)
{
	AcDbObjectId objId, makeId;
	AcDbEntity *pObj;
	int i;
	ads_name ename;

	for (i=0; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) return false;
		if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) 
			return false;
		if (!pObj->isKindOf(AcDbRotatedDimension::desc()) &&
			!pObj->isKindOf(AcDbAlignedDimension::desc())) {
			ads_ssdel(ename, ssname);
			count--;
			i--;
		} 
		pObj->close();
	}
	return true;
}*/

//가져온 블록 이름이 모듈블록인지 확인한다.
bool IsModuleName(TCHAR *rstring)	
{
	CString BLOCKNAME[7] = {_T("Z_CL"), _T("Z_CR"), _T("Z_C"), _T("Z_HL"), _T("Z_HR"), _T("Z_HLL"), _T("Z_HRR")};	
	for (int i=0; i<7; i++) 
		if (!BLOCKNAME[i].CompareNoCase(rstring)) return true;
	return false;
}

/* 영역으로 개체들을 선택하여 작업하는 방식.
문제점 : 화면에 보일때만 정상적으로 동작을 한다.
		 ads_ssget 자체가 화면에서만 잡히도록 설계되어 있다.
		 따라서 작업전에 zoom all한 후 작업을 하고
		 끝난후 zoom previous를 해야 하는 불편함이 있다.
해결책 : 영역은 포기하고 모든 INSERT 블록에 대해서 작업을 진행한다.
*/
bool CheckArea_MakeName(ads_point r1, /*ads_point r2, ads_point r3, ads_point r4, */
						TCHAR Name[10], double radian)	
{
	struct resbuf *filter;//, *region;
	filter = ads_buildlist(RTDXF0, _T("INSERT"), NULL);	
	//region = ads_buildlist(RTPOINT, r1,
	//						RTPOINT, r2,
	//						RTPOINT, r3,
	//						RTPOINT, r4, 0);
	if (/*!region ||*/ !filter) return false;
	ads_name ssname;
	//ads_ssget("CP", region, NULL, filter, ssname);
	VarSetShort(_T("OSMODE"), 0);	
	ads_ssget(_T("X"), NULL, NULL, filter, ssname);	
	//ads_relrb(region);
	ads_relrb(filter);
	long count, len1, len2;
	struct resbuf *rb, *ls;
	if (ads_sslength(ssname, (Adesk::Int32*)&count)==RTNORM) {
		//블록 이름이 변하는지 검사한다.
		ads_name en;
		CString xs, ys, xs2, ys2, ra1, ra2;
		TCHAR bName[10];	
		xs.Format(_T("%.0lf"), r1[X]);	
		ys.Format(_T("%.0lf"), r1[Y]);	
		ra1.Format(_T("%.0lf"), radian);	
		for (int i=0; i<count; i++) {
			ads_ssname(ssname, i, en);
			rb = ads_entget(en);
			ls = dxf(rb, 2);//get block name
			if (ls && IsModuleName(ls->resval.rstring)) {//모듈이름이라면
				_stprintf(bName, _T("%s\0"), ls->resval.rstring);	
				ls = dxf(rb, 10);
				xs2.Format(_T("%.0lf"), ls->resval.rpoint[X]);	
				ys2.Format(_T("%.0lf"), ls->resval.rpoint[Y]);	
				if (!xs.CompareNoCase(xs2) &&
					!ys.CompareNoCase(ys2)) { //삽입점 일치
					//블록이름이 같고 방향이 일치하면 삭제하고 리턴
					if (!_tcsicmp(Name, bName)) {	
						ls = dxf(rb, 50);
						if (ls) ra2.Format(_T("%.0lf"), ls->resval.rreal);	
						ads_relrb(rb);
						if (ls && !ra1.CompareNoCase(ra2)) 
							ads_entdel(en);
						continue;
					}
					//블록 이름 합성 작업
					//둘다 5문자라면 작업 계속
					//둘중 하나가 5문자라면 5번째 문자를 4번째로 상속
					//무조건 합성시 처음 세문자는 Z_C
					len1 = _tcslen(Name);	
					len2 = _tcslen(bName);	
					if (len1 == 5 && len2 == 5) {
						ads_relrb(rb);
						continue;
					}
					if (!_tcsicmp(bName, _T("Z_CL")) || !_tcsicmp(bName, _T("Z_CR")))	
						_tcscpy(Name, bName);	
					else if (!_tcsicmp(Name, _T("Z_CL")) || !_tcsicmp(Name, _T("Z_CR")))	
						;
					else if (len1 == 5) {
						_stprintf(bName, _T("Z_C%c\0"), Name[4]);	
						_tcscpy(Name, bName);	
					} else if (len2 == 5) 
						_stprintf(Name, _T("Z_C%c\0"), bName[4]);	
					else _stprintf(Name, _T("Z_C"));	
					ads_relrb(rb);
					ads_entdel(en);
				} else ads_relrb(rb);
			} else ads_relrb(rb);
		}
	}
	ads_ssfree(ssname);
	return true;
}


//	modified by iknow...
//	거리 측정 부분 변경.. 
//	dimensionText로 받아 낼수 없는 경우 때문.. 
bool IsMarkableModule(AcDbAlignedDimension *pDim, double& dimlen)
{
	double dist = ads_distance(asDblArray(pDim->xLine1Point()),
							asDblArray(pDim->xLine2Point()));
	dimlen = dist;
	dist = dist - ((int)(dist / 100)) * 100;
	if (dist) return false;
	return true;
}

/*
bool IsMarkableModule(AcDbAlignedDimension *pDim, double& dimlen)
{
	//////////////Dimension 길이 가져오기/////////////////////////
	AcDbObjectId blockId;
	AcDbBlockTableRecord* pBTR=NULL;

	blockId = pDim->dimBlockId();
	if (acdbOpenObject(pBTR, blockId, AcDb::kForRead) != Acad::eOk) 
		return false;
	AcDbBlockTableRecordIterator* pBI;
	pBTR->newIterator(pBI);
	char *text=NULL;
	for (;!pBI->done(); pBI->step(Adesk::kTrue, Adesk::kTrue)) {
		AcDbEntity *pEnt;
		pBI->getEntity(pEnt, AcDb::kForRead, Adesk::kTrue);
		if (pEnt->isKindOf(AcDbMText::desc())) {
			AcDbMText *pMText;
			pMText = (AcDbMText *)AcDbEntity::cast(pEnt);
			text = pMText->contents(); //please free [text] var
			pEnt->close();
			break;
		}
		pEnt->close();
	}
	delete pBI;
	pBTR->close();
	//////////////////////////////////////////////////////////////
	//for (int i=0; i<4; i++) //  [   \A1;  ] 값을 걸러낸다.
	//	*(text+i) = ' ';
	int length = strlen(text);
	for (int i=0; i<length; i++) {
		if (*(text+i) == ',') {
			for (int j=i; j<length-1; j++)
				*(text+j) = *(text+j+1);
			*(text+length-1) = '\0';
			length--;
		}
	}
	double dist = atof(text); //Dimension 의 길이값
	delete text;

	dimlen = dist;
	dist = dist - ((int)(dist / 100)) * 100;
	if (dist) return false;
	return true;
}
*/


int ModulePorcess(ads_name& ename, double length, double diameter, double &D, bool& First)
{
	//치수선의 정보를 얻어온다.
	AcDbObjectId objId;
	AcDbEntity *pObj;
	AcDbAlignedDimension *pDim;
	AcGePoint3d dimpt, spt, ept, ndimpt;

	if (acdbGetObjectId(objId, ename) != Acad::eOk) return 0;
	if (acdbOpenObject(pObj, objId, AcDb::kForRead) != Acad::eOk) return 0;
	pDim = (AcDbAlignedDimension *)AcDbEntity::cast(pObj);
	if (!pDim) {
		pObj->close();
		return 0;
	}
	spt = pDim->xLine1Point();
	ept = pDim->xLine2Point();
	dimpt = pDim->dimLinePoint();

	//문자가 수록되지 않은 치수선에 한해서 그 길이가 100으로 나누어 떨어지면 
	//모듈을 생성할 수 있다.
	{
		int len;
		TCHAR *dimtxt = pDim->dimensionText();	
		len = _tcslen(dimtxt);	
		delete [] dimtxt;
		if (len) return -1;
	}

	double dimlen;
	if (!IsMarkableModule(pDim, dimlen)) {
		pObj->close();
		return -1;
	}
	pObj->close();

	//Fix된 위치가 없다면 거리값을 받아오고, 그에 따른 거리값을 결정한다.
	double upradian; //치수선의 수직적인 각도
	upradian = ads_angle(asDblArray(ept), asDblArray(dimpt));

	if (First) { //fix된 위치도 아니며 처음으로 작업을 진행한다면...
		ads_point lpt; //location point
		ads_redraw(ename, 3);
		int status = GetPoint(asDblArray(dimpt), _T("\n위치: "), lpt);	
		ads_redraw(ename, 4);
		if (status != RTNORM) return 0;
		perpendicular(asDblArray(dimpt), lpt, upradian, 2);
		D = ads_distance(asDblArray(dimpt), lpt); //거리를 결정한다.
		First = false;
	} 
	//////////////////////////////////////////////////////////////////////////

	double radian;
	//치수선의 각도를 구한다.
	radian = RTD(upradian) - 90;
	if (radian < 360) radian -= 360;
	if (radian < 0) radian += 360;
	//치수선상의 점을 구한다.
	ads_point ppt;
	ppt[X] = spt.x; ppt[Y] = spt.y; ppt[Z] = spt.z;
	perpendicular(asDblArray(dimpt), ppt, DTR(radian), 2);
	ndimpt.set(ppt[X], ppt[Y], ppt[Z]);
	//치수선의 각도를 구한다.
	radian = ads_angle(asDblArray(ndimpt), asDblArray(dimpt));
	//ndimpt-->dimpt (radian)

	//모듈이 들어갈 기본 모양을 설정한다
	//치수선의 생긴 방향에 따라서 달라진다.
	double scale;
//	VarGetReal("LTSCALE", scale);
//	VarGetReal("DIMSCALE", scale);	// modified by lado
	scale = getCpScale();			//-- by iknow... 2003.06.02 --//

	TCHAR SName[10], EName[10];	
	{
		double angle1, angle2, len;
		angle1 = RTD(upradian);
		angle2 = RTD(radian);
		angle1 -= angle2;
		if (angle1 <= 0) angle1 += 360;
		if (angle1 > 180) {
			_stprintf(SName, _T("Z_HR"));	
			_stprintf(EName, _T("Z_HL"));	
			angle1 = RTD(radian);
			angle1 -= 180;
			if (angle1 < 0) angle1 += 360;
			radian = DTR(angle1);
		} else {
			_stprintf(SName, _T("Z_HL"));	
			_stprintf(EName, _T("Z_HR"));	
		}
		len = diameter * scale;
		if (dimlen < len) {
			SName[4] = SName[3];
			SName[5] = _T('\0');	
			EName[4] = EName[3];
			EName[5] = _T('\0');	
		}
	}

	//생성 위치에 모듈이 있는지 영역으로 검색하고 삽입점이 일치한다면 
	//현 모듈 삭제후 합성된 모듈로 재구성
	//시작점 처리........................................
		//영역 생성
	ads_point r1;//, r2, r3, r4;
	upradian = ads_angle(asDblArray(spt), asDblArray(ndimpt));
	ads_polar(asDblArray(ndimpt), upradian, D, r1); 
	//ads_polar(r1, upradian, (length+diameter)*scale, r2);
	//ads_polar(r2, radian, diameter*scale, r3);
	//ads_polar(r1, radian, diameter*scale, r4);
	if (!CheckArea_MakeName(r1, /*r2, r3, r4,*/ SName, radian)) return -1;
		//삽입
	ads_command(RTSTR, _T("INSERT"), RTSTR, SName, RTPOINT, r1,		
		RTREAL, scale, RTREAL, scale, 
		RTREAL, RTD(radian), RTNONE);
	
	//끝점 처리.........................................
		//영역 생성
	upradian = ads_angle(asDblArray(ept), asDblArray(dimpt));
	ads_polar(asDblArray(dimpt), upradian, D, r1); 
	//ads_polar(r1, upradian, (length+diameter)*scale, r2);
	//ads_polar(r2, radian, diameter*scale, r3);
	//ads_polar(r1, radian, diameter*scale, r4);
	if (!CheckArea_MakeName(r1, /*r2, r3, r4,*/ EName, radian)) return -1;
		//삽입
	ads_command(RTSTR, _T("INSERT"), RTSTR, EName, RTPOINT, r1,		
		RTREAL, scale, RTREAL, scale, 
		RTREAL, RTD(radian), RTNONE);
	return 1;
}




void InsideMeasureDim()
{
    ads_printf(_T("\n>> 안목치수 그리기..."));	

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
//	CString LAYER = _getLayerName("C21");
	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	
	CString LAYER = strbuf;

//	AcadCmdView(FALSE);
	VarSetShort(_T("cmdecho"), 0);	

//	_makeCurLayer(LAYER);
	setLayer(LAYER);


	//////////////Dim Variable Initialize/////////////////////////////

	_DimMainDlg.LoadProfile();	// 저장값을 불러옴.

/*
	_DimDlg.LoadProfile();
	_DimSetDlg.LoadProfile();
	//VarGetReal("LTSCALE", _DimSetDlg.m_dimscale); //  blocked by lado
	_DimColorSetDlg.LoadProfile();

	_DimSetDlg.DimSet();
	_DimColorSetDlg.DimColorSet();
	MakeDimBlock();
	BOOL iscomma = _DimDlg.m_nUseComma;
*/

// blocked by iknow
/*	// 치수 관련 설정은 DIMDLG에서.
	//AutoCAD DDIM 명령어 사용후
	//Annotation에서 Primary Units의 Units가 Decimal(2) or Windows Desktop(8)인
	//경우이다.
	if (iscomma) 
		VarSetShort("DIMUNIT", 8); //콤마 표현 가능
	else VarSetShort("DIMUNIT", 2); //Decimal Option
	
	////DimBlk Setting
	if (VarGetAcadVer()>ACAD2000)
//		VarSetShort("DIMASSOC", 1); //added by lado
		VarSetShort("DIMASSOC", 2); //modified by iknow
	else
		VarSetShort("DIMASO", 1); //explode 치수선 막기
*/
	//////////////////////////////////////////////////////////////////////////
	_IMD();//imd.cpp

//	AcadCmdView(TRUE);
	VarSetShort(_T("cmdecho"), 1);	

//	setlayer(oldlayerid); //이전 레이어 복원...
	acdbCurDwg()->setClayer(oldlayerid);
	VarSetShort(_T("OSMODE"), osmode);	
	VarSetShort(_T("ORTHOMODE"), ortho);	

}
