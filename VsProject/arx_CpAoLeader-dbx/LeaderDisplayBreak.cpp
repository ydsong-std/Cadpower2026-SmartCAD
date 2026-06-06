// LeaderDisplayBreak.cpp: implementation of the LeaderDisplayBreak class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LeaderDisplayBreak.h"
#include "math.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LeaderDisplayBreak::LeaderDisplayBreak()
{
	m_eptArr = AcGePoint3dArray();
	m_mptArr = AcGePoint3dArray();
}

LeaderDisplayBreak::~LeaderDisplayBreak()
{

}

void LeaderDisplayBreak::setDisplayData(const CpAoLeader* pLeader)
{
	LeaderDisplay::setDisplayData(pLeader);
	m_eptArr = pLeader->getEndPtArray();
	m_mptArr = pLeader->getMidPtArray();
}

bool LeaderDisplayBreak::draw()
{
	LeaderDisplay::draw();
	drawMultipleLine();
	return true;
}

void LeaderDisplayBreak::drawMultipleLine()
{
	m_pLineDraw->setColor(m_realDimclrd);
	m_pLineDraw->setWorldDraw(m_pWorldDraw);

	for (int i = 1;i < m_eptArr.length();i++)	// 첫라인은 생략 -> 두번그리면 잘안보임.
		m_pLineDraw->draw(m_eptArr.at(i), m_mptArr.at(i));
	m_pLineDraw->draw(m_mptArr.first(), m_mptArr.last());
}