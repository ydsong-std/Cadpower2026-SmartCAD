// GirderList.h: interface for the CGirderList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GIRDERLIST_H__46FE0560_10CF_4257_AC5A_BA74738BF677__INCLUDED_)
#define AFX_GIRDERLIST_H__46FE0560_10CF_4257_AC5A_BA74738BF677__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CGirderList : public CStructList  
{
public:
	CGirderList();
	virtual ~CGirderList();

	virtual bool CalcRatio(double width, double height);
	virtual void Draw(ads_point fp, ads_point lp);
	void DrawFrame(ads_point fp, ads_point lp);
	void DrawIndex(ads_point pt, ads_real height, ads_real width);
	void DrawSection(ads_point fp, ads_point lp, int cnt);
	void DrawUnit(ads_point cenPt, ads_real height, ads_real width, int cnt);
};

#endif // !defined(AFX_GIRDERLIST_H__46FE0560_10CF_4257_AC5A_BA74738BF677__INCLUDED_)
