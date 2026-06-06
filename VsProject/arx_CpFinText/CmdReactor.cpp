
#include "stdafx.h"
#include "cmdreactor.h"

	

void
CCmdReactor::commandEnded(const TCHAR *pCommand)	
{
    // If AutoCAD is shutting down,  then do nothing.
    if (!acdbCurDwg()) return;

    CString command(_T("stretch"));
	if (command.CompareNoCase(pCommand) != 0) return;

    // get entities just operated on
    ads_name sset;
    int err = ads_ssget(_T("p"), NULL, NULL, NULL, sset);	
    if (err != RTNORM) return;

	Adesk::Int32 length;
    ads_sslength(sset, &length);
	if (length > 1L) {
		ads_ssfree(sset);
		return;
	}

    ads_name ename;
	ads_ssname(sset, length-1L, ename);
	ads_ssfree(sset);

    AcDbObjectId objectId;
	Acad::ErrorStatus es;
	es = acdbGetObjectId(objectId, ename);
	if (es != Acad::eOk) return;

	AcDbEntity *pEntity;
	es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
	if (es != Acad::eOk) return;

	if (pEntity->isKindOf(AcDbBlockReference::desc()) != Adesk::kTrue) {
		pEntity->close();
		return;
	}

	BOOL bFinText = FALSE;
	int code, Order;
	int count = 0;
	struct resbuf *pRb, *pb;
	pRb = pEntity->xData(_T("CPFINTEXT"));	
	if (pRb != NULL)
	{
		pb = pRb;
		while (pb)
		{
			if (pb->restype == AcDb::kDxfXdInteger16) {
				if (count == 0) code = pb->resval.rint;
				else if (count == 1) Order = pb->resval.rint;
				count++;
			}
			pb = pb->rbnext;
		}
		ads_relrb(pRb);
		if (Order >= 1 && Order <= 6) bFinText = TRUE;
	}
	else
	{
		pEntity->close();
		return;
	}
	pEntity->close();

	if (bFinText == FALSE) return;

	icedPostCommand(_T("FinTextStretch"));	
    
}






