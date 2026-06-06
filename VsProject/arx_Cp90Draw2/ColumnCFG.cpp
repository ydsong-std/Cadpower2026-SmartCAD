// ColumnCFG.cpp

#include "stdafx.h"
#include "aced.h"
#include "ColumnCFG.h"

CColumnCFG::CColumnCFG()
{
}

CColumnCFG::~CColumnCFG()
{
}


CColumnCFG& CColumnCFG::operator = (CColumnCFG& cfg)
{
	// 기둥 유형
	m_nType = cfg.m_nType;
	// 기둥 크기 (A)
	m_nHorSize = cfg.m_nHorSize;				
	// 기둥 크기 (B)
	m_nVerSize = cfg.m_nVerSize;				
	// 기둥 위치 (X)
	m_nHorPos = cfg.m_nHorPos;				
	// 기둥 위치 (Y)
	m_nVerPos = cfg.m_nVerPos;				
	// 리스트 위치
	m_nListPos = cfg.m_nListPos;
	// 철골 높이
	m_nStlHeight = cfg.m_nStlHeight;		 
	// 철골 폭
	m_nStlWidth = cfg.m_nStlWidth;
	// 철골 웨브 두께
	m_nStlWeb = cfg.m_nStlWeb;
	// 철골 플랜지 두께
	m_nStlFlange = cfg.m_nStlFlange;
	// 마감 여부
	m_bFinish = cfg.m_bFinish;
	// 마감 두께
	m_nFinish = cfg.m_nFinish;
	// 해치 여부
	m_bHatch = cfg.m_bHatch;
	// 해치 두께
	m_nHatch = cfg.m_nHatch;
	// 기둥회전각도 여부
	m_bColRotate = cfg.m_bColRotate;
	// 기둥회전 각도
	m_nColRotate = cfg.m_nColRotate;
	// 철골회전각도 여부
	m_bStlRotate = cfg.m_bStlRotate;
	// 철골회전각도
	m_nStlRotate = cfg.m_nStlRotate;
	// 벽체 자동 절단 여부
	m_bAutoBreak = cfg.m_bAutoBreak;
	// 그리기 방법
	m_nMethod = cfg.m_nMethod;

	// 기둥 레이어 & 색상
	m_ColLayerColor = cfg.m_ColLayerColor;
	// 마감선 레이어 & 색상
	m_FinLayerColor = cfg.m_FinLayerColor;
	// 철골 레이어 & 색상
	m_StlLayerColor = cfg.m_StlLayerColor;
	// 해치 레이어 & 색상
	m_HatLayerColor = cfg.m_HatLayerColor;

	return *this;
}

