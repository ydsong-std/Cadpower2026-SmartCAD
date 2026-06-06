#include "stdafx.h"

//----------------------------------------------------------------
// 두 Point를 교환한다.
//----------------------------------------------------------------
void rg_exPoint(AcGePoint3d& p1, AcGePoint3d& p2)
{
	AcGePoint3d pt;
	pt = p1;
	p1 = p2;
	p2 = pt;
}

//----------------------------------------------------------------
// 두 Point의 거리차이를 리턴한다.
//----------------------------------------------------------------
double	rg_distance(const AcGePoint3d& pt1, const AcGePoint3d& pt2)
{
	return acutDistance(asDblArray(pt1),asDblArray(pt2));
}

//----------------------------------------------------------------
// 두 angle의 각도를 리턴한다.
//----------------------------------------------------------------
double rg_Angle(double startAng, double endAng)
{
	double startAng_D = RTD(startAng);
	double endAng_D   = RTD(endAng);

	double angle;
	if (startAng_D > endAng_D)
		angle = DTR( 360 - (startAng_D-endAng_D) );
	else
		angle = DTR( endAng_D-startAng_D );
	return angle;
}

//----------------------------------------------------------------
// pt1을 기준으로 pt2의 각도를 리턴한다.
//----------------------------------------------------------------
double	rg_angle(const AcGePoint3d& pt1, const AcGePoint3d& pt2)
{
	return acutAngle(asDblArray(pt1), asDblArray(pt2));
}

//----------------------------------------------------------------
// pc를 중심점으로 하는 ps와 pe의 각도
//----------------------------------------------------------------
double  rg_angle(AcGePoint3d pc, AcGePoint3d ps, AcGePoint3d pe)
{
	return rg_Angle(rg_angle(pc,ps), rg_angle(pc,pe));
}

//----------------------------------------------------------------
// pt에서 angle과 dist만큼 떨어진 좌표를 리턴한다.
//----------------------------------------------------------------
AcGePoint3d	rg_polar(const AcGePoint3d& pt, double angle, double dist)
{
	AcGePoint3d rpt;
	acutPolar(asDblArray(pt),angle,dist,asDblArray(rpt));
	return rpt;
}

//----------------------------------------------------------------
//
//----------------------------------------------------------------
AcGePoint3d rg_additionPoint(const AcGePoint3d& p1, const AcGePoint3d& p2)
{
	return AcGePoint3d(p1.x+p2.x, p1.y+p2.y, p1.z+p2.z);
}

//----------------------------------------------------------------
//
//----------------------------------------------------------------
AcGePoint3d rg_subtractionPoint(const AcGePoint3d& p1, const AcGePoint3d& p2)
{
	return AcGePoint3d(p1.x-p2.x, p1.y-p2.y, p1.z-p2.z);
}

//----------------------------------------------------------------
// p1에서 p2까지 div만큼 등분점을 리턴한다.
//----------------------------------------------------------------
AcGePoint3d rg_dividePoint(const AcGePoint3d& p1, const AcGePoint3d& p2, int div)
{
	AcGePoint3d pt, pt1, pt2;
	pt1 = p1; pt2 = p2;

	if (div<0)
	{
		rg_exPoint(pt1,pt2);
		div *= -1;
	}

	pt = rg_polar(pt1, rg_angle(pt1,pt2), rg_distance(pt1,pt2)/(double)div);

	return pt;
}

//----------------------------------------------------------------
// line(p1, p2)을 offset만큼 평행 이동한 Line(ps1, ps2)으로 가져온다.
//----------------------------------------------------------------
void rg_lineOffset(AcGePoint3d p1, AcGePoint3d p2, double offset, AcGePoint3d& ps1, AcGePoint3d& ps2)
{
	double ang = rg_angle(p1,p2);
	ps1 = rg_polar(p1, ang+DTR(90), offset);
	ps2 = rg_polar(p2, ang+DTR(90), offset);
}

//----------------------------------------------------------------
//        length     length
//     +----------+----------+   ----> angle
//    ps1         pt         ps2
//----------------------------------------------------------------
void rg_point2Line(AcGePoint3d pt, double angle, double length, AcGePoint3d& ps1, AcGePoint3d& ps2)
{
	ps1 = rg_polar(pt, angle, -length);
	ps2 = rg_polar(pt, angle, +length);
}

