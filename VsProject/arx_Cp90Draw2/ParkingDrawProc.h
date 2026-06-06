//----------------------------------------------------------------
//
//  ParkingDrawProc.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.12
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_PARKINGDRAWPROC_H_INCLUDED_
#define __CP8_PARKINGDRAWPROC_H_INCLUDED_

#include "CommonClass.h"

class CpParking;

void 
ParkingDrawStart(void);

// 주차장을 그려준다.
void
ParkingDraw(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept);

// 사용자가 입력한 좌표를 재설정한다.		
void
setUserPoint(CpParking*& gvParking, AcGePoint3d& spt, AcGePoint3d& ept);

extern void
ParkingDrawPatternA(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept);

extern void
ParkingDrawPatternB(CpParking* gvParking, const AcGePoint3d spt, const AcGePoint3d ept);

//----------------------------------------------------------------
// CpParking Class 
//----------------------------------------------------------------
class CpParking {
public:
	//
	// 주차장 유형
	//
	typedef enum {
		kParkingType1 = 0,
		kParkingType2,
		kParkingType3,
		kParkingType4,
		kParkingType5
	} parkingType;

	//
	// 주차장 형태
	//
	typedef enum {
		kParkingPatternA = 0,
		kParkingPatternB,
	} parkingPattern;

	//
	// 주차장 회전 각도 유형
	//
	typedef enum {
		kParkingAngle45 = 0,
		kParkingAngle60,
		kParkingAngle90,
		kParkingAngle120,
		kParkingAngle135
	} parkingAngle;

	//
	// 주차장 그려지는 방향
	//
	typedef enum {
		kParkingUp = 0,
		kParkingDown
	} parkingDirection;

	//
	// 주차장 정렬 방식
	//
	typedef enum {
		kParkingLeft = 0,
		kParkingCenter,
		kParkingRight
	} parkingJustify;

	//
	// 문자 기입 유형
	//
	typedef enum {
		kParkingNumberOnly = 0,
		kParkingCircleNumber
	} parkingText;

private:
	int						m_nListPos;			// 주차장 리스트 위치
	parkingType				m_nType;			// 주차장 유형
	parkingPattern			m_nPattern;			// 주차장 형태
	Adesk::UInt16			m_nWidth;			// 주차장 폭
	Adesk::UInt16			m_nHeight;			// 주차장 너비
	Adesk::UInt16			m_nStopperLength;	// Car stopper line length
	Adesk::UInt16			m_nStopperWidth;	// Car Stopper line width
	Adesk::UInt16			m_nStopperOffset;	// Car Stopper offset
	Adesk::UInt16			m_nThick;			// 주차선 두께
	parkingAngle			m_nAngle;			// 회전 각도
	parkingDirection		m_nDirection;		// 그려지는 방향
	parkingJustify			m_nJustify;			// 정렬기준
	Adesk::UInt16			m_nStart;			// 시작번호
	Adesk::UInt16			m_nIncrease;		// 증가치
	Adesk::UInt16			m_nDiameter;		// 원의 지름
	Adesk::Boolean			m_bSlash;			// 사선그리기 여부
	Adesk::Boolean			m_bText;			// 문자 기입하기 여부
	parkingText				m_nText;			// 문자 기입 유형

	CpTextStyle				parTextStyle;		// 주차장 문자 유형 클래스

	CpLayerColor			parLayerColor;		// 주차장 레이어/색상 클래스
	CpLayerColor			txtLayerColor;		// 문자 레이어/색상 클래스
	CpLayerColor			symLayerColor;		// 심볼 레이어/색상 클래스

	Adesk::UInt16			m_nLastNum;			// 마지막 주차장 번호

public: 
	// 주차장 리스트 위치를 리턴한다.
	int						getListPos() const;
	// 주차장 리스트 위치를 설정한다.
	void					setListPos(const int nListPos);

	// 주차장 유형을 리턴한다.
	parkingType				getType() const;
	// 주차장 유형을 설정한다.
	void					setType(const parkingType nType);

	// 주차장 형태를 리턴한다.
	parkingPattern			getPattern() const;
	// 주차장 형태를 설정한다.
	void					setPattern(const parkingPattern nPattern);

	// 주차장 폭을 리턴한다.
	Adesk::UInt16			getWidth() const;
	// 주차장 폭을 설정한다.
	void					setWidth(const Adesk::UInt16 nWidth);
	
	// 주차장 너비를 리턴한다.
	Adesk::UInt16			getHeight() const;
	// 주차장 너비를 설정한다.
	void					setHeight(const Adesk::UInt16 nHeight);
	
