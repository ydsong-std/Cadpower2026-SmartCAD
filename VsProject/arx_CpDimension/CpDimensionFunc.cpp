//////////////////////////////////////////////////////////////////////
//
//	 CpDimensionFunc.cpp: implementation of the CpDimension Fuction.
//						- made by iknow - 2002/12/17
//
//////////////////////////////////////////////////////////////////////

// 14, 15  별도 파일..

#include "stdafx.h"
#include "adslib.h"
#include "dbents.h"
//#include "cvar.h"
//#include "CommonFunc.h"
//#include "DimMainDlg.h"
//#include "dimmake.h"
#include "maacXData.h"
//#include "CpDimensionFunc.h"


extern CDimMainDlg _DimMainDlg;
extern AsdkDataManager<CDocData> *gpDocVars;


double getCpScale()		// 우선은 LTSCALE
{
	double val;
	VarGetReal(_T("LTSCALE"), val);	
	return val;
}

bool setCpScale(double val)
{
//	return VarSetReal("LTSCALE", val);
	return true;
}

void DimArcDrawFunc()
{
	AcDbObjectId arcId;
	ads_name en;
	ads_point ptr;
	if (EntSel(_T("\n 호 를 선택하세요."), en, ptr)!= RTNORM)	
		return; // 선택이 올바르지 않을때 탈출.
	acdbGetObjectId(arcId, en);

	AcDbEntity *pEnt;
	if (acdbOpenObject(pEnt, arcId, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("\n\n <*ERROR*>Arc를 여는데 실패 했습니다\n"));	
		return;
	}
	if (!pEnt->isKindOf(AcDbArc::desc())) {
		pEnt->close();
		ads_printf(_T("\n\n <*ERROR*>Arc가 아닙니다!\n"));	
		return;
	}
	AcDbArc* pArc;
	AcGePoint3d ept;
	double len;
	pArc = AcDbArc::cast(pEnt);
	if (pArc==NULL)
		return;	
	pArc->getEndPoint(ept);
	pArc->getDistAtPoint(ept, len);
	pArc->close();

	CString str = getDimensionText(len, AcDbObjectId::kNull);

	struct resbuf rb;
	if (ads_getvar(_T("dimaso"), &rb)!=RTNORM)		return;			
	if (!rb.resval.rint) {
		ads_command(RTSTR, _T("_dimangular"),	
					RTPOINT, ptr,
					RTSTR, _T("T"),	
					RTSTR, str,
					RTSTR, PAUSE,
					RTSTR, _T(""),	
					RTNONE);
		return;
	}
	ads_command(RTSTR, _T("_dimangular"),	
				RTPOINT, ptr,
				RTSTR, _T("T"),	
				RTSTR, str,
				RTSTR, PAUSE,
				RTNONE);

	ads_name arcDim;
	ads_entlast(arcDim);
	AcDbObjectId idArcDim;
	acdbGetObjectId(idArcDim, arcDim);
	if (idArcDim != AcDbObjectId::kNull) 
	{
//-- by iknow... 2006.9.21 --// 호치수 업데이트 삭제..
		//addArcDimXdata(idArcDim);
		//addArcDimReactor(idArcDim);
		double dTmp = (_DimMainDlg.m_bByCpScale)?_DimMainDlg.m_dCpScale:_DimMainDlg.m_dDimscale; //-- by iknow... 2003.08.04 --//
		setDimensionVar(idArcDim, _DimMainDlg.GetSelDimstyleId(), dTmp);
	}
}

