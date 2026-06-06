// pGeMath.h: interface for the CpGeMath class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PGEMATH_H__72DA0EAC_A275_48F0_ADF7_6F8ECB88AC40__INCLUDED_)
#define AFX_PGEMATH_H__72DA0EAC_A275_48F0_ADF7_6F8ECB88AC40__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpGeMath  
{
public:
	CpGeMath();
	virtual ~CpGeMath();
public:
/////////////////////////////////////////////////////////////////////////////////
// [MANIA STAGE START]
	void _lowhigh(int &data1, int &data2);
	void _lowhigh(long &data1, long &data2);
	void _lowhigh(double &data1, double &data2);
// [MANIA STAGE END]
/////////////////////////////////////////////////////////////////////////////////

public:
/////////////////////////////////////////////////////////////////////////////////
// [LADO STAGE START]

// [LADO STAGE END]
/////////////////////////////////////////////////////////////////////////////////


};

#endif // !defined(AFX_PGEMATH_H__72DA0EAC_A275_48F0_ADF7_6F8ECB88AC40__INCLUDED_)
