// ColumnList.h: interface for the CColumnList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_COLUMNLIST_H__A0BEE79B_166B_4389_A4F5_8BCBAD5967DB__INCLUDED_)
#define AFX_COLUMNLIST_H__A0BEE79B_166B_4389_A4F5_8BCBAD5967DB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CColumnList : public CStructList  
{
public:
	CColumnList();
	virtual ~CColumnList();

	virtual bool CalcRatio(double width, double height);
	virtual void Draw(ads_point fp, ads_point lp);
	void DrawFrame(ads_point fp, ads_point lp);
	void DrawIndex(ads_point pt, ads_real height, ads_real width);
	void DrawSection(ads_point fp, ads_point lp, int cnt);
	void box_drawing(ads_point cenPt, ads_real height, ads_real width);
	void circle_drawing(ads_point cenPt, ads_real height, ads_real width);
	void onlyS_drawing(ads_point cenPt, ads_real height, ads_real width);
};

#endif // !defined(AFX_COLUMNLIST_H__A0BEE79B_166B_4389_A4F5_8BCBAD5967DB__INCLUDED_)
