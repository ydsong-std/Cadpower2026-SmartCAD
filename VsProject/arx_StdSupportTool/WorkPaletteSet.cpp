#include "StdAfx.h"
#include "WorkPaletteSet.h"

IMPLEMENT_DYNCREATE(CustPaletteSet, CAdUiPaletteSet)

BEGIN_MESSAGE_MAP(CustPaletteSet, CAdUiPaletteSet)
END_MESSAGE_MAP()

CustPaletteSet::CustPaletteSet(){

}

CustPaletteSet::~CustPaletteSet(){
	
}

void CustPaletteSet::GetMinimumSize(CSize& size)
{
	CAdUiPaletteSet::GetMinimumSize(size);
}

void CustPaletteSet::GetMaximumSize(CSize& size)
{
	CAdUiPaletteSet::GetMaximumSize(size);
}

// Create a paletteSet
void CustPaletteSet::CreateNew(CString Name, CRect rect)
{
	this->Create(Name.GetBuffer(Name.GetLength()-1),WS_OVERLAPPED|WS_DLGFRAME,rect,acedGetAcadFrame(), PSS_EDIT_NAME|PSS_PROPERTIES_MENU|PSS_AUTO_ROLLUP|PSS_CLOSE_BUTTON );
}
