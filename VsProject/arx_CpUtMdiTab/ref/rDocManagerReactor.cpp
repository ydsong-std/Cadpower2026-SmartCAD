//////////////////////////////////////////////////////////////////////////////
// AcApDocManagerReactor reactors, created by  [5/16/2002], , 

#include "StdAfx.h"
#include "StdArx.h"
#include "CpAoMdiTab.h"

extern CpAoMdiTab* gpDlgBar;
//extern CpAoDocReactor* gpDocReactor;

//-----------------------------------------------------------------------------
CpAoDocReactor::CpAoDocReactor(const bool autoInitAndRelease)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - () called.");
#endif // OARXWIZDEBUG

	m_autoInitAndRelease = autoInitAndRelease;
	if (m_autoInitAndRelease)
		if (NULL != acDocManager)
			acDocManager->addReactor(this);
		else
			m_autoInitAndRelease = false;
}

//-----------------------------------------------------------------------------
CpAoDocReactor::~CpAoDocReactor()
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoDocReactor::~CpAoDocReactor() called.");
#endif // OARXWIZDEBUG

	if (m_autoInitAndRelease)
		if (NULL != acDocManager)
			acDocManager->removeReactor(this);
}

//-----------------------------------------------------------------------------
void CpAoDocReactor::documentDestroyed(const char* fileName)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoDocReactor::documentDestroyed() called.");
#endif // OARXWIZDEBUG

	// TODO: implement this function.
	//AfxMessageBox("Destroy");
	if (gpDlgBar) {
		gpDlgBar->Update();
	}
}

//-----------------------------------------------------------------------------
void CpAoDocReactor::documentCreated(AcApDocument* pDocCreating)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoDocReactor::documentCreated() called.");
#endif // OARXWIZDEBUG

	// TODO: implement this function.
	if (gpDlgBar) {
		gpDlgBar->Update();
	}
	// AfxMessageBox("create");


}

