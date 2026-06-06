//----------------------------------------------------------------
//
//  WallCommonHeader.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.9.21
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_WALLCOMMONHEADER_H_INCLUDED_
#define __CP8_WALLCOMMONHEADER_H_INCLUDED_

//
// Auto Break 관련 변수
//
static Adesk::Boolean firstBreak;
static Adesk::Boolean secondBreak;

//
// Auto Break 종류
//
enum AutoBreakType {
	kNoAutoBreak = 0,
	kOneAutoBreak,
	kMoreAutoBreak
};

//
// Auto Break 에러 상황
//
enum AutoBreakStatus {
	kNoBreakWallSelect= 0,
	kBreakArcWallSelect,
	kBreakFinishSelect,
	kBreakWallSelect
};

//
// 벽체 그리기 방법
// 
enum WallDrawMethod {
	kPointDraw = 0,
	kCenterSelect,
	kTwoPointDraw,
	kColumnWall
};

//
// 중심선 위치
//
enum CenterLocation {
	kCenterWallMiddle = 0,
	kCenterWallTop,
	kCenterWallBottom,
	kCenterUserDefine
};

//
// 직선 벽체 or 곡선 벽체
//
enum WallStatus {
	kLineWall = 0,
	kArcWall
};

//
// 벽체 위치
//
enum JustifyStatus {
	kJustifyWallCenter = 0,
	kJustifyWallTop,
	kJustifyWallBottom,
	kJustifyUserDefined
};

// 
// 절단되는 벽체 정보
//
typedef struct tagBreakWallInfo {
	Adesk::Boolean	kFinExist;
	AcGePoint3d		kFinPt1;
	AcGePoint3d		kFinPt2;
	AcGePoint3d		kFinPt3;
	AcDbObjectId	kFinId;
	Adesk::Boolean	kWalExist;
	AcGePoint3d		kWalPt1;
	AcGePoint3d		kWalPt2;
	AcGePoint3d		kWalPt3;
	AcDbObjectId	kWalId;
} BreakWallInfo;

//
// 절단되는 기둥 정보
//
typedef struct tagBreakColumnInfo {
	Adesk::Boolean	kFinPerExist;
	AcGePoint3d		kFinPt1;
	AcGePoint3d		kFinPt2;
	AcDbObjectId	kFinId;
	Adesk::Boolean	kWalPerExist;
	AcGePoint3d		kWalPt1;
	AcGePoint3d		kWalPt2;
	AcDbObjectId	kWalId;
} BreakColumnInfo;

//
// 벽체 데이터 구조체
//
typedef struct tagWallData {
	Adesk::Boolean	kExtFinExist;			// 외부 마감 존재 여부
 	Adesk::Int16	kExtFinWidth;			// 외부 마감 두께
	Adesk::Boolean	kExtWalExist;			// 외부 벽체 존재 여부
	Adesk::Int16	kExtWalWidth;			// 외부 벽체 두께
	Adesk::Int16	kMidWalWidth;			// 공간벽 두께
	Adesk::Boolean	kIntWalExist;			// 내부 벽체 존재 여부
	Adesk::Int16	kIntWalWidth;			// 내부 벽체 두께
	Adesk::Boolean	kIntFinExist;			// 내부 마감 존재 여부
	Adesk::Int16	kIntFinWidth;			// 내부 마감 두께

	CString			kExtFinLayer;			// 외부 마감 레이어
	Adesk::Int16	kExtFinColor;			// 외부 마감 색상
	CString			kExtWalLayer;			// 외부 벽체 레이어
	Adesk::Int16	kExtWalColor;			// 외부 벽체 색상
	CString			kMidWalLayer;			// 공간 벽체 레이어
	Adesk::Int16	kMidWalColor;			// 공간 벽체 색상
	CString			kIntWalLayer;			// 내부 벽체 레이어
	Adesk::Int16	kIntWalColor;			// 내부 벽체 색상
	CString			kIntFinLayer;			// 내부 마감 레이어
	Adesk::Int16	kIntFinColor;			// 내부 마감 색상

	Adesk::Boolean	kAutoBreak;				// Auto Break
	Adesk::Boolean	kMessageOnOff;			// Message On/Off
} kWallData;

//
// 벽체 옵셋 좌표 클래스
//
typedef struct tagOffsetPt {
	AcGePoint3d		pt1;
	AcGePoint3d		pt2;
	AcGePoint3d		pt3;
} OffsetPt;

