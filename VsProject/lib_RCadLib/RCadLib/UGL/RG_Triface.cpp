#include "stdafx.h"
//#include "RG_Triface.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////
//  RgTriface Class
//

RgTriface::RgTriface(RgPointArray& ptArray)
{
	makeTriangle(ptArray);
}

RgTriface::RgTriface(int i_pt, RgPoint p_pt[])
{
	RgPointArray apt;
	for(int in=0; in<i_pt; in++)
	{
		apt.Append(p_pt[in]);
	}

	makeTriangle(apt);
}


RgTriface::~RgTriface()
{
	clear();
}

void RgTriface::initPtArray(RgPointArray& arrpt)
{
	int dir=0;
	int iMax = arrpt.Length();

	for(int in=2; in<iMax; in++){
		dir += rg_hand(arrpt[in-2], arrpt[in-1],arrpt[in]);
		}

	if (dir > 0){ //--- 시계 방향이면
		RgPoint ptmp;
		for(int i=0; i<iMax/2; i++){
			ptmp = arrpt[i];
			arrpt[i] = arrpt[iMax-i-1];
			arrpt[iMax-i-1] = ptmp;
			}
		}
}

void RgTriface::makeTriangle(RgPointArray& ptArray)
{
	RgPoint p1, p2, p3;
	RgPointArray arrpt = ptArray;
	rg_initptArray(arrpt);

	while(true){
		if (arrpt.Length()<4)
			break;
		p1 = arrpt[0];
		p2 = arrpt[1];
		p3 = arrpt[2];

		if (rg_coline(p1,p2,p3) || rg_hand(p1,p2,p3)==-1 && CheckTri(arrpt)){
			arrpt.RemoveAt(1);
			Add3Point(p1,p2,p3);
			}
		else {
			arrpt.RemoveAt(0);
			arrpt.Append(p1);
			}
		}
	Add3Point(arrpt[0], arrpt[1], arrpt[2]);
}

BOOL RgTriface::CheckTri(RgPointArray& arrpt)  
{
	RgPoint pn,pn2, p1,p2,p3,pt;

	if (arrpt.Length()<3)
		return false;
	p1 = arrpt[0];
	p2 = arrpt[1];
	p3 = arrpt[2];
	if (rg_eqPoint(p1,p2) || rg_eqPoint(p2,p3) || rg_eqPoint(p1,p3))
		return false;

	int iMax = arrpt.Length();
	for(int index=3; index<iMax; ){
		pn = arrpt[index];
		index++;

		if (rg_hand(p2,p1,pn)==1 && rg_hand(p3,p2,pn)==1 && rg_hand(p1,p3,pn)==1){
			return false;
			}
		else if(index<iMax){
			pn2 = arrpt[index];
			if (rg_LLinters(p1,p3,pn,pn2,1,pt)){
				if (rg_distance(pt,p1) >0.01 && rg_distance(pt,p2)>0.01 &&
					rg_distance(pt,pn) >0.01 && rg_distance(pt,pn2)>0.01 ){
					return false;
					}
				}
			}
       }

   return true;
}

void RgTriface::Add3Point(RgPoint& p1, RgPoint& p2, RgPoint& p3)
{
	if (p1==p2 || p1==p3 || p2==p3)
		return;

	TRI_OBJECT* pObj = new TRI_OBJECT;
		pObj->m_p1 = p1;
		pObj->m_p2 = p2;
		pObj->m_p3 = p3;
	AddTail(pObj);
}

TRI_OBJECT* RgTriface::GetFace(int index)
{
	POSITION pos = FindIndex(index);
	if (!pos)
		return NULL;
	return GetAt(pos);
}

//--- pt점이 포함되는 트라이를 찾는다.
TRI_OBJECT* RgTriface::GetFace(RgPoint& pt)
{
	POSITION pos = GetHeadPosition();
	while(pos)
	{
		TRI_OBJECT* pObj = GetNext(pos);
		int ihand1 = rg_hand(pObj->m_p1, pObj->m_p2, pt);
		int ihand2 = rg_hand(pObj->m_p2, pObj->m_p3, pt);
		int ihand3 = rg_hand(pObj->m_p3, pObj->m_p1, pt);

		if (ihand1==ihand2 && ihand2==ihand3)
			return pObj;
		else if (ihand1==0 && rg_perp(pt, pObj->m_p1, pObj->m_p2))
			return pObj;
		else if (ihand2==0 && rg_perp(pt, pObj->m_p2, pObj->m_p3))
			return pObj;
		else if (ihand3==0 && rg_perp(pt, pObj->m_p3, pObj->m_p1))
			return pObj;
	}
	return NULL;
}

//--- 영역안에 포함되는지
BOOL RgTriface::isAreaIn(RgPoint& pt)
{
	TRI_OBJECT* pObj = GetFace(pt);
	if (pObj)
		return true;
	return false;
}

//--- 영역안의 pt점에서 
BOOL RgTriface::SetPtHeight(RgPoint& pt)
{
	TRI_OBJECT* pObj = GetFace(pt);
	if (!pObj)
		return false;

	RgPoint pm, p1(pObj->m_p1), p2(pObj->m_p2), p3(pObj->m_p3);
	if (rg_eqPoint(p1,pt,0.01)) { pt.m_z=p1.m_z; return true; }
	if (rg_eqPoint(p2,pt,0.01)) { pt.m_z=p2.m_z; return true; }
	if (rg_eqPoint(p3,pt,0.01)) { pt.m_z=p3.m_z; return true; }

	rg_LLinters(p1,pt,p2,p3,0,pm);
	pm.m_z = __Abs(p2.m_z-p3.m_z)*(rg_distance(p2,pm)/rg_distance(p2,p3)) + __min(p2.m_z,p3.m_z);
	pt.m_z = __Abs(p1.m_z-pm.m_z)*(rg_distance(p1,pt)/rg_distance(p1,pm)) + __min(p1.m_z,pm.m_z);

	return true;
}

double RgTriface::GetArea()
{
	double sum=0;
	POSITION pos = GetHeadPosition();
	while(pos)
	{
		TRI_OBJECT* pObj = GetNext(pos);
		sum += rg_area(pObj->m_p1, pObj->m_p2, pObj->m_p3);
	}
	return sum;
}
