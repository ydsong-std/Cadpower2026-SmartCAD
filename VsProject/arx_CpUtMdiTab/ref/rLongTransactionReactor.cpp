//////////////////////////////////////////////////////////////////////////////
// AcApLongTransactionReactor reactors, created by  [5/16/2002], , 

#include "StdAfx.h"
#include "StdArx.h"


//-----------------------------------------------------------------------------
CpAoLongTransaction::CpAoLongTransaction(const bool autoInitAndRelease)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - () called.");
#endif // OARXWIZDEBUG

	m_autoInitAndRelease = autoInitAndRelease;
	if (m_autoInitAndRelease)
		if (NULL != acapLongTransactionManager)
			acapLongTransactionManager->addReactor(this);
		else
			m_autoInitAndRelease = false;
}

//-----------------------------------------------------------------------------
CpAoLongTransaction::~CpAoLongTransaction()
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoLongTransaction::~CpAoLongTransaction() called.");
#endif // OARXWIZDEBUG

	if (m_autoInitAndRelease)
		if (NULL != acapLongTransactionManager)
			acapLongTransactionManager->removeReactor(this);
}

