#include "stdafx.h"
#include "OptimizeFunc.h"
#include "DictFunc.h"




#define RXOK(what)			{ Acad::ErrorStatus es; if ( (es =(what)) != Acad::eOk ) return es; }
#define RXOK2(what, does)	{ Acad::ErrorStatus es; if ( (es =(what)) != Acad::eOk ) {	does; return es; }	}
#define RXNULL(what)		if ( (what) == NULL )	return Acad::eNullObjectPointer;
#define RXCLOSE(what)	if ( what != NULL && what->objectId () != AcDbObjectId::kNull ) { what->close () ; }\
						else if ( what != NULL ) { delete what ; what =NULL ; }



void DeleteGhost()
{
	ads_printf(_T("\n>> 고스트 객체 삭제..."));

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	int nCount = 0;
	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			deleteGhostEntity(pDb, nCount);
		}
	}
	acDocManager->unlockDocument(pDoc);

	if (nCount==0)
		ads_printf(_T("\n>> 고스트 객체가 발견되지 않았습니다."));
	else
		ads_printf(_T("\n>> %d개의 고스트 객체가 제거 되었습니다."), nCount);
	acedPostCommandPrompt();
}

void DeleteGroup()
{
	ads_printf(_T("\n>> 빈 객체 그룹 삭제..."));

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	int nCount = 0;
	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			deleteEmptyGroup(pDb, nCount);
		}
	}
	acDocManager->unlockDocument(pDoc);

	if (nCount==0)
		ads_printf(_T("\n>> 빈 객체 그룹이 발견되지 않았습니다."));
	else
		ads_printf(_T("\n>> %d개의 빈 객체 그룹이 제거 되었습니다."), nCount);
	acedPostCommandPrompt();
}


void InitUcs()
{
	ads_printf(_T("\n>> 상대 UCS 객체 초기화..."));

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}

	int nCount = 0;
	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc)
	{
		if (acDocManager->lockDocument(pDoc, AcAp::kWrite)==Acad::eOk)
		{
			AcDbDatabase*pDb = pDoc->database();
			InitEntityUcs(pDb, nCount);
		}
	}
	acDocManager->unlockDocument(pDoc);

	if (nCount==0)
		ads_printf(_T("\n>> 상대 UCS 객체가  없습니다."));
	else
		ads_printf(_T("\n>> %d개의 상대 UCS 객체가 초기화  되었습니다."), nCount);
	acedPostCommandPrompt();
}




// 빈 그룹 지우기..
//////////////////////////////////////////////////////////////////////////
Acad::ErrorStatus deleteEmptyGroup(AcDbDatabase* pDb, int& nCount)
{
	// Some variables...
	AcDbDictionary *pGroupDict;
	AcDbDictionaryIterator *pIter;

	// Get the group dictionary
	RXOK(pDb->getGroupDictionary(pGroupDict, AcDb::kForRead));

	// Create a group iterator
	pIter = pGroupDict->newIterator();	//-- by iknow... 2006.6.28 --// AcRx::kDictSorted 제거..
	if (pIter)
	{
		// Get all elements from the group dictionary
		AcDbObject *pObj;		  // one group (before casting)
		AcDbGroup *pGroup;		  // one group
		TCHAR groupName[128] = {0};		  // group name

		for (; !pIter->done(); pIter->next())
		{
			// Store group name (if group can be erased)
			_tcscpy(groupName, pIter->name());

			if (Acad::eOk != pIter->getObject(pObj, AcDb::kForRead))
			{
				continue;
			}
			if (!pObj->isKindOf(AcDbGroup::desc()))
			{
				pObj->close();
				continue;
			}

			pGroup = (AcDbGroup*) pObj;
			if (pGroup->numEntities() == 0)
			{
				pGroup->upgradeOpen();
				pGroup->erase();	
				++nCount;
			}
			pGroup->close();

		} // pIter->next()

		// Delete the group iterator
		delete pIter;
	}

	return pGroupDict->close();
}


