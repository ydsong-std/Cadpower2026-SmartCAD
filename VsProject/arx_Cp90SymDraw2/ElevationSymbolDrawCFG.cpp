// ElevationSymbolDrawCFG.cpp

#include "stdafx.h"
#include "ElevationSymbolDrawCFG.h"

CElevationSymbolDrawCFG::CElevationSymbolDrawCFG()
{
}

CElevationSymbolDrawCFG::~CElevationSymbolDrawCFG()
{
}


CElevationSymbolDrawCFG& CElevationSymbolDrawCFG::operator = (CElevationSymbolDrawCFG& cfg)
{
	m_nType = cfg.m_nType;
	m_bFill = cfg.m_bFill;
	m_nDiameter = cfg.m_nDiameter;
	
	m_TextStyle = cfg.m_TextStyle;
	
	m_SymLayerColor = cfg.m_SymLayerColor;
	m_TxtLayerColor = cfg.m_TxtLayerColor;

	return *this;
}