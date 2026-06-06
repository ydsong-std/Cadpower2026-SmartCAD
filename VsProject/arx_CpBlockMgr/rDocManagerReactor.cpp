/////////////////////////////////////////////
// AcApDocManagerReactor reactors.

#include "StdAfx.h"
#include "StdArx.h"
#include "Resource.h"
#include "BlockMgrDlg.h"

extern CBlockMgrDlg *pDlg;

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

void CpDocMgrReactor::documentBecameCurrent(AcApDocument* x0) 
{
	// TODO: implement this function.
//	if (pDlg) pDlg->RefreshList();
	if (pDlg) {
		pDlg->ClearData();
		pDlg->m_lcBlock.Init(x0->database());
	}
}

