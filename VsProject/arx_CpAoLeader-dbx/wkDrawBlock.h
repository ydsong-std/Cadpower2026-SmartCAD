// wkDrawBlock.h: interface for the wkDrawBlock class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WKDRAWBLOCK_H__223F52F2_B312_4583_A954_5F6EBF258327__INCLUDED_)
#define AFX_WKDRAWBLOCK_H__223F52F2_B312_4583_A954_5F6EBF258327__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wkDrawLine.h"

class wkDrawBlock : public wkDrawLine  
{
public:
	wkDrawBlock();
	virtual ~wkDrawBlock();

	virtual bool draw(const AcGePoint3d& insert);

	virtual void setMatrix(const AcGeMatrix3d& mat)		{ m_Mat = mat; }
	virtual void setBlockId(const AcDbObjectId& objId)	{ m_blkId = objId; }

protected:

	AcDbObjectId	m_blkId;
	AcGeMatrix3d	m_Mat;
};

#endif // !defined(AFX_WKDRAWBLOCK_H__223F52F2_B312_4583_A954_5F6EBF258327__INCLUDED_)
