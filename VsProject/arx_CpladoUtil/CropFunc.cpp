// made by lado

#include "StdAfx.h"
#include "StdArx.h"
//#include "postToDb.h"

bool isInternalEnt(AcDbEntity* pEnt, AcGePoint3dArray arrPt);
bool isInternalPnt(const AcGePoint3d& ptOne, const AcGePoint3dArray& ptArrRegion);
bool CropEntity(AcDbObjectIdArray arrCurveId,
				AcGePoint3dArray arrCropPt,
				bool bCropIn,
				AcDbObjectIdArray &arrRetId
				);

bool CropFunc(AcDbObjectIdArray arrPrevId)
{
	AcDbObjectIdArray arrCurveId;
	int rc;

	if (arrPrevId.length()>0)
		arrCurveId = arrPrevId;
	else {
		ads_name ssname;

		ads_printf(_T(">> 잘려질 대상 객체 선택.."));	
		rc = ads_ssget(NULL, NULL, NULL, NULL, ssname);
		if (rc != RTNORM) return false;

		Adesk::Int32 lCount = 0l;
		ads_sslength(ssname, (Adesk::Int32*)&lCount);

		ads_name ename;
		AcDbObjectId idObj;
		AcDbCurve *pCurve;
		
		for (long i=0l; i<lCount; i++) {
			if (ads_ssname(ssname, i, ename) != RTNORM) continue;

			if (acdbGetObjectId(idObj, ename) != Acad::eOk) continue;

			if (acdbOpenObject(pCurve, idObj, AcDb::kForRead) != Acad::eOk) continue;
			pCurve->close();

			arrCurveId.append(idObj);
		}
		
		ads_ssfree(ssname);
	}

	while(1)
	{
		int nCntCurve = arrCurveId.length();
		if (nCntCurve<1) break;

		ads_point sp, ep;
		AcGePoint3dArray arrCropPt;

		// 1. 선택을 위한 두개의 Point를 받아들인다.
		if (GetPoint(NULL, _T("\n>> 첫번째 선택점: "), sp) != RTNORM)	
			break;
		if (GetCorner(sp, _T("\n>> 두번째 선택점: "), ep) != RTNORM)	
			break;

		arrCropPt.append(asPnt3d(sp));
		arrCropPt.append(AcGePoint3d(ep[0], sp[1], sp[2]));
		arrCropPt.append(asPnt3d(ep));
		arrCropPt.append(AcGePoint3d(sp[0], ep[1], sp[2]));

		// 2. 안쪽을 자를 지 바깥쪽을 자를 지 선택한다.
		bool bCropIn;
		{
			static bool sbCropIn = false;

			TCHAR prompt[64];	
			TCHAR kword[132];	
			if (sbCropIn) _tcscpy(prompt, _T("\n>> 남겨둘 영역 [안쪽(In)/바깥쪽(Out)] <안쪽>: "));	
			else _tcscpy(prompt, _T("\n>> 남겨둘 영역 [안쪽(In)/바깥쪽(Out)] <바깥쪽>: "));	

			ads_initget(0, _T("In Out"));	
			rc = ads_getkword(prompt, kword);
			if (rc == RTNONE) _tcscpy(kword, sbCropIn ? _T("In") : _T("Out"));	
			else if (rc != RTNORM) break;

			if (_tcsicmp(kword, _T("In"))==0) bCropIn = true;	
			else bCropIn = false;

			sbCropIn = bCropIn;
		}

		// 3. 잘라내기 실행.
		AcDbObjectIdArray arrRetId;
		if (!CropEntity(arrCurveId, arrCropPt, bCropIn, arrRetId)) {
			ads_printf(_T(">> [ERROR] 잘라내기 실패!!"));	
			return false;
		}

		arrCurveId = arrRetId;
	}

	return true;
}