//----------------------------------------------------------------
// line(p1, p2)을 rlen만큼 양쪽으로 stretch한 Line(p_1, p_2)으로 가져온다.
//----------------------------------------------------------------
void rg_lineStretch(AcGePoint3d p1, AcGePoint3d p2, double rlen, AcGePoint3d& p_1, AcGePoint3d& p_2)
{
	AcGePoint3d p11,p22;
	double ang = rg_angle(p1,p2);
	p11 = rg_polar(p1, ang, -rlen);
	p22 = rg_polar(p2, ang, +rlen);
	p_1 = p11;
	p_2 = p22;
}

//----------------------------------------------------------------
// sp, ep 라인 선상에서 pt가 어느쪽에 있는지 리턴한다. (left:-1, right:1, on line:0)
//----------------------------------------------------------------
int rg_hand(const AcGePoint3d& sp, const AcGePoint3d& ep, const AcGePoint3d& pt)
{
	double value;
	double tol=1.0e-4;

	value = (sp.y - ep.y)*(pt.x - sp.x) + (ep.x - sp.x)*(pt.y - sp.y);
	if( value > tol )
		return( -1 );		// LEFT_SIDE
	else if( value < tol )
		return( +1 );		// RIGHT_SIDE
	else
		return( 0 );		// On Line
}

//----------------------------------------------------------------
// p1, p2 라인과 post가 수직교차가 가능한지 검사한다.
//----------------------------------------------------------------
bool rg_perp(const AcGePoint3d& post, const AcGePoint3d& p1, const AcGePoint3d& p2)
{
    double angle;
    AcGePoint3d p11, p22;
	AcGePoint3d pt1, pt2, pt3;

	pt1.set(post.x, post.y, 0.0);
	pt2.set(p1.x, p1.y, 0.0);
	pt3.set(p2.x, p2.y, 0.0);

	if(pt1.isEqualTo(pt2) || pt1.isEqualTo(pt3))
       return TRUE;

	angle = rg_angle(pt2,pt3)+DTR(90);
	p11 = rg_polar(pt2, angle, 100);
	p22 = rg_polar(pt3, angle, 100);

	if (rg_hand(pt2,p11,post)==rg_hand(pt3,p22,post))
		return FALSE;
	return TRUE;
}

//----------------------------------------------------------------
// p1, p2 라인과 post가 수직교차한 점을 구한다.
//----------------------------------------------------------------
bool rg_perp(const AcGePoint3d& post, const AcGePoint3d& p1, const AcGePoint3d& p2, AcGePoint3d& pint)
{
	AcGePoint3d ptmp;
	ptmp = rg_polar(post, rg_angle(p1,p2)+DTR(90), 100);
	return rg_lLinters(p1,p2,post,ptmp,0,pint);
}

//----------------------------------------------------------------
// 점 pt가 arc(pc, ps, pe)와 수직교차점을 구한다.
//----------------------------------------------------------------
BOOL rg_aperp(AcGePoint3d pt, AcGePoint3d pc, AcGePoint3d ps, AcGePoint3d pe, AcGePoint3d& pint)
{
	pint = rg_polar(pc, rg_angle(pc,pt), rg_distance(pc,ps));
	if (rg_distance(pint,ps)<0.05 || rg_distance(pint,pe)<0.05)
		return true;
	
	double angc = rg_angle(pc,ps,pe);
	double angs = rg_angle(pc,ps,pt);
	return (angs<=angc);
}

//----------------------------------------------------------------
// 점 pt가 arc(pc, ps, pe)와 수직교차 가능한지 검사한다.
//----------------------------------------------------------------
BOOL rg_aperp(AcGePoint3d pt, AcGePoint3d pc, AcGePoint3d ps, AcGePoint3d pe)
{
	AcGePoint3d pint;

	return rg_aperp(pt, pc, ps, pe, pint);
}

