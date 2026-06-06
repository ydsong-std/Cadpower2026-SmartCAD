#include "stdafx.h"
#include "LayerDisabler.h"

CLayerDisabler::CLayerDisabler(int grayColor) : m_iGrayColor(grayColor)
{
	
}

CLayerDisabler::~CLayerDisabler()
{
	if(!m_sExceptLayers.IsEmpty())    m_sExceptLayers.RemoveAll();
	if(!m_sExceptDimStyles.IsEmpty()) m_sExceptDimStyles.RemoveAll();
}

//건축 도면 객체 회색 처리
bool CLayerDisabler::DoApplyArchitectureColor()
{
	// 색 변경 작업 전 모든 레이어 잠금 해제
	UnlockLayer();

	//Layer Table에서 sExceptLayers을 제외만 모든 Layer들의 색상을 회색으로 변경
	SetAllLayerTableColor();
	// DimStyle Table에서 sExceptDimStyles을 제외한 모든 DimStyle들의 치수선, 치수보조선, 문자들의 색상을 byLayer로 변경
	SetAllDimStyleColor(AcCmEntityColor::kACIbyLayer, AcCmEntityColor::kACIbyLayer, AcCmEntityColor::kACIbyLayer);
	// 모든 Entity들의 색상을 byLayer로 변경
	SetAllEntityColor();

	// 레이어 잠금 상태를 다시 원래대로 되돌려주면서 함수를 끝낸다
	RestoreLockedLayer();
	return true;
}

//회색 처리된 건축 도면 객체 색상 복구
bool CLayerDisabler::UnDoApplyArchitectureColor()
{
	UnlockLayer();
    
	//////////////////////////////////////////////////////////
	char cType;
	ads_name objName;
	ULONG col1, col2, col3;
	AcDbObjectId ObjId;
	AcDbObject* pObj;
	AcCmColor color;
	RgStringArray sLockedLayers;

	m_memFile.SeekToBegin();
	while(m_memFile.GetPosition() < m_memFile.GetLength())
	{
		m_memFile.Read(&cType, sizeof(char));
		m_memFile.Read(objName, sizeof(LONGLONG)*2);
		acdbGetObjectId(ObjId, objName);
		
		if(cType == 'L')		//Layer Table 복구
		{
			m_memFile.Read(&col1, sizeof(Adesk::UInt32));
			
			if(!ObjId.isNull() && ObjId.isValid())
			{
				pObj = rg_OpenObject(ObjId, true);
				if(!pObj)	continue;

				AcDbLayerTableRecord* pRecord = AcDbLayerTableRecord::cast(pObj);
				color.setRGBM(col1);
				pRecord->setColor(color);

				pObj->close();
			}
		}
		else if(cType == 'D')	//DimStyle 복구
		{
			m_memFile.Read(&col1, sizeof(Adesk::UInt32)); 
			m_memFile.Read(&col2, sizeof(Adesk::UInt32)); 
			m_memFile.Read(&col3, sizeof(Adesk::UInt32)); 
			
			if(!ObjId.isNull() && ObjId.isValid())
			{
				pObj = rg_OpenObject(ObjId, true);
				if(!pObj)	continue;
				AcDbDimStyleTableRecord* pRecord = AcDbDimStyleTableRecord::cast(pObj);
				color.setRGBM(col1); pRecord->setDimclrd(color);
				color.setRGBM(col2); pRecord->setDimclre(color);
				color.setRGBM(col3); pRecord->setDimclrt(color);
				pObj->close();
			}
		}
		else if(cType == 'E')	//Entity 복구
		{
			m_memFile.Read(&col1, sizeof(Adesk::UInt32));

			if(!ObjId.isNull() && ObjId.isValid())
			{
				AcDbEntity* pEnt = rg_OpenEntity(ObjId, true);
				if(!pEnt)	continue;

				color.setRGBM(col1);
				pEnt->setColor(color);
				
				pEnt->close(); 
			}
		}
	}
	
	RestoreLockedLayer();

	return true;
}