// 고스트 객체 제거.... 현재는 모델스페이스만 지원..
//////////////////////////////////////////////////////////////////////////
Acad::ErrorStatus deleteGhostEntity(AcDbDatabase* pDb, int& nCount)
{
	AcDbBlockTable* pTable;
	RXOK(pDb->getBlockTable(pTable, AcDb::kForRead));

	AcDbBlockTableRecord* pRec;
	RXOK2(pTable->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead), pTable->close());
	pTable->close();

	AcDbBlockTableRecordIterator* pIter;
	if (pRec->newIterator(pIter)==Acad::eOk)
	{
		AcDbEntity *pEnt;
		for (pIter->start();!pIter->done(); pIter->step())
		{
			if (pIter->getEntity(pEnt, AcDb::kForRead)!=Acad::eOk)	continue;

			if (pEnt->isKindOf(AcDbLine::desc()))		// 길이가 0인 라인 제거
			{
				AcDbLine* pLine = AcDbLine::cast(pEnt);
				if (pLine->startPoint()==pLine->endPoint())
				{
					pLine->upgradeOpen();		
					pLine->erase();
					++nCount;
				}
			}	

			// 다운돼어 막아 놓음...
			//if (pEnt->isKindOf(AcDbCurve::desc()))		// 길이가 0인 커브 제거
			//{
			//	AcDbCurve* pCrv = AcDbCurve::cast(pEnt);
			//	AcGePoint3d pt;
			//	pCrv->getEndPoint(pt);
			//	double val;
			//	pCrv->getDistAtPoint(pt, val);
			//	if (0==val)
			//	{
			//		// complex entity...
			//		if (pEnt->isKindOf(AcDb2dPolyline::desc()))	
			//		{
			//			AcDb2dPolyline* pPline = AcDb2dPolyline::cast(pEnt);						
			//			AcDbObjectIterator* pIt=pPline->vertexIterator();
			//			AcDbEntity* pEnt; 
			//			for (;!pIt->done();)
			//			{
			//				pEnt=pIt->entity(); 
			//				pIt->step();
			//				delete pEnt;
			//			}
			//			delete pIt;
			//			delete pPline;
			//		}
			//		// complex entity...
			//		else if (pEnt->isKindOf(AcDb3dPolyline::desc()))	
			//		{
			//			AcDb3dPolyline* pPline = AcDb3dPolyline::cast(pEnt);						
			//			AcDbObjectIterator* pIt=pPline->vertexIterator();
			//			AcDbEntity* pEnt; 
			//			for (;!pIt->done();)
			//			{
			//				pEnt=pIt->entity(); 
			//				pIt->step();
			//				delete pEnt;
			//			}
			//			delete pIt;
			//			delete pPline;
			//		}
			//		
			//		else
			//		{
			//			pCrv->upgradeOpen();		
			//			pCrv->erase();
			//		}
			//	}
			//}	


			else if (pEnt->isKindOf(AcDbText::desc())) 	// 내용이 없는TEXT 제거..
			{	
				AcDbText* pTxt = AcDbText::cast(pEnt);
				TCHAR* pBuf;
				pBuf = pTxt->textString();
				if (pBuf==NULL || _tcslen(pBuf)==0)
				{
					pTxt->upgradeOpen();		
					pTxt->erase();
					++nCount;
				}
				free(pBuf);				
			}	

			else if (pEnt->isKindOf(AcDbMText::desc())) // 내용이 없는MTEXT 제거..
			{
				AcDbMText* pTxt = AcDbMText::cast(pEnt);
				TCHAR* pBuf;
				pBuf = pTxt->contents();
				if (pBuf==NULL || _tcslen(pBuf)==0)
				{
					pTxt->upgradeOpen();	
					pTxt->erase();
					++nCount;
				}
				free(pBuf);				
			}

			pEnt->close();	// 엔티티 닫기..			
		}
		delete pIter;
	}

	return pRec->close();
}


//  객체의 UCS 초기화
//////////////////////////////////////////////////////////////////////////
Acad::ErrorStatus InitEntityUcs(AcDbDatabase* pDb, int& nCount)
{
	AcDbBlockTable* pTbl;
	RXOK(pDb->getBlockTable(pTbl, AcDb::kForRead));

	AcDbBlockTableRecord* pRec;
	RXOK2(pTbl->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead), pTbl->close());
	pTbl->close();

	AcGeVector3d vec(0,0,1);
	AcGeTol tol;
	tol.setEqualVector(1.e-10);					//-- by iknow... 2006.6.28 --// 테스트후 수정...

	AcDbBlockTableRecordIterator* pIter;
	if (pRec->newIterator(pIter)==Acad::eOk)
	{
		pRec->close();
		for (pIter->start();!pIter->done(); pIter->step())
		{
			AcDbEntity *pEnt;
			if (pIter->getEntity(pEnt, AcDb::kForWrite)!=Acad::eOk)		continue;

			if (pEnt->isKindOf(AcDb2dPolyline::desc()))
			{
				AcDb2dPolyline* pObject = AcDb2dPolyline::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbArc::desc()))
			{
				AcDbArc* pObject = AcDbArc::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbBlockReference::desc()))
			{
				AcDbBlockReference* pObject = AcDbBlockReference::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbCircle::desc()))
			{
				AcDbCircle* pObject = AcDbCircle::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbDimension::desc()))
			{
				AcDbDimension* pObject = AcDbDimension::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbHatch::desc()))
			{
				AcDbHatch* pObject = AcDbHatch::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbLine::desc()))
			{
				AcDbLine* pObject = AcDbLine::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbMline::desc()))
			{
				AcDbMline* pObject = AcDbMline::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbPoint::desc()))
			{
				AcDbPoint* pObject = AcDbPoint::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbPolyline::desc()))
			{
				AcDbPolyline* pObject = AcDbPolyline::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbText::desc()))
			{
				AcDbText* pObject = AcDbText::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}
			else if (pEnt->isKindOf(AcDbSolid::desc()))
			{
				AcDbSolid* pObject = AcDbSolid::cast(pEnt);
				if (pObject)
				{
					if (!vec.isEqualTo(pObject->normal(), tol))
					{
						pObject->setNormal(vec);
						++nCount;
					}
				}
			}

			pEnt->close();			
		}
		delete pIter;	
	}
	return Acad::eOk;
}