//----------------------------------------------------------------
// 라인(p1, p2)과 라인(p3, p4)의 교차점을 구한다. (mod:0이면 연장교차점 고려)
//----------------------------------------------------------------
bool rg_lLinters(const AcGePoint3d& p1, const AcGePoint3d& p2, 
	 			 const AcGePoint3d& p3, const AcGePoint3d& p4, 
				 int mod, AcGePoint3d& pint)
{
	if (p1.isEqualTo(p3) || p1.isEqualTo(p4)){
		pint = p1;
		return TRUE;
	}
	else if(p2.isEqualTo(p3) || p2.isEqualTo(p4)){
		pint = p2;
		return TRUE;
	}

	if (rg_hand(p3,p4,p1)==0){
		pint = p1;
		if (mod==0) return true;
		return (rg_perp(p1,p3,p4) ? true : false);
	}
	
	if (rg_hand(p1,p2,p3)==0){
		pint = p3;
		if (mod==0) return true;
		return (rg_perp(p3,p1,p2) ? true: false);
	}

	if (rg_hand(p1,p2,p4)==0){
		pint = p4;
		if (mod==0) return true;
		return (rg_perp(p4,p1,p2) ? true : false);
	}

	if (rg_hand(p3,p4,p2)==0){
		pint = p2;
		if (mod==0) return true;
		return (rg_perp(p2,p3,p4) ? true : false);
	}

    /*----------------------------------------
         y=ax
         y=ex+b
     
         cy=e*cx+b  => b=cy-e*cx
     
     
         |  P4        p2 + 
         |  +          / 
         |    \      /   
         |      \  /     
         |       /\      
         |     /    \    
         |   /        + P3    +  
        P1 /                  | cy 
        -+------------------  + 
         |     cx         
         +------------+  
         |              
    *///---------------------------------------

	double Rmin=0.05;
	double a,e,b,x,y,cx,cy;

	a = tan(rg_angle(p1,p2));
	e = tan(rg_angle(p3,p4));
	pint.set(0, 0, 0);

    if(fabs(p3.y-p4.y)<Rmin){
       if(fabs(p1.y-p2.y)<Rmin){
           return false;
       }
       else if(fabs(p1.x-p2.x)<Rmin){
           x=0;
           y=p3.y-p1.y;
       }
       else{
           y=p3.y-p1.y;
           x=y/a;
       }
    }else if(fabs(p3.x-p4.x)<Rmin){
       if(fabs(p1.y-p2.y)<Rmin){
           y=0;
           x=p3.x-p1.x;
       }
       else if(fabs(p1.x-p2.x)<Rmin){
           return FALSE;
       }
       else{
           x=p3.x-p1.x;
           y=a*x;
       }
    }
    else{
      cx=p3.x-p1.x;
      cy=p3.y-p1.y;
      b = cy-e*cx;

      x = b/(a-e);
      y = a*x;
    }

	pint.set(p1.x+x, p1.y+y, 0);

    if (mod==0)
        return true;
	if (rg_perp(pint,p1,p2) && rg_perp(pint,p3,p4))
		return true;

	return false;
}

//----------------------------------------------------------------
// 직선과 원의 교차점
//
//   ps      . - .      pe    ps         pe      ps           pe
//     ----.-------.-----     -------X----        ---x-----x---
//         .   +   .              ret=1              ret=2
//          .  pc .
//             -
//----------------------------------------------------------------
int rg_lCinters(AcGePoint3d ps, AcGePoint3d pe, 
				AcGePoint3d pc, double rad, 
				AcGePoint3d& px1, AcGePoint3d& px2)
{
	AcGePoint3d pm;
	rg_perp(pc,ps,pe,pm);
	double ds = rg_distance(pc,pm);
	if (ds > rad)
		return 0;
	else if (fabs(ds-rad)<0.1)
	{
		px1=px2=pm;
		return -1;
	}

	double tl = sqrt(rad*rad - ds*ds);
	double ang = rg_angle(ps,pe);
	px1 = rg_polar(pm, ang, -tl);
	px2 = rg_polar(pm, ang, +tl);

	BOOL perp1 = rg_perp(px1,ps,pe);
	BOOL perp2 = rg_perp(px2,ps,pe);
	if (perp1 && perp2)
		return 2;
	else if (perp1)
		return 1;
	else if (perp2)
	{
		rg_exPoint(px1,px2);
		return 1;
	}
	return false;
}

//----------------------------------------------------------------
// 직선과 Arc의 교차점
//
//   ps      . - .      pe     ps         pe      ps           pe
//     ----.-------.-----      -------X----        ---x-----x---
//         .   +   .               ret=1              ret=2
//        pa1 pc pa2
//----------------------------------------------------------------
int rg_lAinters(AcGePoint3d ps, AcGePoint3d pe, 
				AcGePoint3d pc, AcGePoint3d pa1, AcGePoint3d pa2, 
				AcGePoint3d& px1, AcGePoint3d& px2)
{
	double rad = rg_distance(pc,pa1);
	int ret = rg_lCinters(ps, pe, pc, rad, px1, px2);
	if (ret==0)
		return 0;
	else if (ret==2)
	{
		BOOL bA1 = rg_aperp(px1,pc,pa1,pa2);
		BOOL bA2 = rg_aperp(px2,pc,pa1,pa2);
		if (!bA1 && !bA2) return 0;
		else if (bA1 && bA2) return 2;
		else if (bA1) return 1;
		else if (bA2)
		{
			rg_exPoint(px1,px2);
			return 1;
		}
	}

	if (!rg_aperp(px1,pc,pa1,pa2))
		return 0;
	return 1;
}

