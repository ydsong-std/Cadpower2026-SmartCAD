// TitleSymbolDrawCFG.h

#ifndef __TITLESYMBOLDRAWCFG__H__INCLUDED
#define __TITLESYMBOLDRAWCFG__H__INCLUDED

#include "CommonClass.h"

class CTitleSymbolDrawCFG
{
public:
	typedef enum {
		kTitleSymbolType1 = 0,
		kTitleSymbolType2,
		kTitleSymbolType3
	} TitleSymbolType;

	CTitleSymbolDrawCFG();
	virtual ~CTitleSymbolDrawCFG();
	CTitleSymbolDrawCFG& operator = (CTitleSymbolDrawCFG& cfg);
	
	//----------------------------------------------------------------
	int							getType() const
	{ return m_nType; }
	int							getDiameter() const
	{ return m_nDiameter; }
	CString					getDrawingCode() const
	{ return m_szDrawingCode; }
	CString					getDrawingNum() const
	{ return m_szDrawingNum; }
	CString					getDrawingName() const
	{ return m_szDrawingName; }
	
	CString					getTextStyle() const
	{ return titTextStyle.getStyle(); }
	Adesk::UInt16	  getTextHeight() const
	{ return titTextStyle.getHeight(); }

	CString					getSymLayer() const
	{ return symLayerColor.getLayer(); }
	Adesk::UInt16	  getSymColor() const
	{ return symLayerColor.getColor(); }
	CString					getTxtLayer() const
	{ return txtLayerColor.getLayer(); }
	Adesk::UInt16	  getTxtColor() const
	{ return txtLayerColor.getColor(); }

	//----------------------------------------------------------------
	void						setType(const int nType)
	{ m_nType = nType; }
	void						setDiameter(const int nDiameter)
	{ m_nDiameter = nDiameter; }
	void						setDrawingCode(const CString szCode)
	{ m_szDrawingCode = szCode; }
	void						setDrawingNum(const CString szNum)
	{ m_szDrawingNum = szNum; }
	void						setDrawingName(const CString szName)
	{ m_szDrawingName = szName; }

	void						setTextStyle(const CString szStyle)
	{ titTextStyle.setStyle(szStyle); }
	void						setTextHeight(const Adesk::UInt16 nHeight)
	{ titTextStyle.setHeight(nHeight); }

	void						setSymLayer(const CString szLayer)
	{ symLayerColor.setLayer(szLayer); }
	void						setSymColor(const Adesk::UInt16 nColor)
	{ symLayerColor.setColor(nColor); }
	void						setTxtLayer(const CString szLayer)
	{ txtLayerColor.setLayer(szLayer); }
	void						setTxtColor(const Adesk::UInt16 nColor)
	{ txtLayerColor.setColor(nColor); }

private:
	int							m_nType;						// 타이틀 심볼 유형
	int							m_nDiameter;				// 원의 직경
	CString					m_szDrawingCode;		// 도면 코드
	CString					m_szDrawingNum;			// 도면 번호
	CString					m_szDrawingName;		// 도면명

	CpTextStyle			titTextStyle;				// 도면타이틀 문자 유형 클래스

	CpLayerColor		symLayerColor;			 // 심볼 레이어/색상 클래스
	CpLayerColor		txtLayerColor;			 // 문자 레이어/색상 클래스
};

#endif // __TITLESYMBOLDRAWCFG__H__INCLUDED