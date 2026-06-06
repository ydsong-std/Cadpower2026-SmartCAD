// CpOsMode.cpp: implementation of the CpOsmode class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "aced.h"
//#include "adslib.h"
#include "CpOsMode.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


static	int count = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpOsMode::CpOsMode()
{

}

CpOsMode* CpOsMode::GetPtr()
{
	static	CpOsMode _osmode;
	return &_osmode;
}

int CpOsMode::initialize()
{
	m_nOrigin = 0;
	m_nCurrent = 0;
	m_nAdd = 0;
	m_nSubtract = 0;

	if ((m_nOrigin=getOsMode()) != -1)
		m_nCurrent = m_nOrigin;

	return m_nOrigin;
}

int CpOsMode::justRecover()
{
//	단지 최초값 만 리셋.
	if(setOsMode(m_nOrigin))	return -1;

	m_nCurrent = m_nOrigin;
	m_nAdd = m_nSubtract = 0;
	return m_nOrigin;
}

int CpOsMode::restore()
{
//	진행중 사용자가 가감한 값을 제외한 addMask, subMask로 카운팅된 값만큼 원래로 돌림.
	int tmp;
	if ((tmp=getOsMode()) == -1)	return tmp;

	int nMaskToSub, nMaskToAdd;
	nMaskToSub = ~m_nOrigin;
	nMaskToSub &= m_nAdd;
	tmp &= ~nMaskToSub;

	nMaskToAdd = m_nOrigin;
	nMaskToAdd &= ~m_nSubtract;
	tmp |= nMaskToAdd;

	if(setOsMode(tmp)) {
		m_nCurrent = tmp;
		m_nAdd = 0;
		m_nSubtract = 0;
		return m_nCurrent;
	}
	return -1;	
}

int CpOsMode::setMask(int nAdd, int nSub)
{
	int tmp;
	if ((tmp=getOsMode()) == -1)	return tmp;
	tmp |= nAdd;
	tmp &= ~nSub;

	if(setOsMode(tmp)) {
		m_nCurrent = tmp;
		m_nAdd |= nAdd;
		m_nSubtract &= nSub;
	}
	return m_nCurrent;
}

int CpOsMode::getOsMode()
{
	struct resbuf rb;
	if(ads_getvar(_T("OSMODE"), &rb) != RTNORM)	// Unicode 2006.05
		return -1;
	return rb.resval.rint;
}

bool CpOsMode::setOsMode(int nVal)
{
	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = nVal;

	if(ads_setvar(_T("OSMODE"), &rb) != RTNORM)	// Unicode 2006.05
		return false;
	return true;
}
