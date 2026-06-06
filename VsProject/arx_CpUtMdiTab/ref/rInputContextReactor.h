//////////////////////////////////////////////////////////////////////////////
// AcEdInputContextReactor reactors, created by  [5/17/2002], , 

#if !defined(ARX__RINPUTCONTEXTREACTOR_H__20020517_160541)
#define ARX__RINPUTCONTEXTREACTOR_H__20020517_160541

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "acedinpt.h"


class CpAoEdInputContextReactor : public AcEdInputContextReactor
{
public:

	// Constructor / Destructor
	CpAoEdInputContextReactor(const bool storeInDocVars = true, AcApDocument* pDoc = curDoc());
	virtual ~CpAoEdInputContextReactor();

	//{{AFX_ARX_METHODS(CpAoEdInputContextReactor)
	//}}AFX_ARX_METHODS

private:
	// Pointer to the document this reactor instance belongs to.
	AcApDocument* m_pDoc;
};



#endif // !defined(ARX__RINPUTCONTEXTREACTOR_H__20020517_160541)