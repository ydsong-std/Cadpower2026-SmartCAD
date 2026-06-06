#include "stdafx.h"

void rg_line(AcGePoint3d p1,AcGePoint3d p2,int color,int hl)
{
	acedGrDraw(asDblArray(p1),asDblArray(p2),color,hl);
}

void rg_polyline(AcGePoint3dArray& ptArr,int color,int hl)
{
	if(ptArr.length()<2) return ;

	for(int i=1;i<ptArr.length();i++)
	{
		rg_line(ptArr[i-1],ptArr[i],color,hl);
	}
}

void rg_polygon(AcGePoint3dArray& ptArr,int color,int hl)
{
	if(ptArr.length()<3) return ;

	for(int i=1;i<ptArr.length();i++)
	{
		rg_line(ptArr[i-1],ptArr[i],color,hl);
	}

	rg_line(ptArr[0],ptArr.last(),color,hl);
}

void rg_box(AcDbExtents& ext,int color,int hl)
{
	AcGePoint3dArray points;

	rg_getExtPoints(ext,points);

	rg_polygon(points,color,hl);
}

void rg_box(AcGePoint3d p1,AcGePoint3d p2,int color,int hl)
{
	AcDbExtents ext;

	ext.addPoint(p1);
	ext.addPoint(p2);

	rg_box(ext,color,hl);
}

void rg_box(AcGePoint3d& center,double width,double height, int color,int hl)
{
	AcGePoint3d pt1 = center - AcGeVector3d(width/2,height/2,0);
	AcGePoint3d pt2 = center + AcGeVector3d(width/2,height/2,0);

	rg_box(pt1,pt2,color,hl);
}

void rg_circle(AcGePoint3d cpt,double radius,int color,int hl)
{
	AcGePoint3d spt,ept;

	spt = rg_polar(cpt, 0, radius);

	for(int i=1; i<=12; i++)
	{
		ept = rg_polar(cpt, DTR(30*(i)), radius);
		rg_line(spt, ept,color,hl);
		spt = ept;
	}
}

void rg_circle(AcGePoint3dArray& ptArr,double minRadius,double incDist,int color,int hl)
{
	for(int i=0;i<ptArr.length();i++)
	{
		rg_circle(ptArr[i],minRadius+i*incDist,color,hl);
	}
}