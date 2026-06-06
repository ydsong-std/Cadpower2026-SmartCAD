// LeaderJig.cpp: implementation of the LeaderJig class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LeaderJig.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LeaderJig::LeaderJig()
{
	m_nCounter = 0;
}

LeaderJig::~LeaderJig()
{

}

double LeaderJig::getTempEptOff() const
{
	double val;
	AcDbDimStyleTableRecord* pRec;
	if(acdbOpenObject(pRec, m_idDimsty, AcDb::kForRead) != Acad::eOk) {
		pRec->close();
		return OFF_FACTOR * TXT_SIZE;
	}
	val = pRec->dimtxt();
	pRec->close();
	return OFF_FACTOR * val;
}

AcDbObjectId LeaderJig::doIt()
{
	DragStatus stat;
    m_pLeader = new CpAoLeader;
	m_pLeader->setDimensionStyle(m_idDimsty);
	m_pLeader->setAnnotation((LPCTSTR)m_Annot);
	m_pLeader->setLdrType(m_type);
	m_pLeader->setLayer(m_layer);
	
	setDispPrompt(_T("\n 중간 점을 입력하세요. : ")); 
	if ((stat = drag()) == AcEdJig::kCancel) {
		delete m_pLeader;
		m_pLeader = NULL;
		return AcDbObjectId::kNull;
	}
	m_nCounter++;   // now == 1
	int ortho = getIntSysVar(_T("ORTHOMODE")); 
	setIntSysVar(_T("ORTHOMODE"), 1); 
	setDispPrompt(_T("\n 끝점을 입력하세요. : ")); 
	if ((stat = drag()) == AcEdJig::kCancel) {
		delete m_pLeader;
		m_pLeader = NULL;
		setIntSysVar(_T("ORTHOMODE"), ortho);	 
		return AcDbObjectId::kNull;
	}
	setIntSysVar(_T("ORTHOMODE"), ortho); 
	return append();
}

AcEdJig::DragStatus LeaderJig::sampler()
{
	static AcGePoint3d tpt;	// 깜빡임 방지... 임시 저장..	
    DragStatus stat;
    setSpecialCursorType(AcEdJig::kCrosshair);
	setUserInputControls((UserInputControls)
		( AcEdJig::kGovernedByOrthoMode
		| AcEdJig::kNoNegativeResponseAccepted
		| AcEdJig::kNoZeroResponseAccepted));
	
	if (m_nCounter == 0) {  // 중간점 입력 동작.
		stat = AcEdJig::acquirePoint(m_ptMid, m_ptPos);
		if(m_ptMid == tpt)
			return AcEdJig::kNoChange;
		tpt = m_ptMid;
		if(m_ptPos == tpt)
			return AcEdJig::kNoChange; // 시작점과 동일. 예외처리.
	}

	else if(m_nCounter == 1) {  // 끝점 입력 동작..
		stat = AcEdJig::acquirePoint(m_ptEnd, m_ptMid);
		if(m_ptEnd == tpt)
			return AcEdJig::kNoChange;
		tpt = m_ptEnd;
		if(m_ptPos == tpt || m_ptMid == tpt)
			return AcEdJig::kNoChange; // 시작점과 동일. 예외처리.
	}
	return stat;
}

Adesk::Boolean LeaderJig::update()
{
	//AcGeVector3d xDir(1,0,0);
	//m_ptEnd = m_ptMid + xDir * getTempEptOff();

	//-- by iknow... 2006.6.28 --//
	AcGeVector3d xDir(1,0,0);
	switch (m_nCounter) {
	case 0:
		if (m_ptMid.x >= m_ptPos.x)
			m_ptEnd = m_ptMid + xDir * getTempEptOff();
		else
			//-- by iknow... 2006.6.28 --//
			m_ptEnd = m_ptMid + (-xDir) * getTempEptOff();
		//m_ptEnd = m_ptMid + AcGeVector3d(xDir).negate() * getTempEptOff();
		break;

		//-- by iknow... 2005.7.10 --//
	case 1:	break;
	default:
		m_ptEnd = m_ptMid + (-xDir) * getTempEptOff();		
		//m_ptEnd = m_ptMid + AcGeVector3d(xDir).negate() * getTempEptOff();		
		break;
	}
	m_pLeader->set(m_ptPos,
		AcGeVector3d(m_ptMid - m_ptPos),
		AcGeVector3d(m_ptEnd - m_ptMid),
		m_type);
	return Adesk::kTrue;

//	AcGeVector3d xDir(1,0,0);
//	m_ptEnd = m_ptMid + xDir * getTempEptOff();
//
////	AcGeVector3d xDir(1,0,0);
////	switch (m_nCounter) {
////	case 0:
////		if (m_ptMid.x >= m_ptPos.x)
////			m_ptEnd = m_ptMid + xDir * getTempEptOff();
////		else
////			m_ptEnd = m_ptMid + AcGeVector3d(xDir).negate() * getTempEptOff();
////		break;
////
//////-- by iknow... 2005.7.10 --//
////	case 1:
////	default:
////		m_ptEnd = m_ptMid + AcGeVector3d(xDir).negate() * getTempEptOff();		
////		break;
////	}
//	m_pLeader->set(m_ptPos,
//				   AcGeVector3d(m_ptMid - m_ptPos),
//				   AcGeVector3d(m_ptEnd - m_ptMid),
//				   m_type);
//	return Adesk::kTrue;
}