// DoorCFG.h

#ifndef __DOORCFG__H__INCLUDED
#define __DOORCFG__H__INCLUDED

#include <afxcoll.h>

class CDoorCFG
{
public:
	typedef enum {
		Detail = 0,
		Simple
	} DoorDetailSimple;

	typedef enum {
		DoorType1 = 0,
		DoorType2,
		DoorType3,
		DoorType4,
		DoorType5,
		DoorType6,
		DoorType7,
		DoorType8,
		DoorType9,
		DoorType10,
		DoorType11,
		DoorType12
	} DoorType;

	typedef enum {
		Sill = 0,		
		None,
		Threshold
	} DoorSill;

	typedef enum {
		Center = 0,
		UserDefine
	} DoorPosition;

	typedef enum {
		OnePoint = 0,
		ThreePoint,
		MLine
	} DoorMethod;

	typedef enum {
		Wood = 0,
		Steel
	} DoorWoodSteel;

	typedef enum {
		FrameType1 = 0,
		FrameType2,
		FrameType3,
		FrameType4
	} DoorFrameType;

	typedef enum {
		TrimType1 = 0,
		TrimType2,
		TrimType3,
		TrimType4
	} DoorTrimType;
	
	typedef enum {    //ryu code : 기준점 설정 옵션
		LeftBase = 0,
		CenterBase,
		RightBase
	}DoorDatumPoint;

	CDoorCFG();
	virtual ~CDoorCFG();
	CDoorCFG& operator = (CDoorCFG& cfg);
	
	//----------------------------------------------------------------
	int	 getDetailSimple() const { return m_nDetailSimple; }
	int	 getDoorType() const { return m_nDoorType; }
	int	 getDoorSize() const { return m_nDoorSize; }
	int	 getSillType() const { return m_nSillType; }
	int	 getPosition() const { return m_nPosition; }
	int	 getPositionValue() const { return m_nPositionValue; }
	int	 getMethod() const { return m_nMethod; }
	int	 getWallDist() const { return m_nWallDist; }
	BOOL getFrameCheck() const { return m_bFrameCheck; }
	int  getFrameWidth() const { return m_nFrameWidth; }
	int	 getWoodSteel() const { return m_nWoodSteel; }
	int	 getFrameType() const { return m_nFrameType; }
	BOOL getFinishCheck() const { return m_bFinishCheck; }
	int	 getFinishWidth() const { return m_nFinishWidth; }
	int	 getTrimType() const { return m_nTrimType; }

	CString			getDoorLayer() const { return m_szDoorLayer; }
	Adesk::UInt16	getDoorColor() const { return m_nDoorColor; }
	Adesk::UInt16	getFrameColor() const { return m_nFrameColor; }
	Adesk::UInt16	getSillColor() const { return m_nSillColor; }

	BOOL getCheckPoint() const { return m_bCheckPoint; }
	int  getGapSize() const { return m_nGapSize; }

	int getDatumPointType() const { return m_nDatumPoint; }

	//----------------------------------------------------------------
	
	void setDetailSimple(const int nDetailSimple) { m_nDetailSimple = nDetailSimple; }
	void setDoorType(const int nDoorType) { m_nDoorType = nDoorType; }
	void setDoorSize(const int nDoorSize) { m_nDoorSize = nDoorSize; }
	void setSillType(const int nSillType) { m_nSillType = nSillType; }
	void setPosition(const int nPosition) { m_nPosition = nPosition; }
	void setPositionValue(const int nPositionValue) { m_nPositionValue = nPositionValue; }
	void setMethod(const int nMethod) { m_nMethod = nMethod; }
	void setWallDist(const int nWallDist) { m_nWallDist = nWallDist; }
	void setFrameCheck(const BOOL bFrameCheck) { m_bFrameCheck = bFrameCheck; }
	void setFrameWidth(const int nFrameWidth) { m_nFrameWidth = nFrameWidth; }
	void setWoodSteel(const int nWoodSteel) { m_nWoodSteel = nWoodSteel; }
	void setFrameType(const int nFrameType) { m_nFrameType = nFrameType; }
	void setFinishCheck(const BOOL bFinishCheck) { m_bFinishCheck = bFinishCheck; }
	void setFinishWidth(const int nFinishWidth) { m_nFinishWidth = nFinishWidth; }
	void setTrimType(const int nTrimType) { m_nTrimType = nTrimType; }
	void setDoorLayer(const CString szDoorLayer) { m_szDoorLayer = szDoorLayer; }
	void setDoorColor(const Adesk::UInt16 nDoorColor) { m_nDoorColor = nDoorColor; }
	void setFrameColor(const Adesk::UInt16 nFrameColor) { m_nFrameColor = nFrameColor; }
	void setSillColor(const Adesk::UInt16 nSillColor) { m_nSillColor = nSillColor; }

	void setCheckPoint(const BOOL bCheckPoint) { m_bCheckPoint = bCheckPoint; }
	void setGapSize(const int nGapSize) { m_nGapSize = nGapSize; }

	void setDatumPointType(const int nDatumPoint){ m_nDatumPoint = nDatumPoint; }

//-- by iknow... 2003.12.04 --//
//	재실행시 기존 사용값을 볼러올 수 있도록 확장.
	void loadDoorCFG();
	void saveDoorCFG();

private:

	int				m_nDetailSimple;	// Detail/Simple
	int				m_nDoorType;		// 유형
	int				m_nDoorSize;		// 크기
	int				m_nSillType;		// 문턱
	int				m_nPosition;		// 위치
	int				m_nPositionValue;	// 위치값
	int				m_nMethod;			// 방법
	int				m_nWallDist;		// 벽끝선에서 거리
	BOOL			m_bFrameCheck;		// 문틀 체크
	int				m_nFrameWidth;		// 문틀폭
	int				m_nWoodSteel;		// Wood/Steel
	int				m_nFrameType;		// 문틀유형
	BOOL			m_bFinishCheck;		// 마감선 두께 체크
	int				m_nFinishWidth;		// 마감선 두께
	int				m_nTrimType;		// 마구리 정리
	
	CString			m_szDoorLayer;		// 문 레이어
	Adesk::UInt16	m_nDoorColor;		// 문 색상
	Adesk::UInt16	m_nFrameColor;		// 문틀 색상
	Adesk::UInt16	m_nSillColor;		// 문턱 색상

	BOOL			m_bCheckPoint;		// Pointing된 위치에 Door그리기 
	UINT			m_nGapSize;			// 벽마구리와 프래임 Gap size

	int             m_nDatumPoint;      // 작성시 기준점 옵션
};

#endif // __DOORCFG__H__INCLUDED
