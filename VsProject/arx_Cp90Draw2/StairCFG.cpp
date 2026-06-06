// StairCFG.cpp

#include "stdafx.h"
#include "aced.h"
#include "StairCFG.h"

CStairCFG::CStairCFG()
{
}

CStairCFG::~CStairCFG()
{
}


CStairCFG& CStairCFG::operator = (CStairCFG& cfg)
{
	m_nStairType = cfg.m_nStairType;			// 계단 유형
	m_nStairCategory = cfg.m_nStairCategory;	// 계단 유형 (Plan/Elevation/Section)
	m_nDirection = cfg.m_nDirection;			// 방향
	m_nLandingWidth = cfg.m_nLandingWidth;		// 계단참의 폭
	m_nTreadWidth = cfg.m_nTreadWidth;			// 디딤판의 폭
	m_nTreadNumber = cfg.m_nTreadNumber;		// 디딤판의 갯수
	m_nLandingType = cfg.m_nLandingType;		// 계단참 유형
	m_nSlabThick = cfg.m_nSlabThick;			// 슬라브 두께
	m_nFinishThk1 = cfg.m_nFinishThk1;			// 마감 두께 1
	m_nFinishThk2 = cfg.m_nFinishThk2;			// 마감 두께 2
	m_bHandRail = cfg.m_bHandRail;				// 핸드 레일 여부
	m_nHandRailType = cfg.m_nHandRailType;		// 핸들 레일 유형
	m_bNonSlip = cfg.m_bNonSlip;				// 논슬립 여부
	m_nNonSlipType = cfg.m_nNonSlipType;		// 논슬립 유형
	m_nGapWidth = cfg.m_nGapWidth;				// Gap Width

	m_stairTextStyle = cfg.m_stairTextStyle;	// 계단 문자 유형 클래스

	m_stairLayerColor = cfg.m_stairLayerColor;	// 계단 레이어/색상 클래스
	m_symbolLayerColor = cfg.m_symbolLayerColor;// 심볼 레이어/색상 클래스	
	m_textLayerColor = cfg.m_textLayerColor;	// 문자 레이어/색상 클래스

	return *this;
}