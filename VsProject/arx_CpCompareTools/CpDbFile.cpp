// CpDbFile.cpp: implementation of the CpDbFile class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpObjList.h"
#include "CpDbAgg.h"
#include "CpDbCompare.h"
#include "CpDbFile.h"

#include "CpGeRect.h"
#include "CpMetaData.h"

#include "math.h" // fabs();

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


//-- by iknow... 2007.5.2 --// CpMacro.h 사용..
//#define PI      ((double)3.14159265358979323846)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbFile::CpDbFile()
{
	m_bIsLayerFrozen = true;
}

CpDbFile::CpDbFile(const TCHAR *filename, CpDbFile *pSourceFile)	
: m_pSourceFile(pSourceFile)
{
	m_strFileName.Format(filename);
	m_pMEntList = new CpObjList;
	m_pPEntList = new CpObjList;
	m_pMEntList->RemoveAll();
	m_pPEntList->RemoveAll();

	m_bIsLayerFrozen = true;

	m_arVirtualId.setPhysicalLength(10);
	m_arVirtualId.setGrowLength(5);
//	m_arVirtualId.removeSubArray(0, m_arVirtualId.length()-1); // ASSERTION Failure 뜬다.
}

CpDbFile::~CpDbFile()
{
	m_pMEntList->RemoveAll();
	m_pPEntList->RemoveAll();
	delete m_pMEntList, m_pPEntList;
}

bool CpDbFile::OpenFile()
{
	Acad::ErrorStatus es = acDocManager->appContextOpenDocument(m_strFileName), es2;
	if(es!=Acad::eOk) {
		acedAlert(_T("\nError opening DWG!!"));	
		return false;
	}
	
	m_pDocument = acDocManager->curDocument(); // m_pDocument 초기화
	AcDbDatabase *pDatabase = m_pDocument->database();

	AcDbBlockTable *pTable;
	if (Acad::eOk != pDatabase->getBlockTable(pTable, AcDb::kForRead)) {
		acedAlert(_T("Error getting BlockTable of DWG!"));	
	//	delete pDatabase;
        return false;
	}

	AcDbBlockTableRecord *pRecord1, *pRecord2;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord1, AcDb::kForRead);
	es2 = pTable->getAt(ACDB_PAPER_SPACE, pRecord2, AcDb::kForRead);
	pTable->close();
	if (es != Acad::eOk) {
		acedAlert(_T("Error getting model space of DWG!"));	
	//	delete pDatabase;
		return false;
	}
	if (es2 != Acad::eOk) {
		acedAlert(_T("Error getting paper space of DWG!"));	
	//	delete pDatabase;
		return false;
	}

	AcDbBlockTableRecordIterator *pIter1, *pIter2;
	if (Acad::eOk != pRecord1->newIterator(pIter1)) {
        acedAlert(_T("Error iterating model space of DWG!"));	
        pRecord1->close();
		pRecord2->close();
	//	delete pDatabase;
        return false;
    }
	if (Acad::eOk != pRecord2->newIterator(pIter2)) {
        acedAlert(_T("Error iterating paper space of DWG!"));	
        pRecord1->close();
		pRecord2->close();
		delete pIter1;
	//	delete pDatabase;
        return false;
    }

	AcDbObjectId tempId;
	int cnt = 1;
	for(pIter1->start(); !pIter1->done(); pIter1->step()) {
		if (Acad::eOk != pIter1->getEntityId(tempId)) {
			acedAlert(_T("Error getting ObjectId!!"));	
			continue;
		}
		CpDbObject tempObj(tempId);
		tempObj.SetID(cnt++);
		m_pMEntList->AddTail(tempObj);
	}
	cnt = 1;
	for(pIter2->start(); !pIter2->done(); pIter2->step()) {
		if (Acad::eOk != pIter2->getEntityId(tempId)) {
			acedAlert(_T("Error getting ObjectId!!"));	
			continue;
		}
		CpDbObject tempObj(tempId);
		tempObj.SetID(cnt++);
		m_pPEntList->AddTail(tempObj);
	}

	delete pIter1, pIter2;
	pRecord1->close();
	pRecord2->close();
	return true;
}

