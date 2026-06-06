// LeaderJigSpline.cpp: implementation of the LeaderJigSpline class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LeaderJigSpline.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


LeaderJig* NewLeaderJig(int nType)
{
	switch(nType) {
	case TypeNormal :	
	case TypeBreak :	
	case TypeExtend :	return new LeaderJig;
	case TypeSpline :	return new LeaderJigSpline;
	default :			return new LeaderJig;
	}
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LeaderJigSpline::LeaderJigSpline()
{

}

LeaderJigSpline::~LeaderJigSpline()
{

}

AcDbObjectId LeaderJigSpline::doIt()
{
	DragStatus stat;
    m_pLeader = new CpAoLeader;
	m_pLeader->setDimensionStyle(m_idDimsty);
	m_pLeader->setAnnotation(m_Annot);
	m_pLeader->setLdrType(m_type);

	setDispPrompt(_T("\n 끝점을 입력하세요. : ")); 
	if ((stat = drag()) == AcEdJig::kCancel) {
		delete m_pLeader;
		m_pLeader = NULL;
		return AcDbObjectId::kNull;
	}
	return append();
}

AcEdJig::DragStatus LeaderJigSpline::sampler()
{
    DragStatus stat;
	static AcGePoint3d tpt;	// 깜빡임 방지... 임시 저장..	
    setSpecialCursorType(AcEdJig::kCrosshair);
	setUserInputControls((UserInputControls)
		(AcEdJig::kAccept3dCoordinates
		| AcEdJig::kNoNegativeResponseAccepted
		| AcEdJig::kNoZeroResponseAccepted));
	
	if (m_nCounter != 0)
		return AcEdJig::kNoChange;
	stat = AcEdJig::acquirePoint(m_ptEnd, m_ptPos);
	if(m_ptEnd == tpt)
		return AcEdJig::kNoChange;
	tpt = m_ptEnd;
	if(m_ptPos == tpt)
		return AcEdJig::kNoChange;
	return stat;
}

Adesk::Boolean LeaderJigSpline::update()
{
	AcGeVector3d xDir(1,0,0);
	double off = m_ptPos.distanceTo(m_ptEnd) / 3;

	if (m_nCounter == 0)
		m_ptMid = m_ptEnd + xDir.negate() * off;

	m_pLeader->set(m_ptPos,
				   AcGeVector3d(m_ptMid - m_ptPos),
				   AcGeVector3d(m_ptEnd - m_ptMid),
				   m_type);

	return Adesk::kTrue;
}
