/////////////////////////////////////////////
// AcApDocManagerReactor reactors.

#if !defined(ARX__RDOCMANAGERREACTOR_H__20030602_195041)
#define ARX__RDOCMANAGERREACTOR_H__20030602_195041

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "acdocman.h"


class CpDocMgrReactor : public AcApDocManagerReactor
{
public:

	// Constructor / Destructor
	CpDocMgrReactor(const bool autoInitAndRelease = true);
	virtual ~CpDocMgrReactor();

	//{{AFX_ARX_METHODS(CpDocMgrReactor)
	virtual void documentBecameCurrent(AcApDocument* x0) ;
	//}}AFX_ARX_METHODS

private:
	// Auto initialization and release flag.
	bool m_autoInitAndRelease;
};



#endif // !defined(ARX__RDOCMANAGERREACTOR_H__20030602_195041)