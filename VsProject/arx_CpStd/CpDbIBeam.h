// pDbIBeam.h: interface for the CpDbIBeam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PDBIBEAM_H__2CC23677_C34D_4B26_B1FB_42DE443BB7BD__INCLUDED_)
#define AFX_PDBIBEAM_H__2CC23677_C34D_4B26_B1FB_42DE443BB7BD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpDbBeam.h"

class CpDbIBeam : public CpDbBeam  
{
public:
	virtual void GeneratePolygon(CpGePoint2dList *&pList);
	CpDbIBeam();
	virtual ~CpDbIBeam();

};

#endif // !defined(AFX_PDBIBEAM_H__2CC23677_C34D_4B26_B1FB_42DE443BB7BD__INCLUDED_)
