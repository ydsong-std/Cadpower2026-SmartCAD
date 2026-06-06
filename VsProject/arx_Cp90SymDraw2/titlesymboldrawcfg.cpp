// TitleSymbolDrawCFG.cpp

#include "stdafx.h"
#include "TitleSymbolDrawCFG.h"

CTitleSymbolDrawCFG::CTitleSymbolDrawCFG()
{
}

CTitleSymbolDrawCFG::~CTitleSymbolDrawCFG()
{
}


CTitleSymbolDrawCFG& CTitleSymbolDrawCFG::operator = (CTitleSymbolDrawCFG& cfg)
{
	m_nType = cfg.m_nType;
	m_nDiameter = cfg.m_nDiameter;
	m_szDrawingCode = cfg.m_szDrawingCode;
	m_szDrawingNum = cfg.m_szDrawingNum;
	m_szDrawingName = cfg.m_szDrawingName;
	titTextStyle = cfg.titTextStyle;
	symLayerColor = cfg.symLayerColor;
	txtLayerColor = cfg.txtLayerColor;

	return *this;
}