	// Car stopper line length를 리턴한다.
	Adesk::UInt16			getStopperLength() const;
	// Car stopper line length를 설정한다.
	void					setStopperLength(const Adesk::UInt16 nStopperLength);
	
	// Car stopper line width를 리턴한다.
	Adesk::UInt16			getStopperWidth() const;
	// Car stopper line width를 설정한다.
	void					setStopperWidth(const Adesk::UInt16 nStopperWidth);
	
	// Car Stopper offset을 리턴한다.
	Adesk::UInt16			getStopperOffset() const;
	// Car Stopper offset을 설정한다.
	void					setStopperOffset(const Adesk::UInt16 nStopperOffset);

	// 주차선 두께를 리턴한다.
	Adesk::UInt16			getThick() const;
	// 주차선 두께를 설정한다.
	void					setThick(const Adesk::UInt16 nThick);
	
	// 회전 각도를 리턴한다.
	parkingAngle			getAngle() const;
	// 회전 각도를 설정한다.
	void					setAngle(const parkingAngle nAngle);
	
	// 그려지는 방향을 리턴한다.
	parkingDirection		getDirection() const;
	// 그려지는 방향을 설정한다.
	void					setDirection(const parkingDirection nDirection);
	
	// 정렬기준을 리턴한다.
	parkingJustify			getJustify() const;
	// 정렬기준을 설정한다.
	void					setJustify(const parkingJustify nJustify);
	
	// 시작번호를 리턴한다.
	Adesk::UInt16			getStart() const;
	// 시작번호를 설정한다.
	void					setStart(const Adesk::UInt16 nStart);
	// 시작번호를 증가한다.
	void					setIncStart(const Adesk::UInt16 nInc);
	
	// 증가치를 리턴한다.
	Adesk::UInt16			getIncrease() const;
	// 증가치를 설정한다.
	void					setIncrease(const Adesk::UInt16 nIncrease);	

	// 원의 지름을 리턴한다.
	Adesk::UInt16			getDiameter() const;
	// 원의 지름을 설정한다.
	void					setDiameter(const Adesk::UInt16 nDiameter);
	
	// 사선그리기 여부를 리턴한다.
	Adesk::Boolean			isGetSlash() const;
	// 사선그리기 여부를 설정한다.
	void					isSetSlash(const Adesk::Boolean bSlash);
	
	// 문자 기입하기 여부를 리턴한다.
	Adesk::Boolean			isGetText() const;
	// 문자 기입히가 여부를 설정한다.
	void					isSetText(const Adesk::Boolean bText);
	
	// 문자 기입 유형을 리턴한다.
	parkingText				getText() const;
	// 문자 기입 유형을 설정한다.
	void					setText(const parkingText nText);
	
	// 주차장 문자 유형을 리턴한다.
	CString					getTextStyle() const;
	// 주차장 문자 유형을 설정한다.
	void					setTextStyle(const CString strStyle);
	// 주차장 문자 높이를 리턴한다.
	Adesk::UInt16			getTextHeight() const;
	// 주차장 문자 높이를 설정한다.
	void					setTextHeight(const Adesk::UInt16 nHeight);
	
	// 주차장 레이어를 리턴한다.
	CString					getParLayer() const;
	// 주차장 레이어를 설정한다.	
	void					setParLayer(const CString strLayer);
	// 주차장 색상을 리턴한다.
	Adesk::UInt16			getParColor() const;
	// 주자장 색상을 설정한다.
	void					setParColor(const Adesk::UInt16 nColor);
	
	// 문자 레이어를 리턴한다.
	CString					getTxtLayer() const;
	// 문자 레이어를 설정한다.
	void					setTxtLayer(const CString strLayer);
	// 문자 색상을 리턴한다.
	Adesk::UInt16			getTxtColor() const;
	// 문자 색상을 설정한다.
	void					setTxtColor(const Adesk::UInt16 nColor);

	// 심볼 레이어를 리턴한다.
	CString					getSymLayer() const;
	// 심볼 레이어를 설정한다.
	void					setSymLayer(const CString strLayer);
	// 심볼 색상을 리턴한다.
	Adesk::UInt16			getSymColor() const;
	// 심볼 색상을 설정한다.
	void					setSymColor(const Adesk::UInt16 nColor);

	// 마지막 주차장 번호를 리턴한다.
	Adesk::UInt16			getLastNum() const;
	// 마지막 주차장 번호를 설정한다.
	void					setLastNum(const Adesk::UInt16 nNum);
};

#endif // __CP8_PARKINGDRAWPROC_H_INCLUDED_