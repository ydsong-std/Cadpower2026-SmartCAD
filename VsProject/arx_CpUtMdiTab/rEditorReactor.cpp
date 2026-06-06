//////////////////////////////////////////////////////////////////////////////
// AcEditorReactor reactors, created by  [5/17/2002], , 

#include "StdAfx.h"
#include "StdArx.h"
#include "CpAoMdiTab.h"

extern CpAoMdiTab* gpDlgBar;

//-----------------------------------------------------------------------------
CpAoEditorReactor::CpAoEditorReactor(const bool autoInitAndRelease)
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - () called."));  
#endif // OARXWIZDEBUG
	m_autoInitAndRelease = autoInitAndRelease;
	if (m_autoInitAndRelease)
		if (NULL != acedEditor)
			acedEditor->addReactor(this);
		else
			m_autoInitAndRelease = false;
}

//-----------------------------------------------------------------------------
CpAoEditorReactor::~CpAoEditorReactor()
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpAoEditorReactor::~CpAoEditorReactor() called."));  
#endif // OARXWIZDEBUG
	if (m_autoInitAndRelease)
		if (NULL != acedEditor)
			acedEditor->removeReactor(this);
}

//-----------------------------------------------------------------------------
void CpAoEditorReactor::saveComplete(AcDbDatabase* x0,
                                     const TCHAR* pActualName)  
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpAoEditorReactor::saveComplete() called."));  
#endif // OARXWIZDEBUG

	// TODO: implement this function.
	if (gpDlgBar) {
		gpDlgBar->m_ctrlTab.Update();
		gpDlgBar->SelectTab(g_pDocVars->docData().m_nIndex); // added by lado
	}
}