//-- by iknow... 2006.9.21 --//		호치수 업데이트 삭제....
//
//void updateArcDim()
//{
//	ArcDimensionReactor* pDimReactor = gpDocVars->docData(curDoc()).m_ArcDimReactor;
//	if (pDimReactor == NULL) {
//		ads_printf(_T("\n\n <*ERROR*>호 치수 업데이트에 실패 하였습니다!\n"));	
//		return;
//	}
//
//	AcDbObjectId arcDimId;
//	while(!pDimReactor->m_updateList.isEmpty()) {
//		if (pDimReactor->m_updateList.length()==0)
//			return;
//		arcDimId = pDimReactor->m_updateList.first();
//		updateArcDim(arcDimId);  // 순환 반복 막을것.
//		pDimReactor->m_updateList.removeFirst();
//	}
//	pDimReactor->m_updateList.setLogicalLength(0);
//}
//
//
//// 생성시와는 다른 루틴..
//// Jig에서는 스타일 setDimstyleData 사용으로 현재설정 또는 스타일로 출력.
////
//bool updateArcDim(AcDbObjectId arcDimId)
//{
//	AcDb3PointAngularDimension* pArcDim;
//	if (acdbOpenObject(pArcDim, arcDimId, AcDb::kForWrite) != Acad::eOk)
//		return false;
//
//	TCHAR* outPut=NULL;	
//	CString post1, post2;
//	double lfac;
//	int dec, zin, lunit;
//	dimpost(pArcDim, outPut);
//
//	post1 = post2 = outPut;
//	if(!post1.IsEmpty())
//		delString(outPut);
//
//	dec = dimdec(pArcDim);
//	zin = dimzin(pArcDim);
//	lunit = dimunit(pArcDim);
//	lfac = dimlfac(pArcDim);
//
//	AcGePoint3d arcPt = pArcDim->arcPoint();
//	AcGePoint3d cenPt = pArcDim->centerPoint();
//	AcGePoint3d xl1Pt = pArcDim->xLine1Point();
//	AcGePoint3d xl2Pt = pArcDim->xLine2Point();
//
//	//	process
//	CString str;//1, str2;
//	double ang = AcGeVector3d(xl1Pt-cenPt).angleTo(AcGeVector3d(xl2Pt-cenPt), AcGeVector3d(0,0,1));
//
//	int pos;
//	CString tmp;
//	double len1 = getArcLength(cenPt.distanceTo(xl1Pt), ang);
//	len1 *= lfac; // 비율로 곱할것.
//	roundString(str, len1, dec);
//	strByDimzin(str, zin);
//	if (lunit == 6)
//		addComma2Num(str);
//	pos = post1.Find(_T("<>"));	
//	if (pos==-1)	
//		post1 = str + post1;
//	else {
//		tmp = post1;
//		post1.Left(pos);
//		tmp.Mid(pos+2);
//		post1 = post1 + str + tmp;
//	}
//
//	double len2 = getArcLength(cenPt.distanceTo(xl2Pt), ang);	
//	len2 *= lfac; // 비율로 곱할것.
//	roundString(str, len2, dec);
//	strByDimzin(str, zin);
//	if (lunit == 6)
//		addComma2Num(str);
//	pos = post2.Find(_T("<>"));	
//	if (pos==-1)
//		post2 = str + post2;
//	else {
//		tmp = post2;
//		post2.Left(pos);
//		tmp.Mid(pos+2);
//		post2 = post2 + str + tmp;
//	}
//
//	if (post1 != post2)
//		post1 = post1 + _T(" ~ ") + post2;	
//
//	pArcDim->setDimensionText((LPCTSTR)post1);
//	pArcDim->close();
//	return true;
//}
//
//
//
//// 2. 도면이 바뀌고. 복사해서 붙일때.
//// 1. 명령어 사용하여 새로 만들때... 되구.
//// 3. 프로그램 로딩하여 다 붙일때.
//void addArcDimReactor()
//{
//	Acad::ErrorStatus es ;
//	AcDbBlockTable* pBlockTbl ;
//	AcDbBlockTableRecord* pMS ;
//
//	if ( (es = acdbCurDwg()->getBlockTable (pBlockTbl, AcDb::kForRead)) != Acad::eOk ) {
//		ads_printf (_T("\n\n <*ERROR*>Block Table을 열수 없습니다!\n")) ;	
//		return ;
//	}
//	if ( (es =pBlockTbl->getAt(ACDB_MODEL_SPACE, pMS, AcDb::kForWrite)) != Acad::eOk ) {
//		ads_printf (_T("\n\n <*ERROR*>Model Space를 얻을수 없습니다!\n")) ;	
//		pBlockTbl->close () ;
//		return ;
//	}
//	pBlockTbl->close () ;
//
//	AcDbBlockTableRecordIterator *pBtrIter ;
//	if ( (es =pMS->newIterator (pBtrIter) ) != Acad::eOk ) {
//		ads_printf (_T("\n\n <*ERROR*>Model Space iterator를 생성할수 없습니다!\n")) ;	
//		pMS->close () ;
//		return ;
//	}
//	AcDbEntity* pEnt;
//	for ( pBtrIter->start (); !pBtrIter->done () ; pBtrIter->step () ) {
//		if ( (es =pBtrIter->getEntity (pEnt, AcDb::kForWrite)) != Acad::eOk ) {
//			//-- by iknow... 2004.07.02 --//	특정 레이어가 잠겨있을 경우 에러 메시지 
//			//			ads_printf ("\n\n <*ERROR*>Entity를 열수 없습니다!\n");
//			continue ;
//		}
//		if ( pEnt->isA() != AcDb3PointAngularDimension::desc () ) {
//			pEnt->close () ;
//			continue ;
//		}
//		if (!maacXData::IsContainXData(pEnt)) {
//			pEnt->close();
//			continue ;
//		}
//		addArcDimReactor(pEnt);
//		es = pEnt->close();
//	}
//	delete pBtrIter;
//	pMS->close ();
//}
//
//
//void addArcDimReactor(AcDbEntity* pEnt)
//{
//	CString appname, data;
//	appname.Format(_T("CP10_ARCDIMENSION"));	
//	maacXData::GetObjXData(pEnt, appname, data);
//	if (data != _T("CP10_ARCDIMENSION_OBJECT"))	
//		return;
//
//	AcDbObject* pObj = AcDbObject::cast(pEnt);
//	ArcDimensionReactor* pDimReactor = gpDocVars->docData().m_ArcDimReactor;
//	if (pDimReactor == NULL) {
//		ads_printf(_T("\n\n <*ERROR*>리액터 부착 실패\n"));	
//		return;
//	}
//	pDimReactor->addToObject(pObj);
//	pObj->close();
//}
//
//
//void addArcDimReactor(AcDbObjectId arcDimId)
//{
//	AcDbObject* pObj;
//	if (acdbOpenObject(pObj, arcDimId, AcDb::kForWrite) != Acad::eOk) {
//		ads_printf(_T("\n\n <*ERROR*>객체를 여는데 실패\n"));	
//		return;
//	}
//
//	ArcDimensionReactor* pDimReactor = gpDocVars->docData().m_ArcDimReactor;
//	if (pDimReactor == NULL) {
//		ads_printf(_T("\n\n <*ERROR*>리액터 부착 실패\n"));	
//		return;
//	}
//	pDimReactor->addToObject(pObj);
//	pObj->close();
//}
//
//
//void remArcDimReactor(AcDbObjectId arcDimId)
//{
//	AcDbEntity* pEnt;
//	if (acdbOpenObject(pEnt, arcDimId, AcDb::kForWrite) != Acad::eOk) {
//		ads_printf(_T("\n\n <*ERROR*>객체를 여는데 실패 하였습니다!\n"));	
//		return;
//	}	
//
//	AcDbVoidPtrArray* arr = pEnt->reactors();
//	ArcDimensionReactor* pArcDimReactor = (ArcDimensionReactor*)arr->first();
//
//	pEnt->removeReactor(pArcDimReactor);
//	pEnt->close();
//}
//
//void addArcDimXdata(AcDbObjectId arcDimId)
//{
//	CString appName, xData;
//	appName.Format(_T("CP10_ARCDIMENSION"));	
//	xData.Format(_T("CP10_ARCDIMENSION_OBJECT"));	
//	maacXData::addXdata(arcDimId, appName, xData);
//}



CString getDimensionText(double val, AcDbObjectId dimstyle) // 치수유형에 따른 스트링 문자 구하기.
{
	CString str;
	TCHAR* dimtext = NULL;	
	AcGePoint3d x1p, x2p, dp;
	x1p = AcGePoint3d(0,0,0);
	dp = x2p = x1p + AcGeVector3d(1,0,0) * val;

	TCHAR measureBuf[512];	
	AcDbAlignedDimension dim(x1p, x2p, dp, dimtext, dimstyle); //치수유형없음 현재유형.
#ifdef _ACR23
	dim.formatMeasurement(measureBuf, 512, val, _T(""));	
#else
	dim.formatMeasurement(measureBuf, val, _T(""));	
#endif
	str.Format(measureBuf);
	return str;
}
