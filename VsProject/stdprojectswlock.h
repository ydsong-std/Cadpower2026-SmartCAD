#pragma once

// 공용 및, 당!!! 프로젝트 sw lock을 위한 헤더


#define STRING_PROPSHT_CAPTION	_T("권한코드 발급 마법사")
#define STRING_HEADER_BOLD		_T("정품 사용자는 권한 코드를 발급 받으실수 있습니다.")
#define STRING_HEADER_SUB		_T("정품 사용자 인증 시스템")
#define STRING_DISPLAY_NORMAL	_T("정품 사용자는 권한 코드를 발급 받으시기 바랍니다. (설치후 %d일째)")
#define STRING_DISPLAY_LAST		_T("정품 사용자는 권한 코드를 발급 받으시기 바랍니다. (최종 사용일)")
#define	STRING_DISPLAY_ERROR	_T("설치 에러입니다. 설치된 날짜가 현재 날짜보다 늦습니다.")
#define STRING_DISPLAY_EXPIRE	_T("사용 유예 기간이 만료되었습니다.")


// 제품별 권한코드 정리
#define AUTHO_CODE_GEN	
// 캐드파워 2007, 캐드파워 2006, 파워 플롯 1.0, 파워 페인트 1.0,  파워 뷰 2.0 
//#define AUTHO_CODE_B   // 캐드파워 2005
//#define AUTHO_CODE_A   // 캐드파워 2004

// 등록없이 사용가능한 기간 지정....	// 7, 14, 30, 60 중...
#define EVAL_DAY_7		7
#define EVAL_DAY_14		14
#define EVAL_DAY_30		30
#define EVAL_DAY_60		60


//-- by iknow... 2008.3.13 --//
//////////////////////////////////////////////////////////////////////////
// 기존 등록 제품 리스트...
// CADPOWER			1X
// CADPOWER	LT		2X
// POWER MANAGER	32
// ARCHIPAINT		01
// PowerView 		92
// PowerPaint		81 
// PowerPlot		71
// PowerPlot 2.0	72
// PowerExpress		51
// PowerExpress LT	61
// Cad Net Manager	41

// 2006+, 2007+	82, 83



//////////////////////////////////////////////////////////////////////////

// N, n, P, p, A, a, B, b  - 기존 구버전 사용코드임 사용하지 말것...
// 캐드파워 2026
#define CP2026X_KEY_PCODE	3
#define CP2026X_KEY_VNUM	22
#define CP2026X_AUTHO_CHAR1	'r'
#define CP2026X_AUTHO_CHAR2	'R'

// 캐드파워 2025
#define CP2025X_KEY_PCODE	3
#define CP2025X_KEY_VNUM	21
#define CP2025X_AUTHO_CHAR1	'j'
#define CP2025X_AUTHO_CHAR2	'J'

// 캐드파워 2023
#define CP2023X_KEY_PCODE	3
#define CP2023X_KEY_VNUM	19
#define CP2023X_AUTHO_CHAR1	'h'
#define CP2023X_AUTHO_CHAR2	'H'

