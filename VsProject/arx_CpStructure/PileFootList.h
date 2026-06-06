// PileFootList.h: interface for the CPileFootList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PILEFOOTLIST_H__EA747179_3369_43AD_BB65_40CA64CE8067__INCLUDED_)
#define AFX_PILEFOOTLIST_H__EA747179_3369_43AD_BB65_40CA64CE8067__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CPileFootList : public CStructList  
{
public:
	CPileFootList();
	virtual ~CPileFootList();

	virtual bool CalcRatio(double width, double height);
	virtual void Draw(ads_point fp, ads_point lp);
	void DrawFrame(ads_point fp, ads_point lp);
	void DrawIndex(ads_point pt, ads_real height, ads_real width);
	void DrawSection(ads_point fp, ads_point lp, int cnt);
};

#endif // !defined(AFX_PILEFOOTLIST_H__EA747179_3369_43AD_BB65_40CA64CE8067__INCLUDED_)
