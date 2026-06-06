// (C) Copyright 1996,1998 by Autodesk, Inc. 
//
// Permission to use, copy, modify, and distribute this software in
// object code form for any purpose and without fee is hereby granted, 
// provided that the above copyright notice appears in all copies and 
// that both that copyright notice and the limited warranty and
// restricted rights notice below appear in all supporting 
// documentation.
//
// AUTODESK PROVIDES THIS PROGRAM "AS IS" AND WITH ALL FAULTS. 
// AUTODESK SPECIFICALLY DISCLAIMS ANY IMPLIED WARRANTY OF
// MERCHANTABILITY OR FITNESS FOR A PARTICULAR USE.  AUTODESK, INC. 
// DOES NOT WARRANT THAT THE OPERATION OF THE PROGRAM WILL BE
// UNINTERRUPTED OR ERROR FREE.
//
// Use, duplication, or disclosure by the U.S. Government is subject to 
// restrictions set forth in FAR 52.227-19 (Commercial Computer
// Software - Restricted Rights) and DFAR 252.227-7013(c)(1)(ii)
// (Rights in Technical Data and Computer Software), as applicable.
//

#include "stdafx.h"

#include "acdb.h"
#include "adslib.h"
#include "rxregsvc.h"
#include "dbents.h"
#include "dbsymtb.h"
#include "acdocman.h"
#include "dropTarget.h"

BOOL PasteFromData(COleDataObject* pDataObject, CString& blockname)
{
    STGMEDIUM medium;

    if (!SUCCEEDED(pDataObject->GetData(CF_TEXT, &medium)))
	    return FALSE;

    TCHAR * pstr = (TCHAR*) ::GlobalLock (medium.hGlobal); 
	blockname = pstr;
    ::GlobalUnlock(medium.hGlobal);

    ::ReleaseStgMedium(&medium);
    return TRUE;
}

CMyOverrideDropTarget::CMyOverrideDropTarget()
{
//	m_rad = 0;
	m_bFirstCall = TRUE;
}

CMyOverrideDropTarget::~CMyOverrideDropTarget()
{
}

DROPEFFECT CMyOverrideDropTarget::OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject,
		DWORD dwKeyState, CPoint point)
{
    if (! pDataObject->IsDataAvailable(CF_TEXT))
        return DROPEFFECT_NONE;

    return OnDragOver(pWnd, pDataObject, dwKeyState, point); 
}

DROPEFFECT CMyOverrideDropTarget::OnDragOver(CWnd* pWnd, COleDataObject* pDataObject,
		DWORD dwKeyState, CPoint point)
{
	if (NULL==pDataObject)
		return DROPEFFECT_NONE;

	return DROPEFFECT_COPY;
}

void CMyOverrideDropTarget::OnDragLeave(CWnd* pWnd)
{

}

DROPEFFECT CMyOverrideDropTarget::OnDropEx(CWnd* pWnd, COleDataObject* pDataObject,
		DROPEFFECT dropDefault, DROPEFFECT dropList, CPoint point)
{
    return -1; // calls OnDrop();
}

BOOL CMyOverrideDropTarget::OnDrop(CWnd* pWnd, COleDataObject* pDataObject,
		DROPEFFECT dropEffect, CPoint point)
{
	BOOL fRet = TRUE;

	if (NULL == pDataObject) return FALSE;

	if (m_bFirstCall) {
		icedPostCommand(_T("\x1B\x1B")); 
		m_bFirstCall = FALSE;
		return TRUE;
	}

	CString blockname;
	fRet = ::PasteFromData(pDataObject, blockname);

	if (blockname.IsEmpty()) return FALSE;

	acedDwgPoint dwgPt;

	int windnum = acedGetWinNum(point.x, point.y);
	if (windnum == 0) return FALSE;

	acedCoordFromPixelToWorld(windnum, point, dwgPt);

	icedPostCommand(_T("\x1B\x1B"));
	icedPostCommand(_T("_CpBlockInsert")); 

	return TRUE;
}