// 아래 arrCurveSegment의 각 객체 포인터들을 deallocate시켜줘야 한다고 manual에
// 나와 있는데, delete해주니까 계속 죽어서 일단은 deallocate 안하고 나둔다.
bool CropEntity(AcDbObjectIdArray arrCurveId,
				AcGePoint3dArray arrCropPt,
				bool bCropIn,
				AcDbObjectIdArray &arrRetId
				)
{
	int nCntCurve = arrCurveId.length();
	if (nCntCurve<1) return false;

	AcDbObjectId idTemp;
	AcDbObjectIdArray arrAddId, arrEraseId;

	AcGePlane plan;
	AcDbPolyline *pPlCrop = new AcDbPolyline(arrCropPt.length());
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0; i<arrCropPt.length(); i++)
		pPlCrop->addVertexAt(i, arrCropPt[i].convert2d(plan));
	pPlCrop->setClosed(Adesk::kTrue);
	pPlCrop->setElevation(arrCropPt[0].z);

	// 각 객체마다 iterate하면서...
	for (int j=0; j<nCntCurve; j++) {
		AcDbCurve *pCurve;
		if (acdbOpenObject(pCurve, arrCurveId[j], AcDb::kForRead) != Acad::eOk)
			continue;

		// 1. 해당 객체가 crop polyline과 만나는 점을 모두 구한다.
		AcGePoint3dArray arrPtInter;
		if (pCurve->intersectWith(pPlCrop, AcDb::kOnBothOperands, arrPtInter) != Acad::eOk) {
			pCurve->close();
			continue;
		}

		if (arrPtInter.length()<1) {
			bool bIn = isInternalEnt((AcDbEntity*)pCurve, arrCropPt);
			if ((bCropIn && bIn) || (!bCropIn && !bIn)) ;
			else { pCurve->upgradeOpen(); pCurve->erase(); }
			pCurve->close();
			
			continue;
		}

		// 교차점의 배열을 해당 entity에서의 parameter값으로 sort한다.
		// 이걸 해야 crop polyline의 방향에 관계없이 정상적으로 작동한다.
		for (int z=0; z<arrPtInter.length(); z++) {
			for (int y=z+1; y<arrPtInter.length(); y++) {
				double dZ, dY;
				pCurve->getParamAtPoint(arrPtInter[z], dZ);
				pCurve->getParamAtPoint(arrPtInter[y], dY);
				if (dZ > dY) arrPtInter.swap(z, y);
			}
		}

		// 2. getSplitCurves()로 몇개의 새 객체들을 얻어낸다.
		AcDbVoidPtrArray arrCurveSegment;
		if (pCurve->getSplitCurves(arrPtInter, arrCurveSegment) != Acad::eOk) {
			pCurve->close();
			continue;
		}

		if (arrCurveSegment.length()<1) { pCurve->close(); continue; }

		pCurve->upgradeOpen();
		pCurve->erase();
		pCurve->close();
		arrEraseId.append(arrCurveId[j]);

		// 3. 각각의 새 객체들이 crop polyline의 안에 있는지 밖에 있는지 판별한다.
		// 4. 기존 객체는 지우고, 위에서 선별한 새 객체만을 저장한다.
		bool bIn;
		//AcDbVoidPtrArray arrToDel;
		for (int k=0; k<arrCurveSegment.length(); k++) {
			bIn = isInternalEnt((AcDbEntity*)arrCurveSegment[k], arrCropPt);

			if ((bCropIn && bIn) || (!bCropIn && !bIn))
				if (postToDb((AcDbEntity*)arrCurveSegment[k], idTemp) == Acad::eOk) {
					arrAddId.append(idTemp);
					continue;
				}

			//delete arrCurveSegment[k]; // 이러면 죽는다..
			//arrToDel.append(arrCurveSegment[k]);
		}

		//for (int z=0; z<arrToDel.length(); z++) delete arrToDel[z]; // 이래도 죽는다..
	}

	delete pPlCrop;

	//for (int z=0; z<arrToDel.length(); z++) delete arrToDel[z]; // 이래도 죽는다..

	for (i=0; i<arrEraseId.length(); i++)
		arrCurveId.remove(arrEraseId[i]);

	arrCurveId.append(arrAddId);

	arrRetId = arrCurveId;
	return true;
}

