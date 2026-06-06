// LibDraw.h: interface for the LibDraw class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LIBDRAW_H__50BB8B49_1363_4FD0_B2E0_27BB5F0B94AF__INCLUDED_)
#define AFX_LIBDRAW_H__50BB8B49_1363_4FD0_B2E0_27BB5F0B94AF__INCLUDED_

#include "LibData.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef enum _DRAW_BASE
{
	TOP_LEFT,
	TOP_CENTER,
	TOP_RIGHT,
	MIDDLE_LEFT,
	MIDDLE_CENTER,
	MIDDLE_RIGHT,
	BOTTOM_LEFT,
	BOTTOM_CENTER,
	BOTTOM_RIGHT
} DRAW_BASE;

class LibDraw  
{
public:

	void MakeGroup();
	CString GetGroupName();
	void DrawBox(AcGePoint3d bpt, double dAng, double dWidth, double dThick, bool bMark=false);
	BOOL setDrawData(const LibData &data, int nColor, const CString& strLayer, bool bMark);
	BOOL RectOffsetArray(const AcGePoint3dArray& pa, AcGePoint3dArray& rpa, double dOffset);

	LibDraw();
	virtual ~LibDraw();

	void InitData();
	BOOL draw();
	BOOL drawFridge();
	BOOL drawWasher();
	BOOL drawAircon();

	LibData m_LibData;
	long m_lHorSize;
	long m_lVerSize;

	bool		m_bMark;
	AcGePoint3d	m_ptBase;			// 심볼 기준점.
	double		m_dBAng;			// 기준 각도..
//	CString		m_strLayer;
//	int			m_nColor;
	AcDbObjectIdArray	m_objArr;	// 그려진 선분들..

};

#endif // !defined(AFX_LIBDRAW_H__50BB8B49_1363_4FD0_B2E0_27BB5F0B94AF__INCLUDED_)
