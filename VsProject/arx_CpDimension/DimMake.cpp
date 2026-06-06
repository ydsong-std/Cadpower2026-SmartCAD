#include "stdafx.h"
#include "math.h"
#include "geassign.h"
//#include "CpMacro.h"
#include "DimMainDlg.h"



extern CDimMainDlg _DimMainDlg;
extern void add2DimSet4Explode(AcDbObjectId& objId);


bool setDimensionVar(AcDbObjectId idTarget, AcDbObjectId idStyle, double dScale)
{
	AcDbDimension* pDim;
	if (acdbOpenObject(pDim, idTarget, AcDb::kForWrite)!=Acad::eOk)	return false;
	if (!idStyle)
		idStyle = acdbCurDwg()->dimstyle();

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
	pDim->setDimensionStyle(idStyle);	
//	if (dScale!=0.0)	//-- by iknow... 2003.06.11 --//
	setDimvar(pDim, 40, 0, dScale, NULL);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
	pDim->setDimensionStyle(idStyle);	//스타일 지정->현재스타일 아닐경우 차이값이 모두 재정의됨.
	pDim->setDimstyleData(idStyle);	//해당 스타일값을 적용 -> 재정의 없음.;
//	if (dScale!=0.0)	//-- by iknow... 2003.06.11 --//
	pDim->setDimscale(dScale);
#endif

	pDim->close();
	return true;
}

//-- by iknow... 2003.06.23 --//
bool copyDimensionVar(AcDbObjectId idTo, AcDbObjectId idFrom)
{
	AcDbDimension *pDimTo, *pDimFrom;
	if (acdbOpenObject(pDimFrom, idFrom, AcDb::kForRead)!=Acad::eOk)	return false;
	if (acdbOpenObject(pDimTo, idTo, AcDb::kForWrite)!=Acad::eOk) {
		pDimFrom->close();
		return false;
	}

	AcDbObjectId idStyle = pDimFrom->dimensionStyle();	
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_
	pDimTo->setDimensionStyle(idStyle);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
	pDimTo->setDimensionStyle(idStyle);	//스타일 지정->현재스타일 아닐경우 차이값이 모두 재정의됨.
	pDimTo->setDimstyleData(idStyle);	//해당 스타일값을 적용 -> 재정의 없음.;
#endif		
	struct resbuf *pRb = pDimFrom->xData(_T("ACAD"));	
	if (pRb != NULL)
	{
		pDimTo->setXData(pRb);
		ads_relrb(pRb);
	}

	pDimFrom->close();
	pDimTo->close();
	return true;
}

//angle :: radian angle
//AcDbRotatedDimension make func
AcDbObjectId DimensionMake(AcGePoint3d& basept, double angle, double dist, 
						   AcGePoint3d dimpt, double rotate, double dimlineangle)
{
	ads_point apt1, apt2, apt3, apt4;
	double radian;
	
	ads_polar(asDblArray(basept), angle, dist, apt1); //다음 점에 따른 임시 위치 설정
	radian = RTD(dimlineangle);
	angle = RTD(angle);
	//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
	//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
	if (fabs(angle-radian) > 90 && fabs(angle-radian) < 270) {
		dimlineangle = radian + 180;
		if (dimlineangle > 360) dimlineangle -= 360;
		dimlineangle = DTR(dimlineangle);
	}
	//치수선의 각도에 맞게 거리 만큼 떨어진 임시 위치 지정..
	ads_polar(asDblArray(basept), dimlineangle, dist, apt2); 
	radian = radian - 90;
	if (radian < 0) radian += 360;
	ads_polar(apt2, DTR(radian), dist, apt3); //보조선에 해당하는 선을 구성..
	ads_inters(asDblArray(basept), apt1, apt2, apt3, 0, apt4);

	AcDbObjectId objId = DimensionMake(basept, asPnt3d(apt4), dimpt, rotate);

	basept = asPnt3d(apt4);
	return objId;
}

