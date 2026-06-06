// CpDbBeam.cpp: implementation of the CpDbBeam class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpDbBeam.h"
#include "CpGePoint2d.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbBeam::CpDbBeam()
{
	SetKind(DB_BEAM);
	m_dX=0;						// 웨브
	m_dY=0;						// 플랜지
	m_dWeb=0;					// 웨브두께
	m_dFlg=0;					// 플랜지두께
	m_dRotate=0;				// 회전각도
}

CpDbBeam::~CpDbBeam()
{

}


// Generate순서
// 1. 원점(0,0)기준으로 Shape을 만든다.
// 2. 삽입기준 설정(LT, CM, RB, ...)에  따라 이동한다.
// 3. 회전한다.
void CpDbBeam::GeneratePolygon(CpGePoint2dList *&pList)
{
	// Thtis is Override function.
	// Empty...
}

void CpDbBeam::Set(double dx, double dy, double web, double flg, double radianRotate, DWORD hpos, DWORD vpos)
{
	m_dX = dx;
	m_dY = dy;
	m_dWeb = web;
	m_dFlg = flg;
	m_dRotate = radianRotate;
	m_hPos = (HPOS) hpos;					// 호리존탈 기준위치
	m_vPos = (VPOS) vpos;					// 버티컬 기준위치
}
