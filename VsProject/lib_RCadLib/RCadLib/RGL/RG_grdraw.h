#pragma once

void	rg_line(AcGePoint3d p1,AcGePoint3d p2,int color,int hl=0);
void	rg_polyline(AcGePoint3dArray& ptArr,int color,int hl=0);
void	rg_polygon(AcGePoint3dArray& ptArr,int color,int hl=0);
void	rg_box(AcGePoint3d p1,AcGePoint3d p2,int color,int hl=0);
void	rg_box(AcDbExtents& ext,int color,int hl=0);
void	rg_box(AcGePoint3d& center,double width,double height, int color,int hl=0);
void	rg_circle(AcGePoint3d cpt,double radius,int color,int hl=0);
void	rg_circle(AcGePoint3dArray& ptArr,double minRadius,double incDist,int color,int hl=0);