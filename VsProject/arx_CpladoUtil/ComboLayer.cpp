/////////////////////////////////////////////////////////////////////////////
//
//	ComboStyle.cpp - implementation of class 'CComboStyle'
//		- made by lado - 2002/10/07
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ComboLayer.h"
#include <dbmain.h>
#include <dbsymtb.h>
#include "Migrtion.h"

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
		free(pszName);
		idRecord = pRecord->objectId();
		pRecord->close();

		if (!strLayerName.IsEmpty())
		{
			nIndex = AddString(strLayerName);
			SetItemData(nIndex, (DWORD_PTR)idRecord.asOldId());		//-- by iknow... 2007.5.2 --// x64 Migration
		}
	}
	delete pIter;
	pTable->close();
/*
	if (strCurLayerName.IsEmpty()) {
		AcDbObjectId idLayer = acdbCurDwg()->clayer();

		char* temp;
		AcDbLayerTableRecord* pTemp;
		acdbOpenObject(pTemp, idLayer, AcDb::kForRead);
		pTemp->getName(temp);
		strCurLayerName = temp;
		pTemp->close();
		free(temp);
	}
*/
	nIndex = FindString(-1, strCurLayerName);
	//if (nIndex == CB_ERR) nIndex = 0;
	if (nIndex == CB_ERR) {
		AcDbObjectId idLayer = acdbCurDwg()->clayer();

		TCHAR* temp;	
		AcDbLayerTableRecord* pTemp;
		acdbOpenObject(pTemp, idLayer, AcDb::kForRead);
		pTemp->getName(temp);
		strCurLayerName = temp;
		pTemp->close();
		free(temp);

		nIndex = FindString(-1, strCurLayerName);
	}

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

int CComboLayer::GetSelLayerColor()
{
	int nIndex = GetCurSel();
	AcDbObjectId idLayer;
	idLayer.setFromOldId((LONG_PTR)GetItemData(nIndex)); // 2007.1 x64 Migration

	AcDbLayerTableRecord* pRecord;
	if (acdbOpenObject(pRecord, idLayer, AcDb::kForRead) != Acad::eOk)
		return -1;
	int nLayerColor = (int)pRecord->color().colorIndex();
	pRecord->close();

	return nLayerColor;
}