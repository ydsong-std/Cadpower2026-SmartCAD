#include "stdafx.h"
//#include "RgEh3Point.h"

RgEh3Point::RgEh3Point(void)
:RgEhObject()
{
}

RgEh3Point::~RgEh3Point(void)
{
}

void RgEh3Point::Get3Point(AcGePoint3dArray& ptArr)
{
	ptArr.append(m_ptArr);
}

void RgEh3Point::GetBoxBy3Point(AcGePoint3dArray& ptArr)
{
	ptArr.append(m_ptArr);

	int nPoints = m_ptArr.length();
	if(nPoints == 3)
	{
		double angle = rg_angle(m_ptArr[nPoints-2], m_ptArr[nPoints-1]);
		double dist = m_ptArr[nPoints-2].distanceTo(m_ptArr[nPoints-1]);
		AcGePoint3d newPt = rg_polar(m_ptArr.first(), angle, dist);
		ptArr.append(newPt);
	}
}

void RgEh3Point::Draw(const AcGePoint3d& pt)
{	
	AcGePoint3dArray tmpArr;

	tmpArr.append(m_ptArr);
	tmpArr.append(pt);

	int nPoints = tmpArr.length();

	if(nPoints<2) return;

	for(int i=1;i<nPoints;i++)
	{
		rg_line(tmpArr[i-1],tmpArr[i],1);
	}

	if(nPoints>=3)
	{
		double angle = rg_angle(tmpArr[nPoints-2], tmpArr[nPoints-1]);
		double dist = tmpArr[nPoints-2].distanceTo(tmpArr[nPoints-1]);
		AcGePoint3d newPt = rg_polar(tmpArr.first(), angle, dist);
		rg_line(tmpArr.first(), newPt, 1);
		rg_line(newPt, tmpArr.last(), 1);
	}
}
