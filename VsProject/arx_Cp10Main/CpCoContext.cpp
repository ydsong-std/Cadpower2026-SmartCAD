// CpCoContext.cpp: implementation of the CpCoContext class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpCoContext.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



 
extern  HINSTANCE _hdllInstance;
HINSTANCE hResFile = NULL;



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpCoContext::CpCoContext(CString strResFile, CString strResName, const AcRxClass *pClass)
{
	m_strResFile = strResFile;	//리소스 파일이름.

	if (pClass == NULL)
		m_strClass = _T("");
	else 
		m_strClass = pClass->name();	//적용될 클래스..

	hResFile = LoadLibrary(m_strResFile);
	if (!hResFile) {
		FreeLibrary(hResFile);
		return;
	}

    //acDocManager->pushResourceHandle(hResFile);
	acDocManager->pushAcadResourceHandle();
    m_pMenu = new CMenu;
	m_pMenu->LoadMenu(strResName);

	FreeLibrary(hResFile);
    acDocManager->popResourceHandle();
}

CpCoContext::~CpCoContext()
{
   if (m_pMenu) {
        delete m_pMenu;
    }
}


void* CpCoContext::getMenuContext(const AcRxClass *pClass, const AcDbObjectIdArray& ids)
{
    m_tempHMenu = m_pMenu->GetSubMenu(0)->GetSafeHmenu();
    return &m_tempHMenu;    
}

// This function is called when user selects a ARX added item
// The cmdIndex is the ID of the menu item as supplied by ARX app.
void CpCoContext::onCommand(Adesk::UInt32 cmdIndex)
{
	hResFile = LoadLibrary(m_strResFile);
	if (!hResFile) {
		FreeLibrary(hResFile);
		return;
	}

	CString cmd;
	TCHAR buf[128]; 

	MENUITEMINFO mii;
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_TYPE | MIIM_ID | MIIM_SUBMENU;
	mii.fType = MFT_STRING;
	mii.dwTypeData = buf;
	mii.cch = 128;

    //acDocManager->pushResourceHandle(hResFile);
	acDocManager->pushAcadResourceHandle();

    // display the command prompt again.
    acedPostCommandPrompt();
	
	m_pMenu->GetMenuItemInfo(cmdIndex, &mii);	
	cmd.LoadString(mii.wID);
	cmd += _T(" "); 
    icedPostCommand(cmd);  

	FreeLibrary(hResFile);
    acDocManager->popResourceHandle();
}

// Change the state of the menu items here. This function is
// called by AutoCAD just before querying the app for the context menu
void CpCoContext::OnUpdateMenu()
{
//	일단 기능 없음.
//    m_pMenu->EnableMenuItem(ID_CIRCLE_ITEM1,MF_GRAYED);
//    m_pMenu->EnableMenuItem(ID_CIRCLE_SUB_ITEM1,MF_GRAYED);
}







