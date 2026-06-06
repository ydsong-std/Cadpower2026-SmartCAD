/////////////////////////////////////////////////////////////////////////////
//
//	ComboDimStyle.cpp - implementation of class 'CComboDimStyle'
//		- made by lado - 2002/10/07
//
/////////////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "ComboDimStyle.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CComboDimStyle

CComboDimStyle::CComboDimStyle()
{
}

CComboDimStyle::~CComboDimStyle()
{
}


BEGIN_MESSAGE_MAP(CComboDimStyle, CComboBox)
	//{{AFX_MSG_MAP(CComboDimStyle)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CComboDimStyle message handlers

void CComboDimStyle::Init(AcDbObjectId styleId)
{
//	Acad::ErrorStatus es;
	int nIndex;
	if (styleId == AcDbObjectId::kNull)
		styleId = acdbCurDwg()->dimstyle();

	CString strCurStyleName;
	AcDbDimStyleTable *pTable;
	if (acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForRead) != Acad::eOk) return;

	AcDbDimStyleTableIterator *pIter;
	if (pTable->newIterator(pIter) != Acad::eOk) {
		pTable->close();
		return;
	}

	AcDbDimStyleTableRecord *pRecord;
	for (pIter->start(); !pIter->done(); pIter->step()) {
		if (pIter->getRecord(pRecord, AcDb::kForRead) != Acad::eOk) continue;

		TCHAR *buf = NULL; 
		if (pRecord->getName(buf) == Acad::eOk) {
			int index = AddString(buf);
		//	DWORD data;
			AcDbObjectId oId = pRecord->objectId();
			if (oId == styleId) strCurStyleName = buf;
		//	::memcpy(&data, &oId, sizeof(AcDbObjectId));
			free(buf);
			SetItemData(index, (DWORD_PTR)oId.asOldId());		//-- by iknow... 2007.5.2 --// x64 Migration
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

void CComboDimStyle::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	int nIndex = GetCurSel();
	if (nIndex == CB_ERR) m_strStyleName.Empty();

	SetCurrentSelect(nIndex);

	GetParent()->SendMessage(WM_COMBODIMSTYLE_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)nIndex);
}

BOOL CComboDimStyle::SetCurrentSelect(AcDbObjectId styleId)
{
	int nCount = GetCount();
	if (nCount < 1) return FALSE;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope º¯°æ...
	for (i=0; i<nCount; i++)
		if ((long)GetItemData(i) == styleId.asOldId())
			break;

	return SetCurrentSelect(i);
}

BOOL CComboDimStyle::SetCurrentSelect(int nIndex)
{
	if (nIndex < -1 || nIndex >= GetCount()) return FALSE;

	if (nIndex == -1) m_strStyleName.Empty();
	else {
		GetLBText(nIndex, m_strStyleName);
	//	AcDbObjectId oId;
	//	oId.setFromOldId((long)GetItemData(nIndex));
	//	DWORD data = GetItemData(nIndex);
	//	::memcpy(&oId, &data, sizeof(AcDbObjectId));

	//	AcDbTextStyleTableRecord *pRecord;
	//	if (acdbOpenObject(pRecord, oId, AcDb::kForRead) != Acad::eOk) return FALSE;
	//	m_dHeight = pRecord->textSize();
	//	pRecord->close();
	}

	//return TRUE;
	return (SetCurSel(nIndex) != CB_ERR);
}
