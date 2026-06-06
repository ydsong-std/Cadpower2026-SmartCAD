// SectionSymbolDrawCFG.cpp

#include "stdafx.h"
#include "SectionSymbolDrawCFG.h"

CSectionSymbolDrawCFG::CSectionSymbolDrawCFG()
{
}

CSectionSymbolDrawCFG::~CSectionSymbolDrawCFG()
{
}


CSectionSymbolDrawCFG& CSectionSymbolDrawCFG::operator = (CSectionSymbolDrawCFG& cfg)
{
	m_nType = cfg.m_nType;
	m_szSectionNum = cfg.m_szSectionNum;
	m_szSectionCode = cfg.m_szSectionCode;
	m_szSectionNo = cfg.m_szSectionNo;
	
	m_TextStyle = cfg.m_TextStyle;
	
	m_SymLayerColor = cfg.m_SymLayerColor;
	m_TxtLayerColor = cfg.m_TxtLayerColor;

	return *this;
}