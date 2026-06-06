// SymbolTableCombo.cpp : implementation file
//

#include "stdafx.h"
#include "SymbolTableCombo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SymbolTableCombo

SymbolTableCombo::SymbolTableCombo()
{
	m_pTblClass = NULL;
}

SymbolTableCombo::~SymbolTableCombo()
{
	m_pTblClass = NULL;
}

BEGIN_MESSAGE_MAP(SymbolTableCombo, CComboBox)
	//{{AFX_MSG_MAP(SymbolTableCombo)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SymbolTableCombo message handlers


void SymbolTableCombo::Init(LPCTSTR lpName)
{
	AcDbSymbolTable *pTbl=openSymbolTable(AcDb::kForRead);
	if (pTbl)
	{
		AcDbSymbolTableIterator *pIter;
		if (pTbl->newIterator(pIter)==Acad::eOk)
		{
			ResetContent();	// 콤보 초기화.
			const TCHAR *strItem;	// Unicode 2006.05
			AcDbSymbolTableRecord *pRec;
			for(pIter->start();!pIter->done();pIter->step())
			{
				if (pIter->getRecord(pRec, AcDb::kForRead)==Acad::eOk)
				{					
					if (pRec->getName(strItem)==Acad::eOk)
					{
						bool add = true;
						int len = _tcslen(m_lpMask); // 마스크 설정시 아이템 추가 안함.	// Unicode 2006.05
						for(int i=0;i<len;i++)
						{
							if(strItem[0]==m_lpMask[i])
							{
								add = false;
								break;
							}
						}
						if (add)
							AddString(strItem);	// 아이템 추가.
					}
					pRec->close();
				}
			}			
			delete pIter;
		}
		pTbl->close();
	}
	m_strCur = lpName;
	setCurSelName(lpName);
}

bool SymbolTableCombo::setCurSelName(LPCTSTR lpName)
{
	int nIndex = FindString(-1, lpName);
	if (nIndex!=CB_ERR)
	{
		SetCurSel(nIndex);
		m_strCur = lpName;
		return true;
	}
	SetCurSel(0);
	GetLBText(0, m_strCur);
	return false;
}

bool SymbolTableCombo::setCurSelId(AcDbObjectId idItem)
{
	CString strName;
	if(symbolIdToName(idItem, strName)==Acad::eOk)
		return setCurSelName(strName);
	SetCurSel(0);
	GetLBText(0, m_strCur);
	return false;
}

AcDbObjectId SymbolTableCombo::getCurSelId()
{
	AcDbObjectId objId;
	nameToSymbolId(m_strCur, objId);
	return objId;
}


void SymbolTableCombo::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	int nIndex = GetCurSel();
	if (nIndex==CB_ERR)
		m_strCur.Empty();
	else
		GetLBText(nIndex, m_strCur);

	GetParent()->SendMessage(WM_SYMBOLTABLE_COMBO_SELCHANGE, (WPARAM)GetDlgCtrlID(), (LPARAM)nIndex);	
}


Acad::ErrorStatus SymbolTableCombo::symbolIdToName(const AcDbObjectId& symbolId, CString& name)
{   
    AcDbSymbolTableRecord* tblRec;
    Acad::ErrorStatus es;
    es = acdbOpenObject(tblRec, symbolId, AcDb::kForRead);
    if (es == Acad::eOk) {
        const TCHAR* locName;	// Unicode 2006.05
        tblRec->getName(locName);
        name = locName;
        tblRec->close();
    }
    else
        es = Acad::eInvalidInput;
    return es;
}

Acad::ErrorStatus SymbolTableCombo::nameToSymbolId(LPCTSTR name, AcDbObjectId& recordId)
{
	ASSERT(m_pTblClass != NULL);
    AcDbSymbolTable* symTbl;
    if ((symTbl = openSymbolTable(AcDb::kForRead)) == NULL)
        return Acad::eInvalidInput;

    Acad::ErrorStatus es;
    es = symTbl->getAt(name, recordId);
    symTbl->close();
    return es;
}

AcDbSymbolTableRecord* SymbolTableCombo::openSymbolTableRecord(const TCHAR *strRec, AcDb::OpenMode mode)	// Unicode 2006.05
{
	AcDbSymbolTableRecord *pRec = NULL;
	AcDbSymbolTable *pTbl = openSymbolTable(AcDb::kForRead);
	if (pTbl)
	{
		pTbl->getAt(strRec, pRec, mode);
		pTbl->close();
	}
	return pRec;
}

AcDbSymbolTable* SymbolTableCombo::openSymbolTable(AcDb::OpenMode mode)
{
	AcDbDatabase* db = acdbCurDwg();

	ASSERT(m_pTblClass != NULL);
	ASSERT(db != NULL);

    AcDbSymbolTable* symTbl = NULL;
    Acad::ErrorStatus es;

    if (m_pTblClass == AcDbBlockTableRecord::desc()) {
        AcDbBlockTable* blkTbl;
        es = db->getBlockTable(blkTbl, mode);
        symTbl = blkTbl;
    }
    else if (m_pTblClass == AcDbDimStyleTableRecord::desc()) {
        AcDbDimStyleTable* dimTbl;
        es = db->getDimStyleTable(dimTbl, mode);
        symTbl = dimTbl;
    }
    else if (m_pTblClass == AcDbLayerTableRecord::desc()) {
        AcDbLayerTable* layerTbl;
        es = db->getLayerTable(layerTbl, mode);
        symTbl = layerTbl;
    }
    else if (m_pTblClass == AcDbLinetypeTableRecord::desc()) {
        AcDbLinetypeTable* ltypeTbl;
        es = db->getLinetypeTable(ltypeTbl, mode);
        symTbl = ltypeTbl;
    }
    else if (m_pTblClass == AcDbTextStyleTableRecord::desc()) {
        AcDbTextStyleTable* textTbl;
        es = db->getTextStyleTable(textTbl, mode);
        symTbl = textTbl;
    }
    else if (m_pTblClass == AcDbRegAppTableRecord::desc()) {
        AcDbRegAppTable* appTbl;
        es = db->getRegAppTable(appTbl, mode);
        symTbl = appTbl;
    }
    else if (m_pTblClass == AcDbUCSTableRecord::desc()) {
        AcDbUCSTable* ucsTbl;
        es = db->getUCSTable(ucsTbl, mode);
        symTbl = ucsTbl;
    }
    else if (m_pTblClass == AcDbViewTableRecord::desc()) {
        AcDbViewTable* viewTbl;
        es = db->getViewTable(viewTbl, mode);
        symTbl = viewTbl;
    }
    else if (m_pTblClass == AcDbViewportTableRecord::desc()) {
        AcDbViewportTable* vportTbl;
        es = db->getViewportTable(vportTbl, mode);
        symTbl = vportTbl;
    }
    else
        es = Acad::eInvalidInput;    // passed in a class type that is illegal

    ASSERT(es == Acad::eOk);    // should never fail!
    if (es != Acad::eOk) {
//        ArxDbgUtils::rxErrorMsg(es); // 에러메세지..
        return NULL;
    }
    else
        return symTbl;
}