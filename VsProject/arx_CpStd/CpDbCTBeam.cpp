// CpDbCTBeam.cpp: implementation of the CpDbCTBeam class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpDbCTBeam.h"
#include "CpGeMath.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbCTBeam::CpDbCTBeam()
{

}

CpDbCTBeam::~CpDbCTBeam()
{

}
// Generate순서
// 1. 원점(0,0)기준으로 Shape을 만든다.
// 2. 삽입기준 설정(LT, CM, RB, ...)에  따라 이동한다.
// 3. 회전한다.
void CpDbCTBeam::GeneratePolygon(CpGePoint2dList *&pList)
{
	int nCnt = 9;
	CpGePoint2d pt[9];

//-- by iknow... 2005.11.25 --//	웨브, 플렌지 두께값이 바뀐 버그...	m_dFlg, m_dWeb 상호 교체..
	// 좌측하단
	pt[0].x = -m_dX/2;
	pt[0].y = m_dY/2;
	
	pt[1].x = pt[0].x;
	pt[1].y = pt[0].y - m_dWeb;

	pt[2].x = pt[1].x + m_dX/2 - (m_dFlg/2);
	pt[2].y = pt[1].y;

	pt[3].x = pt[2].x;
	pt[3].y = pt[2].y - (m_dY-m_dWeb);

	pt[4].x = pt[3].x + m_dFlg;
	pt[4].y = pt[3].y;

	pt[5].x = pt[4].x;
	pt[5].y = pt[4].y + (m_dY-m_dWeb);

	pt[6].x = pt[5].x + m_dX/2 - (m_dFlg/2);
	pt[6].y = pt[5].y;

	pt[7].x = pt[6].x;
	pt[7].y = pt[6].y + m_dWeb;

	// 처음점으로 이동
	pt[8].x = pt[0].x;
	pt[8].y = pt[0].y;
//


/*
	// 우측상단
	pt[6].x = pt[5].x;
	pt[6].y = pt[5].y + m_dY;

	pt[7].x = pt[6].x - m_dWeb;
	pt[7].y = pt[6].y;

	pt[8].x = pt[7].x;
	pt[8].y = pt[7].y - (m_dY/2-m_dFlg/2);

	pt[9].x = pt[8].x - (m_dX - m_dWeb*2);
	pt[9].y = pt[8].y;

	pt[10].x = pt[9].x;
	pt[10].y = pt[9].y + (m_dY/2-m_dFlg/2);

	pt[11].x = pt[10].x - m_dWeb;
	pt[11].y = pt[10].y;

	// 처음점으로 이동
	pt[12].x = pt[0].x;
	pt[12].y = pt[0].y;
*/

	for(int i=0; i<nCnt; i++)
	{
		CpGePoint2d *newpt = new CpGePoint2d(pt[i].x, pt[i].y);
		pList->AddTail(newpt);
	}


	// 2. 기준점 설정
	CpGePoint2d lb, rt;
	pList->Extents(lb, rt);
	
	double harfX = (rt.x - lb.x)/2;
	double harfY = (rt.y - lb.y)/2;
	double panx=0, pany=0;

	if(m_hPos == LEFT)
		panx = -harfX;
	else if(m_hPos == RIGHT)
		panx = +harfX;
	else
		panx = 0;

	if(m_vPos == BOTTOM)
		pany = -harfY;
	else if(m_vPos == TOP)
		pany = +harfY;
	else
		pany = 0;
	
	// 기준점을 옮긴다는 것은 모든 대상을 반대로 이동한다는 뜻과 같다.
	// 그래서 -1을 곱해준다.
	pList->Move(panx*-1, pany*-1);


	// 3. Rotate 적용
	CpGeMath m;
	if(m_dRotate != 0.0){ 
		POSITION pos = pList->GetHeadPosition();
		if(!pos) return;
		while(pos){
			CpGePoint2d *pt = (CpGePoint2d *) pList->GetNext(pos);
			m.RotatePt(pt->x, pt->y, m_dRotate);
		}
	}
}