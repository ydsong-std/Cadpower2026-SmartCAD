#include "stdafx.h"
//#include "RgRubBlock.h"

RgRubBlock::RgRubBlock(void)
:RgRubObject()
{
	m_strBasePointLayer = _T("");
}

RgRubBlock::RgRubBlock(AcDbObjectId objId,CString strBasePointLayer,bool bShowSimple)
:RgRubObject()
{
	SetBlockTableRecord(objId,strBasePointLayer,bShowSimple);
}

RgRubBlock::RgRubBlock(CString strBlockName,CString strBasePointLayer,bool bShowSimple)
:RgRubObject()
{
	SetBlockTableRecord(strBlockName,strBasePointLayer,bShowSimple);
}


RgRubBlock::~RgRubBlock(void)
{
	
}

bool RgRubBlock::SetBlockTableRecord(CString strBlockName,CString strBasePointLayer,bool bShowSimple)
{
	AcDbObjectId IdBlockTR = rg_GetSymbolObjectId(_T("BLOCK"), strBlockName.GetBuffer());
	if (!IdBlockTR) return false;

	return SetBlockTableRecord(IdBlockTR,strBasePointLayer,bShowSimple);
}

bool RgRubBlock::SetBlockTableRecord(AcDbObjectId objId,CString strBasePointLayer,bool bShowSimple)
{	
	AcDbObject* pObj = rg_OpenObject(objId, false, false);
	if(pObj == NULL) return false;	

	if(pObj->isKindOf(AcDbBlockTableRecord::desc()))
	{
		AcDbBlockTableRecordIterator* pIter;
		AcDbBlockTableRecord* pBlkTR = AcDbBlockTableRecord::cast(pObj);
		
		//m_ext.addBlockExt(pBlkTR);

		m_strBasePointLayer = strBasePointLayer;

		m_originPoint = pBlkTR->origin();
		AddBasePoint(pBlkTR->origin());

		if(Acad::eOk == pBlkTR->newIterator(pIter, true, true))
		{
			AcDbEntity* pSubEnt = NULL;
			for(; !pIter->done(); pIter->step(true, true))
			{
				if(Acad::eOk == pIter->getEntity(pSubEnt, AcDb::kForRead, false))
				{
					if(bShowSimple && pSubEnt->isKindOf(AcDbBlockReference::desc()))
					{
						AcDbExtents bnds;						
						if(Acad::eOk == pSubEnt->getGeomExtents(bnds))
						{
							AddBox(bnds);
						}						
					}
					else
					{
						GetRubLines(pSubEnt);
					}
					pSubEnt->close();
				}
			}
			delete pIter;
		}

		m_blockId = objId;
	}

	pObj->close();

	return true;
}

void RgRubBlock::GetRubLines(AcDbObject* pObj)
{
	AcDbEntity* pEnt = AcDbEntity::cast(pObj);
	if(pEnt == NULL) return;

	AcDbVoidPtrArray Ents;
	if(Acad::eOk == pEnt->explode(Ents) && Ents.length() > 1)
	{
		AcDbEntity* pSubEnt = NULL;
		for(int i=0; i<Ents.length(); i++)
		{
			pSubEnt = AcDbEntity::cast((AcDbEntity*)Ents[i]);
			if(pSubEnt != NULL)
			{
				GetRubLines(pSubEnt);
				pSubEnt->close();			
				delete pSubEnt;
			}
		}
	}
	else
	{
		AcDbLayerTableRecord* pLayerRecord = (AcDbLayerTableRecord*)rg_OpenSymbolTableRecord(pEnt->layerId(),false);

		bool bIsOff = pLayerRecord->isOff(); 

		pLayerRecord->close();

		if(pEnt->isKindOf(AcDbPoint::desc()))
		{
			AcDbPoint* pPoint = AcDbPoint::cast(pEnt);
			CString sLayer = pPoint->layer();
			if(sLayer.CompareNoCase(m_strBasePointLayer) == 0)
			{
				AddBasePoint(pPoint->position());
			}
		}
		else if(pEnt->isKindOf(AcDbLine::desc()))
		{			
			AcDbLine* pLine = AcDbLine::cast(pEnt);

			if(bIsOff) return;
			/*
			CString sLayer = pLine->layer();
			if(sLayer.CompareNoCase(DVM_UNIT_BP) == 0)
			SetOffSetInputState(true);
			*/

			AddLine(pLine->startPoint(), pLine->endPoint());
		}
		else if(pEnt->isKindOf(AcDbCircle::desc()))
		{
			if(bIsOff) return;

			AcGePoint3d sPt, ePt, tPt;
			double rad = 0, ang = 0;
			AcDbCircle* pCircle = AcDbCircle::cast(pEnt);
			tPt = pCircle->center();
			rad = pCircle->radius();
			for(int i=0; i<=12; i++)
			{
				if(i==0){
					sPt = rg_polar(tPt, 0, rad);
				}else{
					ePt = rg_polar(tPt, DTR(30*(i)), rad);
					AddLine(sPt, ePt);
					sPt = ePt;
				}
			}
		}
		else if(pEnt->isKindOf(AcDbCurve::desc()))
		{
			if(bIsOff) return;

			AcDbCurve* pCurve = AcDbCurve::cast(pEnt);
			AcGePoint3d sPt, ePt, tPt;
			double len = 0, gap = 0, dist = 0;
			int cnt = 0;
			pCurve->getStartPoint(sPt);
			pCurve->getEndPoint(ePt);		
			pCurve->getDistAtPoint(ePt, len);

			int nCount=20;

			if(pCurve->isKindOf(AcDbArc::desc())) nCount = 6;
			if(len>nCount)
			{
				cnt = (int)(len/nCount);
				gap = len/cnt;
				for(int i=1; i<cnt; i++)
				{
					dist += gap;
					pCurve->getPointAtDist(dist, tPt);
					AddLine(sPt, tPt);
					sPt = tPt;
				}
				AddLine(sPt, ePt);
			}
			else
			{
				AddLine(sPt, ePt);
			}
		}
	}
}