//----------------------------------------------------------------
// 한점(post)이 직선(pl1, p2) 선상에 있는지 검사한다.
//----------------------------------------------------------------
BOOL rg_isOnLine(AcGePoint3d post, AcGePoint3d pL1, AcGePoint3d pL2)
{
	double delta = rg_distance(pL1,pL2) - (rg_distance(post,pL1) + rg_distance(post,pL2)); 
	if (fabs(delta) > 0.1)
		return false;
	return true;
}

//----------------------------------------------------------------
// 한점(post)이 연속선(ptr)에 있는지 검사한다.
//----------------------------------------------------------------
BOOL rg_isOnLine(AcGePoint3d post, AcGePoint3dArray ptr)
{
	for(int i=0; i<ptr.length()-1; i++)
	{
		if(rg_isOnLine(post, ptr[i], ptr[i+1]))
			return true;
	}

	return false;
}

//----------------------------------------------------------------
// 한점(post)이 직선(pl1, p2)과 평행한지 검사한다.
//----------------------------------------------------------------
BOOL rg_coline(AcGePoint3d post, AcGePoint3d p1, AcGePoint3d p2)
{
	if (!rg_isOnLine(p1, p2, post) && !rg_isOnLine(p2, p1, post) && !rg_isOnLine(post, p1, p2))
		return false;

	if (p1.z != p2.z || p2.z != post.z)
		return false;
	if (p1.isEqualTo(p2) || (p2.isEqualTo(post) || p1.isEqualTo(post)))
		return true;

	double rdx2 = fabs(p2.x - p1.x);
	double rdy2 = fabs(p2.y - p1.y);
	double rdx3 = fabs(post.x - p1.x);
	double rdy3 = fabs(post.y - p1.y);

	double delta2,delta3;
	delta2 = (rdx2<=0.00001 || rdy2<=0.00001) ? 0 : (rdy2 / rdx2);
	delta3 = (rdx3<=0.00001 || rdy3<=0.00001) ? 0 : (rdy3 / rdx3);

	if (delta2==0 && delta3==0){
		if ( (rdx2==rdx3) || (rdy2==rdy3) )
			return true;
		else if (rdx2<=0.00001 && rdx3<=0.00001 || rdy2<=0.00001 && rdy3<=0.00001)
			return true;
		return false;
		}
	else if ( fabs(fabs(delta2)-fabs(delta3)) < 0.00001 )
		return true;
	return false;
}

//----------------------------------------------------------------
// 두 라인(p1,p2)(p3,p4)이 교차하는지 검사한다.
//----------------------------------------------------------------
BOOL rg_isLLinters(AcGePoint3d& p1, AcGePoint3d& p2, AcGePoint3d& p3, AcGePoint3d& p4)
{
	//--- 평행이면
	if (rg_coline(p3,p1,p2) && rg_perp(p3,p1,p2) ||
		rg_coline(p4,p1,p2) && rg_perp(p4,p1,p2) ||
		rg_coline(p1,p3,p4) && rg_perp(p1,p3,p4) ||
		rg_coline(p2,p3,p4) && rg_perp(p2,p3,p4) )
			return true;

	int hand1 = rg_hand(p3,p4,p1);
	int hand2 = rg_hand(p3,p4,p2);
	int hand3 = rg_hand(p1,p2,p3);
	int hand4 = rg_hand(p1,p2,p4);

	if (hand1!=hand2 && hand3!=hand4)
		return true;
	return false;
}

//----------------------------------------------------------------
// 반시계방향 p1->p3에서 bulge를 이용한 중간점을 구한다.
//----------------------------------------------------------------
AcGePoint3d rg_bulgePoint(AcGePoint3d p1, AcGePoint3d p3, double bulge)
{
	AcGePoint3d pmid;
    double  D, h, angle;

	D = rg_distance(p1,p3);
	h = fabs(bulge*D/2.0);
	angle = rg_angle(p1,p3);

	pmid = rg_polar(p1,angle, rg_distance(p1,p3)/2.0);
	if (bulge>0)
       return rg_polar(pmid, angle-DTR(90),h);
    else
       return rg_polar(pmid, angle+DTR(90),h);
}