//Layer Table에서 sExceptLayers을 제외만 모든 Layer들의 
//색상을 icolor로 변경하고 pMemFile에 변경 내용 저장
bool CLayerDisabler::SetAllLayerTableColor()
{
	if(acdbCurDwg() == NULL)
		return false;

	rg_LockEnable();

	AcCmColor color;
	color.setColorIndex(m_iGrayColor/*icolor*/);

	AcDbLayerTable* pLayerTable = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), true);
	if(pLayerTable == NULL){
		rg_LockDisable();
		return false;
	}

	AcDbLayerTableIterator* pIter = NULL;
	if(Acad::eOk != pLayerTable->newIterator(pIter, Adesk::kTrue, Adesk::kTrue))
	{
		pLayerTable->close();
		rg_LockDisable();
		return false;
	}

	char sType = 'L';	// LayerTableRecord는 'L'로 지정
	ads_name objName;
	ULONG col;

	TCHAR* clayname = NULL;
	AcDbLayerTableRecord* pLayerRecord = NULL;
	for(; !pIter->done(); pIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pIter->getRecord(pLayerRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			pLayerRecord->getName(clayname);

			if(!m_sExceptLayers.Contains(clayname))
			{
				acdbGetAdsName(objName, pLayerRecord->objectId());
				col = pLayerRecord->color().getRGBM();
				m_memFile.Write(&sType, sizeof(char));
				m_memFile.Write(objName, sizeof(LONGLONG)*2);
				m_memFile.Write(&col, sizeof(Adesk::UInt32));
			
				pLayerRecord->setColor(color);
			}
			pLayerRecord->close();
		}
	}

	delete pIter;
	pLayerTable->close();

	rg_LockDisable();

	return true;
}

bool CLayerDisabler::SetAllLayerLock(bool bLock)
{
	if(acdbCurDwg() == NULL)
		return false;

	rg_LockEnable();

	AcDbLayerTable* pLayerTable = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), true);
	if(pLayerTable == NULL){
		rg_LockDisable();
		return false;
	}

	AcDbLayerTableIterator* pIter = NULL;
	if(Acad::eOk != pLayerTable->newIterator(pIter, Adesk::kTrue, Adesk::kTrue))
	{
		pLayerTable->close();
		rg_LockDisable();
		return false;
	}

	TCHAR* clayname = NULL;
	AcDbLayerTableRecord* pLayerRecord = NULL;
	for(; !pIter->done(); pIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pIter->getRecord(pLayerRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			pLayerRecord->getName(clayname);
			if(!m_sExceptLayers.Contains(clayname))
			{
				pLayerRecord->setIsLocked(bLock);
			}
			pLayerRecord->close();
		}
	}

	delete pIter;
	pLayerTable->close();

	rg_LockDisable();

	return true;
}

