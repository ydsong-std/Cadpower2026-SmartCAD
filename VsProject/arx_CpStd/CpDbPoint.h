// pDbPoint.h: interface for the CpDbPoint class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PDBPOINT_H__97F2019B_A044_4339_9972_F1699F8567B2__INCLUDED_)
#define AFX_PDBPOINT_H__97F2019B_A044_4339_9972_F1699F8567B2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "CpGePoint2d.h"
#include "CpDbEntity.h"
typedef class CpDbPoint CpDbPoint;
class CpDbPoint : public CpDbEntity  
{
public:
	void SetPoint(double x, double y);
	CpGePoint2d GetOrigin();
	CpDbPoint();
	virtual ~CpDbPoint();
	CpGePoint2d m_pt2d;
};	

#endif // !defined(AFX_PDBPOINT_H__97F2019B_A044_4339_9972_F1699F8567B2__INCLUDED_)