//----------------------------------------------------------------
// 시작점, 끝점, 중앙점을 이용하여 bulge값을 계산하여 리턴한다.
//----------------------------------------------------------------
double rg_getBulge(AcGePoint3d ps, AcGePoint3d pe, AcGePoint3d pcen)
{	
	double D,h,bulge, rad;
	AcGePoint3d pm, p2;

	D = rg_distance(ps, pe);
	rad = rg_distance(pcen,ps);

	pm = rg_polar(ps, rg_angle(ps,pe), D/2.0);
	int idir=-1;
	if (rg_hand(pe,ps,pcen)==1) idir=+1;
	p2 = rg_polar(pcen, rg_angle(pcen,pm), idir*rad);

	h = rg_distance(p2,pm);
	bulge = 2*h/D;
	return bulge;
}

//----------------------------------------------------------------
// 시작점, 끝점, Bulge값을 이용하여 Arc의 중심점을 계산하여 리턴한다.
//----------------------------------------------------------------
void rg_getbulgeArcCenter(AcGePoint3d p1, AcGePoint3d p3, double bulge, AcGePoint3d& pcen)
{
	AcGePoint3d pb = rg_bulgePoint(p1, p3, bulge);
	rg_getArcCenter(p1, pb, p3, pcen);
}


//----------------------------------------------------------------
// 원호(aPt1, aPt2, aPt3)의 중심점을 구한다.
//----------------------------------------------------------------
bool rg_getArcCenter(const AcGePoint3d& aPt1, const AcGePoint3d& aPt3, const AcGePoint3d& aPt2, AcGePoint3d& pcen)
{
    double  V1x,V1y,V2x,V2y;
    double  T1x,T1y,T2x,T2y;
    double  Mx,My;
    double  rT;
    double  decision;
    AcGePoint3d   tempP;
    AcGePoint3d   pt1,pt2;
	BOOL     F12,F13,F23;
	double gvMathTol = 0.1;

	if ((aPt3.x - aPt1.x)*(aPt2.y-aPt1.y)-(aPt2.x-aPt1.x)*(aPt3.y-aPt1.y)<0.0)
    {
        pt1 = aPt2;
        pt2 = aPt1;
    }
	else
	{
		pt1=aPt1;
		pt2=aPt2;
	}

    F12 = (pt1==pt2);
    F13 = (pt1==aPt3);
    F23 = (pt2==aPt3);
    
    if (F12 && F23)
        return false;
    if (F12){
		pcen.set((pt1.x + aPt3.x)/2., (pt1.y + aPt3.y)/2., 0);
        return true;
	}
    if (F13 || F23){
		pcen.set((pt1.x + pt2.x)/2., (pt1.y + pt2.y)/2., 0);
		return  true;
	}

    Mx = (aPt3.x - pt2.x) / 2.0;
    My = (aPt3.y - pt2.y) / 2.0;

    V1x = pt1.y - pt2.y;
    V1y = pt2.x - pt1.x;
    T1x =  V1y;
    T1y = -V1x;

    V2x = pt1.y- aPt3.y;
    V2y = aPt3.x - pt1.x;
    T2x =  V2y;
    T2y = -V2x;

    decision = V1x * T2x + V1y * T2y;

    if(fabs(decision) < 1.0e-7)
    {
        return false; 
    }

    rT = (Mx * T2x + My * T2y) / decision;
	pcen.x = (pt1.x + pt2.x) / 2.0 + rT * V1x;
    pcen.y = (pt1.y + pt2.y) / 2.0 + rT * V1y;

	return true;
}

//----------------------------------------------------------------
// 임의의 점(pt)이 특정 영역안에 포함되는지를 리턴한다.
//----------------------------------------------------------------
bool rg_isInner(const AcGePoint3dArray ptArr, const AcGePoint3d bpt)
{
	bool ret = false;
	int i, j, len;
	
	len = ptArr.length();
	for(i = 0, j = len-1;i < len;j = i++) {
		if((((ptArr[i].y <= bpt.y) && (bpt.y < ptArr[j].y)) || ((ptArr[j].y <= bpt.y) && (bpt.y < ptArr[i].y))) && 
			(bpt.x < (ptArr[j].x - ptArr[i].x) * (bpt.y - ptArr[i].y) / (ptArr[j].y - ptArr[i].y) + ptArr[i].x))
		   ret = !ret;
	}

	return ret;
}

