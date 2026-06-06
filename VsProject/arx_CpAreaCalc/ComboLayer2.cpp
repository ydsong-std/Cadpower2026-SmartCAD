/////////////////////////////////////////////////////////////////////////////
//
//	ComboStyle.cpp - implementation of class 'CComboStyle'
//		- made by lado - 2002/10/07
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include "ComboLayer2.h"
#include <dbmain.h>
#include <dbsymtb.h>


//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//#include <dbapserv.h>
//#include <migrtion.h>
//#endif

/////////////////////////////////////////////////////////////////////////////
// CComboLayer2

CComboLayer2::CComboLayer2()
{
}

CComboLayer2::~CComboLayer2()
{
}


BEGIN_MESSAGE_MAP(CComboLayer2, CComboBox)
	//{{AFX_MSG_MAP(CComboLayer2)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboLayer2 message handlers


void CComboLayer2::Init(CString strCurLayerName)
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
	TCHAR* pszName; // Unicode 2006.05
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
			SetItemData(nIndex, (DWORD_PTR)idRecord.asOldId());
		}
	}
	delete pIter;
	pTable->close();

	if (strCurLayerName.IsEmpty()) {
		AcDbObjectId idLayer = acdbCurDwg()->clayer();

		TCHAR* temp; // Unicode 2006.05
		AcDbLayerTableRecord* pTemp;
		acdbOpenObject(pTemp, idLayer, AcDb::kForRead);
		pTemp->getName(temp);
		strCurLayerName = temp;
		pTemp->close();
		free(temp);
	}

	nIndex = FindString(-1, strCurLayerName);
	if (nIndex == CB_ERR) nIndex = 0;
	SetCurSel(nIndex);
	GetLBText(nIndex, m_strLayerName);
}

void CComboLayer2::OnSelchange() 
{
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) m_strLayerName.Empty();

	GetLBText(nIndex, m_strLayerName);

	GetParent()->SendMessage(WM_COMBOLAYER_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)nIndex);
}

int CComboLayer2::GetSelLayerColor()
{
	int nIndex = GetCurSel();
	AcDbObjectId idLayer;
	idLayer.setFromOldId((Adesk::IntDbId)GetItemData(nIndex));

	AcDbLayerTableRecord* pRecord;
	if (acdbOpenObject(pRecord, idLayer, AcDb::kForRead) != Acad::eOk)
		return -1;
	int nLayerColor = (int)pRecord->color().colorIndex();
	pRecord->close();

	return nLayerColor;
}
