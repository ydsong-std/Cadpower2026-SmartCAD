// WallDrawCFG.cpp

#include "stdafx.h"
#include "aced.h"
#include "WallDrawCFG.h"

CWallDrawCFG::CWallDrawCFG()
{
}

CWallDrawCFG::~CWallDrawCFG()
{
}


CWallDrawCFG& CWallDrawCFG::operator = (CWallDrawCFG& cfg)
{
	m_nWallTypePos		= cfg.m_nWallTypePos;
	m_nTopFinPos		= cfg.m_nTopFinPos;
	m_nTopFin			= cfg.m_nTopFin;
	m_nOutThk			= cfg.m_nOutThk;
	m_nSpcThk			= cfg.m_nSpcThk;
	m_nInThk			= cfg.m_nInThk;
	m_nBotFinPos		= cfg.m_nBotFinPos;
	m_nBotFin			= cfg.m_nBotFin;
	m_nCenLocPos		= cfg.m_nCenLocPos;
	m_nCenLocValue		= cfg.m_nCenLocValue;
	m_nDrawMethod		= cfg.m_nDrawMethod;
	m_bAutoBreak		= cfg.m_bAutoBreak;
	m_bMessageOnOff		= cfg.m_bMessageOnOff;
	
	m_szFinLayer		= cfg.m_szFinLayer;
	m_nFinColor			= cfg.m_nFinColor;
	m_szColLayer		= cfg.m_szColLayer;
	m_nColColor			= cfg.m_nColColor;
	m_szWalLayer		= cfg.m_szWalLayer;
	m_nWalColor			= cfg.m_nWalColor;

	return *this;
}


void CWallDrawCFG::initList()
{
	m_TopFinList.AddTail(_T("+0"));  
	m_TopFinList.AddTail(_T("+25"));  

	m_BotFinList.AddTail(_T("+0"));  
	m_BotFinList.AddTail(_T("+25"));  
}