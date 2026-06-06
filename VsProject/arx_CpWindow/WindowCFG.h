// WindowCFG.h

#ifndef __WINDOWCFG__H__INCLUDED
#define __WINDOWCFG__H__INCLUDED

class CWindowCFG
{
public:
	typedef enum {
		Detail = 1,
		Simple
	} WindowDetailSimple;

	typedef enum {
		WindowType1 = 1,
		WindowType2,
		WindowType3,
		WindowType4,
		WindowType5,
		WindowType6,
		WindowType7,
		WindowType8,
		WindowType9,
		WindowType10
	} WindowType;

	typedef enum {
		LeftSide = 0,
		RightSide
	} WindowSideType;

	typedef enum {
		TrimType1 = 1,
		TrimType2,
		TrimType3,
		TrimType4
	} WindowTrimType;

	typedef enum {
		AutoPick = 1,
		BasePoint,
		MLine
	} WindowDrawMethod;

	typedef enum {
		Sill = 1,
		None
	} WindowSillType;

	typedef enum {
		Center = 0,
		UserDefine
	} WindowMarginSelect;

	typedef enum {    //ryu code : 기준점 설정 옵션
		LeftBase = 0,
		CenterBase,
		RightBase
	}WindowDatumPoint;

	CWindowCFG();
	virtual ~CWindowCFG();
	CWindowCFG& operator = (CWindowCFG& cfg);
	
	//----------------------------------------------------------------

	int getDetailSimple() const { return m_nDetailSimple; }
	int	 getWindowType() const { return m_nWindowType; }
	int  getSideType() const { return m_nSideType; }
	int	 getTrimType() const { return m_nTrimType; }
	int	 getFinishWidth() const { return m_nFinishWidth; }
	BOOL getFinishCheck() const { return m_bFinishCheck; }
	int	 getOpenSize() const { return m_nOpenSize; }
	int	 getSlideSize() const { return m_nSlideSize; }
	int	 getSlideSize1() const { return m_nSlideSize1; }
	int	 getSlideSize2() const { return m_nSlideSize2; }
	int	 getMethod() const { return m_nMethod; }
	int	 getWallDist() const { return m_nWallDist; }
	int	 getGapSize() const { return m_nGapSize; }
	int	 getMarginSelect() const { return m_nMarginSelect; }
	int	 getMargin() const { return m_nMargin; }
	int	 getWoodSize() const { return m_nWoodSize; }
	int	 getSteelSize() const { return m_nSteelSize; }
	BOOL getWoodCheck() const { return m_bWoodCheck; }
	BOOL getSteelCheck() const { return m_bSteelCheck; }
	int	 getSillType() const { return m_nSillType; }
	CString	 getWindowLayer() const { return m_szWindowLayer; }
	Adesk::UInt16  getWindowColor() const { return m_nWindowColor; }
	Adesk::UInt16  getFrameColor() const { return m_nFrameColor; }
	Adesk::UInt16  getSillColor() const { return m_nSillColor; }

	BOOL getCheckPoint() const { return m_bCheckPoint; }

	int	 getDatumPointType() const { return m_nDatumPointType; }
	//----------------------------------------------------------------

	void setDetailSimple(const WindowDetailSimple WDS) { m_nDetailSimple = WDS; }
	void setWindowType(const int nWindowType) { m_nWindowType = nWindowType; }
	void setSideType(const int nSideType) { m_nSideType = nSideType; }
	void setTrimType(const int nTrimType) { m_nTrimType = nTrimType; }
	void setFinishWidth(const int nFinishWidth) { m_nFinishWidth = nFinishWidth; }
	void setFinishCheck(const BOOL bFinishCheck) { m_bFinishCheck = bFinishCheck; }
	void setOpenSize(const int nOpenSize) { m_nOpenSize = nOpenSize; }
	void setSlideSize(const int nSlideSize) { m_nSlideSize = nSlideSize; }
	void setSlideSize1(const int nSlideSize) { m_nSlideSize1 = nSlideSize; }
	void setSlideSize2(const int nSlideSize) { m_nSlideSize2 = nSlideSize; }
	void setMethod(const int nMethod) { m_nMethod = nMethod; }
	void setWallDist(const int nWallDist) { m_nWallDist = nWallDist; }
	void setGapSize(const int nGapSize) { m_nGapSize = nGapSize; }
	void setMarginSelect(const int nMarginSelect) { m_nMarginSelect = nMarginSelect; }
	void setMargin(const int nMargin) { m_nMargin = nMargin; }
	void setWoodSize(const int nWoodSize) { m_nWoodSize = nWoodSize; }
	void setSteelSize(const int nSteelSize) { m_nSteelSize = nSteelSize; }
	void setWoodCheck(const BOOL bWoodCheck) { m_bWoodCheck = bWoodCheck; }
	void setSteelCheck(const BOOL bSteelCheck) { m_bSteelCheck = bSteelCheck; }
	void setSillType(const int nSillType) { m_nSillType = nSillType; }
	void setWindowLayer(const CString szLayer) { m_szWindowLayer = szLayer; }
	void setWindowColor(const Adesk::UInt16 nColor) { m_nWindowColor = nColor; }
	void setFrameColor(const Adesk::UInt16 nColor) { m_nFrameColor = nColor; }
	void setSillColor(const Adesk::UInt16 nColor) { m_nSillColor = nColor; }

	void setCheckPoint(const BOOL bCheckPoint) { m_bCheckPoint = bCheckPoint; }

	void setDatumPointType(const int nDatumPointType) { m_nDatumPointType = nDatumPointType; }

//-- by iknow... 2003.12.04 --//
//	재실행시 기존 사용값을 볼러올 수 있도록 확장.
	void loadWindowCFG();
	void saveWindowCFG();

private:
	int				m_nDetailSimple;	// Detail/Simple
	int				m_nWindowType;		// 유형
	int				m_nSideType;		// Side 유형 (유형 7의 경우만)
	int				m_nTrimType;		// 마구리 정리
	int				m_nFinishWidth;		// Finish Width
	BOOL			m_bFinishCheck;		// Finish Full Size
	int				m_nOpenSize;		// Opening Size
	int				m_nSlideSize;		// Slide Size
	int				m_nSlideSize1;		// Slide Size 1
	int				m_nSlideSize2;		// Slide Size 2
	int				m_nMethod;			// Auto Pick / Base Point
	int				m_nWallDist;		// 벽끝선에서 거리
	int				m_nGapSize;			// Gap Size
	int				m_nMarginSelect;	// Margin Select (벽체중심/위치지정)
	int				m_nMargin;			// Margin
	int				m_nWoodSize;		// Wood Size
	int				m_nSteelSize;		// Steel Size
	BOOL			m_bWoodCheck;		// Wood Frame Full Size
	BOOL			m_bSteelCheck;		// Steel Frame Full Size
	int				m_nSillType;		// Sill Type

	CString			m_szWindowLayer;	// 창문 레이어
	Adesk::UInt16	m_nWindowColor;		// 창문 색상
	Adesk::UInt16	m_nFrameColor;		// 문틀 색상
	Adesk::UInt16	m_nSillColor;		// 문턱 색상

	BOOL			m_bCheckPoint;

	int             m_nDatumPointType;  //ryu code : 기준점 설정 옵션
};

#endif // __WINDOWCFG__H__INCLUDED
