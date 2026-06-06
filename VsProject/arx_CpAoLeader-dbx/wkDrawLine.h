// wkDrawLine.h: interface for the wkDrawLine class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WKDRAWLINE_H__ABA6FC4B_D593_4EBD_BEF0_139F6ADA8A0D__INCLUDED_)
#define AFX_WKDRAWLINE_H__ABA6FC4B_D593_4EBD_BEF0_139F6ADA8A0D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class wkDrawLine
{
public:
	wkDrawLine();
	virtual ~wkDrawLine();

	virtual bool draw(const AcGePoint3dArray& array);
	virtual bool draw(const AcGePoint3d& pt0, const AcGePoint3d& pt1);

	virtual void setNormal(AcGeVector3d normal)		{ m_normal = normal; }
	virtual void setColor(Adesk::UInt16 color)		{ m_color = color; }
	virtual void setLineType(AcDbObjectId ltypeId)	{ m_ltypeId = ltypeId; }
	virtual void setLayer(AcDbObjectId layerId)		{ m_layerId = layerId; }

	virtual void setWorldDraw(AcGiWorldDraw* mode)		{ m_pWorldDraw = mode; }
	virtual void getExplodeEnt(AcDbVoidPtrArray& arr)	{ arr.append(m_arrExplodeEnt); }

protected:

	AcGiWorldDraw*		m_pWorldDraw;
	AcDbVoidPtrArray	m_arrExplodeEnt;

	Adesk::UInt16 		m_color;
	AcGeVector3d		m_normal;
	AcDbObjectId		m_ltypeId, m_layerId;
};

#endif // !defined(AFX_WKDRAWLINE_H__ABA6FC4B_D593_4EBD_BEF0_139F6ADA8A0D__INCLUDED_)
