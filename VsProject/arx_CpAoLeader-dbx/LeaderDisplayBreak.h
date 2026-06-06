// LeaderDisplayBreak.h: interface for the LeaderDisplayBreak class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEADERDISPLAYBREAK_H__12B089A8_2A93_4539_A587_95A625855AA2__INCLUDED_)
#define AFX_LEADERDISPLAYBREAK_H__12B089A8_2A93_4539_A587_95A625855AA2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LeaderDisplay.h"

class LeaderDisplayBreak : public LeaderDisplay  
{
public:
	LeaderDisplayBreak();
	virtual ~LeaderDisplayBreak();

	virtual bool	draw();
	virtual void	drawMultipleLine();

	virtual void	setDisplayData(const CpAoLeader* pLeader);

protected:
	AcGePoint3dArray	m_eptArr, m_mptArr;
};

#endif // !defined(AFX_LEADERDISPLAYBREAK_H__12B089A8_2A93_4539_A587_95A625855AA2__INCLUDED_)
