#ifndef __RG_EXCHANGE_H__
#define __RG_EXCHANGE_H__

 void			rg_setpt(RgPoint& pt, AcGePoint3d pp); 
 void			rg_setpt(RgPoint& pt, AcGePoint2d pp);

 ads_point&	rg_xAdspt(RgPoint& pt, int index=0);
 AcGePoint3d&	rg_xAcPoint3d(RgPoint& pt);
 AcGePoint2d&	rg_xAcPoint2d(RgPoint& pt);
 AcGePoint3dArray&	rg_xAcPoint3dArray(RgPointArray& ptr);
#endif