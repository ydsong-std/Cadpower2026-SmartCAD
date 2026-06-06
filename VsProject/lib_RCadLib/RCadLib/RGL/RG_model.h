#ifndef __RG_MODEL_H__
#define __RG_MODEL_H__

 void	    rg_DrawLine(RgPoint p1, RgPoint p2, int color=1, BOOL bHightLight=false);
 double	rg_getPickBoxSize();
 void	    rg_getScreenMBox(RgPoint& min, RgPoint& max);

 AcApDocument*       rg_getDocument(LPCTSTR lpsDwgFile);

//----------------------------------------------------------------
// 현재 도면에서 pt를 중심으로 width, height만큼 zoom한다.
//----------------------------------------------------------------
 void rg_SetZoomView(ads_point pt, double width, double height);

#endif
