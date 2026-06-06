// FootingList.h: interface for the CFootingList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FOOTINGLIST_H__72685E9B_4128_4473_B331_37390799DDD2__INCLUDED_)
#define AFX_FOOTINGLIST_H__72685E9B_4128_4473_B331_37390799DDD2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CFootingList : public CStructList  
{
public:
	CFootingList();
	virtual ~CFootingList();

	virtual bool CalcRatio(double width, double height);
	virtual void Draw(ads_point fp, ads_point lp);
	void DrawFrame(int count, ads_point fp, ads_point lp);
	void DrawRecord(ads_point fp, ads_point lp, int cnt);

protected:
	ads_real sell_h, sell_w;
};

#endif // !defined(AFX_FOOTINGLIST_H__72685E9B_4128_4473_B331_37390799DDD2__INCLUDED_)
