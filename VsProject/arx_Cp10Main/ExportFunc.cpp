#include "stdafx.h"
#include "stdarx.h"
#include "CpCoContext.h"
#include "ExportFunc.h"

//#include "htmlhelp.h"
//#include "CpVersion.h"

void* g_pAppID = NULL;
AcGeVoidPointerArray g_pMenuArr;

/////////////////////////////////////////////////////////////////////////////
//	For ContextMenu Added by iknow
/////////////////////////////////////////////////////////////////////////////
int findContextByStr(CString strClass)
{
	CpCoContext* pContext;
	int len = g_pMenuArr.length();
	for(int i=0;i<len;i++) {
		pContext = (CpCoContext* )g_pMenuArr.at(i);
		if (pContext == NULL)
			continue;
		if (strClass == pContext->getClassName())
			return i;
	}
	return -1;
}

Adesk::Boolean addContextMenu(CString strResFile, CString strResName, AcRxClass* pClass)
{
	CpCoContext* pContext;
	pContext = new CpCoContext(strResFile, strResName, pClass);

	if (!acedAddObjectContextMenu(pClass, pContext, g_pAppID)) {
		delete pContext;
		acutPrintf(_T("\n\n <*ERROR*>컨텍스트 메뉴 등록 실패!\n"));  
		return Adesk::kFalse;
	}
	g_pMenuArr.append(pContext);
	return Adesk::kTrue;
}

Adesk::Boolean addDefContextMenu(CString strResFile, CString strResName, CString appName)
{
	CpCoContext* pContext;
	pContext = new CpCoContext(strResFile, strResName);
	if (!acedAddDefaultContextMenu(pContext, g_pAppID, (LPCTSTR)appName)) {
		delete pContext;
		acutPrintf(_T("\n\n <*ERROR*>디폴트 메뉴 등록 실패!\n"));  
		return Adesk::kFalse;
	}
	g_pMenuArr.append(pContext);
	return Adesk::kTrue;
}

Adesk::Boolean remContextMenu(AcRxClass *pClass)
{
	int idx;
	CString strClass = pClass->name();
	if ((idx = findContextByStr(strClass)) == -1)
		return Adesk::kFalse;

	CpCoContext* pContext;
	pContext = (CpCoContext*)g_pMenuArr.at(idx);
    if (acedRemoveObjectContextMenu(pClass, pContext)) {
		g_pMenuArr.removeAt(idx);
		delete pContext;
		return Adesk::kTrue;
	}
	acutPrintf(_T("\n\n <*ERROR*>컨텍스트 메뉴 제거 실패!\n"));  
	return Adesk::kFalse;
}

Adesk::Boolean remDefContextMenu() // 디폴트 클래스 삭제시..
{
	int idx;
	CString strClass = _T("");
	if ((idx = findContextByStr(strClass)) == -1)
		return Adesk::kFalse;

	CpCoContext* pContext;
	pContext = (CpCoContext*)g_pMenuArr.at(idx);
	if (acedRemoveDefaultContextMenu(pContext)) {
		g_pMenuArr.removeAt(idx);
		delete pContext;
		return Adesk::kTrue;		
	}
	acutPrintf(_T("\n\n <*ERROR*>컨텍스트 메뉴 제거 실패!\n"));  
	return Adesk::kFalse;
}

Adesk::Boolean remAllContextMenu()
{
	CString strClass;
	AcRxClass* pClass;
	CpCoContext* pContext;
	int len = g_pMenuArr.length();
	for(int i=0;i<len;i++) {
		if ((pContext = (CpCoContext* )g_pMenuArr.at(i)) == NULL)
			continue;
		strClass = pContext->getClassName();
		if (strClass.IsEmpty())
			acedRemoveDefaultContextMenu(pContext);
		else {
			pClass = AcRxClass::cast(acrxClassDictionary->at(strClass));
			acedRemoveObjectContextMenu(pClass, pContext);
		}
	}

	g_pMenuArr.setLogicalLength(0);
	return Adesk::kTrue;
}

