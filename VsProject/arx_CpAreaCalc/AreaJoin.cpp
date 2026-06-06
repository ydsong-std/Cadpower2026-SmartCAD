///////////////////////////////////////////////////////////////////
// AreaJoin

#include "stdafx.h"
#include <dbregion.h>


//-- by iknow... 2004.12.13 --//	refactoring...

//#include "brgbl.h"			// Brep stuff
//#include "brbrep.h"			// AcBrBrep
//#include "brface.h"			// AcBrFace
//#include "brloop.h"			// AcBrLoop
//#include "bredge.h"			// AcBrEdge
//#include "brvtx.h"			// AcBrVertex
//#include "brbftrav.h"		// AcBrBrepFaceTraverser
//#include "brfltrav.h"	    // AcBrFaceLoopTraverser
//#include "brletrav.h"	    // AcBrLoopEdgeTraverser
//#include "breltrav.h"	    // AcBrEdgeLoopTraverser
//#include "brlvtrav.h"	    // AcBrLoopVertexTraverser
//




// Statics functions used in this file. 
//void getRegionPoints(const AcDbObjectId objId, AcGePoint3dArray& array);
Acad::ErrorStatus addToDb(AcDbObjectId& objId, AcDbEntity* ent);

//////////////////////////////////////////////////////////////////////
//void AreaJoinProc(AcDbObjectId ObjId1, AcDbObjectId ObjId2)
//{
//	AcDbEntity *pEnt1, *pEnt2;
//
//	acdbOpenAcDbEntity(pEnt1, ObjId1, AcDb::kForWrite);
//	acdbOpenAcDbEntity(pEnt2, ObjId2, AcDb::kForWrite);
//
//	Acad::ErrorStatus es;
//	AcDbVoidPtrArray firstLines, secondLines;
//	AcDbVoidPtrArray firstRegions, secondRegions;
//	int i;
//
//	es = pEnt1->explode(firstLines);
//	if (es != Acad::eOk) {
//		for (i = 0; i < firstLines.length(); i++)
//			delete (AcRxObject*)firstLines[i];
//		for (i = 0; i < firstRegions.length(); i++)
//			delete (AcRxObject*)firstRegions[i];
//		pEnt1->close();
//		pEnt2->close();
//		return;
//	}
//
//	es = pEnt2->explode(secondLines);
//	if (es != Acad::eOk) {
//		for (i = 0; i < secondLines.length(); i++) 
//			delete (AcRxObject*)secondLines[i];
//		for (i = 0; i < secondRegions.length(); i++)
//			delete (AcRxObject*)secondRegions[i];
//		pEnt1->close();
//		pEnt2->close();
//		return;
//	}
//
//	// 첫번째 실 객체의 AcDbRegion 객체를 생성한다.
//	es = AcDbRegion::createFromCurves(firstLines, firstRegions);
//	if (es != Acad::eOk) {
//		for (i = 0; i < firstLines.length(); i++)
//			delete (AcRxObject*)firstLines[i];
//		for (i = 0; i < firstRegions.length(); i++)
//			delete (AcRxObject*)firstRegions[i];
//		pEnt1->close();
//		pEnt2->close();
//		return;
//	}
//
//	// 두번째 실 객체의 AcDbRegion 객체를 생성한다.
//	es = AcDbRegion::createFromCurves(secondLines, secondRegions);
//	if (es != Acad::eOk) {
//		for (i = 0; i < secondLines.length(); i++)
//			delete (AcRxObject*)secondLines[i];
//		for (i = 0; i < secondRegions.length(); i++)
//			delete (AcRxObject*)secondRegions[i];
//		pEnt1->close();
//		pEnt2->close();
//		return;
//	}
//
//	//pEnt1->erase();
//	pEnt1->close();
//	//pEnt2->erase();
//	pEnt2->close();
//
//
//	AcDbRegion* pFirstRegion = AcDbRegion::cast((AcRxObject*)firstRegions[0]);
//	AcDbRegion* pSecondRegion = AcDbRegion::cast((AcRxObject*)secondRegions[0]);
//		
//	// 선택된 두 실 객체를 Union한다.
//	pFirstRegion->booleanOper(AcDb::kBoolUnite, pSecondRegion);
//
//	//새로 생성된 Region을 create한다
//	AcDbObjectId objId;
//	addToDb(objId, pFirstRegion);
//
//	pFirstRegion->close();
//	pSecondRegion->close();
//
//	AcGePoint3dArray pointArray;
//	getRegionPoints(objId, pointArray);
//
//	/*
//	AcGeDoubleArray bulgeArray;
//	for(i = 0;i < pointArray.length()+1;i++)
//		bulgeArray.append(0.0);
//
//	// 분해된 첫번째 실 객체의 AcDbLine 엔티티를 삭제한다.
//	for (i = 0; i < firstLines.length(); i++) {
//		es = ((AcDbObject*)firstLines[i])->upgradeOpen();
//		if (es != Acad::eOk) ((AcDbObject*)firstLines[i])->erase();
//	}
//	// 분해된 첫번째 실 객체의 AcDbRegion 엔티티를 삭제한다.
//	for (i = 0; i < firstRegions.length(); i++) {
//		es = ((AcDbObject*)firstRegions[i])->upgradeOpen();
//		if (es != Acad::eOk) ((AcDbObject*)firstRegions[i])->erase();
//	}
//
//	// 분해된 두번째 실 객체의 AcDbLine 엔티티를 삭제한다.
//	for (i = 0; i < secondLines.length(); i++) {
//		es = ((AcDbObject*)secondLines[i])->upgradeOpen();
//		if (es != Acad::eOk) ((AcDbObject*)secondLines[i])->erase();
//	}
//	// 분해된 두번째 실 객체의 AcDbRegion 엔티티를 삭제한다.
//	for (i = 0; i < secondRegions.length(); i++) {
//		es = ((AcDbObject*)secondRegions[i])->upgradeOpen();
//		if (es != Acad::eOk) ((AcDbObject*)secondRegions[i])->erase();
//	}
//	*/
//
//}
//////////////////////////////////////////////////
//void getRegionPoints(const AcDbObjectId objId, AcGePoint3dArray& array)
//{
//	AcBrBrep* pBrep = new AcBrBrep;
//	pBrep->setSubentPath(AcDbFullSubentPath(objId, kNullSubentId));
//
//	AcBrBrepFaceTraverser brFaceTrav;
//	for (brFaceTrav.setBrep(*pBrep); !brFaceTrav.done(); brFaceTrav.next()) 
//	{
//		AcBrFaceLoopTraverser faLoopTrav;
//		AcBrFace face;
//		brFaceTrav.getFace(face);
//		for(faLoopTrav.setFace(face); !faLoopTrav.done(); faLoopTrav.next())
//		{
//			AcBrLoopEdgeTraverser loEdgeTrav;
//			if (loEdgeTrav.setLoop(faLoopTrav) == AcBr::eOk)
//			{
//				for( ; !loEdgeTrav.done(); loEdgeTrav.next())
//				{
//					AcBrEdge edge;
//					loEdgeTrav.getEdge(edge);
//					AcBrVertex start;
//					edge.getVertex1(start);
//					AcGePoint3d* pt = NULL;
//					start.getPoint(pt);
//					array.append(*pt);
//				}
//			}
//		}
//	}
//}
///////////////////////////////////////////////////////////////
Acad::ErrorStatus 
addToDb(AcDbObjectId& objId, AcDbEntity* ent)
{

    Acad::ErrorStatus      es;
    AcDbBlockTable*        pBlockTable;
    AcDbBlockTableRecord*  pSpaceRecord;

    if ((es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead))
           != Acad::eOk) {
        return es;
    }

    if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, 
                                 pSpaceRecord,
                                 AcDb::kForWrite)) != Acad::eOk) {
        return es;
    }


    if ((es = pBlockTable->close()) != Acad::eOk) {
        return es;
    }
    if ((es = pSpaceRecord->appendAcDbEntity(objId, ent)) != Acad::eOk) {
        return es;
    }

    return pSpaceRecord->close();
}

////////////////////////////////////////////////////////////////////////////