// 캐드파워 2022
#define CP2022X_KEY_PCODE	3
#define CP2022X_KEY_VNUM	18
#define CP2022X_AUTHO_CHAR1	'n'
#define CP2022X_AUTHO_CHAR2	'N'
//
//// 캐드파워 2020
//#define CP2020X_KEY_PCODE	3
//#define CP2020X_KEY_VNUM	16
//#define CP2020X_AUTHO_CHAR1	'l'
//#define CP2020X_AUTHO_CHAR2	'L'
//
//// 캐드파워 2019
//#define CP2019X_KEY_PCODE	3
//#define CP2019X_KEY_VNUM	15
//#define CP2019X_AUTHO_CHAR1	'b'
//#define CP2019X_AUTHO_CHAR2	'B'
//
//// 캐드파워 2018_GSTARCAD
//#define CP2018G_KEY_PCODE	3
//#define CP2018G_KEY_VNUM	14
//#define CP2018G_AUTHO_CHAR1	'k'
//#define CP2018G_AUTHO_CHAR2	'K'
//
//// 캐드파워 2018
//#define CP2018X_KEY_PCODE	3
//#define CP2018X_KEY_VNUM	13
//#define CP2018X_AUTHO_CHAR1	'j'
//#define CP2018X_AUTHO_CHAR2	'J'
//
//// 캐드파워 2016
//#define CP2016X_KEY_PCODE	3
//#define CP2016X_KEY_VNUM	11
//#define CP2016X_AUTHO_CHAR1	'v'
//#define CP2016X_AUTHO_CHAR2	'V'
//
//// 캐드파워 2015
//#define CP2015X_KEY_PCODE	3
//#define CP2015X_KEY_VNUM	10
//#define CP2015X_AUTHO_CHAR1	'u'
//#define CP2015X_AUTHO_CHAR2	'U'
//
//// 캐드파워 2014
//#define CP2014X_KEY_PCODE	3
//#define CP2014X_KEY_VNUM	9
//#define CP2014X_AUTHO_CHAR1	'w'
//#define CP2014X_AUTHO_CHAR2	'W'
//
//// 캐드파워 2013
//#define CP2013X_KEY_PCODE	3
//#define CP2013X_KEY_VNUM	8
//#define CP2013X_AUTHO_CHAR1	't'
//#define CP2013X_AUTHO_CHAR2	'T'
//
//// 캐드파워 2012
//#define CP2012X_KEY_PCODE	3
//#define CP2012X_KEY_VNUM	7
//#define CP2012X_AUTHO_CHAR1	's'
//#define CP2012X_AUTHO_CHAR2	'S'
//
//// PowerFontChanger
//#define CPDFC_KEY_PCODE	8  
//#define CPDFC_KEY_VNUM	3
//#define CPDFC_AUTHO_CHAR1	'q'
//#define CPDFC_AUTHO_CHAR2	'Q'
//
//// 캐드파워 2011
//#define CP2011X_KEY_PCODE	3
//#define CP2011X_KEY_VNUM	6
//#define CP2011X_AUTHO_CHAR1	'm'
//#define CP2011X_AUTHO_CHAR2	'M'
//
//// 캐드파워 2010
//#define CP2010X_KEY_PCODE	3
//#define CP2010X_KEY_VNUM	5
//#define CP2010X_AUTHO_CHAR1	'f'
//#define CP2010X_AUTHO_CHAR2	'F'
//
//// 캐드파워 2009
//#define CP2009X_KEY_PCODE	3
//#define CP2009X_KEY_VNUM	4
//#define CP2009X_AUTHO_CHAR1	'y'
//#define CP2009X_AUTHO_CHAR2	'Y'
//
//// Power Impression Library
//#define PWIMP_KEY_PCODE	8
//#define PWIMP_KEY_VNUM	2
//#define PWIMP_AUTHO_CHAR1	'i'
//#define PWIMP_AUTHO_CHAR2	'I'
//#define PWIMP_SERIAL_POL1	_T("82")
//#define PWIMP_SERIAL_POL2	_T("82")
//
//// 캐드파워 2008
//#define CP2008_KEY_PCODE	6
//#define CP2008_KEY_VNUM		14
//#define CP2008_AUTHO_CHAR1	'x'
//#define CP2008_AUTHO_CHAR2	'X'
//#define CP2008_SERIAL_POL1	_T("18")
//#define CP2008_SERIAL_POL2	_T("28")
//
//// 캐드파워 2007
//#define CP2007_KEY_PCODE	5
//#define CP2007_KEY_VNUM		13
//#define CP2007_AUTHO_CHAR1	'd'
//#define CP2007_AUTHO_CHAR2	'D'
//#define CP2007_SERIAL_POL1	_T("17")
//#define CP2007_SERIAL_POL2	_T("27")
//
//// 캐드파워 2006
//#define CP2006_KEY_PCODE	3
//#define CP2006_KEY_VNUM		12
//#define CP2006_AUTHO_CHAR1	'c'
//#define CP2006_AUTHO_CHAR2	'C'
//#define CP2006_SERIAL_POL1	_T("16")
//#define CP2006_SERIAL_POL2	_T("26")
//
//// 파워 익스프레스. 
//#define PEXP10_KEY_PCODE	5
//#define PEXP10_KEY_VNUM		1
//#define PEXP10_AUTHO_CHAR1	'e'
//#define PEXP10_AUTHO_CHAR2	'E'
//#define PEXP10_SERIAL_POL1	_T("51")
//#define PEXP10_SERIAL_POL2	_T("61")
//
//// 파워 플롯.
//#define PPLOT10_KEY_PCODE	7
//#define PPLOT10_KEY_VNUM	1
//#define PPLOT10_AUTHO_CHAR1	'g'
//#define PPLOT10_AUTHO_CHAR2	'G'
//#define PPLOT10_SERIAL_POL1	_T("71")
//#define PPLOT10_SERIAL_POL2	_T("71")
//
////-- by iknow... 2007.3.13 --//
//// 파워 플롯 2007
//#define PPLOT20_KEY_PCODE	7
//#define PPLOT20_KEY_VNUM	2
//#define PPLOT20_AUTHO_CHAR1	'K'
//#define PPLOT20_AUTHO_CHAR2	'k'
//#define PPLOT20_SERIAL_POL1	_T("72")
//#define PPLOT20_SERIAL_POL2	_T("72")
//
////-- by ryu... 2008.2.2 --//
//// 파워 플롯 2009
//#define PPLOT30_KEY_PCODE	7
//#define PPLOT30_KEY_VNUM	3
//#define PPLOT30_AUTHO_CHAR1	'r'
//#define PPLOT30_AUTHO_CHAR2	'R'
//#define PPLOT30_SERIAL_POL1	_T("73")
//#define PPLOT30_SERIAL_POL2	_T("73")
//
////-- by ryu... 2009.10.21 --//
//// 파워 플롯 2010
//#define PPLOT40_KEY_PCODE	7
//#define PPLOT40_KEY_VNUM	4
//#define PPLOT40_AUTHO_CHAR1	'l'
//#define PPLOT40_AUTHO_CHAR2	'L'
//#define PPLOT40_SERIAL_POL1	_T("74")
//#define PPLOT40_SERIAL_POL2	_T("74")
//
////-- by ryu... 2010.04.26 --//
//// 파워 플롯 2011
//#define PPLOT50_KEY_PCODE	7
//#define PPLOT50_KEY_VNUM	5
//#define PPLOT50_AUTHO_CHAR1	'o'
//#define PPLOT50_AUTHO_CHAR2	'O'
//#define PPLOT50_SERIAL_POL1	_T("75")
//#define PPLOT50_SERIAL_POL2	_T("75")
//
//// 파워 페인트
//#define PPNT10_KEY_PCODE	8
//#define PPNT10_KEY_VNUM		1
//#define PPNT10_AUTHO_CHAR1	'h'
//#define PPNT10_AUTHO_CHAR2	'H'
//#define PPNT10_SERIAL_POL1	_T("81")
//#define PPNT10_SERIAL_POL2	_T("81")
//
//// 파워 뷰..(선스팟...)
//#define PVIEW20_KEY_PCODE	9
//#define PVIEW20_KEY_VNUM	2
//#define PVIEW20_AUTHO_CHAR1	'j'
//#define PVIEW20_AUTHO_CHAR2	'J'
//#define PVIEW20_SERIAL_POL1	_T("92")
//#define PVIEW20_SERIAL_POL2	_T("92")
//
//// Not Defined..  UnLock 프로젝트 컴파일을 위해...
//#define NO_DEF_KEY_PCODE	1
//#define NO_DEF_KEY_VNUM		1
//#define NO_DEF_AUTHO_CHAR1	'a'
//#define NO_DEF_AUTHO_CHAR2	'a'
//#define NO_DEF_SERIAL_POL1	_T("11")
//#define NO_DEF_SERIAL_POL2	_T("11")





//////////////////////////////////////////////////////////////////////////

