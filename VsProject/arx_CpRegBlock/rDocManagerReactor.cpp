/////////////////////////////////////////////
// AcApDocManagerReactor reactors.

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "RegBlockDlg.h"

extern CRegBlockDlg *pDlg;

CpDocMgrReactor::CpDocMgrReactor(const bool autoInitAndRelease)
{
	m_autoInitAndRelease = autoInitAndRelease;
	if (m_autoInitAndRelease)
		if (NULL != acDocManager)
			acDocManager->addReactor(this);
		else
			m_autoInitAndRelease = false;
}

CpDocMgrReactor::~CpDocMgrReactor()
{
	if (m_autoInitAndRelease)
		if (NULL != acDocManager)
			acDocManager->removeReactor(this);
}

#ifndef WM_DMGR_BECAMECURRENT
#define WM_DMGR_BECAMECURRENT (1000 + 102)
#endif

void CpDocMgrReactor::documentBecameCurrent(AcApDocument* x0) 
{
	// TODO: implement this function.
	if (pDlg) pDlg->SendMessage(WM_DMGR_BECAMECURRENT, 0l, (LPARAM)x0);
}