//DimStyle Table에서 sExceptDimStyles을 제외한 모든 DimStyle들의 
//치수선, 치수보조선, 문자들의 색상을 icolorX로 변경하고 pMemFile에 변경 내용 저장
bool CLayerDisabler::SetAllDimStyleColor(int icolorD, int icolorE, int icolorT)
{
	if(acdbCurDwg() == NULL)
		return false;

	rg_LockEnable();

	AcCmColor colorD, colorE, colorT;
	colorD.setColorIndex(icolorD);
	colorE.setColorIndex(icolorE);
	colorT.setColorIndex(icolorT);

	AcDbDimStyleTable* pDimStyleTable = (AcDbDimStyleTable*)rg_OpenSymbolTable(_T("DIMSTYLE"), true);
	if(pDimStyleTable == NULL){
		rg_LockDisable();
		return false;
	}

	AcDbDimStyleTableIterator* pIter = NULL;
	if(Acad::eOk != pDimStyleTable->newIterator(pIter))
	{
		pDimStyleTable->close();
		rg_LockDisable();
		return false;
	}

	char sType = 'D';	// DimStyleTableRecord는 'D'로 지정
	ads_name objName;
	ULONG colD = 0, colE = 0, colT = 0; 

	long iFoundAt = 0;
	TCHAR* cDimname = NULL;
	AcDbDimStyleTableRecord* pDimStyleRecord = NULL;
	for(; !pIter->done(); pIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pIter->getRecord(pDimStyleRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			pDimStyleRecord->getName(cDimname);
			if(!m_sExceptDimStyles.Contains(cDimname))
			{
				if(m_memFile != NULL)
				{
					acdbGetAdsName(objName, pDimStyleRecord->objectId());
					colD = pDimStyleRecord->dimclrd().getRGBM();
					colE = pDimStyleRecord->dimclre().getRGBM();
					colT = pDimStyleRecord->dimclrt().getRGBM();
					m_memFile.Write(&sType, sizeof(char));
					m_memFile.Write(objName, sizeof(LONGLONG)*2);
					m_memFile.Write(&colD, sizeof(Adesk::UInt32));
					m_memFile.Write(&colE, sizeof(Adesk::UInt32));
					m_memFile.Write(&colT, sizeof(Adesk::UInt32));
				}

				pDimStyleRecord->setDimclrd(colorD);
				pDimStyleRecord->setDimclre(colorE);
				pDimStyleRecord->setDimclrt(colorT);
			}
			pDimStyleRecord->close();
		}
	}

	delete pIter;
	pDimStyleTable->close();

	rg_LockDisable();

	return true;
}

//모든 Entity들의 색상을 icolor로 변경하고 pMemFile에 변경 내용 저장
bool CLayerDisabler::SetAllEntityColor()
{
	if(acdbCurDwg() == NULL)
		return false;

	AcDbBlockTable* pBlockTable = NULL;
	if(Acad::eOk != acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForWrite))
		return false;

	AcDbBlockTableIterator* pBlockIter = NULL;
	if(Acad::eOk != pBlockTable->newIterator(pBlockIter, Adesk::kTrue, Adesk::kTrue))
	{
		pBlockTable->close();
		return false;
	}

	AcDbBlockTableRecord* pBlockRecord = NULL;
	for(; !pBlockIter->done(); pBlockIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pBlockIter->getRecord(pBlockRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			pBlockRecord->upgradeOpen();

			//AcDbBlockTableRecord에 모든 Entity들의 색상을 icolor로 변경하고 pMemeFile에 변경 내용 저장
			SetBlockTableRecordColor(pBlockRecord/*, m_iGrayColor, m_sExceptLayers, m_pMemFile*/);

			pBlockRecord->close();
		}
	}

	delete pBlockIter;
	pBlockTable->close();

	return true;
}

