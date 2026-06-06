// SiteDrawCFG.cpp

#include "stdafx.h"
#include "aced.h"
#include "SiteDrawCFG.h"

CSiteDrawCFG::CSiteDrawCFG()
{
}

CSiteDrawCFG::~CSiteDrawCFG()
{
}


CSiteDrawCFG& CSiteDrawCFG::operator = (CSiteDrawCFG& cfg)
{
	m_nMethod = cfg.m_nMethod;
	m_nTableType = cfg.m_nTableType;
	m_bRevision = cfg.m_bRevision;
	m_nArea = cfg.m_nArea;
	m_nUnit = cfg.m_nUnit;
	m_nPrecision = cfg.m_nPrecision;

	m_TextStyle = cfg.m_TextStyle;

	m_SitLayerColor = cfg.m_SitLayerColor;
	m_TexLayerColor = cfg.m_TexLayerColor;

	return *this;
}