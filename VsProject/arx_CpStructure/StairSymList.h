// StairSymList.h: interface for the CStairSymList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STAIRSYMLIST_H__1EA17536_9D6B_4515_8A51_1F54808DEF41__INCLUDED_)
#define AFX_STAIRSYMLIST_H__1EA17536_9D6B_4515_8A51_1F54808DEF41__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CStairSymList : public CStructList  
{
public:
	CStairSymList(CString name, double height, CString shape);
	virtual ~CStairSymList();

	virtual void Draw(ads_point pt1, ads_point pt2);
	void DrawCircle(ads_point cenPt);
	void DrawEllipse(ads_point cenPt);
	void DrawBox2(ads_point cenPt);
	void DrawDiamond(ads_point cenPt);
	void DrawHexa(ads_point cenPt);

protected:
	CString	m_Shape;
	CString	m_Name;
	double	m_Height;
};

#endif // !defined(AFX_STAIRSYMLIST_H__1EA17536_9D6B_4515_8A51_1F54808DEF41__INCLUDED_)
