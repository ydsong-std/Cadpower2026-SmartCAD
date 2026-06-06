// SlabList.h: interface for the CSlabList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SLABLIST_H__21C8D526_B4CA_40D9_A4AE_78E2CE63CE05__INCLUDED_)
#define AFX_SLABLIST_H__21C8D526_B4CA_40D9_A4AE_78E2CE63CE05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CSlabList : public CStructList  
{
public:
	CSlabList();
	virtual ~CSlabList();

	virtual bool CalcRatio(double width, double height);
	virtual void Draw(ads_point fp, ads_point lp);
	virtual void WatchType(CString temp);
	void DrawFrame(int count, ads_point fp, ads_point lp);
	void DrawRecord(ads_point fp, ads_point lp, int cnt);
	void DrawSection(ads_point fp, ads_point lp, int count);
	CString InsertSection(ads_point ip, ads_real scale);

protected:
	ads_real sell_h, sell_w;
};

#endif // !defined(AFX_SLABLIST_H__21C8D526_B4CA_40D9_A4AE_78E2CE63CE05__INCLUDED_)
