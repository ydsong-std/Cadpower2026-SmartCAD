//////////////////////////////////////////////////////////////////////////////
// AcDbDatabaseReactor reactors, created by  [5/16/2002], , 

#if !defined(ARX__RDATABASEREACTOR_H__20020516_180633)
#define ARX__RDATABASEREACTOR_H__20020516_180633

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbmain.h"


class CpAoDocReactorDatabase : public AcDbDatabaseReactor
{
public:

	// Constructor / Destructor
	CpAoDocReactorDatabase(const bool storeInDocVars = true, AcApDocument* pDoc = curDoc());
	virtual ~CpAoDocReactorDatabase();

	//{{AFX_ARX_METHODS(CpAoDocReactorDatabase)
	//}}AFX_ARX_METHODS

private:
	// Pointer to the document this reactor instance belongs to.
	AcApDocument* m_pDoc;
};



#endif // !defined(ARX__RDATABASEREACTOR_H__20020516_180633)