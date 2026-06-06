// CpDbHBeam.h: interface for the CpDbHBeam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBHBEAM_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_)
#define AFX_CPDBHBEAM_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "CpDbBeam.h"
class CpDbHBeam : public CpDbBeam  
{
public:
	virtual void GeneratePolygon(CpGePoint2dList *&pList);
	CpDbHBeam();
	virtual ~CpDbHBeam();

};

#endif // !defined(AFX_CPDBHBEAM_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_)
