// SectionSymbolDrawCFG.h

#ifndef __SECTIONSYMBOLDRAWCFG__H__INCLUDED
#define __SECTIONSYMBOLDRAWCFG__H__INCLUDED

#include "CommonClass.h"

class CSectionSymbolDrawCFG
{
public:
	typedef enum {
		kSectionSymbolType1 = 0,
		kSectionSymbolType2,
		kSectionSymbolType3,
		kSectionSymbolType4,
		kSectionSymbolType5,
		kSectionSymbolType6,
		kSectionSymbolType7,
		kSectionSymbolType8
	} SectionSymbolType;

	CSectionSymbolDrawCFG();
	virtual ~CSectionSymbolDrawCFG();
	CSectionSymbolDrawCFG& operator = (CSectionSymbolDrawCFG& cfg);
	
	//----------------------------------------------------------------
	int							getType() const
	{ return m_nType; }
	CString					getSectionNum() const
	{ return m_szSectionNum; }
	CString					getSectionCode() const
	{ return m_szSectionCode; }
	CString					getSectionNo() const
	{ return m_szSectionNo; }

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
	void						setSectionNum(const CString szNum)
	{ m_szSectionNum = szNum; }
	void						setSectionCode(const CString szCode)
	{ m_szSectionCode = szCode; }
	void						setSectionNo(const CString szNo)
	{ m_szSectionNo = szNo; }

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
	CString					m_szSectionNum;				 // Section Number
	CString					m_szSectionCode;				 // Section Code
	CString					m_szSectionNo;					  // Section No

	CpTextStyle			m_TextStyle;
	
	CpLayerColor		m_SymLayerColor;			 // 심볼 레이어/색상 클래스
	CpLayerColor		m_TxtLayerColor;			 // 문자 레이어/색상 클래스
};

#endif // __SECTIONSYMBOLDRAWCFG__H__INCLUDED