#include "StdAfx.h"
#include "StdArx.h"

// The one and only document manager object
// You can use the DocVars object to retrieve
// document specific data throughout your application
//AsdkDataManager<CDocData> DocVars;
AsdkDataManager<CDocData>* g_pDocVars = NULL; // modified by lado


//
// Implementation of the document data class.
//
CDocData::CDocData()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_DATA_INIT(CDocData)
//	m_pCpAoDocReactorDatabase = NULL;
//	m_pCpAoTransactionReactor = NULL;
//	m_pCpAoEdInputContextReactor = NULL;
	//}}AFX_ARX_DATA_INIT

	// TODO: add your own initialization.
	m_nIndex = -1;
}

CDocData::CDocData(int n) : m_nIndex(n)
{
	
}

CDocData::CDocData(const CDocData &data)
{
	// TODO: add your own initialization.
}

CDocData::~CDocData()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_DATA_DEL(CDocData)
//	if (m_pCpAoDocReactorDatabase) delete m_pCpAoDocReactorDatabase;
//	if (m_pCpAoTransactionReactor) delete m_pCpAoTransactionReactor;
//	if (m_pCpAoEdInputContextReactor) delete m_pCpAoEdInputContextReactor;
	//}}AFX_ARX_DATA_DEL

	// TODO: clean up.

}