//angle & dimlineangle == radian value
//AcDbAlignedDimension make func
AcDbObjectId DimensionMake(AcGePoint3d& basept, double angle, double dist, 
						   AcGePoint3d dimpt, double dimlineangle)
{
	ads_point apt1, apt2, apt3, apt4;
	double radian;
	
	ads_polar(asDblArray(basept), angle, dist, apt1); //다음 점에 따른 임시 위치 설정
	radian = RTD(dimlineangle);
	angle = RTD(angle);
	//치수선의 진행 각도와 구해진 DimLine 각도가 예각이 아니면 DimLine각도가 
	//반대 방향이므로 이를 수정하여 원래의 방향으로 치수선이 생기도록 보정한다.
	if (fabs(angle-radian) > 90 && fabs(angle-radian) < 270) {
		dimlineangle = radian + 180;
		if (dimlineangle > 360) dimlineangle -= 360;
		dimlineangle = DTR(dimlineangle);
	}
	//치수선의 각도에 맞게 거리 만큼 떨어진 임시 위치 지정..
	ads_polar(asDblArray(basept), dimlineangle, dist, apt2); 
	radian = radian - 90;
	if (radian < 0) radian += 360;
	ads_polar(apt2, DTR(radian), dist, apt3); //보조선에 해당하는 선을 구성..
	ads_inters(asDblArray(basept), apt1, apt2, apt3, 0, apt4);
	
	AcDbObjectId objId = DimensionMake(basept, asPnt3d(apt4), dimpt);

	basept = asPnt3d(apt4);
	return objId;
}


/////////////Default Dimension Make functions///////////////////////////////////////

//AcDbRotatedDimension 
AcDbObjectId DimensionMake(AcGePoint3d basept, AcGePoint3d nextpt,
						   AcGePoint3d dimpt, double rotate)
{
	//CString strFormat;
	//strFormat.Format(L"DimensionMake base = %f, %f, next = %f, %f, dim = %f, %f, obl = %f", basept.x, basept.y, nextpt.x, nextpt.y, dimpt.x, dimpt.y, rotate);
	//::OutputDebugString(strFormat);

	///////////////////Create Entity///////////////////////
	AcDbObjectId idDim;
	AcDbRotatedDimension *pDim;
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_			// 현재설정(재정의X)대로 그리려면, 버전별로 생성해야 한다.
	pDim = new AcDbRotatedDimension;
	if (!pDim)
		return AcDbObjectId::kNull;
	pDim->setDatabaseDefaults(acdbCurDwg());
	pDim->setDimLinePoint(dimpt);
	pDim->setRotation(rotate);
	pDim->setXLine1Point(basept);
	pDim->setXLine2Point(nextpt);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
	pDim = new AcDbRotatedDimension(rotate, basept, nextpt, dimpt);
	if (!pDim)
		return AcDbObjectId::kNull;
#endif
	postToDb(pDim, idDim);
	if (idDim)
		add2DimSet4Explode(idDim);
	return idDim;
}

//AcDbAlignedDimension
AcDbObjectId DimensionMake(AcGePoint3d basept, AcGePoint3d nextpt, AcGePoint3d dimpt)
{
	///////////////////Create Entity///////////////////////
	AcDbObjectId idDim;
	AcDbAlignedDimension *pDim;
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#if _R14_			// 현재설정(재정의X)대로 그리려면, 버전별로 생성해야 한다.
	pDim = new AcDbAlignedDimension;
	if (!pDim)
		return AcDbObjectId::kNull;
	pDim->setDatabaseDefaults(acdbCurDwg());  
	pDim->setDimLinePoint(dimpt);
	pDim->setXLine1Point(basept);
	pDim->setXLine2Point(nextpt);
//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_
	pDim = new AcDbAlignedDimension(basept, nextpt, dimpt);
	if (!pDim)
		return AcDbObjectId::kNull;
#endif
	postToDb(pDim, idDim);
	if (idDim)
		add2DimSet4Explode(idDim);
	return idDim;
}