bool isInternalEnt(AcDbEntity* pEnt, AcGePoint3dArray arrPt)
{
	if (!pEnt->isKindOf(AcDbCurve::desc())) return false;

	AcDbCurve *pCurve = AcDbCurve::cast(pEnt);

	double dStart, dEnd;
	AcGePoint3d ptInner;
	if (pCurve->getStartParam(dStart) != Acad::eOk) return false;
	if (pCurve->getEndParam(dEnd) != Acad::eOk) return false;
	if (pCurve->getPointAtParam((dStart+dEnd)*0.5, ptInner) != Acad::eOk)
		return false;

	return isInternalPnt(ptInner, arrPt);
}

//
// 한 점이 주어진 닫힌영역 내부(또는 경계)에 있는지 판별하는 함수.
// 입력 : 검사하고자 하는 한 점(ptOne), 닫힌영역의 꼭지점 배열(ptArrRegion)
// 출력 : 내부(true)/ 외부(false)
// 주의) 이 함수는 에러 처리를 따로 해주지 않으므로 사용시 적절한 값들을 건내주어야 한다.
//
// <기본 원리>
// 주어진 닫힌영역의 각각의 선분들 중에서 임의의 한 점(ptOne)과 동일한 y축 선상에 있는
// 선분들만을(점이 영역의 경계 위에 있지 않는 한 항상 짝수개로 나온다.) 골라낸 후,
// 그 각각의 선분의 벡터 성분과 주어진 한 점의 사잇각의 sine값들의 부호를 조사한다.
// 선분들의 개수를 n, sine값의 부호가 음수인 경우의 개수를 a라 하면,
// 'n/2 == a'인 경우가 바로 닫힌 영역 밖에 한 점이 위치해 있는 경우이다.
// 'n/2 != a'인 경우는 물론 닫힌 영역 안에 한 점이 위치해 있는 경우이다.
//
bool isInternalPnt(const AcGePoint3d& ptOne, const AcGePoint3dArray& ptArrRegion)
{
	int nTotal = 0, nInside = 0, nCount = ptArrRegion.length();
	AcGeVector3d vecMain, vecBorder, vecNormal;
	vecNormal.set(0, 0, 1); // 차후 다른 용도를 위해 바꿀 수 있다.

	for (int i=0; i<nCount; i++)
	{
		vecBorder = ptArrRegion[ i==nCount-1 ? 0 : i+1 ] - ptArrRegion[i];
		vecMain = ptOne - ptArrRegion[i];

		if (vecBorder.isParallelTo(vecMain) != Adesk::kTrue)
		{
			if ((vecMain.y >= 0 && vecMain.y <= vecBorder.y) ||
				(vecMain.y <= 0 && vecMain.y >= vecBorder.y))
			{
				nTotal++;
			//	AcGeVector3d debug = vecMain.crossProduct(vecBorder);
				if (vecNormal.isCodirectionalTo(vecMain.crossProduct(vecBorder)) == Adesk::kTrue) 
					nInside++;
			}
		}
		else if ((vecBorder.isCodirectionalTo(vecMain) == Adesk::kTrue) &&
			(vecBorder.length() >= vecMain.length()))
			return true; // 점이 경계선 위에 있는 경우..
	}

	if (nTotal%2 != 0) { // nTotal이 홀수, 즉 경계의 vertex중 하나와 동일 선상에 ptOne이 있을 때...
		nTotal--;
		nInside--;
	}

	if (nTotal == 0) return false;

	if (nInside == nTotal/2) return false; // 이게 핵심이다!!
	else return true;
}
