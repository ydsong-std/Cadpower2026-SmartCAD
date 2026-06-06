// ElevationSymbolDrawCFG.h

#ifndef __ELEVATIONSYMBOLDRAWCFG__H__INCLUDED
#define __ELEVATIONSYMBOLDRAWCFG__H__INCLUDED

#include "CommonClass.h"

class CElevationSymbolDrawCFG
{
public:
	typedef enum {
		kElevationSymbolType1 = 0,
		kElevationSymbolType2,
		kElevationSymbolType3,
		kElevationSymbolType4
	} ElevationSymbolType;

	CElevationSymbolDrawCFG();
	virtual ~CElevationSymbolDrawCFG();
	CElevationSymbolDrawCFG& operator = (CElevationSymbolDrawCFG& cfg);
	
	//----------------------------------------------------------------
	int							getType() const
	{ return m_nType; }
	BOOL					getFill() const
	{ return m_bFill; }
	int							getDiameter() const
	{ return m_nDiameter; }

	CString					getTextStyle() const
	{ return m_TextStyle.getStyle(); }
	Adesk::UInt16	  getTextHeight() const
	{ return m_TextStyle.getHeight(); }
	
	CString					getSymLayer() const
	{ return m_SymLayerColor.getLayer(); }
	Adesk::UInt16	  getSymColor() const
	{ return m_SymLayerColor.getColor(); }
	CString					getTxtLayer() const
	{ return m_TxtLayerColor.getLayer(); }
	Adesk::UInt16	  getTxtColor() const
	{ return m_TxtLayerColor.getColor(); }

	//----------------------------------------------------------------
	void						setType(const int nType)
	{ m_nType = nType; }
	void						setFill(const BOOL bFill)
	{ m_bFill = bFill; }
	void						setDiameter(const int nDiameter)
	{ m_nDiameter = nDiameter; }

	void						setTextStyle(const CString szStyle)
	{ m_TextStyle.setStyle(szStyle); }
	void						setTextHeight(const Adesk::UInt16 nHeight)
	{ m_TextStyle.setHeight(nHeight); }

	void						setSymLayer(const CString szLayer)
	{ m_SymLayerColor.setLayer(szLayer); }
	void						setSymColor(const Adesk::UInt16 nColor)
	{ m_SymLayerColor.setColor(nColor); }
	void						setTxtLayer(const CString szLayer)
	{ m_TxtLayerColor.setLayer(szLayer); }
	void						setTxtColor(const Adesk::UInt16 nColor)
	{ m_TxtLayerColor.setColor(nColor); }

private:
	int							m_nType;							// 타이틀 심볼 유형
	BOOL					m_bFill;								// Symbol  Fill On/Off
	int							m_nDiameter;					// Diameter

	CpTextStyle			m_TextStyle;
	
	CpLayerColor		m_SymLayerColor;			 // 심볼 레이어/색상 클래스
	CpLayerColor		m_TxtLayerColor;			 // 문자 레이어/색상 클래스
};

#endif // __ELEVATIONSYMBOLDRAWCFG__H__INCLUDED