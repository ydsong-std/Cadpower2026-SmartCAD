#include "stdafx.h"
//#include "RgEhPolygon.h"

RgEhPolygon::RgEhPolygon(void)
:RgEhObject()
{
}

RgEhPolygon::~RgEhPolygon(void)
{
}

void RgEhPolygon::GetPolygon(AcGePoint3dArray& ptArr)
{
	ptArr.append(m_ptArr);
}

void RgEhPolygon::Draw(const AcGePoint3d& pt)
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
		rg_line(tmpArr.first(),tmpArr.last(),1);
	}

	//추가적인 그리기작업
}