typedef struct tagWallOffsetPt {
	OffsetPt		m_ExtFin;
	OffsetPt		m_ExtWalUp;
	OffsetPt		m_ExtWalDn;
	OffsetPt		m_IntWalUp;
	OffsetPt		m_IntWalDn;
	OffsetPt		m_IntFin;
} WallOffsetPt;

//
// 벽체 교차점 클래스
//
typedef struct tagWallIntersPt {
	AcGePoint3d		m_ExtFin;
	AcGePoint3d		m_ExtWalUp;
	AcGePoint3d		m_ExtWalDn;
	AcGePoint3d		m_IntWalDn;
	AcGePoint3d		m_IntWalUp;
	AcGePoint3d		m_IntFin;
} WallIntersPt;

//
// 원호와 원호 사이에 교차점이 존재하는지의 여부를 판단
//
typedef struct tagArcArcInfo {
	Adesk::Boolean	m_bExtFin;
	AcGePoint3d		m_ptExtFin;
	Adesk::Boolean	m_bExtWalUp;
	AcGePoint3d		m_ptExtWalUp;
	Adesk::Boolean	m_bExtWalDn;
	AcGePoint3d		m_ptExtWalDn;
	Adesk::Boolean	m_bIntWalUp;
	AcGePoint3d		m_ptIntWalUp;
	Adesk::Boolean	m_bIntWalDn;
	AcGePoint3d		m_ptIntWalDn;
	Adesk::Boolean	m_bIntFin;
	AcGePoint3d		m_ptIntFin;
} ArcArcInfo;

//
// 사용자가 입력한 좌표에 대한 노드 구조체
//
class WallPickNode : public CObject {
public:
	WallPickNode() { };
	virtual ~WallPickNode() { };

	WallStatus		getMode() const		
	{ return m_mode; }
	AcGePoint3d		getPt1() const
	{ return m_pt1; }
	AcGePoint3d		getPt2() const
	{ return m_pt2; }
	AcGePoint3d		getPt3() const
	{ return m_pt3; }
	Adesk::Int16	getJustify() const
	{ return m_justify; }

	void			setMode(const WallStatus mode)
	{ m_mode = mode; }
	void			setPt1(const AcGePoint3d pt1)
	{ m_pt1 = pt1; }
	void			setPt2(const AcGePoint3d pt2)
	{ m_pt2 = pt2; }
	void			setPt3(const AcGePoint3d pt3)
	{ m_pt3 = pt3; }
	void			setJustify(const Adesk::Int16 justify)
	{ m_justify = justify; }

private:
	WallStatus		m_mode;
	AcGePoint3d		m_pt1;
	AcGePoint3d		m_pt2;
	AcGePoint3d		m_pt3;
	Adesk::Int16	m_justify;
};

//
// 가상선을 그리기 위한 좌표에 대한 노드 구조체
//
class WallRubberNode : public CObject {
public:
	WallRubberNode() { };
	virtual ~WallRubberNode() { };

	Adesk::Boolean	getFind() const
	{ return m_find; }
	WallStatus		getMode() const
	{ return m_mode; }
	AcGePoint3d		getPt1() const
	{ return m_pt1; }
	AcGePoint3d		getPt2() const
	{ return m_pt2; }
	AcGePoint3d		getPt3() const
	{ return m_pt3; }
	AcGePoint3d		getPt4() const
	{ return m_pt4; }

	void			setFind(const Adesk::Boolean find)
	{ m_find = find; }
	void			setMode(const WallStatus mode)
	{ m_mode = mode; }
	void			setPt1(const AcGePoint3d pt1)
	{ m_pt1 = pt1; }
	void			setPt2(const AcGePoint3d pt2)
	{ m_pt2 = pt2; }
	void			setPt3(const AcGePoint3d pt3)
	{ m_pt3 = pt3; }
	void			setPt4(const AcGePoint3d pt4)
	{ m_pt4 = pt4; }

private:
	Adesk::Boolean	m_find;
	WallStatus		m_mode;
	AcGePoint3d		m_pt1;
	AcGePoint3d		m_pt2;
	AcGePoint3d		m_pt3;
	AcGePoint3d		m_pt4;
};

#endif // __CP8_WALLCOMMONHEADER_H_INCLUDED_