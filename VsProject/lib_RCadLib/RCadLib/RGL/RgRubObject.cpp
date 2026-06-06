#include "stdafx.h"
//#include "RgRubObject.h"

RgRubObject::RgRubObject(void)
{
	m_lineList.setGrowLength(1000);
	m_nLineCount =0;
	m_nColorIndex = 7;
	m_nBasePointIndex = 0;
}

RgRubObject::~RgRubObject(void)
{
	m_lineList.removeAll();
}


void RgRubObject::AddLine(const AcGePoint3d& ptStart, const AcGePoint3d& ptEnd)
{
	m_lineList.append(ptStart.x);
	m_lineList.append(ptStart.y);
	m_lineList.append(ptStart.z);

	m_lineList.append(ptEnd.x);
	m_lineList.append(ptEnd.y);
	m_lineList.append(ptEnd.z);

	m_nLineCount ++;	

	m_ext.addPoint(ptStart);
	m_ext.addPoint(ptEnd);
} 

void RgRubObject::AddPolyline(const AcGePoint3dArray& ptArr)
{
	if(ptArr.length()<=1) return;

	for(int i=1;i<ptArr.length();i++)
	{
		AddLine(ptArr[i-1],ptArr[i]);
	}	
}

void RgRubObject::AddPolygon(const AcGePoint3dArray& ptArr)
{
	if(ptArr.length()<=2) return;

	for(int i=1;i<ptArr.length();i++)
	{
		AddLine(ptArr[i-1],ptArr[i]);
	}

	AddLine(ptArr.last(),ptArr.first());
}

void RgRubObject::AddBox(const AcGePoint3d& bpt,double width,double height)
{
	AddLine(bpt,							    bpt+AcGeVector3d(width,0,0));
	AddLine(bpt+AcGeVector3d(width,0,0),	    bpt+AcGeVector3d(width,height,0));
	AddLine(bpt+AcGeVector3d(width,height,0), bpt+AcGeVector3d(0,height,0));
	AddLine(bpt+AcGeVector3d(0,height,0),	    bpt);
}

void RgRubObject::AddBox(const AcGePoint3d& ptMin,const AcGePoint3d& ptMax)
{
	AddLine(ptMin,						  AcGePoint3d(ptMax.x,ptMin.y,0));
	AddLine(AcGePoint3d(ptMax.x,ptMin.y,0), ptMax);
	AddLine(ptMax,						  AcGePoint3d(ptMin.x,ptMax.y,0));
	AddLine(AcGePoint3d(ptMin.x,ptMax.y,0), ptMin);	
}

void RgRubObject::AddBox(const AcDbExtents& ext)
{
	AddBox(ext.minPoint(),ext.maxPoint());	
}

void RgRubObject::AddBasePoint(const AcGePoint3d& bpt)
{
	m_basePtArr.append(bpt);
}

AcGePoint3d RgRubObject::NextBasePoint() 
{
	m_nBasePointIndex++;
	if(m_nBasePointIndex>=m_basePtArr.length())
	{
		m_nBasePointIndex=0;
	}

	return CurBasePoint();
}


AcGePoint3d	RgRubObject::CurBasePoint() 
{
	AcGePoint3d bpt;

	bpt = m_basePtArr[m_nBasePointIndex];

	return bpt;
}


bool RgRubObject::GetLine(int index, AcGePoint3d& startPt, AcGePoint3d& endPt)
{
	if(index>= m_nLineCount) return false;

	int spos = index*6;

	startPt[0]	= m_lineList[spos];
	startPt[1]	= m_lineList[spos+1];
	startPt[2]	= m_lineList[spos+2];

	endPt[0]	= m_lineList[spos+3];
	endPt[1]	= m_lineList[spos+4];
	endPt[2]	= m_lineList[spos+5];

	return true;
}


void RgRubObject::Draw(const AcGeMatrix3d& mat,int nColorIndex)
{
	for(int i=0;i<m_nLineCount;i++)
	{
		AcGePoint3d spt,ept;

		if(GetLine(i,spt,ept))
		{
			spt.transformBy(mat);
			ept.transformBy(mat);
			
			rg_line(spt,ept,nColorIndex<0 ? m_nColorIndex: nColorIndex);
		}		
	}
}