//-- by iknow... 2003.05.20 --// 사용 안함..
//
//AcDbDiametricDimension 
//AcDbObjectId DimensionMakeDia(AcDbObjectId& idStyle,
//							  AcGePoint3d chord, AcGePoint3d farchord, double length)
//{
//	///////////////////Create Entity///////////////////////
//	AcDbDiametricDimension *pDim = new AcDbDiametricDimension;
//	pDim->setDatabaseDefaults(acdbCurDwg());  
//	pDim->setChordPoint(chord);
//	pDim->setFarChordPoint(farchord);
//	pDim->setLeaderLength(length);
//	AcDbObjectId objId = DimensionAppend((AcDbDimension *)pDim);
//	if (!objId)
//		delete pDim;
//	return objId;
//}
//
//AcDbRadialDimension
//AcDbObjectId DimensionMakeRad(AcDbObjectId& idStyle,
//							  AcGePoint3d cp, AcGePoint3d chord, double length)
//{
//	///////////////////Create Entity///////////////////////
//	AcDbRadialDimension *pDim = new AcDbRadialDimension;
//	pDim->setDatabaseDefaults(acdbCurDwg()); 
//	pDim->setCenter(cp);
//	pDim->setChordPoint(chord);
//	pDim->setLeaderLength(length);
//	AcDbObjectId objId = DimensionAppend((AcDbDimension *)pDim);
//	if (!objId)
//		delete pDim;
//	return objId;
//}
//
//AcDb2LineAngularDimension
//AcDbObjectId DimensionMake2L(AcGePoint3d ap,
//							 AcGePoint3d start1, AcGePoint3d end1,
//							 AcGePoint3d start2, AcGePoint3d end2)
//{
//	///////////////////Create Entity///////////////////////
//	AcDb2LineAngularDimension *pDim = new AcDb2LineAngularDimension;
//	pDim->setDatabaseDefaults(acdbCurDwg()); 
//	pDim->setArcPoint(ap);
//	pDim->setXLine1End(end1);
//	pDim->setXLine1Start(start1);
//	pDim->setXLine2End(end2);
//	pDim->setXLine2Start(start2);
//	AcDbObjectId objId = DimensionAppend((AcDbDimension *)pDim);
//	if (!objId)
//		delete pDim;
//	return objId;
//}
//
//AcDb3PointAngularDimension
//AcDbObjectId DimensionMake3P(AcGePoint3d ap, AcGePoint3d cp, AcGePoint3d p1, AcGePoint3d p2)
//{
//	///////////////////Create Entity///////////////////////
//	AcDb3PointAngularDimension *pDim = new AcDb3PointAngularDimension;
//	pDim->setDatabaseDefaults(acdbCurDwg()); 
//	pDim->setArcPoint(ap);
//	pDim->setCenterPoint(cp);
//	pDim->setXLine1Point(p1);
//	pDim->setXLine2Point(p2);
//	AcDbObjectId objId = DimensionAppend((AcDbDimension *)pDim);
//	if (!objId)
//		delete pDim;
//	return objId;
//}
//
//AcDbOrdinateDimension
//AcDbObjectId DimensionMakeOrd(AcGePoint3d dp, Adesk::Boolean xaxis, 
//							  Adesk::Boolean yaxis, AcGePoint3d ep, AcGePoint3d op)
//{
//	///////////////////Create Entity///////////////////////
//	AcDbOrdinateDimension *pDim = new AcDbOrdinateDimension;
//	pDim->setDatabaseDefaults(acdbCurDwg());
//	pDim->setDefiningPoint(dp);
//	pDim->setLeaderEndPoint(ep);
//	pDim->setOrigin(op);
//
//    if (xaxis == Adesk::kTrue) pDim->useXAxis();
//	if (yaxis == Adesk::kTrue) pDim->useYAxis();
//	AcDbObjectId objId = DimensionAppend((AcDbDimension *)pDim);
//	if (!objId)
//		delete pDim;
//	return objId;
//}
//
//
//////////////////////////////////////////////////////////////////////////
//
//AcDbDimension Append func
//AcDbObjectId DimensionAppend(AcDbDimension *pDim)
//{
//	- blocked by iknow
//
//	//Get Current DWG File information////////////////
//	AcDbDatabase *pDb = acdbCurDwg();
//
//	//15이후부터 속성값을 일일이 다 집어넣어줘야 함.....
//	//정상적인 형태를 유지하기 위해서...
//
//	double dVal;
//	VarGetReal("DIMASZ", dVal);
//	pDim->setDimasz(dVal);
//	CString cBlk;
//	VarGetString("DIMBLK1", cBlk);
//	pDim->setDimblk1(cBlk.GetBuffer(cBlk.GetLength()));
//	VarGetString("DIMBLK2", cBlk);
//	pDim->setDimblk2(cBlk.GetBuffer(cBlk.GetLength()));
//
//	VarGetReal("DIMTXT", dVal);
//	pDim->setDimtxt(dVal);
//	VarGetReal("DIMSCALE", dVal);
//	pDim->setDimscale(dVal);
//	int iVal;
//	VarGetShort("DIMTMOVE", iVal);
//	pDim->setDimtmove(iVal);
//	VarGetShort("DIMDEC", iVal);
//	pDim->setDimdec(iVal);
//	VarGetReal("DIMEXE", dVal);
//	pDim->setDimexe(dVal);
//	VarGetReal("DIMEXO", dVal);
//	pDim->setDimexo(dVal);
//	VarGetReal("DIMGAP", dVal);
//	pDim->setDimgap(dVal);
//	VarGetShort("DIMSAH", iVal);
//	pDim->setDimsah(iVal);
//	VarGetShort("DIMLUNIT", iVal);
//	pDim->setDimlunit(iVal); 
//	VarGetShort("DIMTAD", iVal);
//	pDim->setDimtad(iVal);
//	VarGetShort("DIMTIX", iVal);
//	pDim->setDimtix(iVal);
//	//COLOR SET
//	AcCmColor _Color;
//	VarGetShort("DIMCLRT", iVal);
//	_Color.setColorIndex(iVal);
//	pDim->setDimclrt(_Color);
//	VarGetShort("DIMCLRD", iVal);
//	_Color.setColorIndex(iVal);
//	pDim->setDimclrd(_Color);
//	VarGetShort("DIMCLRE", iVal);
//	_Color.setColorIndex(iVal);
//	pDim->setDimclre(_Color);
//	VarGetShort("DIMTOFL", iVal);
//	pDim->setDimtofl(iVal);
//	
//	AcDbObjectId objId;
//
//	//dimtextstyle
//	VarGetString("DIMTXSTY", cBlk);
//	AcDbTextStyleTable *pStyleTable;
//	if (pDb->getTextStyleTable(pStyleTable, AcDb::kForRead) != Acad::eOk)
//		return objId;
//	AcDbTextStyleTableIterator *pIter;
//	AcDbTextStyleTableRecord *pStyleRec;
//	pStyleTable->newIterator(pIter);
//	for (; !pIter->done(); pIter->step()) {
//		if (pIter->getRecord(pStyleRec, AcDb::kForRead) != Acad::eOk) {
//			pStyleTable->close();
//			delete pIter;
//			return objId;
//		}
//		char *szName=NULL;
//		pStyleRec->getName(szName);
//		if (!cBlk.CompareNoCase(szName)) {
//			objId = pStyleRec->objectId();
//			pStyleRec->close();
//			break;
//		}
//		pStyleRec->close();
//	}
//	delete pIter;
//	pStyleTable->close();
//	if (objId) pDim->setDimtxsty(objId);
//
//
//
//	AcDbDatabase *pDb = acdbCurDwg();
//	AcDbObjectId objId;
//
//	AcDbBlockTable *pBlockTable;
//	if (pDb->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) 
//		return objId;
//	AcDbBlockTableRecord *pBlockRec;
//	if (pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockRec, AcDb::kForWrite) != Acad::eOk) {
//		pBlockTable->close();
//		return objId;
//	}
//	
//	if (pBlockRec->appendAcDbEntity(objId, pDim) != Acad::eOk) {
//		pBlockTable->close();
//		pBlockRec->close();
//		return objId;
//	}
//	pBlockTable->close();
//	pBlockRec->close();
//	return objId;
//}
//
//pDim에 있는 기본 치수 정보들을 objId에 셋팅한다.
//void DimensionInfoCopy(AcDbDimension *pDim, AcDbObjectId objId, bool home)
//{
//	AcDbEntity *pObj;
//	if (acdbOpenObject(pObj, objId, AcDb::kForWrite) != Acad::eOk) return;
//	AcDbDimension *pDestDim = (AcDbDimension *)AcDbEntity::cast(pObj);
//	if (!pDestDim) return;
//	pDestDim->setDimBlockPosition(pDim->dimBlockPosition());
//	pDestDim->setDimensionStyle(pDim->dimensionStyle());
//	pDestDim->setDimensionText(pDim->dimensionText());
//	pDestDim->setHorizontalRotation(pDim->horizontalRotation());
//	pDestDim->setNormal(pDim->normal());
//	if (home) 
//		pDestDim->useDefaultTextPosition();
//	else pDestDim->setTextPosition(pDim->textPosition());
//	pDestDim->setTextRotation(pDim->textRotation());
//	pObj->close();
//}
//
