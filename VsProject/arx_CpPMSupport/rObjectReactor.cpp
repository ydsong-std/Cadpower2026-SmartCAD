/////////////////////////////////////////////
// AcDbObjectReactor reactors.

#include "StdAfx.h"
#include "StdArx.h"
#include "XRecFunc.h"
#include "SummaryFunc.h"

void CpSummaryObjectReactor::modified(const AcDbObject* dbObj)
{
	// TODO: implement this function.
	acutPrintf(_T("\n>> Reactor OK !!")); 

//	AcDbDatabase* pDB = dbObj->database();
	struct resbuf *pRb;
	if (!GetXRec(_T("CP_DWGFORM_REGISTERED"), &pRb)) return; 

	AcDbObjectId idForm;
	acdbGetObjectId(idForm, pRb->resval.rlname);
	ads_relrb(pRb);

	PutDWGProps2FormData(idForm);
}