bool CpDbFile::CloseFile()
{
	if (m_pSourceFile != NULL) {
		acDocManager->lockDocument(m_pDocument); // Application context라서 이래야 save가 된다.

		// Virtual Entity 지우기...
		AcDbEntity *pEnt;
		for (int i=0; i<m_arVirtualId.length(); i++) {
			if (Acad::eOk != acdbOpenObject(pEnt, m_arVirtualId[i], AcDb::kForWrite)) return false;
			pEnt->erase();
			pEnt->close();
		}

		if (Acad::eOk != m_pDocument->database()->saveAs(CpDbAgg::MarkName(m_strFileName))) {
			acedAlert(_T("\nError saving DWG!"));	
			return false;
		}
		if (Acad::eOk != m_pDocument->database()->saveAs(CpDbAgg::MarkName(m_strFileName))) {
			acedAlert(_T("\nError saving DWG!"));	
			return false;
		}
		// save를 두번 하고 닫아야만 저장할 지 묻는 대화창이 안뜬다.
		acDocManager->unlockDocument(m_pDocument);
	}/* // 만일 SourceFile에서 Select4Text를 하게 되면 이 부분을 열어야 한다.
	else {
		acDocManager->lockDocument(m_pDocument);
		acDocManager->sendStringToExecute(m_pDocument, "_qsave ");
		acDocManager->unlockDocument(m_pDocument);
	}*/
/*
	if (Acad::eOk != acDocManager->closeDocument(m_pDocument)) {
		acedAlert("\nError closing DWG!");
		return false;
	}*/ // 이렇게 하면 멘 뒤에꺼만 닫는다. ARX 버그인 듯...
//	acDocManager->sendStringToExecute(m_pDocument, "close ");
	else acDocManager->sendStringToExecute(m_pDocument, _T("close "));	

//	delete pDatabase;
	return true;
}

int CpDbFile::Compare()
{
	CpDbCompare *pComp = new CpDbCompare(m_strFileName);

//	if (pComp->CheckSavetime() == -1) return -1;

	if (!m_pDocument->database()->tilemode()) {
		acDocManager->lockDocument(m_pDocument);
		m_pDocument->database()->setTilemode(true);
		acDocManager->unlockDocument(m_pDocument);
	}

	if (pComp->CheckLayerTable(m_pDocument->database(), m_pSourceFile->m_pDocument->database()) == -1)
		return -1;

	int result = 1;
	// in Model Space
	if (CompareEachSpace(pComp, true) < 0) result -= 3;
	// in Paper Space
//	if (CompareEachSpace(pComp, false) < 0) result -= 5; // 이거 말고 밑에꺼로...
//	if (pComp->CheckPaperSpace(m_pPEntList, m_pSourceFile->GetPaperEntList()) <= 0) 
//		result -= 5;
	m_bIsLayerFrozen = pComp->IsLayerFrozen();
	
	delete pComp;
	return result;
}

