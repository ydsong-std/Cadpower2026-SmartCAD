// LineSymbolDrawCFG.cpp

#include "stdafx.h"
#include "LineSymbolDrawCFG.h"

CLineSymbolDrawCFG::CLineSymbolDrawCFG()
{
}

CLineSymbolDrawCFG::~CLineSymbolDrawCFG()
{
}


CLineSymbolDrawCFG& CLineSymbolDrawCFG::operator = (CLineSymbolDrawCFG& cfg)
{
	m_nType = cfg.m_nType;
	m_nDistA = cfg.m_nDistA;
	m_nDistB = cfg.m_nDistB;
	m_nDistC = cfg.m_nDistC;
	m_nDistD = cfg.m_nDistD;
	symLayerColor = cfg.symLayerColor;

	return *this;
}