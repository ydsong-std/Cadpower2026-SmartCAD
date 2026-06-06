// StairCFG.h

#ifndef __STAIRCFG__H__INCLUDED
#define __STAIRCFG__H__INCLUDED

#include "CommonClass.h"

class CStairCFG
{
public:
	typedef enum {
		Detail = 1,
		Simple,
		Elevation,
		Section
	} StairCategory;

	typedef enum {
		StairType1 = 1,
		StairType2,
		StairType3,
		StairType4,
		StairType5,
		StairType6,
	} StairType;

	typedef enum {
		StairDn = 0,
		StairUp
	} StairDirection;

	typedef enum {
		LandingType1 = 1,
		LandingType2,
		LandingType3,
		LandingType4
	} StairLandingType;

	typedef enum {
		HandRailType1 = 1,
		HandRailType2
	} StairHandRailType;

	typedef enum {
		NonSlipType1 = 1,
		NonSlipType2
	} StairNonSlipType;

	CStairCFG();
	virtual ~CStairCFG();
	CStairCFG& operator = (CStairCFG& cfg);
	
	//----------------------------------------------------------------
	int				getStairType() const
	{ return m_nStairType; }
	int				getStairCategory() const
	{ return m_nStairCategory; }
	int				getDirection() const
	{ return m_nDirection; }
	int				getLandingWidth() const
	{ return m_nLandingWidth; }
	int				getTreadWidth() const
	{ return m_nTreadWidth; }
	int				getTreadNumber()const
	{ return m_nTreadNumber; }
	int				getLandingType() const
	{ return m_nLandingType; }
	int				getSlabThick() const
	{ return m_nSlabThick; }
	int				getFinishThk1() const
	{ return m_nFinishThk1; }
	int				getFinishThk2() const
	{ return m_nFinishThk2; }
	BOOL			getHandRail() const
	{ return m_bHandRail; }
	int				getHandRailType() const
	{ return m_nHandRailType; }
	BOOL			getNonSlip() const
	{ return m_bNonSlip; }
	int				getNonSlipType() const
	{ return m_nNonSlipType; }
	int				getGapWidth() const
	{ return m_nGapWidth; }
	int				getTreadGap() const
	{ return m_nTreadGap; }

	CString			getTextStyle() const
	{ return m_stairTextStyle.getStyle(); }
	Adesk::UInt16	getTextHeight() const
	{ return m_stairTextStyle.getHeight(); }

	CString			getStairLayer() const
	{ return m_stairLayerColor.getLayer(); }
	Adesk::UInt16	getStairColor() const
	{ return m_stairLayerColor.getColor(); }
	CString			getSymbolLayer() const
	{ return m_symbolLayerColor.getLayer(); }
	Adesk::UInt16	getSymbolColor() const
	{ return m_symbolLayerColor.getColor(); }
	CString			getTextLayer() const
	{ return m_textLayerColor.getLayer(); }
	Adesk::UInt16	getTextColor() const
	{ return m_textLayerColor.getColor(); }

	//----------------------------------------------------------------
	void			setStairType(const int nStairType)
	{ m_nStairType = nStairType;}
	void			setStairCategory(const int nStairCategory)
	{ m_nStairCategory = nStairCategory; }
	void			setDirection(const int nDirection)
	{ m_nDirection = nDirection; }
	void			setLandingWidth(const int nLandingWidth)
	{ m_nLandingWidth = nLandingWidth; }
	void			setTreadWidth(const int nTreadWidth)
	{ m_nTreadWidth = nTreadWidth; }
	void			setTreadNumber(const int nTreadNumber)
	{ m_nTreadNumber = nTreadNumber; }
	void			setLandingType(const int nLandingType)
	{ m_nLandingType = nLandingType; }
	void			setSlabThick(const int nSlabThick)
	{ m_nSlabThick = nSlabThick; }
	void			setFinishThk1(const int nFinishThk)
	{ m_nFinishThk1 = nFinishThk; }
	void			setFinishThk2(const int nFinishThk)
	{ m_nFinishThk2 = nFinishThk; }
	void			setHandRail(const BOOL bHandRail)
	{ m_bHandRail = bHandRail; }
	void			setHandRailType(const int nHandRailType)
	{ m_nHandRailType = nHandRailType; }
	void			setNonSlip(const BOOL bNonSlip)
	{ m_bNonSlip = bNonSlip; }
	void			setNonSlipType(const int nNonSlipType)
	{ m_nNonSlipType = nNonSlipType; }
	void			setGapWidth(const int nGapWidth)
	{ m_nGapWidth = nGapWidth; }
	void			setTreadGap(const int nTreadGap)
	{ m_nTreadGap = nTreadGap; }

	void			setTextStyle(const CString szStyle)
	{ m_stairTextStyle.setStyle(szStyle); }
	void			setTextHeight(const Adesk::UInt16 nHeight)
	{ m_stairTextStyle.setHeight(nHeight); }

	void			setStairLayer(const CString szLayer)
	{ m_stairLayerColor.setLayer(szLayer); }
	void			setStairColor(const Adesk::UInt16 nColor)
	{ m_stairLayerColor.setColor(nColor); }
	void			setSymbolLayer(const CString szLayer)
	{ m_symbolLayerColor.setLayer(szLayer); }
	void			setSymbolColor(const Adesk::UInt16 nColor)
	{ m_symbolLayerColor.setColor(nColor); }
	void			setTextLayer(const CString szLayer)
	{ m_textLayerColor.setLayer(szLayer); }
	void			setTextColor(const Adesk::UInt16 nColor)
	{ m_textLayerColor.setColor(nColor); }

private:
	int				m_nStairType;		// 계단 유형
	int				m_nStairCategory;	// 계단 유형 (Plan/Elevation/Section)
	int				m_nDirection;		// 방향
	int				m_nLandingWidth;	// 계단참의 폭
	int				m_nTreadWidth;		// 디딤판의 폭
	int				m_nTreadNumber;		// 디딤판의 갯수
	int				m_nLandingType;		// 계단참 유형
	int				m_nSlabThick;		// 슬라브 두께
	int				m_nFinishThk1;		// 마감 두께 1
	int				m_nFinishThk2;		// 마감 두께 2
	BOOL			m_bHandRail;		// 핸드 레일 여부
	int				m_nHandRailType;	// 핸들 레일 유형
	BOOL			m_bNonSlip;			// 논슬립 여부
	int				m_nNonSlipType;		// 논슬립 유형
	int				m_nGapWidth;		// Gap Width
	int				m_nTreadGap;		// Tread Gap

	CpTextStyle		m_stairTextStyle;	// 계단 문자 유형 클래스

	CpLayerColor	m_stairLayerColor;	// 계단 레이어/색상 클래스
	CpLayerColor	m_symbolLayerColor;	// 심볼 레이어/색상 클래스
	CpLayerColor	m_textLayerColor;	// 문자 레이어/색상 클래스
};

#endif // __STAIRCFG__H__INCLUDED