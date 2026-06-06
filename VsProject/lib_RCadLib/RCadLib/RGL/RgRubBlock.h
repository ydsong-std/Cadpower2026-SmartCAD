#pragma once

//#include "RgRubObject.h"

class RgRubBlock : public RgRubObject
{
public:
	RgRubBlock(void);
	RgRubBlock(AcDbObjectId objId,CString strBasePointLayer=_T(""),bool bShowSimple=true);
	RgRubBlock(CString strBlockName,CString strBasePointLayer=_T(""),bool bShowSimple=true);

	~RgRubBlock(void);

	bool			SetBlockTableRecord(AcDbObjectId objId,CString strBasePointLayer=_T(""),bool bShowSimple=true);
	bool			SetBlockTableRecord(CString strBlockName,CString strBasePointLayer=_T(""),bool bShowSimple=true);
	

	AcGePoint3d		GetOriginPoint();	
	AcDbObjectId	GetBlockId();

protected:
	AcDbObjectId	m_blockId;
	AcGePoint3d		m_originPoint;
	CString			m_strBasePointLayer;	

	void			GetRubLines(AcDbObject* pObj);
};

inline AcGePoint3d RgRubBlock::GetOriginPoint()
{
	return m_originPoint;
}

inline AcDbObjectId	RgRubBlock::GetBlockId()
{
	return m_blockId;
}

