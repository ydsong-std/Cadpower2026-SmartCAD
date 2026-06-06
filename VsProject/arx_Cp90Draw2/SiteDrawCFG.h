// SiteDrawCFG.h

#ifndef __SITEDRAWCFG__H__INCLUDED
#define __SITEDRAWCFG__H__INCLUDED

#include "CommonClass.h"

class CSiteDrawCFG
{
public:
	typedef enum {
		InternalPoint = 0,
		SelectObject
	} SiteSelectMethod;

	typedef enum {
		OneColumn = 0,
		TwoColumn
	} SiteTableType;

	typedef enum {
		AreaM2 = 0,
		AreaPyung
	} SiteUnitType;

	CSiteDrawCFG();
	virtual ~CSiteDrawCFG();
	CSiteDrawCFG& operator = (CSiteDrawCFG& cfg);
	
	//----------------------------------------------------------------
	int				getMethod() const
	{ return m_nMethod; }
	int				getTableType() const
	{ return m_nTableType; }
	BOOL			getRevision() const
	{ return m_bRevision; }
	double			getArea() const
	{ return m_nArea; }
	int				getUnit() const
	{ return m_nUnit; }
	int				getPrecision() const
	{ return m_nPrecision; }

	CString			getTextStyle() const
	{ return m_TextStyle.getStyle(); }
	int				getTextHeight() const
	{ return m_TextStyle.getHeight(); }

	CString			getSitLayer() const
	{ return m_SitLayerColor.getLayer(); }
	Adesk::UInt16	getSitColor() const
	{ return m_SitLayerColor.getColor(); }
	CString			getTexLayer() const
	{ return m_TexLayerColor.getLayer(); }
	Adesk::UInt16	getTexColor() const
	{ return m_TexLayerColor.getColor(); }

	//----------------------------------------------------------------
	void			setMethod(const int nMethod)
	{ m_nMethod = nMethod; }
	void			setTableType(const int nTableType)
	{ m_nTableType = nTableType; }
	void			setRevision(const BOOL bRevision)
	{ m_bRevision = bRevision; }
	void			setArea(const double nArea)
	{ m_nArea = nArea; }
	void			setUnit(const int nUnit)
	{ m_nUnit = nUnit; }
	void			setPrecision(const int nPrecision)
	{ m_nPrecision = nPrecision; }

	void			setTextStyle(const CString szStyle)
	{ m_TextStyle.setStyle(szStyle); }
	void			setTextHeight(const Adesk::UInt16 nHeight)
	{ m_TextStyle.setHeight(nHeight); }

	void			setSitLayer(const CString szLayer)
	{ m_SitLayerColor.setLayer(szLayer); }
	void			setSitColor(const Adesk::UInt16 nColor)
	{ m_SitLayerColor.setColor(nColor); }
	void			setTexLayer(const CString szLayer)
	{ m_TexLayerColor.setLayer(szLayer); }
	void			setTexColor(const Adesk::UInt16 nColor)
	{ m_TexLayerColor.setColor(nColor); }

private:
	int				m_nMethod;			// 선택 방법
	int				m_nTableType;		// 테이블 유형
	BOOL			m_bRevision;		// 면적 보정 여부
	double			m_nArea;			// 면적
	int				m_nUnit;			// 단위 
	int				m_nPrecision;		// 정밀도
	
	CpTextStyle		m_TextStyle;		// 문자 유형 클래스

	CpLayerColor	m_SitLayerColor;	// 심볼 레이어/색상 클래스
	CpLayerColor	m_TexLayerColor;	// 문자 레이어/색상 클래스
};

#endif // __SITEDRAWCFG__H__INCLUDED