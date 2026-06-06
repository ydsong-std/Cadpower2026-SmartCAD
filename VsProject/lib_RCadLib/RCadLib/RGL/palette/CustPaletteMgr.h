
#pragma once

#include "CustPaletteSetMgr.h"

class RGL_EX_IN CustPaletteMgr 
{
public:
	CustPalette* m_pPalette;

public:
	CustPaletteMgr ();
	~CustPaletteMgr ();

	void CreateNew(CString Name, CustPaletteSetMgr* pPalSetMgr);
};
