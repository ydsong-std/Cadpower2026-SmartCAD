#include "StdAfx.h"
#include <dbmain.h>
#include <dbsymtb.h>
#include <dbents.h>
#include "AttrFunc.h"
#include "acestext.h"
#include "acutmigr.h"

bool RetrieveAttribute(AcDbObjectId idBlkRef, CMapStringToAttrData& map, bool& bInRef)
{
	try {
		Acad::ErrorStatus es;
		AcDbBlockReference* pBlkRef = NULL;		//-- by iknow... 2008.4.18 --//
		es = acdbOpenObject((AcDbObject*&)pBlkRef, idBlkRef, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbObjectIterator* pIter = pBlkRef->attributeIterator();
		if (pIter && !pIter->done()) 
		{
			AcDbEntity *pEnt;
			AcDbAttribute *pAtt;
			for (; !pIter->done(); pIter->step()) {
				es = acdbOpenObject(pEnt, pIter->objectId(), AcDb::kForRead);
				if (es != Acad::eOk) continue;

				pAtt = AcDbAttribute::cast(pEnt);
				if (pAtt != NULL && !pAtt->isConstant()) {
					TCHAR *tag = pAtt->tag();  
					TCHAR *value = pAtt->textString();  
					ATTRDATA* pData = new ATTRDATA;
					_tcscpy(pData->pszValue, value);  
					pData->idTextStyle = pAtt->textStyle();
					pData->dTextSize = pAtt->height();
					pData->idLayer = pAtt->layerId();
					pData->nColor = pAtt->colorIndex();
					//map.SetAt(tag, value);
					map.SetAt(tag, pData);
					//free(tag);
					//free(value);
					delString(tag);
					delString(value);
				}

				pEnt->close();
			}

			delete pIter;
			bInRef = true;
		}
		else 
		{
			AcDbObjectId idBlkDef = pBlkRef->blockTableRecord();

			AcDbBlockTableRecord *pBlockDef;
			es = acdbOpenObject(pBlockDef, idBlkDef, AcDb::kForRead);
			if (es != Acad::eOk) { pBlkRef->close(); throw es; }

			AcDbBlockTableRecordIterator *pIterator;
			es = pBlockDef->newIterator(pIterator);
			if (es != Acad::eOk) { pBlockDef->close(); pBlkRef->close(); throw es; }

			AcDbEntity *pEnt;
			AcDbAttributeDefinition *pAttdef;
			for (pIterator->start(); !pIterator->done(); pIterator->step()) {
				es = pIterator->getEntity(pEnt, AcDb::kForRead);
				if (es != Acad::eOk) continue;

				pAttdef = AcDbAttributeDefinition::cast(pEnt);
				if (pAttdef != NULL && !pAttdef->isConstant()) {
					TCHAR *tag = pAttdef->tag();  
					TCHAR *value = pAttdef->textString();  
					ATTRDATA* pData = new ATTRDATA;
					_tcscpy(pData->pszValue, value);  
					pData->idTextStyle = pAttdef->textStyle();
					pData->dTextSize = pAttdef->height();
					pData->idLayer = pAttdef->layerId();
					pData->nColor = pAttdef->colorIndex();
					//map.SetAt(tag, value);
					map.SetAt(tag, pData);
					//free(tag);
					//free(value);
					delString(tag);
					delString(value);
				}

				pEnt->close();
			}

			delete pIterator;
			pBlockDef->close();
			bInRef = false;
		}

		pBlkRef->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'RetrieveAttribute' : %s", acadErrorStatusText(es));
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생 !! 'RetrieveAttribute' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}
}

bool AddAttribute(AcDbObjectId idBlkRef, const CMapStringToAttrData& map)
{
	try {
		Acad::ErrorStatus es;
		AcDbBlockReference* pBlkRef;
		es = acdbOpenObject(pBlkRef, idBlkRef, AcDb::kForWrite);
		if (es != Acad::eOk) throw es;
		AcDbObjectId idBlkDef = pBlkRef->blockTableRecord();

		AcDbBlockTableRecord *pBlockDef;
		es = acdbOpenObject(pBlockDef, idBlkDef, AcDb::kForRead);
		if (es != Acad::eOk) { pBlkRef->close(); throw es; }

		AcDbBlockTableRecordIterator *pIterator;
		es = pBlockDef->newIterator(pIterator);
		if (es != Acad::eOk) { pBlockDef->close(); pBlkRef->close(); throw es; }

		AcDbEntity *pEnt;
		AcDbAttributeDefinition *pAttdef;
		for (pIterator->start(); !pIterator->done(); pIterator->step()) {
			es = pIterator->getEntity(pEnt, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			pAttdef = AcDbAttributeDefinition::cast(pEnt);

			if (pAttdef != NULL && !pAttdef->isConstant()) {
				AcDbAttribute *pAtt = new AcDbAttribute();

				//CString buf("");
				ATTRDATA* pData;
				TCHAR *pStr = pAttdef->tag();  
				pAtt->setTag(pStr);
				//BOOL ret = map.Lookup(pStr, buf);
				BOOL ret = map.Lookup(pStr, pData);
				//free(pStr);
				delString(pStr);
				if (!ret) { delete pAtt; continue; }

				pAtt->setPropertiesFrom(pAttdef);
				pAtt->setInvisible(pAttdef->isInvisible());
				pAtt->setFieldLength(pAttdef->fieldLength());

				pAtt->setHorizontalMode(pAttdef->horizontalMode());
				pAtt->setVerticalMode(pAttdef->verticalMode());

				AcGeScale3d scale = pBlkRef->scaleFactors();
				AcGePoint3d ptPos = pAttdef->position();
				AcGePoint3d ptAlign = pAttdef->alignmentPoint();
				ptPos = AcGeMatrix3d(scale) * ptPos;
				ptAlign = AcGeMatrix3d(scale) * ptAlign;
				ptPos += pBlkRef->position().asVector();
				ptAlign += pBlkRef->position().asVector();
				pAtt->setPosition(ptPos);
				pAtt->setAlignmentPoint(ptAlign);

				//pAtt->setTextString(buf);
				//pAtt->setHeight(pAttdef->height());
				pAtt->setRotation(pAttdef->rotation());

				pAtt->setTextString(pData->pszValue);
				pAtt->setHeight(pData->dTextSize * scale[Y]);
				pAtt->setTextStyle(pData->idTextStyle);
				pAtt->setLayer(pData->idLayer);
				pAtt->setColorIndex(pData->nColor);

				AcDbObjectId attId;
				pBlkRef->appendAttribute(attId, pAtt);

				pAtt->close();
			}

			pEnt->close();
		}

		delete pIterator;
		pBlockDef->close();
		pBlkRef->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'AddAttribute' : %s", acadErrorStatusText(es));
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생 !! 'AddAttribute' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}
}

bool ModifyAttribute(AcDbObjectId idBlkRef, const CMapStringToAttrData& map)
{
	try {
		Acad::ErrorStatus es;
		AcDbBlockReference* pBlkRef;
		es = acdbOpenObject(pBlkRef, idBlkRef, AcDb::kForWrite);
		if (es != Acad::eOk) throw es;

		AcDbObjectIterator* pIter = pBlkRef->attributeIterator();
		if (pIter && !pIter->done()) {
			AcDbEntity *pEnt;
			AcDbAttribute *pAtt;
			for (; !pIter->done(); pIter->step()) {
				es = acdbOpenObject(pEnt, pIter->objectId(), AcDb::kForWrite);
				if (es != Acad::eOk) continue;

				pAtt = AcDbAttribute::cast(pEnt);
				if (pAtt != NULL && !pAtt->isConstant()) {
					//CString buf("");
					ATTRDATA* pData;
					TCHAR *pStr = pAtt->tag();  
					//BOOL ret = map.Lookup(pStr, buf);
					BOOL ret = map.Lookup(pStr, pData);
					//free(pStr);
					delString(pStr);
					if (ret) {
						pAtt->setTextString(pData->pszValue);
						pAtt->setHeight(pData->dTextSize);
						pAtt->setTextStyle(pData->idTextStyle);
						pAtt->setLayer(pData->idLayer);
						pAtt->setColorIndex(pData->nColor);
					}
				}

				pEnt->close();
			}

			delete pIter;
		}

		pBlkRef->close();
		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'ModifyAttribute' : %s", acadErrorStatusText(es));
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생 !! 'ModifyAttribute' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}
}

bool SetAttDef(AcDbObjectId idBlkDef, const CMapStringToString& map)
{
	try {
		Acad::ErrorStatus es;
		AcDbBlockTableRecord *pBlockDef;
		es = acdbOpenObject(pBlockDef, idBlkDef, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbBlockTableRecordIterator *pIterator;
		es = pBlockDef->newIterator(pIterator);
		if (es != Acad::eOk) { pBlockDef->close(); throw es; }

		AcDbEntity *pEnt;
		AcDbAttributeDefinition *pAttdef;
		for (pIterator->start(); !pIterator->done(); pIterator->step()) {
			es = pIterator->getEntity(pEnt, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			pAttdef = AcDbAttributeDefinition::cast(pEnt);
			if (pAttdef != NULL && !pAttdef->isConstant()) {
				CString buf(_T(""));  
				TCHAR *pStr = pAttdef->tag();  
				BOOL ret = map.Lookup(pStr, buf);
				//free(pStr);
				delString(pStr);
				if (ret) {
					pAttdef->upgradeOpen();
					pAttdef->setTextString(buf);
				}
			}

			pEnt->close();
		}

		delete pIterator;
		pBlockDef->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
	//	acrx_abort("에러 발생 !! 'SetAttDef' : %s", acadErrorStatusText(es));
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생 !! 'SetAttDef' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}
}
