// ErasePurgeCFG.cpp

#include "stdafx.h"
#include "ErasePurgeCFG.h"

CErasePurgeCFG::CErasePurgeCFG()
{
}

CErasePurgeCFG::~CErasePurgeCFG()
{
}


CErasePurgeCFG& CErasePurgeCFG::operator = (CErasePurgeCFG& cfg)
{
	m_nOption = cfg.m_nOption;
	m_nSelect = cfg.m_nSelect;
	m_bTotalSelect = cfg.m_bTotalSelect;

	return *this;
}