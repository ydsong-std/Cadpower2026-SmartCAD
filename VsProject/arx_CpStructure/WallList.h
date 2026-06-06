// WallList.h: interface for the CWallList class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_WALLLIST_H__09C4CF4C_A2D2_42DE_8C86_0789096458D7__INCLUDED_)
#define AFX_WALLLIST_H__09C4CF4C_A2D2_42DE_8C86_0789096458D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StructList.h"

class CWallList : public CStructList  
{
public:
	CWallList();
	virtual ~CWallList();

	virtual bool CalcRatio(double width, double height);
	virtual void Draw(ads_point fp, ads_point lp);
	virtual void WatchType(CString temp);
	void DrawFrame(int count, ads_point fp, ads_point lp);
	void DrawRecord(ads_point fp, ads_point lp, int cnt);
	void DrawSection(ads_point fp, ads_point lp);
	CString InsertSection(ads_point ip, ads_real scale);

protected:
	ads_real sell_h, sell_w;
};

#endif // !defined(AFX_WALLLIST_H__09C4CF4C_A2D2_42DE_8C86_0789096458D7__INCLUDED_)
