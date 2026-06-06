//////////////////////////////////////////////////////////////////////////////
// AcApDocManagerReactor reactors, created by  [5/16/2002], , 

#if !defined(ARX__RDOCMANAGERREACTOR1_H__20020516_135247)
#define ARX__RDOCMANAGERREACTOR1_H__20020516_135247

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "acdocman.h"


class CpAoDocReactor : public AcApDocManagerReactor
{
public:

	// Constructor / Destructor
	CpAoDocReactor(const bool autoInitAndRelease = true);
	virtual ~CpAoDocReactor();

	//{{AFX_ARX_METHODS(CpAoDocReactor)
	virtual void documentCreated(AcApDocument* pDocCreating);
	virtual void documentDestroyed(const char* fileName);
	//}}AFX_ARX_METHODS

private:
	// Auto initialization and release flag.
	bool m_autoInitAndRelease;
};



#endif // !defined(ARX__RDOCMANAGERREACTOR_H__20020516_135247)