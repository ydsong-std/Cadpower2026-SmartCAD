//////////////////////////////////////////////////////////////////////////////
// AcEdInputContextReactor reactors, created by  [5/17/2002], , 

#include "StdAfx.h"
#include "StdArx.h"


//-----------------------------------------------------------------------------
CpAoEdInputContextReactor::CpAoEdInputContextReactor(const bool storeInDocVars, AcApDocument* pDoc)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - () called.");
#endif // OARXWIZDEBUG

	if (storeInDocVars) {

		assert(DocVars.docData(pDoc).m_pCpAoEdInputContextReactor == NULL);

		m_pDoc = pDoc;
		m_pDoc->inputPointManager()->addInputContextReactor(this);
		DocVars.docData(m_pDoc).m_pCpAoEdInputContextReactor = this;

	} else
		m_pDoc = NULL;
}

//-----------------------------------------------------------------------------
CpAoEdInputContextReactor::~CpAoEdInputContextReactor()
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoEdInputContextReactor::~CpAoEdInputContextReactor() called.");
#endif // OARXWIZDEBUG

	if (m_pDoc) {
		if (DocVars.docData(m_pDoc).m_pCpAoEdInputContextReactor)
			DocVars.docData(m_pDoc).m_pCpAoEdInputContextReactor = NULL;
		m_pDoc->inputPointManager()->removeInputContextReactor(this);
		m_pDoc = NULL;
	}
}

