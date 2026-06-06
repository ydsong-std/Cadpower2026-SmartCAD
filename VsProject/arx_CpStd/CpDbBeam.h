// CpDbBeam.h: interface for the CpDbBeam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CpDbBeam1_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_)
#define AFX_CpDbBeam1_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpDbHeader.h"
#include "CpDbEntity.h"
#include "CpGePoint2d.h"
typedef class CpDbBeam CpDbBeam;
//
// 040727, mania
// [주요기능]
// 기준위치를 중심으로 (-)값과 (+)값을 적용해서 pointset를 만들어 준다.
//
class CpDbBeam  :public CpDbEntity
{
public:
	enum HPOS{LEFT=0, CENTER=1, RIGHT=2};
	enum VPOS{TOP=0, MIDDLE=1, BOTTOM=2};
					// 버티컬 기준위치
	CpDbBeam();
	virtual ~CpDbBeam();
	void Set(double dx, double dy, double web, double flg, double radianRotate, DWORD hpos, DWORD vpos);
	virtual void GeneratePolygon(CpGePoint2dList *&pList);
public:
	double m_dX;					// 웨브
	double m_dY;					// 플랜지
	double m_dWeb;					// 웨브두께
	double m_dFlg;					// 플랜지두께
	double m_dRotate;	
	HPOS m_hPos;					// 호리존탈 기준위치
	VPOS m_vPos;
};

#endif // !defined(AFX_CpDbBeam_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_)
