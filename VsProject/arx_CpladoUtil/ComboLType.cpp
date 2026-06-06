// ComboLType.cpp : implementation file
//

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "ComboLType.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CComboLType

CComboLType::CComboLType()
{
	m_strLTypeName = _T("");	
}

CComboLType::~CComboLType()
{
}


BEGIN_MESSAGE_MAP(CComboLType, CComboBox)
	//{{AFX_MSG_MAP(CComboLType)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboLType message handlers

void CComboLType::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) m_strLTypeName.Empty();

	SetCurrentSelect(nIndex);

	GetParent()->SendMessage(WM_COMBOLTYPE_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)nIndex);
}

void CComboLType::Init(CString strCurLType)
{
/*	if (strCurLType.IsEmpty()) {
		AcDbObjectId id = acdbCurDwg()->celtype();

		char* temp;
		AcDbLinetypeTableRecord* pTemp;
		acdbOpenObject(pTemp, id, AcDb::kForRead);
		pTemp->getName(temp);
		strCurLType = temp;
		pTemp->close();
		free(temp);
	}*/

	AcDbLinetypeTable *pLtTable = NULL;
	if (acdbCurDwg()->getLinetypeTable(pLtTable, AcDb::kForRead) != Acad::eOk)
		return;

	AcDbLinetypeTableIterator *pLtIterator = NULL;
	if(pLtTable->newIterator(pLtIterator) != Acad::eOk) {
		pLtTable->close();
		return;
	}

	AcDbLinetypeTableRecord *pLtTableRec = NULL;
	for(; !pLtIterator->done(); pLtIterator->step()) {
		if (pLtIterator->getRecord(pLtTableRec, AcDb::kForRead) != Acad::eOk) {
			delete pLtIterator;
			pLtTable->close();
			return;
		}

		TCHAR *buf;	
		if (pLtTableRec->getName(buf) == Acad::eOk) {
			int index = AddString(buf);
			//free(buf);
			delString(buf);

			AcDbObjectId oId = pLtTableRec->objectId();
			SetItemData(index, (DWORD_PTR)oId.asOldId());	//-- by iknow... 2007.5.2 --// x64 Migration
		}

		pLtTableRec->close();
	}

	delete pLtIterator;
	pLtTable->close();

	int nIndex = FindString(-1, strCurLType);
	//if (nIndex == CB_ERR) nIndex = 0;
	if (nIndex == CB_ERR) {
		AcDbObjectId id = acdbCurDwg()->celtype();

		TCHAR* temp;	
		AcDbLinetypeTableRecord* pTemp;
		acdbOpenObject(pTemp, id, AcDb::kForRead);
		pTemp->getName(temp);
		strCurLType = temp;
		pTemp->close();
		free(temp);

		nIndex = FindString(-1, strCurLType);
	}

	SetCurSel(nIndex);
	GetLBText(nIndex, m_strLTypeName);

	return;
}

BOOL CComboLType::SetCurrentSelect(int nIndex)
{
	if (nIndex < -1 || nIndex >= GetCount()) return FALSE;

	if (nIndex == -1) m_strLTypeName.Empty();
	else {
		GetLBText(nIndex, m_strLTypeName);
		AcDbObjectId oId;
		oId.setFromOldId((LONG_PTR)GetItemData(nIndex)); // 2007.1 x64 Migration

		AcDbLinetypeTableRecord *pRecord;
		if (acdbOpenObject(pRecord, oId, AcDb::kForRead) != Acad::eOk) return FALSE;
		pRecord->close();
	}

	//return TRUE;
	return (SetCurSel(nIndex) != CB_ERR);
}
