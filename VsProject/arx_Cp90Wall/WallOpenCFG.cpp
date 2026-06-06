// WallOpenCFG.cpp

#include "stdafx.h"
#include "WallOpenCFG.h"

CWallOpenCFG::CWallOpenCFG()
{
}

CWallOpenCFG::~CWallOpenCFG()
{
}


CWallOpenCFG& CWallOpenCFG::operator = (CWallOpenCFG& cfg)
{
	m_nWidth = cfg.m_nWidth;
	m_nMethod = cfg.m_nMethod;
	m_nDist = cfg.m_nDist;
	m_nTrimType = cfg.m_nTrimType;
	m_dTrimWidth = cfg.m_dTrimWidth; // added by lado

	return *this;
}