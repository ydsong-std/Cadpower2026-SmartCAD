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
//#include "dwgform.h"
#include "ComboStyle.h"
#include "dbapserv.h"
#include "migrtion.h"
#include "acutmigr.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CComboStyle

CComboStyle::CComboStyle()
{
	m_strStyleName = _T("");	// Unicode 2006.05
	m_dHeight = 0.0;
}

CComboStyle::~CComboStyle()
{
}


BEGIN_MESSAGE_MAP(CComboStyle, CComboBox)
	//{{AFX_MSG_MAP(CComboStyle)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboStyle message handlers

void CComboStyle::Init(AcDbObjectId styleId)
{
//	Acad::ErrorStatus es;
	int nIndex;
	if (styleId == AcDbObjectId::kNull)
		styleId = acdbCurDwg()->textstyle();

	CString strCurStyleName;
	AcDbTextStyleTable *pTable;
	if (acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead) != Acad::eOk) return;

	AcDbTextStyleTableIterator *pIter;
	if (pTable->newIterator(pIter) != Acad::eOk) {
		pTable->close();
		return;
	}

	AcDbTextStyleTableRecord *pRecord;
	for (pIter->start(); !pIter->done(); pIter->step()) {
		if (pIter->getRecord(pRecord, AcDb::kForRead) != Acad::eOk) continue;

		TCHAR *buf = NULL;	// Unicode 2006.05
		if (pRecord->getName(buf) == Acad::eOk) {
			int index = AddString(buf);
		//	DWORD data;
			AcDbObjectId oId = pRecord->objectId();
			if (oId == styleId) strCurStyleName = buf;
		//	::memcpy(&data, &oId, sizeof(AcDbObjectId));
			//free(buf);
			delString(buf);
			SetItemData(index, (DWORD)oId.asOldId());
		}

		pRecord->close();
	}

	delete pIter;
	pTable->close();

	nIndex = FindString(-1, strCurStyleName);
	if (nIndex == CB_ERR) nIndex = 0;
	SetCurSel(nIndex);
	SetCurrentSelect(nIndex);
}

void CComboStyle::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) m_strStyleName.Empty();

	SetCurrentSelect(nIndex);

	GetParent()->SendMessage(WM_COMBOSTYLE_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)nIndex);
}

BOOL CComboStyle::SetCurrentSelect(AcDbObjectId styleId)
{
	int nCount = GetCount();
	if (nCount < 1) return FALSE;

	for (int i=0; i<nCount; i++)
		if ((long)GetItemData(i) == styleId.asOldId())
			break;

	return SetCurrentSelect(i);
}

BOOL CComboStyle::SetCurrentSelect(int nIndex)
{
	if (nIndex < -1 || nIndex >= GetCount()) return FALSE;

	if (nIndex == -1) m_strStyleName.Empty();
	else {
		GetLBText(nIndex, m_strStyleName);
		AcDbObjectId oId;
		oId.setFromOldId((long)GetItemData(nIndex));
	//	DWORD data = GetItemData(nIndex);
	//	::memcpy(&oId, &data, sizeof(AcDbObjectId));
		AcDbTextStyleTableRecord *pRecord;
		if (acdbOpenObject(pRecord, oId, AcDb::kForRead) != Acad::eOk) return FALSE;
		m_dHeight = pRecord->textSize();
		pRecord->close();
	}

	//return TRUE;
	return (SetCurSel(nIndex) != CB_ERR);
}