//----------------------------------------------------------------
// 중앙점 pt와 gapDist를 이용하여 사각 영역의 좌하단 좌표, 우상단 좌표를 가져온다.
//----------------------------------------------------------------
void rg_rectPoint(AcGePoint3d pt, double gapDist, AcGePoint3d& pmin, AcGePoint3d& pmax)
{
	pmin.set(pt.x - gapDist, pt.y - gapDist, 0);
	pmax.set(pt.x + gapDist, pt.y + gapDist, 0);
}

//----------------------------------------------------------------
// 두점 p1, p2를 Normal한 Rect Point(p1:좌하단, p2:우상단)으로 바꾼다.
//----------------------------------------------------------------
void rg_normalRectPoint(AcGePoint3d& p1, AcGePoint3d& p2)
{
	AcGePoint3d p11(p1), p22(p2);

	p1.set(__min(p11.x, p22.x), __min(p11.y, p22.y), 0);
	p2.set(__max(p11.x, p22.x), __max(p11.y, p22.y), 0);
}

//----------------------------------------------------------------
// 두점 sp, ep를 사각형의 Polyline로 변환하여 리턴한다.
//----------------------------------------------------------------
bool rg_twoPointToBox(AcGePoint3d sp, AcGePoint3d ep, AcGePoint3dArray& apt)
{
	AcGePoint3d p1,p2,p3,p4;
	AcGePoint3dArray rapt;

	if(sp.isEqualTo(ep))
		return false;

	rapt.append(sp);
	rapt.append(ep);

	rg_getMinMax(rapt,p1,p3);

	rapt.removeAll();

	p2.set(p3.x,p1.y,0.0);
	p4.set(p1.x,p3.y,0.0);

	apt.removeAll();
	
	apt.append(p1);
	apt.append(p2);
	apt.append(p3);
	apt.append(p4);

	return true;
}

//----------------------------------------------------------------
// 세점 sp, ep, dp를 사각형의 Polyline로 변환하여 리턴한다.
//----------------------------------------------------------------
bool rg_threePointToBox(AcGePoint3d sp, AcGePoint3d ep, AcGePoint3d dp, AcGePoint3dArray& apt)
{
	AcGePoint3d p1,p2,p3,p4;
	AcGePoint3dArray rapt;

	if(sp.isEqualTo(ep) || sp.isEqualTo(dp) || ep.isEqualTo(dp))
		return false;

	p1 = sp;
	p2 = ep;
	p3 = dp;
	p4 = rg_polar(p1, rg_angle(ep, dp), rg_distance(ep, dp));

	apt.removeAll();
	
	apt.append(p1);
	apt.append(p2);
	apt.append(p3);
	apt.append(p4);

	return true;
}

//----------------------------------------------------------------
// adt에서 Min, Max 값을 가져온다.
//----------------------------------------------------------------
void rg_getMinMax(RgDoubleArray adt, double& min, double& max)
{
	min = 1.0e10;
	max= -1.0e10;
	for (int i=0; i<adt.Length(); i++)
	{
		min = __min(min, adt[i]);
		max = __max(max, adt[i]);
	}
}

//----------------------------------------------------------------
// apt에서 Min, Max 값을 가져온다.
//----------------------------------------------------------------
void rg_getMinMax(AcGePoint3dArray apt, AcGePoint3d& min, AcGePoint3d& max)
{
	min.x = min.y = min.z = 1.0e10;
	max.x = max.y = max.z = -1.0e10;
	for(int i=0; i<apt.length(); i++)
	{
		if(apt[i].x < min.x)	min.x = apt[i].x;
		if(apt[i].y < min.y)	min.y = apt[i].y;
		if(apt[i].z < min.z)	min.z = apt[i].z;

		if(apt[i].x > max.x)	max.x = apt[i].x;
		if(apt[i].y > max.y)	max.y = apt[i].y;
		if(apt[i].z > max.z)	max.z = apt[i].z;
	}
}

//----------------------------------------------------------------
// ptArr의 연속된 같은 점을 삭제하여 apt로 리턴한다.
//----------------------------------------------------------------
void rg_setNormalPtArray(AcGePoint3dArray& ptArr, AcGePoint3dArray& apt)
{
	AcGePoint3dArray ptar = ptArr;
	int ipts = ptar.length();

	apt.removeAll();
	if (ipts)
		apt.append( ptar[0] );
	for(int in=1; in<ipts; in++){
		if (!ptar[in].isEqualTo(ptar[in-1]))
			apt.append( ptar[in] );
	}
}