int CpDbFile::CompareEachSpace(CpDbCompare *pComp, bool isModel)
{
	// 기준 도면의 각각의 Entity를 추출하여 비교 루틴으로 보냄.
	CpObjList *pTempList = isModel ? m_pSourceFile->GetModelEntList() : m_pSourceFile->GetPaperEntList();
//	CpObjList *pTempList;
//	if (isModel) pTempList = m_pSourceFile->GetModelEntList();
//	else pTempList = m_pSourceFile->GetPaperEntList();
	
	CpDbObject *pTempObj;
	AcDbEntity *pOpenedSourceEnt;
	CpObjPtrList *pPtrList = new CpObjPtrList;

//	Select4Dim(isModel); // Explode된 dimension 객체를 걸러내기 위함...
//	Select4Text(isModel); // Explode된 dimension 객체를 걸러내기 위함...
	
	bool result = true;
	POSITION pos = pTempList->GetHeadPosition();
	//int count = pTempList->GetCount();
	while (pos) {
		pTempObj = &pTempList->GetNext(pos); // .

		if (pTempObj->GetCheckFlag() == MATCHED) continue;

		if (Acad::eOk != acdbOpenObject(pOpenedSourceEnt, pTempObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			delete pPtrList;
			return -1;
		}

	//	CpObjPtrList *pPtrList = new CpObjPtrList;
		pPtrList->RemoveAll();

		// Selection Set 가져오기...
		// Text는 그 특수 알고리즘에 의해 따로 구현됨
		int rs = SelectByCross(pOpenedSourceEnt, pPtrList, isModel);

		if (rs <= 0) {
			pTempObj->SetCheckFlag(UNCHECKED);
			pTempObj->SetMatchFlag(rs == 0 ? (UINT)1 : (UINT)0); // IDS_.._NOMATCHENT의 구분코드
			pOpenedSourceEnt->close();
			continue;
		}

		int count2 = pPtrList->GetCount();
		// 비교가 끝난 Entity에 check를 해준다.
		switch (pComp->Run(pPtrList, pOpenedSourceEnt)) {
		case 0:
			pTempObj->SetCheckFlag(NONMATCHED);
			break;
		case 1:
			pTempObj->SetCheckFlag(MATCHED);
			break;
		case 2:
			pTempObj->SetCheckFlag(UNCHECKED);
			pTempObj->SetMatchFlag((UINT)1); // IDS_.._NOMATCHENT의 구분코드
			break;
		default:
			acedAlert(_T("Invalid return from CpDbCompare!!"));	
		}

	//	if (pPtrList->GetCount() > 1) result = EraseVirtualEnt(pPtrList);

		pOpenedSourceEnt->close();
	//	delete pPtrList;
		if (!result) break;
	}

	delete pPtrList;
	return (result ? 1 : 2);
}

int CpDbFile::SelectFiltering(const AcDbEntity *pSrcEnt, const AcDbEntity *pTarEnt)
{
	// dimension은 자기와 같은 객체 또는 Text, MText를 filtering한다.
//	if (pSrcEnt->isKindOf(AcDbDimension::desc()) != Adesk::kTrue && 
//		pTarEnt->isKindOf(pSrcEnt->isA()) != Adesk::kTrue) return 0;
	if (pSrcEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue) {
		if (pTarEnt->isKindOf(pSrcEnt->isA()) == Adesk::kTrue ||
			pTarEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pTarEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue)
			return 1;
		else return 0;
	}
	else if (pTarEnt->isKindOf(pSrcEnt->isA()) != Adesk::kTrue) return 0;

	// 선의 경우, 두 선이 평행할 경우를 filter에 추가 시킨다.
	if (pSrcEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) {
		AcDbLine *pSrcLine = AcDbLine::cast(pSrcEnt);
		AcDbLine *pTarLine = AcDbLine::cast(pTarEnt);
		if (!pTarLine) return 0;
		AcGeVector3d srcVec = pSrcLine->startPoint() - pSrcLine->endPoint();
		AcGeVector3d tarVec = pTarLine->startPoint() - pTarLine->endPoint();
		AcGeTol tol;
		tol.setEqualVector(input.m_dSelTol * 0.1); // 허... 이거 참 귀찮군...
		if (srcVec.isParallelTo(tarVec, tol) != Adesk::kTrue) return 0;
	}

	if (pSrcEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDbArc::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDbCircle::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDbEllipse::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDbPolyline::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDb2dPolyline::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDb3dPolyline::desc()) == Adesk::kTrue ||
	//	pSrcEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue ||
	//	pSrcEnt->isKindOf(AcDbLeader::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
		pSrcEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) {

		AcDbExtents srcExt, tarExt;
		if (pSrcEnt->getGeomExtents(srcExt) != Acad::eOk) return -1;
		if (pTarEnt->getGeomExtents(tarExt) != Acad::eOk) return -1;

		// 각각의 rect를 만들고, 그 rect가 slim할 경우(line) 그 폭, 또는 높이를 더해준다...
		CpGeRect srcRect, tarRect;
		if (!srcRect.Set(srcExt.minPoint(), srcExt.maxPoint())) return -1;
		if (!tarRect.Set(tarExt.minPoint(), tarExt.maxPoint())) return -1;
		if (!srcRect.MakeTrueRect(input.m_dSelTol, input.m_dTolerance)) return -1;
		if (!tarRect.MakeTrueRect(input.m_dSelTol, input.m_dTolerance)) return -1;
		
	//	if (!srcRect.Offset(input.m_dSelTol)) return -1;
		// 이거 하면 더 안잡힌다. 해보면 안다...

		// 두 rect의 substract rect의 넓이가 source rect 또는 target rect의 
		// 넓이의 반 이상을 차지할 경우를 주 filter로 함...
		CpGeRect substRect = srcRect.Substract(tarRect);
		if (substRect.IsEqualTo(CpGeRect::NullRect, input.m_dTolerance)) return 0;
		if (substRect.CalcArea() < 0.48 * srcRect.CalcArea() && // '&&' ? '||' ?...
			substRect.CalcArea() < 0.48 * tarRect.CalcArea()) // 0.5보단 이게 낫더군..
			return 0;
	}

	return 1;
}

int CpDbFile::SelTextFiltering(const AcDbEntity *pSrcEnt, const AcDbEntity *pTarEnt)
{
	// text의 경우, layer가 같은 경우를 filter에 추가한다.
	TCHAR *SrcBuf = pSrcEnt->layer();	
	TCHAR *TarBuf = pTarEnt->layer();	
	if (_tcsicmp(SrcBuf, TarBuf) != 0) {	
		acutDelString(SrcBuf);
		acutDelString(TarBuf);
		return 0;
	}
	acutDelString(SrcBuf);
	acutDelString(TarBuf);

	AcDbExtents srcExt, tarExt;
	if (pSrcEnt->getGeomExtents(srcExt) != Acad::eOk) return -1;
	if (pTarEnt->getGeomExtents(tarExt) != Acad::eOk) return -1;

	// 각각의 rect를 만들고, 그 rect가 slim할 경우(line) 그 폭, 또는 높이를 더해준다...
	CpGeRect srcRect, tarRect;
	if (!srcRect.Set(srcExt.minPoint(), srcExt.maxPoint())) return -1;
	if (!tarRect.Set(tarExt.minPoint(), tarExt.maxPoint())) return -1;
	if (!srcRect.MakeTrueRect(input.m_dSelTol, input.m_dTolerance)) return -1;
	if (!tarRect.MakeTrueRect(input.m_dSelTol, input.m_dTolerance)) return -1;
	CpGeRect uniRect = srcRect.Union(srcRect.Clon(srcRect.width(), srcRect.height()));

	// 걸치기만 하면 잡아내기로 함...
	CpGeRect substRect = uniRect.Substract(tarRect);
	if (substRect.IsEqualTo(CpGeRect::NullRect, input.m_dTolerance)) return 0;
	if (substRect.CalcArea() <= 0.0) return 0; // in case of text
//	if (substRect.CalcArea() < 0.5 * uniRect.CalcArea() &&
//		substRect.CalcArea() < 0.5 * tarRect.CalcArea()) 
//		return 0;
//	if (uniRect.CalcArea() < 0.5 * tarRect.CalcArea()) return 0;

	return 1;
}

