
#include "StdAfx.h"

CustPaletteMgr::CustPaletteMgr ()
{
	m_pPalette = NULL;
}

CustPaletteMgr::~CustPaletteMgr () 
{
	if(m_pPalette !=- NULL)
		delete m_pPalette;
}	

void CustPaletteMgr::CreateNew(CString Name, CustPaletteSetMgr* pPalSetMgr)
{
	if(m_pPalette !=- NULL)
		delete m_pPalette;

	m_pPalette = new CustPalette();
	m_pPalette->Create(pPalSetMgr->m_pPaletteSet);
	m_pPalette->SetName(Name);

	pPalSetMgr->m_pPaletteSet->AddPalette(m_pPalette);
}
