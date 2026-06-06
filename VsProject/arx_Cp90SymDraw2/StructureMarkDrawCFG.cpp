// StructureMarkDrawCFG.cpp

#include "stdafx.h"
#include "StructureMarkDrawCFG.h"

CStructureMarkDrawCFG::CStructureMarkDrawCFG()
{
}

CStructureMarkDrawCFG::~CStructureMarkDrawCFG()
{
}


CStructureMarkDrawCFG& CStructureMarkDrawCFG::operator = (CStructureMarkDrawCFG& cfg)
{
	m_nType = cfg.m_nType;
	m_nSubType = cfg.m_nSubType;
	m_bGroup = cfg.m_bGroup;	
	
	m_TextStyle = cfg.m_TextStyle;
	
	m_SymLayerColor = cfg.m_SymLayerColor;
	m_TxtLayerColor = cfg.m_TxtLayerColor;

	return *this;
}