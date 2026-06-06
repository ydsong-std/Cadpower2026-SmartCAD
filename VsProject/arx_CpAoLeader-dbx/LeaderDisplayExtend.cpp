// LeaderDisplayExtend.cpp: implementation of the LeaderDisplayExtend class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LeaderDisplayExtend.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LeaderDisplayExtend::LeaderDisplayExtend()
{
	m_iptArr = AcGePoint3dArray();
}

LeaderDisplayExtend::~LeaderDisplayExtend()
{

}

void LeaderDisplayExtend::setDisplayData(const CpAoLeader* pLeader)
{
	LeaderDisplayBreak::setDisplayData(pLeader);
	m_iptArr = pLeader->getIntPtArray();
}

void LeaderDisplayExtend::drawMultipleLine()
{
	m_pLineDraw->setColor(m_realDimclrd);
	m_pLineDraw->setWorldDraw(m_pWorldDraw);

	// 연장선의 교차 왜곡 방지. skip
	if (m_vtDir2.normalize() != AcGeVector3d(m_eptArr.last()-m_iptArr.last()).normalize())
		return;

	// 연장선 길이가 지나치게 길게 나오면 skip
	if (AcGeVector3d(m_eptArr.last()-m_iptArr.last()).length() >
		AcGeVector3d(m_eptArr.first()-m_iptArr.first()).length() * 2 
		&& externPt1(m_ptPos+m_vtDir1, m_ptPos, m_iptArr.last()))
		return;

	// 리더가 거꾸로 설때 메인선을 중심점까지 연장.
	if (externPt1(m_ptPos+m_vtDir1, m_ptPos, m_iptArr.last()))
		m_pLineDraw->draw(m_iptArr.first(), m_iptArr.last());

	// 하단 연장선이 기준선 넘어서면. 건너뜀.
	if (externPt1(m_ptPos, m_ptPos+m_vtDir1, m_iptArr.last()))
			return;
	int len = m_eptArr.length();
	for (int i=1;i<len;i++)		 // 첫라인은 생략 -> 두번그리면 잘안보임.
	{
		m_pLineDraw->draw(m_eptArr.at(i), m_iptArr.at(i));
	}
}

