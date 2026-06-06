// (C) Copyright 1996-1998 by Autodesk, Inc. 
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
//////////////////////////////////////////////////////////////
//
// Includes
//
//////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <afxwin.h>
#include <afxdllx.h>

#include "AttributeDlg.h"
#include "AttrFunc.h"

HINSTANCE _hdllInstance = NULL; // added by lado

/////////////////////////////////////////////////////////////////////////////
// Define the sole extension module object.

AC_IMPLEMENT_EXTENSION_MODULE(theAttrDlgDLL);

//////////////////////////////////////////////////////////////
//
// MFC Initialization - DllMain will be called first once 
// the application loaded.
//
//////////////////////////////////////////////////////////////
extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// Remove this if you use lpReserved
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH) {
        theAttrDlgDLL.AttachInstance(hInstance);
		_hdllInstance = hInstance; // added by lado
	} else if (dwReason == DLL_PROCESS_DETACH)
        theAttrDlgDLL.DetachInstance();  
	
	return 1;   // ok
}

extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory
		acrxDynamicLinker->unlockApplication(pkt);
		acrxDynamicLinker->registerAppMDIAware(pkt);
		break;
	}
	return AcRx::kRetOK;
}

//-- by iknow... 2007.4.30 --// x64 Migration  long -> LONG_PTR
extern "C" INT_PTR CallAttrDlg(LONG_PTR lObjId) 
{
	//AFX_MANAGE_STATE(AfxGetStaticModuleState());
	
	CAcModuleResourceOverride resOverride;

	AcDbObjectId idBlkRef;
	idBlkRef.setFromOldId((Adesk::IntDbId)lObjId);  // 2007.1 x64 Migration
	CMapStringToAttrData map;
	bool bInRef;
	if (!RetrieveAttribute(idBlkRef, map, bInRef)) return 0;

	AcDbEntity* pEnt;
	if (acdbOpenObject(pEnt, idBlkRef, AcDb::kForRead) != Acad::eOk) return 0;
	int nBlockColor = pEnt->colorIndex();
	pEnt->close();

	CAttributeDlg dlg;
	dlg.SetAttribute(map);
	dlg.m_nBlockColor = nBlockColor;

	if (dlg.DoModal() == IDOK) {
		dlg.GetAttribute(map);
		bool ret = true;
		if (bInRef)
			ret = ModifyAttribute(idBlkRef, map);
		else
			ret = AddAttribute(idBlkRef, map);

		if (ret)	return 1;
		else		return 0;
	}

	return 0;
}

//-- by iknow... 2007.4.30 --// x64 Migration  long -> LONG_PTR
extern "C" INT_PTR SetAttDef(LONG_PTR lObjId, const CMapStringToString* pMap)  
{
	//AFX_MANAGE_STATE(AfxGetStaticModuleState());

	AcDbObjectId idBlkDef;
	idBlkDef.setFromOldId((Adesk::IntDbId)lObjId);  // 2007.1 x64 Migration

	if (SetAttDef(idBlkDef, *pMap)) return 1;

	return 0;
}
