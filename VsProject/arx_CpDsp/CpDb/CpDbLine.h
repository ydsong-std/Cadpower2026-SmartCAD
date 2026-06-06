// pDbLine.h: interface for the CpDbLine class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PDBLINE_H__BA3D2D8F_60B6_4506_9C07_30640BDC51EC__INCLUDED_)
#define AFX_PDBLINE_H__BA3D2D8F_60B6_4506_9C07_30640BDC51EC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpDbEntity.h"
typedef class CpDbLine CpDbLine;
class CpDbLine : public CpDbEntity  
{
public:
	CpDbLine();
	virtual ~CpDbLine();

};

#endif // !defined(AFX_PDBLINE_H__BA3D2D8F_60B6_4506_9C07_30640BDC51EC__INCLUDED_)