//----------------------------------------------------------------
// ptArr의 모든 같은 점을 삭제하여 apt로 리턴한다.
//----------------------------------------------------------------
void rg_setSinglePtArray(AcGePoint3dArray& ptArr, AcGePoint3dArray& apt)
{
	AcGePoint3dArray ptar = ptArr;
	int ipts = ptar.length();

	apt.removeAll();
	if (ipts)
		apt.append( ptar[0] );
	for(int in=1; in<ipts; in++)
	{
		BOOL bOk=false;
		for (int is=0; is<apt.length(); is++)
		{
			if (apt[is].isEqualTo(ptar[in]))
				bOk=true;
		}
		if (!bOk)
			apt.append( ptar[in] );
	}
}

//----------------------------------------------------------------
// ptArr의 모든 같은 점을 roff 만큼 평행이동한다.
//----------------------------------------------------------------
void rg_ptArrayOffset(AcGePoint3dArray& ptArr, double roff, AcGePoint3dArray& apt)
{
	if (ptArr.length()<2)
		return;

	AcGePoint3dArray ptr;
	rg_setNormalPtArray(ptArr, ptr);
	apt.removeAll();

	AcGePoint3d p1,p2,p1_,p2_,pint;
	for (int in=1; in<ptr.length(); in++){
		rg_lineOffset(ptr[in-1], ptr[in], roff, p1,p2);
		if (in>1){
			rg_lLinters(p1,p2,p1_,p2_,0,pint);
			p1 = pint;
		}

		apt.append(p1);
		p1_=p1;
		p2_=p2;
	}
	
	if (ptr[0]==ptr[ptr.length()-1]){  //--- Closed
		rg_lineOffset(ptr[0], ptr[1], roff, p1_,p2_);
		rg_lLinters(p1,p2,p1_,p2_,0,pint);
		apt.append(pint);
		apt[0] = pint;
	}
	else
		apt.append(p2);

	if (ptr.length() && ptr[0].isEqualTo(ptr[ptr.length()-1]) && apt.length())
	{
		apt[0] = apt[apt.length()-1];
	}
}

//----------------------------------------------------------------
// p0를 기준으로 apt를 정렬한다.
//----------------------------------------------------------------
void rg_sortPtArray(AcGePoint3dArray& apt, AcGePoint3d p0)
{
	int lastChangeNode = apt.length()-1;

	while(lastChangeNode)
	{
		int k = lastChangeNode;
		lastChangeNode = 0;
		for(int i=0; i<k; i++)
		{
			if (rg_distance(p0, apt[i]) > rg_distance(p0, apt[i+1]))
			{
				apt.swap(i, i+1);
				lastChangeNode = i+1;/* latest change */
			}
		}
	}
}

//----------------------------------------------------------------
// 연속점 apt에 pt와 가장 가까운 라인의 index를 리턴한다.
//----------------------------------------------------------------
int rg_getIndexPointNearPline(AcGePoint3d pt, AcGePoint3dArray& apt)
{
	int index=-1;
	double rdist=-1;
	AcGePoint3d pint;

	for (int in=1; in<apt.length(); in++)
	{
		rg_perp(pt, apt[in-1], apt[in], pint);
		if (!rg_isOnLine(pint,apt[in-1],apt[in]))
			continue;
		double rlen = rg_distance(pt,pint);
		if (rdist<0 || rlen<rdist)
		{
			rdist = rlen;
			index = in-1;
		}
	}
	return index;
}

//----------------------------------------------------------------
// 연속점 arrpt가 반시계방향인지 검사한다.
//----------------------------------------------------------------
bool rg_getPtArrayDir(AcGePoint3dArray& arrpt)
{
	int dir=0;
	int CNT = arrpt.length();
	if (CNT<=2)
		return true;
	else if (CNT>2 && arrpt[0].isEqualTo(arrpt[CNT-1]))
		CNT--;

	float Area=0.0f;
	for (int i=1; i<=CNT; i++)
	{
		 Area+= (float)(arrpt[i%CNT].x * arrpt[i-1].y - arrpt[i-1].x * arrpt[i%CNT].y) * 0.5f;
	}
	if (Area > 0.0f)
		return false;
	return true;
}

