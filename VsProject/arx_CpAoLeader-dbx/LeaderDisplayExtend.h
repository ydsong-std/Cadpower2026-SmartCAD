// LeaderDisplayExtend.h: interface for the LeaderDisplayExtend class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEADERDISPLAYEXTEND_H__C64B0ED8_7A30_49A8_8565_9FBEF3F90D1F__INCLUDED_)
#define AFX_LEADERDISPLAYEXTEND_H__C64B0ED8_7A30_49A8_8565_9FBEF3F90D1F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LeaderDisplayBreak.h"

class LeaderDisplayExtend : public LeaderDisplayBreak  
{
public:
	LeaderDisplayExtend();
	virtual ~LeaderDisplayExtend();

	virtual void	drawMultipleLine();
	virtual void	setDisplayData(const CpAoLeader* pLeader);

protected:
	AcGePoint3dArray	m_iptArr;
};

#endif // !defined(AFX_LEADERDISPLAYEXTEND_H__C64B0ED8_7A30_49A8_8565_9FBEF3F90D1F__INCLUDED_)