int CpDbFile::SelectByCross(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel)
{
	AcDbEntity *pEnt;
	CpDbObject *pTempObj;

	POSITION pos = isModel ? m_pMEntList->GetHeadPosition() : m_pPEntList->GetHeadPosition();
	if (!pos) return -1;
	while (pos) {
		pTempObj = isModel ? &m_pMEntList->GetNext(pos) : &m_pPEntList->GetNext(pos);

		if (pTempObj->GetCheckFlag() == MATCHED) continue;

		if (pTempObj->GetEntityPtr(pEnt) != Acad::eOk) return -1;
	/* // 이 기능은 빼달라는 요청이..
		if (pOpenedSourceEnt->isKindOf(AcDbDimension::desc()) != Adesk::kTrue &&
			pTempObj->GetCheckFlag() == NONMATCHED) {
			pEnt->close();
			continue; // 과연 무사할지..
		}
	*/
		int rs;
		if (pOpenedSourceEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pOpenedSourceEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
			rs = SelTextFiltering(pOpenedSourceEnt, pEnt);
		else rs = SelectFiltering(pOpenedSourceEnt, pEnt);

		if (rs == 1) pPtrList->AddTail(pTempObj);
		
		pEnt->close();
	}

//	return (pPtrList->IsEmpty() ? 0 : 1);
	if (pPtrList->IsEmpty()) return 0;

	// 선 연결 불량 경우를 위해 virtual entity를 만든다.
	// 이는 후에 도면을 닫을 때 일괄적으로 지워준다. (m_arVirtualId)
//	bool result = true;
//	if (pPtrList->GetCount() > 1 &&
//		pOpenedSourceEnt->isKindOf(AcDbLine::desc()) == Adesk::kTrue) // 일단은 line만..
//		result = CreateVirtualEnt(pOpenedSourceEnt, pPtrList, isModel);

//	return (result ? 1 : 2);
	return true;
}

bool CpDbFile::CreateVirtualEnt(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel)
{
	CpObjPtrList *pBufList = new CpObjPtrList;
	CpDbObject *pFirstObj = NULL;

	if (!ExtractEnts(pOpenedSourceEnt, pPtrList, pBufList)) {
		delete pBufList;
		return false;
	}
	if (!FindFirstEnts(pBufList, pFirstObj)) {
		delete pBufList;
		return false;
	}
	if (!CreateFromList(pPtrList, pBufList, pFirstObj, isModel)) {
		delete pBufList;
		return false;
	}

	delete pBufList;
	return true;
}

bool CpDbFile::ExtractEnts(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, CpObjPtrList *pBufList)
{
	AcDbEntity *pEnt;
	CpDbObject *pObj;

	AcDbLine *pSrcLine = AcDbLine::cast(pOpenedSourceEnt);
	AcGePoint3d srcPt1 = pSrcLine->startPoint();
	AcGePoint3d srcPt2 = pSrcLine->endPoint();
	AcGeVector3d srcVec = srcPt2 - srcPt1;

	POSITION pos = pPtrList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pObj = pPtrList->GetNext(pos);

		if (pObj->GetEntityPtr(pEnt) != Acad::eOk) return false;

		if (pOpenedSourceEnt->isKindOf(pEnt->isA()) != Adesk::kTrue) {
			pEnt->close();
			continue;
		}
		
		AcDbLine *pTarLine = AcDbLine::cast(pEnt);
		AcGePoint3d tarPt1 = pTarLine->startPoint();
		AcGePoint3d tarPt2 = pTarLine->endPoint();
		if ((srcPt1 == tarPt1 && srcPt2 == tarPt2) ||
			(srcPt1 == tarPt2 && srcPt2 == tarPt1)) return false; // 완전히 똑같을 때...

		AcGePoint3d cenPt;
		cenPt.x = (tarPt2.x + tarPt1.x)/2.0;
		cenPt.y = (tarPt2.y + tarPt1.y)/2.0;
		cenPt.z = tarPt2.z;
		if (srcVec.isParallelTo(tarPt2 - tarPt1) == Adesk::kTrue &&
			srcVec.isParallelTo(srcPt1 - cenPt) == Adesk::kTrue &&
			srcVec.isParallelTo(srcPt2 - cenPt) == Adesk::kTrue) 
			pBufList->AddTail(pObj);

		pEnt->close();
	}

	return (pBufList->GetCount() > 1 ? true : false);
}

