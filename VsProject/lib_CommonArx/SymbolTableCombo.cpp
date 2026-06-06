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
	//-- by iknow... 2006.3.27 --//
	memset(m_lpMask, _T('\0'), sizeof(m_lpMask));

	m_pTblRecClass = NULL;

	//-- by iknow... 2006.3.22 --//
	m_pDb = NULL;
	bDeleteDb = FALSE;
}

SymbolTableCombo::~SymbolTableCombo()
{
	m_pTblRecClass = NULL;

	//-- by iknow... 2006.3.22 --//
	if (m_pDb!=NULL && bDeleteDb)		delete m_pDb;
}

BEGIN_MESSAGE_MAP(SymbolTableCombo, CComboBox)
	//{{AFX_MSG_MAP(SymbolTableCombo)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SymbolTableCombo message handlers


//-- by iknow... 2006.3.22 --//
void SymbolTableCombo::setDatabase(LPCTSTR lpszFilePath)
{
	// 파일 재지정의 경우..
	if (m_pDb!=NULL && bDeleteDb)
	{
		delete m_pDb;
		bDeleteDb = FALSE;
	}

	AcDbDatabase* pDb = new AcDbDatabase(false, true);
	if (pDb==NULL)	return;

	if (pDb->readDwgFile(lpszFilePath, (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare)==Acad::eOk)
	{
		m_pDb = pDb;
		bDeleteDb = TRUE;
	}
}

void SymbolTableCombo::setTable(AcRxClass* symTblRecClass, AcDbDatabase* pDb)
{
	m_pTblRecClass = symTblRecClass;

	//-- by iknow... 2006.6.11 --//	  외부 DB 지원..
	bDeleteDb = FALSE;
	if (pDb==NULL)
		m_pDb = acdbCurDwg();
	else
		m_pDb = pDb;		
}

//-- by iknow... 2006.3.27 --//  bylayer, byblock 을 제외 시키기위해..
// SetMask 에서.. ; 로 구분...
//void SymbolTableCombo::Initialize(LPCTSTR lpName)
//{
//	AcDbSymbolTable *pTbl=openSymbolTable(AcDb::kForRead);
//	if (pTbl)
//	{
//		AcDbSymbolTableIterator *pIter;
//		if (pTbl->newIterator(pIter)==Acad::eOk)
//		{
//			ResetContent();	// 콤보 초기화.
//			const char *strItem;
//			AcDbSymbolTableRecord *pRec;
//			for(pIter->start();!pIter->done();pIter->step())
//			{
//				if (pIter->getRecord(pRec, AcDb::kForRead)==Acad::eOk)
//				{					
//					if (pRec->getName(strItem)==Acad::eOk)
//					{
//
//						TCHAR szSep[] = _T(";");
//						TCHAR *lpToken = NULL;
//						TCHAR *szString = _tcsdup(m_StrTextCode);
//						lpToken = _tcstok(szString, szSep);
//						if (lpToken != NULL)
//							m_StrTextCode1 = lpToken;
//						if (lpToken != NULL)
//							m_StrTextCode2 = _tcstok(NULL, szSep);
//						if (lpToken != NULL)
//							m_StrTextCode3 = _tcstok(NULL, szSep);
//						if (lpToken != NULL)
//							m_StrTextCode4 = _tcstok(NULL, szSep);
//
//
//
//						bool add = true;
//						int len = strlen(m_lpMask); // 마스크 설정시 아이템 추가 안함.
//						for(int i=0;i<len;i++)
//						{
//							if(strItem[0]==m_lpMask[i])
//							{
//								add = false;
//								break;
//							}
//						}
//						if (add)
//							AddString(strItem);	// 아이템 추가.
//					}
//					pRec->close();
//				}
//			}			
//			delete pIter;
//		}
//		pTbl->close();
//	}
//	m_strCur = lpName;
//	setCurSelName(lpName);
//}

void SymbolTableCombo::Init(LPCTSTR lpName)
{
	AcDbSymbolTable *pTbl=openSymbolTable(AcDb::kForRead);
	if (pTbl)
	{
		AcDbSymbolTableIterator *pIter;
		if (pTbl->newIterator(pIter)==Acad::eOk)
		{
			ResetContent();	// 콤보 초기화.
			const TCHAR *strItem;
			AcDbSymbolTableRecord *pRec;
			for(pIter->start();!pIter->done();pIter->step())
			{
				if (pIter->getRecord(pRec, AcDb::kForRead)==Acad::eOk)
				{					
					if (pRec->getName(strItem)==Acad::eOk)
					{
						bool add = true;
						int len = _tcslen(m_lpMask); // 마스크 설정시 아이템 추가 안함.
						for(int i=0;i<len;i++)
						{
							if(strItem[0]==m_lpMask[i])
							{
								add = false;
								//-- by iknow... 2006.9.21 --// 일부만 찾는 문제 해결..
								continue;	// break;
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
//-- by iknow... 2006.9.21 --//
	int nCount = GetCount();
	if (nCount==0)
	{
		m_strCur = _T("");
		return false;
	}

	int nSel = 0;
	if (lpName==NULL || _tcslen(lpName)<1)
	{
		nSel = 0;
	}
	else
	{
		for (int i=0;i<nCount;i++)
		{
			GetLBText(i, m_strCur);
			if (!m_strCur.CompareNoCase(lpName))	// 맞으면..
				nSel = i;
		}
	}
	SetCurSel(nSel);
	GetLBText(nSel, m_strCur);
	return false;

	////-- by iknow... 2006.6.11 --//
	//if (lpName==NULL || _tcslen(lpName)<1)
	//{
	//	SetCurSel(0);
	//	GetLBText(0, m_strCur);
	//	return false;
	//}
	//int nCount = GetCount();
	//for (int i=0;i<nCount;i++)
	//{
	//	GetLBText(i, m_strCur);
	//	if (!m_strCur.CompareNoCase(lpName))	// 맞으면..
	//	{
	//		SetCurSel(i);
	//		return true;
	//	}
	//}
	//SetCurSel(0);
	//GetLBText(0, m_strCur);
	//return false;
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
        const TCHAR* locName;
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
	ASSERT(m_pTblRecClass != NULL);
    AcDbSymbolTable* symTbl;
    if ((symTbl = openSymbolTable(AcDb::kForRead)) == NULL)
        return Acad::eInvalidInput;

    Acad::ErrorStatus es;
    es = symTbl->getAt(name, recordId);
    symTbl->close();
    return es;
}

AcDbSymbolTableRecord* SymbolTableCombo::openSymbolTableRecord(const TCHAR *strRec, AcDb::OpenMode mode)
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
	ASSERT(m_pTblRecClass != NULL);
	if (m_pDb==NULL)	return NULL;		//-- by iknow... 2006.3.22 --//

    AcDbSymbolTable* symTbl = NULL;
    Acad::ErrorStatus es;

    if (m_pTblRecClass == AcDbBlockTableRecord::desc()) {
        AcDbBlockTable* blkTbl;
        es = m_pDb->getBlockTable(blkTbl, mode);
        symTbl = blkTbl;
    }
    else if (m_pTblRecClass == AcDbDimStyleTableRecord::desc()) {
        AcDbDimStyleTable* dimTbl;
        es = m_pDb->getDimStyleTable(dimTbl, mode);
        symTbl = dimTbl;
    }
    else if (m_pTblRecClass == AcDbLayerTableRecord::desc()) {
        AcDbLayerTable* layerTbl;
        es = m_pDb->getLayerTable(layerTbl, mode);
        symTbl = layerTbl;
    }
    else if (m_pTblRecClass == AcDbLinetypeTableRecord::desc()) {
        AcDbLinetypeTable* ltypeTbl;
        es = m_pDb->getLinetypeTable(ltypeTbl, mode);
        symTbl = ltypeTbl;
    }
    else if (m_pTblRecClass == AcDbTextStyleTableRecord::desc()) {
        AcDbTextStyleTable* textTbl;
        es = m_pDb->getTextStyleTable(textTbl, mode);
        symTbl = textTbl;
    }
    else if (m_pTblRecClass == AcDbRegAppTableRecord::desc()) {
        AcDbRegAppTable* appTbl;
        es = m_pDb->getRegAppTable(appTbl, mode);
        symTbl = appTbl;
    }
    else if (m_pTblRecClass == AcDbUCSTableRecord::desc()) {
        AcDbUCSTable* ucsTbl;
        es = m_pDb->getUCSTable(ucsTbl, mode);
        symTbl = ucsTbl;
    }
    else if (m_pTblRecClass == AcDbViewTableRecord::desc()) {
        AcDbViewTable* viewTbl;
        es = m_pDb->getViewTable(viewTbl, mode);
        symTbl = viewTbl;
    }
    else if (m_pTblRecClass == AcDbViewportTableRecord::desc()) {
        AcDbViewportTable* vportTbl;
        es = m_pDb->getViewportTable(vportTbl, mode);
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