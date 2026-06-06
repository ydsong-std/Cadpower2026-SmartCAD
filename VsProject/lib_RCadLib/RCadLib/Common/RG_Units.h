#ifndef __RG_UNITS_H__
#define __RG_UNITS_H__

#define CODE_KS   0
#define CODE_ACI  1
#define CODE_BS   2

#define UT_DECIMAL  0	// Decimal			16.4492
#define UT_ENGLISH	1	// English			1' - 4.4492"
#define UT_ARCHI    2	// Architectural	1' - 4  7/16"
#define UT_FRACT    3	// Fractional		16 7/16

///////////////////////////////////////////////////////////////
////
class UNITS
{
public:
	UNITS()  { set(0,0,0); };
	UNITS(int code, int unit, int disp) { set(code, unit, disp); }
	~UNITS() {};

	int iCode;			// 0=Ks, 1=ACI, 2=BS
	int	iUnitMode;		// 0=Metric, 1=English
	int	iDispMode;		// 치수표현 모드

	void set(int code, int unit, int disp)
	{
		iCode=code; iUnitMode=unit; iDispMode=disp;
	}

	void set(UNITS& units)
	{
		iCode = units.iCode;
		iUnitMode = units.iUnitMode;
		iDispMode = units.iDispMode;
	}

	void operator = (UNITS& units)
	{
		set(units);
	}

	BOOL operator == (UNITS& units)
	{
		int ret = 1;
		ret *= (iCode == units.iCode);
		ret *= (iUnitMode == units.iUnitMode);
		ret *= (iDispMode == units.iDispMode);
		return ret;
	}

	BOOL operator != (UNITS& unit)
	{
		return !(*this == unit);
	}

	void write(CArchive& ar)
	{
		ar << iCode;
		ar << iUnitMode;
		ar << iDispMode;
	}

	void read(CArchive& ar)
	{
		ar >> iCode;
		ar >> iUnitMode;
		ar >> iDispMode;
	}
};

#endif