bool CpDbFile::FindFirstEnts(const CpObjPtrList *pBufList, CpDbObject *&pFirstObj)
{
	CpDbObject *pObj, *pTempObj = NULL;
	AcDbEntity *pEnt;//, *pTempEnt;
	AcGePoint3dArray gripPt;
	AcDbIntArray temp1, temp2;
	AcGePoint3d leftbottom;

	POSITION pos = pBufList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pObj = pBufList->GetNext(pos);
		if (pObj->GetEntityPtr(pEnt) != Acad::eOk) return false;
		if (pEnt->getGripPoints(gripPt, temp1, temp2) != Acad::eOk) return false;

		if (pTempObj == NULL) {
			leftbottom = gripPt[1];
			pTempObj = pObj;
			continue;
		}

		if (leftbottom.x - gripPt[1].x > AcGeContext::gTol.equalPoint()) {
			leftbottom = gripPt[1];
			pTempObj = pObj;
		}
		else if (fabs(leftbottom.x - gripPt[1].x) <= AcGeContext::gTol.equalPoint()) {
			if (leftbottom.y - gripPt[1].y > AcGeContext::gTol.equalPoint()) {
				leftbottom = gripPt[1];
				pTempObj = pObj;
			}
		}

		pEnt->close();
	}

	pFirstObj = pTempObj;
	return true;
}

bool CpDbFile::CreateFromList(CpObjPtrList *pPtrList, CpObjPtrList *pBufList, CpDbObject *pFirstObj, bool isModel)
{
	AcDbEntity *pFirstEnt;
	Acad::ErrorStatus es = pFirstObj->GetEntityPtr(pFirstEnt);
	if (es != Acad::eOk) return false;
//	AcDbLine *pVirtualLine = AcDbLine::cast(pFirstEnt->clone());
// 이렇게 복사할 경우 ObjectId가 엉켜버린다.
	AcGePoint3d startPt = AcDbLine::cast(pFirstEnt)->startPoint();
	AcGePoint3d endPt = AcDbLine::cast(pFirstEnt)->endPoint();
	TCHAR *layerBuf = pFirstEnt->layer();	
	Adesk::UInt16 colorBuf = pFirstEnt->colorIndex();
	TCHAR *ltypeBuf = pFirstEnt->linetype();	
	pFirstEnt->close();

	CpDbObject *pTempObj;
	AcDbEntity *pTempEnt;
	AcGePoint3d tempPt1, tempPt2;
	POSITION pos = pBufList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pTempObj = pBufList->GetNext(pos);
		if (pTempObj == pFirstObj) {
			pPtrList->RemoveObject(pTempObj);
			continue;
		}

		if (pTempObj->GetEntityPtr(pTempEnt) != Acad::eOk) return false;
		tempPt1 = AcDbLine::cast(pTempEnt)->startPoint();
		tempPt2 = AcDbLine::cast(pTempEnt)->endPoint();
		pTempEnt->close();

		if (startPt == tempPt1) startPt = tempPt2;
		else if (startPt == tempPt2) startPt = tempPt1;
		else if (endPt == tempPt1) endPt = tempPt2;
		else if (endPt == tempPt2) endPt = tempPt1;
		else continue;

		pTempObj->SetCheckFlag(MATCHED); // 이걸 꼭 해야 되는지는 생각을 좀...
		pPtrList->RemoveObject(pTempObj);
	//	pTempEnt->close();
	}

	AcDbObjectId lineId;
	AcDbLine *pVirtualLine = new AcDbLine(startPt, endPt);
	es = pVirtualLine->setLayer(layerBuf); 
	es = pVirtualLine->setColorIndex(colorBuf); 
	es = pVirtualLine->setLinetype(ltypeBuf);
	delete layerBuf, ltypeBuf;
//	pVirtualLine->setStartPoint(startPt);
//	pVirtualLine->setEndPoint(endPt);
	if (CpDbAgg::postToDb(pVirtualLine, lineId, isModel) != Acad::eOk) {
		delete pVirtualLine;
		return false;
	}

	CpDbVirtualObject *pVirtual = new CpDbVirtualObject(pFirstObj, lineId);
	pPtrList->AddTail(pVirtual);
/*
	CpDbVirtualObject virtualLine;
	if (isModel) { 
		m_pMEntList->AddTail(virtualLine);
		pPtrList->AddTail(&m_pMEntList->GetTail());
	}
	else {
		m_pPEntList->AddTail(virtualLine);
		pPtrList->AddTail(&m_pPEntList->GetTail());
	}
*/	
	return true;
}

bool CpDbFile::EraseVirtualEnt(CpObjPtrList *pPtrList)
{
	CpDbObject *pTempObj;
//	AcDbEntity *pTempEnt;
	POSITION pos = pPtrList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pTempObj = pPtrList->GetNext(pos);
		if (!pTempObj->IsVirtual()) continue;
/*
		acDocManager->lockDocument(m_pDocument);
		if (pTempObj->GetEntityPtr(pTempEnt, AcDb::kForWrite) != Acad::eOk) return false;
		pTempEnt->erase();
		pTempEnt->close();
		acDocManager->unlockDocument(m_pDocument);
*/	// 이렇게 하면 Error가 생긴다. 아무래도 DB 순서상 ObjectID들이 엉키는 듯 하다.
	// 지우는 작업은 도면을 닫을 때(CloseFile()) 해주도록 한다.

		m_arVirtualId.append(pTempObj->GetObjectId()); // 지워질 virtual entity들...

		CpDbVirtualObject *pVirtual = (CpDbVirtualObject *)pTempObj;
	//	*pVirtual->GetFirstObj() = *pTempObj; 
		pVirtual->GetFirstObj()->SetObjectId(pTempObj->GetObjectId()); // 글쎄...
		pVirtual->GetFirstObj()->SetCheckFlag(NONMATCHED);
		pVirtual->GetFirstObj()->SetMatchFlag(pTempObj->GetMatchFlag() | NM_PROPERTY);
		pVirtual->GetFirstObj()->SetNMConnect(true);
		delete pTempObj;
	}

	return true;
}

