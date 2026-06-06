// CpGeMath.h: interface for the CpGeMath class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CpGeMath1_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_)
#define AFX_CpGeMath1_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define PI 3.14159265358979323846
#define CLOCK(ax, ay, bx, by, px, py) (((px)-(ax))*((ay)-(by))-((py)-(ay))*((ax)-(bx)))
#define SWAP(a,b) ((a)^=(b)^=(a)^=(b))	//정수만 가능하다
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define RAD_TO_DEG(x) (((x) * 180.0) / PI)
#define DEG_TO_RAD(x) (PI * ((x) / 180.0))

#define TOLERANCE 0.00001  // 십만분의 1의 허용오차 적용


class CpGeMath
{
public:
	void CalcPolarPt(double Px, double Py, double radianSeta,
					   double dist, double& oQx, double& oQy);
	void RotatePt(double& x, double& y, double radianSeta);
	CpGeMath();
	virtual ~CpGeMath();

};

#endif // !defined(AFX_CpGeMath_H__5115BDB8_F0A4_4A42_9C6A_235572219D64__INCLUDED_)
