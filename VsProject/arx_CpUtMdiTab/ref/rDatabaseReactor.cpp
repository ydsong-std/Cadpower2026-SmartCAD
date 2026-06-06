//////////////////////////////////////////////////////////////////////////////
// AcDbDatabaseReactor reactors, created by  [5/16/2002], , 

#include "StdAfx.h"
#include "StdArx.h"


//-----------------------------------------------------------------------------
CpAoDocReactorDatabase::CpAoDocReactorDatabase(const bool storeInDocVars, AcApDocument* pDoc)
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - () called.");
#endif // OARXWIZDEBUG

	if (storeInDocVars) {

		assert(DocVars.docData(pDoc).m_pCpAoDocReactorDatabase == NULL);

		m_pDoc = pDoc;
		m_pDoc->database()->addReactor(this);
		DocVars.docData(m_pDoc).m_pCpAoDocReactorDatabase = this;

	} else
		m_pDoc = NULL;
}

//-----------------------------------------------------------------------------
CpAoDocReactorDatabase::~CpAoDocReactorDatabase()
{
#ifdef OARXWIZDEBUG
	acutPrintf ("\nOARXWIZDEBUG - CpAoDocReactorDatabase::~CpAoDocReactorDatabase() called.");
#endif // OARXWIZDEBUG

	if (m_pDoc) {
		if (DocVars.docData(m_pDoc).m_pCpAoDocReactorDatabase)
			DocVars.docData(m_pDoc).m_pCpAoDocReactorDatabase = NULL;
		m_pDoc->database()->removeReactor(this);
		m_pDoc = NULL;
	}
}

