// CpGeoMath.cpp: implementation of the CpGeoMath class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "stdarx.h"
#include "resource.h"
#include "CpDbObject.h"
#include "CpGeRect.h"
#include "CpGeoMath.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpGeoMath::CpGeoMath()
{

}

CpGeoMath::~CpGeoMath()
{

}

bool CpGeoMath::IsSamePoint()
{
	return true;
}

bool CpGeoMath::IsSameAngle()
{
	return true;
}

bool CpGeoMath::IsParallel()
{
	return true;
}

int CpGeoMath::DrawDonut(CString Msg, AcGePoint3d pt)
{
	return 1;
}

int CpGeoMath::GetBoundary(const CpDbObject *pEnt, CpGeRect *pRect)
{
	return 1;
}

int CpGeoMath::GetOriginPoint(AcGePoint3d *pt)
{
	return 1;
}