// Source file에서만 사용하는 함수.. CpProject에서 직접 call함.
// Source file의 표제 부분(text + ..)을 이후의 모든 비교에서 제외하는 함수.
bool CpDbFile::Select4Text(bool isModel)
{
	CpDbObject *pTempObj;
	AcDbEntity *pEnt;

	POSITION pos = isModel ? m_pMEntList->GetHeadPosition() : m_pPEntList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pTempObj = isModel ? &m_pMEntList->GetNext(pos) : &m_pPEntList->GetNext(pos); // .

		if (Acad::eOk != acdbOpenObject(pEnt, pTempObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return false;
		}

		if (pEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue)
		{	
			CpObjPtrList *pPtrList = new CpObjPtrList;
		//	SelectIfText(pEnt, pPtrList, isModel);
			SelectByCross(pEnt, pPtrList, isModel);
			POSITION pos2 = pPtrList->GetHeadPosition();
			while (pos2) 
				pPtrList->GetNext(pos2)->SetCheckFlag(MATCHED);
			delete pPtrList;
			pTempObj->SetCheckFlag(UNCHECKED); // text 자체는 UNCHECKED로 돌려주어야 한다.
		}

		pEnt->close();
	}
	
	return true;
}

bool CpDbFile::IsValidDim(const AcDbEntity *pEntity, bool isModel)
{
	TCHAR *buf1 = pEntity->layer();	
	AcDbEntity *pEnt;
	CpDbObject *pTempObj;
	int dimcount = 0, solidcount = 0;

	POSITION pos = isModel ? m_pMEntList->GetHeadPosition() : m_pPEntList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pTempObj = isModel ? &m_pMEntList->GetNext(pos) : &m_pPEntList->GetNext(pos);

		if (Acad::eOk != acdbOpenObject(pEnt, pTempObj->GetObjectId(), AcDb::kForRead))
			return false;

		TCHAR *buf2 = pEnt->layer();	
		if (pEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue && 
			_tcsicmp(buf2, buf1) == 0) dimcount++;	
		else if (pEnt->isKindOf(AcDbSolid::desc()) == Adesk::kTrue &&
			_tcsicmp(buf2, buf1) == 0) solidcount++;	

		pEnt->close();
		delete buf2;
	}

	delete buf1;

	if (dimcount >= 1 || solidcount > 4) return true; // 이 개수는 내맘대로 한 것임...
	else return false;
}

// Select4Dim 전용...
int CpDbFile::SelectByLayer(const AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList, bool isModel)
{
	AcDbEntity *pEnt;
	CpDbObject *pTempObj;

	POSITION pos = isModel ? m_pMEntList->GetHeadPosition() : m_pPEntList->GetHeadPosition();
	if (!pos) return -1;
	while (pos) {
		pTempObj = isModel ? &m_pMEntList->GetNext(pos) : &m_pPEntList->GetNext(pos);

		if (pTempObj->GetCheckFlag() == MATCHED) continue;

		if (Acad::eOk != acdbOpenObject(pEnt, pTempObj->GetObjectId(), AcDb::kForRead))
			return -1;

		if (pEnt->isKindOf(AcDbDimension::desc()) == Adesk::kTrue ||
			pEnt->isKindOf(AcDbText::desc()) == Adesk::kTrue ||
			pEnt->isKindOf(AcDbMText::desc()) == Adesk::kTrue) {
			pEnt->close();
			continue; // 이것들은 나중에 처리해줄 거니까...
		}

		TCHAR *buf1 = pOpenedSourceEnt->layer();	
		TCHAR *buf2 = pEnt->layer();	

		if (_tcsicmp(buf1, buf2) == 0) pPtrList->AddTail(pTempObj);	

		acutDelString(buf1);
		acutDelString(buf2);
		
		pEnt->close();
	}

	return (pPtrList->IsEmpty() ? 0 : 1);
}

