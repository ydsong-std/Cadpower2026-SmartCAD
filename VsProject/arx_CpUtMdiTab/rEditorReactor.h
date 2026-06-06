//////////////////////////////////////////////////////////////////////////////
// AcEditorReactor reactors, created by  [5/17/2002], , 

#if !defined(ARX__REDITORREACTOR1_H__20020517_160541)
#define ARX__REDITORREACTOR1_H__20020517_160541

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbidmap.h"
#include "aced.h"


class CpAoEditorReactor : public AcEditorReactor
{
public:

	// Constructor / Destructor
	CpAoEditorReactor(const bool autoInitAndRelease = true);
	virtual ~CpAoEditorReactor();

	//{{AFX_ARX_METHODS(CpAoEditorReactor)
	virtual void saveComplete(AcDbDatabase* x0,
	                          const TCHAR* pActualName);  
	//}}AFX_ARX_METHODS

private:
	// Auto initialization and release flag.
	bool m_autoInitAndRelease;
};



#endif // !defined(ARX__REDITORREACTOR_H__20020517_160541)