//AcDbBlockTableRecord에 모든 Entity들의 색상을 icolor로 변경하고 pMemeFile에 변경 내용 저장
bool CLayerDisabler::SetBlockTableRecordColor(AcDbBlockTableRecord* pBlockRecord)
{
	AcDbBlockTableRecordIterator* pBlockRecordIter = NULL;
	if(Acad::eOk != pBlockRecord->newIterator(pBlockRecordIter, Adesk::kTrue, Adesk::kTrue))
		return false;

	AcCmColor color;
	color.setColorIndex(m_iGrayColor);

	char sType = 'E';	// Entity는 'E'로 지정
	ads_name objName;
	ULONG col;

	for(; !pBlockRecordIter->done(); pBlockRecordIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		AcDbEntity* pEntity = NULL;
		if(Acad::eOk == pBlockRecordIter->getEntity(pEntity, AcDb::kForWrite))
		{
			if(m_sExceptLayers.Contains(pEntity->layer()))
			{
				pEntity->close();
				continue;
			}

			//if(m_memFile != NULL)
			//{
				acdbGetAdsName(objName, pEntity->objectId());
				col = pEntity->color().getRGBM();
				m_memFile.Write(&sType, sizeof(char));
				m_memFile.Write(objName, sizeof(LONGLONG)*2);
				m_memFile.Write(&col, sizeof(Adesk::UInt32));
			//}
			pEntity->setColor(color);

			if(pEntity->isKindOf(AcDbBlockReference::desc()))	//Block의 Attribute객체의 색상 변경
			{
				AcDbBlockReference* pBlockReference = AcDbBlockReference::cast(pEntity);

				AcDbObjectIterator* attribIter = pBlockReference->attributeIterator();
				if (attribIter != NULL) 
				{
					while (attribIter->done() == false) 
					{
						AcDbEntity* pEntAttr = rg_OpenEntity(attribIter->objectId(), true);
						if(pEntAttr)
						{
							acdbGetAdsName(objName, pEntAttr->objectId());
							col = pEntAttr->color().getRGBM();

							//if(m_memFile != NULL)
							//{
								m_memFile.Write(&sType, sizeof(char));
								m_memFile.Write(objName, sizeof(LONGLONG)*2);
								m_memFile.Write(&col, sizeof(Adesk::UInt32));
							//}

							pEntAttr->setColor(color);
							pEntAttr->close();
						}
							
						attribIter->step();
					}
					delete attribIter;
				}
			}

			pEntity->close();
		}
	}

	delete pBlockRecordIter;

	return true;
}

void CLayerDisabler::UnlockLayer()
{
	// 현재 도면층 잠김 상태 저장
	StoreLockedLayer();

	AcDbLayerTable*         pLayerTable = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), true);
	AcDbLayerTableIterator* pIter       = NULL;

	if(Acad::eOk != pLayerTable->newIterator(pIter, Adesk::kTrue, Adesk::kTrue))
	{
		pLayerTable->close();
		return;
	}

	TCHAR* clayname = NULL;
	AcDbLayerTableRecord* pLayerRecord = NULL;
	for(; !pIter->done(); pIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pIter->getRecord(pLayerRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			if(pLayerRecord->isLocked())
				pLayerRecord->setIsLocked(false);

			pLayerRecord->close();
		}
	}

	delete pIter;
	pLayerTable->close();
}

void CLayerDisabler::StoreLockedLayer()
{
	m_sLockedLayers.RemoveAll();

	TCHAR* clayname                       = NULL;
	AcDbLayerTable*         pLayerTable   = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), true);
	AcDbLayerTableIterator* pIter         = NULL;
	AcDbLayerTableRecord*   pLayerRecord  = NULL;

	if(pLayerTable->newIterator(pIter, Adesk::kTrue, Adesk::kTrue) != Acad::eOk)
	{
		pLayerTable->close();
		return;
	}

	for(; !pIter->done(); pIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pIter->getRecord(pLayerRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			pLayerRecord->getName(clayname);

			if(pLayerRecord->isLocked())
				m_sLockedLayers.Append(clayname);
			
			pLayerRecord->close();
		}
	}
	delete pIter;
	pLayerTable->close();
}

void CLayerDisabler::RestoreLockedLayer()
{
	TCHAR*                  clayname      = NULL;
	AcDbLayerTable*         pLayerTable   = (AcDbLayerTable*)rg_OpenSymbolTable(_T("LAYER"), true);
	AcDbLayerTableIterator* pIter         = NULL;
	AcDbLayerTableRecord*   pLayerRecord  = NULL;

	if(Acad::eOk != pLayerTable->newIterator(pIter, Adesk::kTrue, Adesk::kTrue))
	{
		pLayerTable->close();
		return;
	}

	for(; !pIter->done(); pIter->step(Adesk::kTrue, Adesk::kTrue))
	{
		if(Acad::eOk == pIter->getRecord(pLayerRecord, AcDb::kForWrite, Adesk::kFalse))
		{
			pLayerRecord->getName(clayname);

			if(m_sLockedLayers.Contains(clayname))
				pLayerRecord->setIsLocked(true);

			pLayerRecord->close();
		}
	}

	delete pIter;
	pLayerTable->close();
}