bool CpDbFile::Select4Dim(bool isModel)
{
	CpDbObject *pTempObj;
	AcDbEntity *pEnt;

	POSITION pos = isModel ? m_pMEntList->GetHeadPosition() : m_pPEntList->GetHeadPosition();
	if (!pos) return false;
	while (pos) {
		pTempObj = isModel ? &m_pMEntList->GetNext(pos) : &m_pPEntList->GetNext(pos); // .

		if (Acad::eOk != acdbOpenObject(pEnt, pTempObj->GetObjectId(), AcDb::kForRead)) {
		//	acedAlert("Error getting Object!!");
		//	continue;
			return false;
		}

		if (pEnt->isKindOf(AcDbSolid::desc()) == Adesk::kTrue) {
			CpObjPtrList *pPtrList = new CpObjPtrList;
		//	SelectIfText(pEnt, pPtrList, isModel);
			if (IsValidDim(pEnt, isModel)) {
				if (SelectByLayer(pEnt, pPtrList, isModel) <= 0) {
					delete pPtrList;
					continue;
				}
			}
			POSITION pos2 = pPtrList->GetHeadPosition();
			while (pos2) 
				pPtrList->GetNext(pos2)->SetCheckFlag(MATCHED);
			delete pPtrList;
		}/*
		else if (pEnt->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue)
		{	
			CpObjPtrList *pPtrList = new CpObjPtrList;
		//	SelectIfText(pEnt, pPtrList, isModel);
			SelectByLayer(pEnt, pPtrList, isModel);
			POSITION pos2 = pPtrList->GetHeadPosition();
			while (pos2) 
				pPtrList->GetNext(pos2)->SetCheckFlag(MATCHED);
			delete pPtrList;
		}*/ // 요구하면 해주자...

		pEnt->close();
	}
	
	return true;
}

int CpDbFile::LogProcess()
{
	int result = 1;

//	if (!CpDbAgg::ReadDonutVar()) acedAlert("Error in reading INI file!!");

	// in Source File
	//// Model Space
	if (!LogProc_SrcMS()) result += -2;

	//// Paper Space
//	if (!LogProc_SrcPS()) result += -3; // 안한다...

	// in Target File
	//// Model Space
	if (!LogProc_TarMS()) result += -5;

	//// Paper Space
//	if (!LogProc_TarPS()) result += -9; // for CP

	// Final Log File
//	if (!LogProc_Final()) result += -17; // for CP

	return result;
}

bool CpDbFile::LogProc_SrcMS()
{
	CpObjList *pTempList = m_pSourceFile->GetModelEntList();
	if (pTempList->IsEmpty()) return false;
	POSITION pos = pTempList->GetHeadPosition();

	CpDbObject tempObj;
	CheckFlag ch;
	UINT mark;
	int count = -1;
	while (pos) {
		tempObj = pTempList->GetNext(pos);
		ch = tempObj.GetCheckFlag();
		mark = tempObj.GetMatchFlag();
		count = -1*tempObj.GetID(); // for Debug
		if (ch==UNCHECKED) {
			if (mark==0) { // 도면 비교가 도중에 중단되었을 경우.
				CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_ABORT);
			//	CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_ABORT, count);
			//	CpDbAgg::DrawDonut(tempObj, count);
				return false;
			}
			else {// 기준 도면의 어떠한 엔터티에 대응하는 엔터티가 대상 도면에 없을 때.
				CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_NOMATCHENT, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_NOMATCHENT, count);
				CpDbAgg::DrawDonut(tempObj, count);
			}
		}
	//	count--;
	}
	return true;
}

bool CpDbFile::LogProc_SrcPS()
{
	CpObjList *pTempList = m_pSourceFile->GetPaperEntList();
	if (pTempList->IsEmpty()) return false;
	POSITION pos = pTempList->GetHeadPosition();

	CpDbObject tempObj;
	CheckFlag ch;
	UINT mark;
	int count = -1;
	while (pos) {
		tempObj = pTempList->GetNext(pos);
		ch = tempObj.GetCheckFlag();
		mark = tempObj.GetMatchFlag();
		count = -1*tempObj.GetID(); // for Debug
		if (ch==UNCHECKED) {
			if (mark==0) { // 도면 비교가 도중에 중단되었을 경우.
				CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_ABORT);
				return false;
			}
			else {// 기준 도면의 어떠한 엔터티에 대응하는 엔터티가 대상 도면에 없을 때.
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_NOMATCHENT, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_NOMATCHENT, count);
				CpDbAgg::DrawDonut(tempObj, count, false);
			}
		}
	//	count--;
	}
	return true;
}

