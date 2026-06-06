// LineSymbolDrawCFG.h

#ifndef __LINESYMBOLDRAWCFG__H__INCLUDED
#define __LINESYMBOLDRAWCFG__H__INCLUDED

#include "CommonClass.h"

class CLineSymbolDrawCFG
{
public:
	typedef enum {
		kLineSymbolType1 = 0,
		kLineSymbolType2,
		kLineSymbolType3,
		kLineSymbolType4,
		kLineSymbolType5
	} LineSymbolType;

	CLineSymbolDrawCFG();
	virtual ~CLineSymbolDrawCFG();
	CLineSymbolDrawCFG& operator = (CLineSymbolDrawCFG& cfg);
	
	//----------------------------------------------------------------
	int							getType() const
	{ return m_nType; }
	int							getDistA() const
	{ return m_nDistA; }
	int							getDistB() const
	{ return m_nDistB; }
	int							getDistC() const
	{ return m_nDistC; }
	int							getDistD() const
	{ return m_nDistD;}
	
	CString					getSymLayer() const
	{ return symLayerColor.getLayer(); }
	Adesk::UInt16	  getSymColor() const
	{ return symLayerColor.getColor(); }

	//----------------------------------------------------------------
	void						setType(const int nType)
	{ m_nType = nType; }
	void						setDistA(const int nDist)
	{ m_nDistA = nDist; }
	void						setDistB(const int nDist)
	{ m_nDistB = nDist; }
	void						setDistC(const int nDist)
	{ m_nDistC = nDist; }
	void						setDistD(const int nDist)
	{ m_nDistD = nDist; }

	void						setSymLayer(const CString szLayer)
	{ symLayerColor.setLayer(szLayer); }
	void						setSymColor(const Adesk::UInt16 nColor)
	{ symLayerColor.setColor(nColor); }

private:
	int							m_nType;						// 타이틀 심볼 유형
	int							m_nDistA;					   // 간격 A
	int							m_nDistB;						// 간격 B
	int							m_nDistC;						// 높이 C
	int							m_nDistD;						// 높이 D
	
	CpLayerColor		symLayerColor;			 // 심볼 레이어/색상 클래스
};

#endif // __LINESYMBOLDRAWCFG__H__INCLUDED