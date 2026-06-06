// CpDbCBeam.h: interface for the CpDbCBeam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBCBEAM_H__96C335D6_6CF7_4777_9B6C_EA1A4449406D__INCLUDED_)
#define AFX_CPDBCBEAM_H__96C335D6_6CF7_4777_9B6C_EA1A4449406D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpDbBeam.h"

class CpDbCBeam : public CpDbBeam  
{
public:
	virtual void GeneratePolygon(CpGePoint2dList *&pList);
	CpDbCBeam();
	virtual ~CpDbCBeam();

};

#endif // !defined(AFX_CPDBCBEAM_H__96C335D6_6CF7_4777_9B6C_EA1A4449406D__INCLUDED_)
