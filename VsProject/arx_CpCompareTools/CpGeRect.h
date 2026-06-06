// CpGeRect.h: interface for the CpGeRect class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CpGeRect_H__AE68CBCE_C486_49BE_A73C_D86A31400B85__INCLUDED_)
#define AFX_CpGeRect_H__AE68CBCE_C486_49BE_A73C_D86A31400B85__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpGeRect  
{
public:
	CpGeRect();
	CpGeRect(double left, double top, double right, double bottom);
	CpGeRect(const AcGePoint3d &BottomLeft, const AcGePoint3d &TopRight);
	CpGeRect(const CpGeRect &rect);
	virtual ~CpGeRect();

public:
	static CpGeRect NullRect;

	bool MakeCenSquare(double width, double height);
	bool MakeTrueRect(double length, double tolerance);
	double CalcArea() { return (m_dTop - m_dBottom) * (m_dRight - m_dLeft); }
	CpGeRect Clon(double x, double y);
	CpGeRect Union(const CpGeRect &rect);
	CpGeRect Substract(const CpGeRect &rect);
	bool IsPntInRect(const AcGePoint3d &pnt);
	AcGePoint3d GetRB();
	AcGePoint3d GetRT();
	AcGePoint3d GetLB();
	AcGePoint3d GetLT();
	double width() { return __max(m_dRight - m_dLeft, 0.0); }
	double height() { return __max(m_dTop - m_dBottom, 0.0); }
	bool IsValidRect();
	void MakeNullRect();
	bool IsEqualTo(const CpGeRect &rect, double tolerance);
	bool operator== (const CpGeRect &rect);
	CpGeRect& operator= (const CpGeRect &rect);
/////////////////////////////////////////////////////////////////////////////////
// [MANIA STAGE START]
	CpGeRect& operator += (const CpGeRect& r);
	void Get(AcGePoint3d &lb, AcGePoint3d &rt);
	bool Offset(double offset, double widthfactor = 1.0);
	bool Set(const AcGePoint3d &lb, const AcGePoint3d &rt);
// [MANIA STAGE END]
/////////////////////////////////////////////////////////////////////////////////

private:
	double m_dTop;
	double m_dBottom;
	double m_dLeft;
	double m_dRight;

};

#endif // !defined(AFX_CpGeRect_H__AE68CBCE_C486_49BE_A73C_D86A31400B85__INCLUDED_)
