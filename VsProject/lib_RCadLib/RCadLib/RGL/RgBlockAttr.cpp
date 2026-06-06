#include "stdafx.h"
#include "RgBlockAttr.h"

RgBlockAttr::RgBlockAttr(AcDbObjectId objId, bool bWrite)
{
	m_pObj=NULL;
	m_objId=objId;
	m_bWriteMode = bWrite;

	Open();
}

RgBlockAttr::RgBlockAttr(AcDbObject* pObj, bool bWrite)
{
	m_pObj=pObj;
	m_bWriteMode = bWrite;

	Open();
}

RgBlockAttr::~RgBlockAttr()
{
	Close();
}

void RgBlockAttr::SetObjectId(AcDbObjectId objId)
{
	m_objId=objId;
}

bool RgBlockAttr::Open()
{	
	if(!m_objId.isNull())
	{
		if(acdbOpenObject(m_pObj, m_objId, m_bWriteMode ? AcDb::kForWrite : AcDb::kForRead) != Acad::eOk)
			return false;
	}	

	return true;
}

void RgBlockAttr::Close()
{	
	if(!m_objId.isNull())
	{
		if(m_pObj!=NULL) m_pObj->close();
	}

	m_pObj=NULL;
}

bool RgBlockAttr::AddData(CString strTag, LPCTSTR lpszValue, int colorIndex)
{
	Acad::ErrorStatus es;

	try
	{
		AcDbBlockReference* pBlkRef = AcDbBlockReference::cast(m_pObj);
		if(!pBlkRef) return false;

		AcDbObjectId idBlkDef = pBlkRef->blockTableRecord();
		AcDbBlockTableRecord *pBlockDef;
		es = acdbOpenObject(pBlockDef, idBlkDef, AcDb::kForWrite);
		if (es != Acad::eOk) { throw es; }

		AcDbBlockTableRecordIterator *pIterator;
		es = pBlockDef->newIterator(pIterator);
		if (es != Acad::eOk) { pBlockDef->close();  throw es; }

		AcDbEntity *pEnt;
		AcDbAttributeDefinition *pAttdef;
		for (pIterator->start(); !pIterator->done(); pIterator->step()) {
			es = pIterator->getEntity(pEnt, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			pAttdef = AcDbAttributeDefinition::cast(pEnt);
			if (pAttdef != NULL && !pAttdef->isConstant()) 
			{				
				TCHAR *sTag = pAttdef->tag(); 
				if(_tcsicmp(sTag, strTag.GetBuffer())==0)
				{
					AcDbAttribute* pAtt = new AcDbAttribute();

					pAtt->setTag(sTag);
					delString(sTag);
					
					pAtt->setPropertiesFrom(pAttdef);

					pAtt->setInvisible(pAttdef->isInvisible());
					pAtt->setFieldLength(pAttdef->fieldLength());
					pAtt->setHorizontalMode(pAttdef->horizontalMode());
					pAtt->setVerticalMode(pAttdef->verticalMode());
					pAtt->setWidthFactor(pAttdef->widthFactor());
					
					//acutPrintf(_T("\nHorizontalMode = %d, VerticalMode = %d"), pAttdef->horizontalMode(), pAttdef->verticalMode());

					AcGeScale3d scale = pBlkRef->scaleFactors();
					AcGePoint3d ptPos = pAttdef->position();
					AcGePoint3d ptAlign = pAttdef->alignmentPoint();
					double rotation = pAttdef->rotation();

					/*
					ptPos = AcGeMatrix3d(scale) * ptPos;
					ptAlign = AcGeMatrix3d(scale) * ptAlign;
					ptPos += pBlkRef->position().asVector();
					ptAlign += pBlkRef->position().asVector();
					*/

					pAtt->setRotation(rotation);
					pAtt->setPosition(ptPos);
					pAtt->setAlignmentPoint(ptAlign);

					AcGeMatrix3d mat = pBlkRef->blockTransform();
					pAtt->transformBy(mat);
				
					if(colorIndex == -1) pAttdef->colorIndex();

					pAtt->setTextString(lpszValue);
					pAtt->setHeight(pAttdef->height()*scale[Y]);
					pAtt->setTextStyle(pAttdef->textStyle());
					pAtt->setColorIndex(colorIndex);
					
					pAtt->setLayer(rg_GetEntLayer(pAttdef));
					
					pBlkRef->appendAttribute(pAtt);

					pAtt->close();
					pEnt->close();
					pBlockDef->close();

					delString(sTag);
					delete pIterator;
					return true;
				}
				delString(sTag);
			}

			pEnt->close();
		}

		pBlockDef->close();
		delete pIterator;
		return false;
	}
	catch (...)
	{
		acutPrintf(_T("error : %s"), acadErrorStatusText(es));
		return false;
	}
}

bool RgBlockAttr::SetData(CString strTag, LPCTSTR lpszValue, int colorIndex)
{
	Acad::ErrorStatus es;

	try
	{
		AcDbBlockReference* pBlkRef = AcDbBlockReference::cast(m_pObj);
		if(!pBlkRef) return false;

		AcDbObjectIterator* pIter = pBlkRef->attributeIterator();
		if(pIter && !pIter->done())
		{
			AcDbEntity *pEnt;
			AcDbAttribute *pAtt;
			for (; !pIter->done(); pIter->step()) {
				es = acdbOpenObject(pEnt, pIter->objectId(), AcDb::kForWrite);
				if (es != Acad::eOk) continue;

				pAtt = AcDbAttribute::cast(pEnt);
				if (pAtt != NULL && !pAtt->isConstant()) 
				{
					TCHAR* sTag = pAtt->tag();  
					if(_tcsicmp(sTag, strTag.GetBuffer())==0)
					{
						pAtt->setTextString(lpszValue);

						if(colorIndex != -1)
							pAtt->setColorIndex(colorIndex);
						delString(sTag);
						
						pEnt->close();
						delete pIter;
						return true;
					}
					delString(sTag);
				}
				pEnt->close();
			}
			delete pIter;
		}
		
		return AddData(strTag, lpszValue, colorIndex);
	}
	catch (...)
	{
		acutPrintf(_T("error : %s"), acadErrorStatusText(es));
		return false;
	}
}

bool RgBlockAttr::SetData(CString strTag, int val, int colorIndex)
{
	return SetData(strTag, rg_itoa(val), colorIndex);
}

bool RgBlockAttr::SetData(CString strTag, double val, int colorIndex)
{
	return SetData(strTag, rg_strFtos(val), colorIndex);
}

bool RgBlockAttr::SetData(CString strTag, bool val, int colorIndex)
{
	return SetData(strTag, rg_btoa(val), colorIndex);
}

///////////////////////////////////////////////////////////

bool RgBlockAttr::GetData(CString strTag, CString& strValue)
{
	Acad::ErrorStatus es;

	try
	{
		AcDbBlockReference* pBlkRef = AcDbBlockReference::cast(m_pObj);
		if(!pBlkRef) return false;

		AcDbObjectIterator* pIter = pBlkRef->attributeIterator();
		if(pIter && !pIter->done())
		{
			for(; !pIter->done(); pIter->step())
			{
				AcDbEntity* pEnt = NULL;
				AcDbAttribute* pAtt = NULL;
				es = acdbOpenObject(pEnt, pIter->objectId(), AcDb::kForRead);
				if(es != Acad::eOk) continue;

				pAtt = AcDbAttribute::cast(pEnt);
				if(pAtt != NULL && !pAtt->isConstant())
				{
					TCHAR *sTag = pAtt->tag(); 
					TCHAR *sValue = pAtt->textString(); 
					if(_tcsicmp(strTag.GetBuffer(), pAtt->tag())==0)
					{
						strValue.Format(_T("%s"), sValue);
			
						pEnt->close();

						delString(sTag);
						delString(sValue);
						delete pIter;
						return true;
					}
					delString(sTag);
					delString(sValue);
				}

				pEnt->close();
			}

			delete pIter;
		}	
	}
	catch (...)
	{
		acutPrintf(_T("error : %s"), acadErrorStatusText(es));
		return false;
	}

	return true;
}

bool RgBlockAttr::GetData(CString strTag, int& val)
{
	CString strValue;
	if(!GetData(strTag, strValue)) 
		return false;

	val = rg_atoi(strValue.GetBuffer());
	return true;  
}

bool RgBlockAttr::GetData(CString strTag, double& val)
{
	CString strValue;
	if(!GetData(strTag, strValue)) 
		return false;

	val = rg_atof(strValue.GetBuffer());
	return true;  
}

bool RgBlockAttr::GetData(CString strTag, bool& val)
{
	CString strValue;
	if(!GetData(strTag, strValue)) 
		return false;

	val = rg_atob(strValue.GetBuffer()) ? true : false;
	return true;  
}