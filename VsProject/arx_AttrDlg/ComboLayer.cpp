/////////////////////////////////////////////////////////////////////////////
//
//	ComboStyle.cpp - implementation of class 'CComboStyle'
//		- made by lado - 2002/10/07
//		- for DLL ( free()->delString() )
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <dbmain.h>
#include <dbsymtb.h>
#include "ComboLayer.h"
#include "dbapserv.h"
#include "migrtion.h"
#include "acutmigr.h"

/////////////////////////////////////////////////////////////////////////////
// CComboLayer

CComboLayer::CComboLayer()
{
}

CComboLayer::~CComboLayer()
{
}


BEGIN_MESSAGE_MAP(CComboLayer, CComboBox)
	//{{AFX_MSG_MAP(CComboLayer)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboLayer message handlers


void CComboLayer::Init(CString strCurLayerName)
{
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}

	int nIndex;
	TCHAR* pszName;  
	CString strLayerName;
	AcDbLayerTableRecord* pRecord;
	AcDbObjectId idRecord;

	for( ; !pIter->done(); pIter->step()) 
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			pTable->close();
			return;
		}

		pRecord->getName(pszName);
		strLayerName = pszName;
		//free(pszName);
		delString(pszName);
		idRecord = pRecord->objectId();
		pRecord->close();

		if (!strLayerName.IsEmpty())
		{
			nIndex = AddString(strLayerName);
			SetItemData(nIndex, (DWORD_PTR)idRecord.asOldId());		//-- by iknow... 2007.5.2 --// x64 Migration DWORD ->
		}
	}
	delete pIter;
	pTable->close();

	if (strCurLayerName.IsEmpty()) {
		AcDbObjectId idLayer = acdbCurDwg()->clayer();

		TCHAR* temp;  
		AcDbLayerTableRecord* pTemp;
		acdbOpenObject(pTemp, idLayer, AcDb::kForRead);
		pTemp->getName(temp);
		strCurLayerName = temp;
		pTemp->close();
		//free(temp);
		delString(temp);
	}

	nIndex = FindString(-1, strCurLayerName);
	if (nIndex == CB_ERR) nIndex = 0;
	SetCurSel(nIndex);
	GetLBText(nIndex, m_strLayerName);
}

void CComboLayer::OnSelchange() 
{
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) m_strLayerName.Empty();

	GetLBText(nIndex, m_strLayerName);

	GetParent()->SendMessage(WM_COMBOLAYER_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)nIndex);
}

BOOL CComboLayer::SetCurrentSelect(AcDbObjectId styleId)
{
	int nCount = GetCount();
	if (nCount < 1) return FALSE;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope º¯°æ..
	for (i=0; i<nCount; i++)
		if ((LONG_PTR)GetItemData(i) == styleId.asOldId())	//-- by iknow... 2007.5.2 --// x64 Migration long ->
			break;

	return SetCurrentSelect(i);
}

BOOL CComboLayer::SetCurrentSelect(CString strLayer)
{
	if (SelectString(-1, strLayer) != CB_ERR) {
		m_strLayerName = strLayer;
		return TRUE;
	}
	return FALSE;
}

BOOL CComboLayer::SetCurrentSelect(int nIndex)
{
	if (nIndex < -1 || nIndex >= GetCount()) return FALSE;

	if (nIndex == -1) m_strLayerName.Empty();
	else {
		GetLBText(nIndex, m_strLayerName);
	/*	AcDbObjectId oId;
		oId.setFromOldId((LONG_PTR)GetItemData(nIndex));	//-- by iknow... 2007.5.2 --// x64 Migration
	//	DWORD_PTR data = GetItemData(nIndex);		//-- by iknow... 2007.5.2 --// x64 Migration
	//	::memcpy(&oId, &data, sizeof(AcDbObjectId));
		AcDbLayerTableRecord *pRecord;
		if (acdbOpenObject(pRecord, oId, AcDb::kForRead) != Acad::eOk) return FALSE;
		char* buf;
		pRecord->getName(buf);
		pRecord->close();
		m_strLayerName = buf;
		//free(buf);
		delString(buf);*/
	}

	//return TRUE;
	return (SetCurSel(nIndex) != CB_ERR);
}

int CComboLayer::GetSelLayerColor()
{
	int nIndex = GetCurSel();
	AcDbObjectId idLayer;
	idLayer.setFromOldId((Adesk::IntDbId)GetItemData(nIndex)); // 2007.1 x64 Migration

	AcDbLayerTableRecord* pRecord;
	if (acdbOpenObject(pRecord, idLayer, AcDb::kForRead) != Acad::eOk)
		return -1;
	int nLayerColor = (int)pRecord->color().colorIndex();
	pRecord->close();

	return nLayerColor;
}
