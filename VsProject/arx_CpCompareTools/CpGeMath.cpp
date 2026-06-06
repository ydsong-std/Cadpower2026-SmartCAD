// pGeMath.cpp: implementation of the CpGeMath class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpGeMath.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpGeMath::CpGeMath()
{

}

CpGeMath::~CpGeMath()
{

}

/////////////////////////////////////////////////////////////////////////////////
// [MANIA STAGE START]

//같은 형의 두 데이타를 오름차순으로 정리한다.
void CpGeMath::_lowhigh(int &data1, int &data2)
{
	int tmp;

	if (data1 > data2) {
		tmp = data1;
		data1 = data2;
		data2 = tmp;
	}
}

void CpGeMath::_lowhigh(long &data1, long &data2)
{
	long tmp;

	if (data1 > data2) {
		tmp = data1;
		data1 = data2;
		data2 = tmp;
	}
}

void CpGeMath::_lowhigh(double &data1, double &data2)
{
	double tmp;

	if (data1 > data2) {
		tmp = data1;
		data1 = data2;
		data2 = tmp;
	}
}

// [MANIA STAGE END]
/////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////
// [MANIA STAGE START]

	// To do ....

// [MANIA STAGE END]
/////////////////////////////////////////////////////////////////////////////////
