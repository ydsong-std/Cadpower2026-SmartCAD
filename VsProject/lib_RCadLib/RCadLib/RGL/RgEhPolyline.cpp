#include "stdafx.h"
//#include "RgEhPolyline.h"

RgEhPolyline::RgEhPolyline(void)
:RgEhObject()
{
}

RgEhPolyline::~RgEhPolyline(void)
{
}

void RgEhPolyline::GetPolyline(AcGePoint3dArray& ptArr)
{
	ptArr.append(m_ptArr);
}


void RgEhPolyline::Draw(const AcGePoint3d& pt)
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

	//추가적인 그리기작업
}
