// StructureMarkDrawCFG.h

#ifndef __STRUCTUREMARKDRAWCFG__H__INCLUDED
#define __STRUCTUREMARKDRAWCFG__H__INCLUDED

#include "CommonClass.h"

class CStructureMarkDrawCFG
{
public:
	typedef enum {
		kStructureMarkType1 = 0,
		kStructureMarkType2,
		kStructureMarkType3,
		kStructureMarkType4,
		kStructureMarkType5,
		kStructureMarkType6
	} StructureMarkType;

	typedef enum {
		kStructureMarkSubType1 = 0,
		kStructureMarkSubType2,
		kStructureMarkSubType3,
		kStructureMarkSubType4,
		kStructureMarkSubType5,
		kStructureMarkSubType6
	} StructureMarkSubType;

	CStructureMarkDrawCFG();
	virtual ~CStructureMarkDrawCFG();
	CStructureMarkDrawCFG& operator = (CStructureMarkDrawCFG& cfg);
	
	//----------------------------------------------------------------
	int							getType() const
	{ return m_nType; }
	int							getSubType() const
	{ return m_nSubType; }
	BOOL					getGroup() const
	{ return m_bGroup; }
	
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
	void						setSubType(const int nSubType)
	{ m_nSubType = nSubType; }
	void						setGroup(const BOOL bGroup)
	{ m_bGroup = bGroup; }
	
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
	int							m_nType;							// 심볼 유형1
	int							m_nSubType;						// 심볼 유형2
	BOOL					m_bGroup;						 // Group Number
	
	CpTextStyle			m_TextStyle;
	
	CpLayerColor		m_SymLayerColor;			 // 심볼 레이어/색상 클래스
	CpLayerColor		m_TxtLayerColor;			 // 문자 레이어/색상 클래스
};

#endif // __STRUCTUREMARKDRAWCFG__H__INCLUDED