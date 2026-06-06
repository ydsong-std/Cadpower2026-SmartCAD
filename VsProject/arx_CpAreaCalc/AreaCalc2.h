#pragma once

//#include "EntMaker.h"

//////////////////////////////////////////////////////////////////////////
// modeless 대화상자에서 "-boundary" 명령 사용을 위해..

#define STRING_CAD_INPUT	_T("(CAD 구적치)")

//////////////////////////////////////////////////////////////////////////
// 면적표 그리기 클래스...

class AreaCalc2
{
public:
	AreaCalc2(void);
	~AreaCalc2(void);

	void Draw();
	void Init();
	// 점지정에 따라...???

	BOOL DrawProcess();

	void Polar(AcGePoint3dArray& rArray, double angle, double dist);
	BOOL GridPoint(int nToRight, int nToBottom, AcGePoint3d& pt);
	AcGePoint3d GridPoint(int nToRight, int nToBottom);

private:
	//  사용자 지정값..
	AcGePoint3d		m_bpt;
	double	m_dWidth;
	double	m_dScaleFac;	// 축척비율, (LTscale)

	//  ini 저장값.. ( 축척 반영전...)
	CString m_strColFac;		// ||| 파이프 구분 컬럼 비율..
	double m_dColMargin2;		// 산식 컬럼 여백
	double m_dColMargin3;
	double m_dColMargin4;		// CAD 구적치 컬럼 여백..
	// 계산값..

	//	간격..
	AcGeDoubleArray m_arrGapX;	// 가로 간격...
	double m_dGapY;

	EntMaker m_Line, m_Poly, m_Text;
};

