/////////////////////////////////////////////
// AcDbObjectReactor reactors.

#if !defined(ARX__ROBJECTREACTOR_H__20021202_152421)
#define ARX__ROBJECTREACTOR_H__20021202_152421

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbmain.h"


class CpSummaryObjectReactor : public AcDbObjectReactor
{
public:

	//{{AFX_ARX_METHODS(CpSummaryObjectReactor)
	virtual void modified(const AcDbObject* dbObj);
	//}}AFX_ARX_METHODS

};



#endif // !defined(ARX__ROBJECTREACTOR_H__20021202_152421)