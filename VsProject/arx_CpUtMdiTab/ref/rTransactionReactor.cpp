//////////////////////////////////////////////////////////////////////////////
// AcTransactionReactor reactors, created by  [5/16/2002], , 

#include "StdAfx.h"
#include "StdArx.h"


//-----------------------------------------------------------------------------
CpAoTransactionReactor::CpAoTransactionReactor(const bool storeInDocVars, AcApDocument* pDoc)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - () called.");
#endif // OARXWIZDEBUG

	if (storeInDocVars) {

		assert(DocVars.docData(pDoc).m_pCpAoTransactionReactor == NULL);

		m_pDoc = pDoc;
		m_pDoc->transactionManager()->addReactor(this);
		DocVars.docData(m_pDoc).m_pCpAoTransactionReactor = this;

	} else
		m_pDoc = NULL;
}

//-----------------------------------------------------------------------------
CpAoTransactionReactor::~CpAoTransactionReactor()
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoTransactionReactor::~CpAoTransactionReactor() called.");
#endif // OARXWIZDEBUG

	if (m_pDoc) {
		if (DocVars.docData(m_pDoc).m_pCpAoTransactionReactor)
			DocVars.docData(m_pDoc).m_pCpAoTransactionReactor = NULL;
		m_pDoc->transactionManager()->removeReactor(this);
		m_pDoc = NULL;
	}
}

