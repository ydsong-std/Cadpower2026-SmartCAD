// CpGeMath.cpp: implementation of the CpGeMath class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "resource.h"	//-- by iknow... 2006.5.12 --//
#include "CpGeMath.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#include "math.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpGeMath::CpGeMath()
{
}

CpGeMath::~CpGeMath()
{

}
void CpGeMath::CalcPolarPt(double Px, double Py, double radianSeta,
								   double dist, double& oQx, double& oQy)
{
	oQx = Px + dist * cos(radianSeta);
	oQy = Py + dist * sin(radianSeta);
}
void CpGeMath::RotatePt(double& x, double& y, double radianSeta)
{
	double Px = x, Py = y;
	x = cos(radianSeta) * Px - sin(radianSeta) * Py;
	y = sin(radianSeta) * Px + cos(radianSeta) * Py;
}
