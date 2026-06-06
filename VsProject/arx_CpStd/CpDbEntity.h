// pDbEntity.h: interface for the CpDbEntity class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PDBENTITY_H__42CDE57A_4593_4B2F_B812_6BCC55083D2D__INCLUDED_)
#define AFX_PDBENTITY_H__42CDE57A_4593_4B2F_B812_6BCC55083D2D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpDbHeader.h"
typedef class CpDbEntity CpDbEntity;
class CpDbEntity  
{
public:
	CPDB_KIND GetKind();
	void SetKind(CPDB_KIND kind);
	CpDbEntity();
	virtual ~CpDbEntity();
private:
	CPDB_KIND	m_kind;
	COLORREF m_color;
	int		m_linetype;
};

#endif // !defined(AFX_PDBENTITY_H__42CDE57A_4593_4B2F_B812_6BCC55083D2D__INCLUDED_)