bool CpDbFile::LogProc_TarMS()
{
	CpDbObject tempObj;
	CheckFlag ch;
	UINT mark;
	int count = 1;

	if (m_pMEntList->IsEmpty()) return false;
	POSITION pos = m_pMEntList->GetHeadPosition();
	while (pos) {
		tempObj = m_pMEntList->GetNext(pos);
		ch = tempObj.GetCheckFlag();
		mark = tempObj.GetMatchFlag();
		count = tempObj.GetID(); // for Debug

		if (input.m_bDimExpCheck && tempObj.IsExpDim()) {
	//	if (tempObj.IsExpDim()) {
			CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_EXPDIM, count);
			CpDbAgg::DrawDonut(tempObj, count);
		}

		if (ch==UNCHECKED) {
			CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_UNNEC, count);
		//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_UNNEC, count);
			CpDbAgg::DrawDonut(tempObj, count);
			//break;
		}
		else if (ch==NONMATCHED) {
			if (mark & NM_LAYER) {
			//	AcDbObjectId debug = tempObj.GetObjectId();
				CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_LAYER, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_LAYER, count);
			}
			if (mark & NM_COLOR) {
				CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_COLOR, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_COLOR, count);
			}
			if (mark & NM_LINETYPE) {
				CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_LINETYPE, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_LINETYPE, count);
			}
			if (mark & NM_PROPERTY) {
				if (tempObj.GetNMDim()) CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_DIMPROPERTY, count);
				else if (tempObj.GetNMConnect()) CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_CONNECT, count);
				else CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_PROPERTY, count);
			//	CpDbAgg::Write2Log(m_strFileName, 
			//		tempObj.GetNMDim() ? IDS_MODEL_DIMPROPERTY : IDS_MODEL_PROPERTY, 
			//		count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_PROPERTY, count);
			}
			if (mark == 0) {// 선 겹침 
				CpDbAgg::Write2Log(m_strFileName, IDS_MODEL_DUPLICATE, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_MODEL_DUPLICATE, count);
			}
			CpDbAgg::DrawDonut(tempObj, count);
		}
	//	count++;
	}
	return true;
}

bool CpDbFile::LogProc_TarPS()
{
	CpDbObject tempObj;
	CheckFlag ch;
	UINT mark;
	int count = 1;
	bool bIsTitleValid = false;

	if (m_pPEntList->IsEmpty()) return false;
	POSITION pos = m_pPEntList->GetHeadPosition();
	while (pos) {
		tempObj = m_pPEntList->GetNext(pos);
		ch = tempObj.GetCheckFlag();
		mark = tempObj.GetMatchFlag();
		count = tempObj.GetID(); // for Debug
		if (ch==UNCHECKED) {
			;// 일단은.. 아무것도 안한다.
		}
		else if (ch==NONMATCHED) {
			if (mark & NM_LAYER) {
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_LAYER, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_PAPER_LAYER, count);
			}
			if (mark & NM_COLOR) {
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_COLOR, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_PAPER_COLOR, count);
			}
			if (mark & NM_LINETYPE) {
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_LINETYPE, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_PAPER_LINETYPE, count);
			}
			if (mark & NM_PROPERTY) {
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_PROPERTY, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_PAPER_PROPERTY, count);
			}
			if (mark == 0 && tempObj.GetVPScale()) {// 선 겹침
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_DUPLICATE, count);
			//	CpDbAgg::DrawDonut(tempObj, IDS_PAPER_DUPLICATE, count);
			}
			if (!tempObj.GetVPScale()) {// Viewport scale 틀림
				CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_INVVIEWPORT, count);
			}
			CpDbAgg::DrawDonut(tempObj, count, false);
		}
		else {
			AcDbEntity *pEntity;
			if (Acad::eOk != acdbOpenAcDbEntity(pEntity, tempObj.GetObjectId(), AcDb::kForRead)) {
			//	acedAlert("Error getting Object!!");
			//	continue;
				return false;
			}

			// 현재 엔터티가 표제란의 제목 text일 경우 - 그냥 넘어간다.
			TCHAR *content = NULL;	
			if (pEntity->isKindOf(AcDbText::desc()) == Adesk::kTrue) 
				content = AcDbText::cast(pEntity)->textString();
			else if (pEntity->isKindOf(AcDbMText::desc()) == Adesk::kTrue) 
				content = AcDbMText::cast(pEntity)->contents();
			CString cont;
			if (content) {
				cont = content;		// x64...
				delete content;
			}

			// 내용 비교까지 하지는 않고 그져 text일 경우는 모두 넘어가도록 해도 되긴 하지만...
			CString buf = CpDbAgg::GetFileName(m_strFileName);

			cont.Remove(_T('{')); cont.Remove('}');	
			int slash;
			while ((slash = cont.ReverseFind(_T('\\'))) >= 0)	
				cont.Delete(slash, 2); // backslash 뒷 문자까지 지워줘야 함.
			int semi = cont.ReverseFind(_T(';'));	
			if (semi>=0) cont.Delete(0, semi+1);

			if (cont.CompareNoCase(buf)) bIsTitleValid = true;

		//	cont.MakeUpper(); buf.MakeUpper();
		//	if (cont.Find(buf) >= 0) bIsTitleValid = true;
		//	if (buf.CompareNoCase(cont) == 0) bIsTitleValid = true;

			pEntity->close();
		}

	//	count++;
	}

	if (!bIsTitleValid) 
		CpDbAgg::Write2Log(m_strFileName, IDS_PAPER_TITLE);
	if (!m_bIsLayerFrozen) 
		CpDbAgg::Write2Log(m_strFileName, IDS_COMMON_LAYERFREEZED); // for CP

	return true;
}

bool CpDbFile::LogProc_Final()
{// 실제로는 각각의 log 파일이 쓰여질 때에 최종 log 파일 또한 같이 써진다.
 // 여기에서는 단지 평가하는 작업을 할 뿐이다.
	return CpDbAgg::Estimate(m_strFileName);
}
