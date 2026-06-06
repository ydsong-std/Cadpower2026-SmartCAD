#include "stdafx.h"
//#include "..\\RG_Header.h"

ads_point   gvXadspt[2];
AcGePoint3d gvXAcPoint3d;
AcGePoint2d gvXAcPoint2d;
AcGePoint3dArray gvXAcPoint3dArray;


void rg_setpt(RgPoint& pt, AcGePoint3d pp) 
{ 
	pt.m_x = pp.x; 
	pt.m_y = pp.y; 
	pt.m_z = pp.z; 
}


void rg_setpt(RgPoint& pt, AcGePoint2d pp) 
{ 
	pt.m_x = pp.x; 
	pt.m_y = pp.y; 
	pt.m_z = 0; 
}


ads_point& rg_xAdspt(RgPoint& pt, int index)
{ 
	gvXadspt[index][0] = pt.m_x;
	gvXadspt[index][1] = pt.m_y;
	gvXadspt[index][2] = pt.m_z;
	
	return gvXadspt[index];
}


AcGePoint3d& rg_xAcPoint3d(RgPoint& pt) 
{ 
	gvXAcPoint3d.set(pt.m_x, pt.m_y, pt.m_z); 
    
	return gvXAcPoint3d;
}


AcGePoint2d& rg_xAcPoint2d(RgPoint& pt) 
{
	gvXAcPoint2d.set(pt.m_x, pt.m_y);
	
	return gvXAcPoint2d;
}

 AcGePoint3dArray&	rg_xAcPoint3dArray(RgPointArray& ptr)
{
	int in=0;
	for(in=0; in<gvXAcPoint3dArray.length(); in++)
		gvXAcPoint3dArray.removeFirst();

	for(in=0; in<ptr.Length(); in++)
	{
		gvXAcPoint3dArray.append(rg_xAcPoint3d(ptr[in]));
	}

	return gvXAcPoint3dArray;
}