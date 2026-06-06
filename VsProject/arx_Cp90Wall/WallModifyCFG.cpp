// WallModifyCFG.cpp

#include "stdafx.h"
#include "WallModifyCFG.h"

CWallModifyCFG::CWallModifyCFG()
{
}

CWallModifyCFG::~CWallModifyCFG()
{
}


CWallModifyCFG& CWallModifyCFG::operator = (CWallModifyCFG& cfg)
{
	m_nMethod = cfg.m_nMethod;
	m_nTrimWidth = cfg.m_nTrimWidth;
	m_bDiffWall = cfg.m_bDiffWall;
	m_nTrimType = cfg.m_nTrimType;

	return *this;
}