//----------------------------------------------------------------
// 반지름(rad), 시작각(sang), 끝각(eang)를 이용하여 원호 정보의 길이를 구한다.
//----------------------------------------------------------------
double rg_getArcLength(double rad, double sang, double eang)
{
	if (sang==eang)	// Circle
		return 2*M_PI*rad;
	return 2*M_PI*rad*(rg_Angle(sang,eang)/DTR(360));
}

//----------------------------------------------------------------
// 중심점(pcen), 시작점(ps), 끝점(pe)을 이용하여 원호 정보의 길이를 구한다.
//----------------------------------------------------------------
double rg_getArcLength(AcGePoint3d& pcen, AcGePoint3d& ps, AcGePoint3d& pe)
{
	return rg_getArcLength(rg_distance(pcen,ps), rg_angle(pcen,ps), rg_angle(pcen,pe));
}

//----------------------------------------------------------------
// 시작점(ps), 끝점(pe), Bulge를 이용하여 원호 정보의 길이를 구한다.
//----------------------------------------------------------------
double rg_getArcLength(AcGePoint3d ps, AcGePoint3d pe, double bulge)
{
	AcGePoint3d pb, pcen;
	pb = rg_bulgePoint(ps, pe, bulge);
	rg_getArcCenter(ps, pb, pe, pcen);

	if (rg_hand(ps,pe,pb)==-1)
		rg_exPoint(ps,pe);
	return rg_getArcLength(pcen,ps,pe);
}

//----------------------------------------------------------------
// polyline apt의 총 길이를 계산하여 리턴한다.
//----------------------------------------------------------------
double rg_getLength(AcGePoint3dArray& apt, RgDoubleArray* pBulgrArray)
{
	AcGePoint3d pcen;
	double bulge, Length=0;
	for (int in=1; in<apt.length(); in++)
	{
		if (pBulgrArray && pBulgrArray->IsValid(in-1))
		{
			bulge = pBulgrArray->At(in-1);
			Length += rg_getArcLength(apt[in-1], apt[in], bulge);
		}
		else
		{
			Length += rg_distance(apt[in-1], apt[in]);
		}
	}
	return Length;
}

//----------------------------------------------------------------
// polyline 면적을 계산한다.
//----------------------------------------------------------------
double rg_getArea(AcGePoint3dArray& apt, BOOL bInit)
{
	if (bInit)	rg_initptArray(apt);

	AcDbPolyline PLine;
	
	for (int i=0; i<apt.length(); i++)
	{
		PLine.addVertexAt(i, AcGePoint2d(apt[i].x, apt[i].y), 0);
	}

	double dArea=0;
	if(Acad::eOk != PLine.getArea(dArea))
		return 0;
	
	return fabs(dArea);

	//double area, asum=0;
	//for (int in=1; in<apt.length(); in++){
	//	area = (apt[in-1].y + apt[in].y) * (apt[in-1].x - apt[in].x) * 0.5;
	//	asum += area;
	//}
	//return asum;
}

//----------------------------------------------------------------
// polyline을 반시계방향의 닫혀진 polyline으로 초기화한다.
//----------------------------------------------------------------
void rg_initptArray(AcGePoint3dArray& apt, BOOL bClose)
{
	if (rg_getPtArrayDir(apt)==false) //--- 시계 방향이면
		rg_reversPtArray(apt);

	//--- 마지막 포인트 추가
	if (bClose && apt.length()>2 && apt[0]!=apt[apt.length()-1])
		apt.append(apt[0]);
}

//----------------------------------------------------------------
// polyline의 좌표의 순서를 반대로 바꾼다.
//----------------------------------------------------------------
void rg_reversPtArray(AcGePoint3dArray& apt)
{
	AcGePoint3d ptmp;
	int iMax = apt.length();

	for(int i=0; i<iMax/2; i++){
		ptmp = apt[i];
		apt[i] = apt[iMax-i-1];
		apt[iMax-i-1] = ptmp;
	}
}

//----------------------------------------------------------------
// ext의 box좌표를 가져온다.
//----------------------------------------------------------------
void rg_getExtPoints(AcDbExtents ext,AcGePoint3dArray& points)
{
	AcGePoint3d ptMin,ptMax;

	ptMin = ext.minPoint();
	ptMax = ext.maxPoint();

	points.append(ptMin);
	points.append(ptMin + AcGeVector3d(ptMax.x-ptMin.x,0,0));
	points.append(ptMin + AcGeVector3d(ptMax.x-ptMin.x,ptMax.y-ptMin.y,0));
	points.append(ptMin + AcGeVector3d(0,ptMax.y-ptMin.y,0));
}