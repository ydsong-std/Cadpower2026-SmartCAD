//////////////////////////////////////////////////////////////////////////////
// AcApLongTransactionReactor reactors, created by  [5/16/2002], , 

#if !defined(ARX__RLONGTRANSACTIONREACTOR_H__20020516_180635)
#define ARX__RLONGTRANSACTIONREACTOR_H__20020516_180635

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbltrans.h"
#include "lngtrans.h"


class CpAoLongTransaction : public AcApLongTransactionReactor
{
public:

	// Constructor / Destructor
	CpAoLongTransaction(const bool autoInitAndRelease = true);
	virtual ~CpAoLongTransaction();

	//{{AFX_ARX_METHODS(CpAoLongTransaction)
	//}}AFX_ARX_METHODS

private:
	// Auto initialization and release flag.
	bool m_autoInitAndRelease;
};



#endif // !defined(ARX__RLONGTRANSACTIONREACTOR_H__20020516_180635)