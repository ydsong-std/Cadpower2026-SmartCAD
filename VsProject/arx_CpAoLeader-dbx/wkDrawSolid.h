// wkDrawSolid.h: interface for the wkDrawSolid class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WKDRAWSOLID_H__ABF9A72E_6F22_4E57_B045_EB9C82D939A0__INCLUDED_)
#define AFX_WKDRAWSOLID_H__ABF9A72E_6F22_4E57_B045_EB9C82D939A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wkDrawLine.h"

class wkDrawSolid : public wkDrawBlock  
{
public:
	wkDrawSolid();
	virtual ~wkDrawSolid();

	virtual bool draw(const AcGePoint3d& insert);
	virtual void setPoint(const int ptNum, const AcGePoint3d* ptList);

protected:

	int				m_ptNum;
	AcGePoint3d*	m_ptList;
};

#endif // !defined(AFX_WKDRAWSOLID_H__ABF9A72E_6F22_4E57_B045_EB9C82D939A0__INCLUDED_)
