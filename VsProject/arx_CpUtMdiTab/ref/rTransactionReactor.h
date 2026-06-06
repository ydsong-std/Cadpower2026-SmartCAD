//////////////////////////////////////////////////////////////////////////////
// AcTransactionReactor reactors, created by  [5/16/2002], , 

#if !defined(ARX__RTRANSACTIONREACTOR_H__20020516_180635)
#define ARX__RTRANSACTIONREACTOR_H__20020516_180635

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "actrans.h"


class CpAoTransactionReactor : public AcTransactionReactor
{
public:

	// Constructor / Destructor
	CpAoTransactionReactor(const bool storeInDocVars = true, AcApDocument* pDoc = curDoc());
	virtual ~CpAoTransactionReactor();

	//{{AFX_ARX_METHODS(CpAoTransactionReactor)
	//}}AFX_ARX_METHODS

private:
	// Pointer to the document this reactor instance belongs to.
	AcApDocument* m_pDoc;
};



#endif // !defined(ARX__RTRANSACTIONREACTOR_H__20020516_180635)