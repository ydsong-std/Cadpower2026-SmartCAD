//////////////////////////////////////////////////////////////////////
//
//	 CommonFunc.cpp: implementation of the Common Fuction.
//						- made by iknow - 2002/12/17
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "math.h"
#include "adslib.h"
#include "aced.h"
#include "dbfcf.h"		// fcf
#include "dblead.h"		// leader
#include "actrans.h"
//#include "extDxfLib.h"
#include "CommonFunc.h"


//-- by iknow... 2003.07.08 --//
BOOL addLayer(const TCHAR* szName, const TCHAR* szLineType, int color)	
{
	AcDbLayerTable *LT=NULL;
	Acad::ErrorStatus es;
	BOOL isexist;
	AcDbObjectId id;

	es = acdbCurDwg()->getLayerTable(LT, AcDb::kForRead);
	if (es != Acad::eOk)
		return FALSE;
	isexist = LT->has(szName);
	if (isexist) {
		LT->close();
		return TRUE;
	} else { //layer 추가
		AcDbLayerTableRecord *LTR = new AcDbLayerTableRecord;
		LTR->setName(szName); //레이어 레코드 생성후 초기화
		//레이어 레코드 라인타입 초기화
		AcDbLinetypeTable *LineTT; 
		acdbCurDwg()->getLinetypeTable(LineTT, AcDb::kForRead);
		AcDbObjectId linetypeid;
		LineTT->getAt(szLineType, linetypeid);
		LineTT->close();
		LTR->setLinetypeObjectId(linetypeid);
		
		AcCmColor cmclr;					
		cmclr.setColorIndex(color);
		LTR->setColor(cmclr);
		/////////////////////////////////////////
		LT->upgradeOpen();
		LT->add(LTR); //레이어 테이블에 추가....
		LTR->close();
	}
	LT->close();
	
    return TRUE;
}



void UpdateDimension()
{
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#ifdef _R14_	// 114 에서 치수객체는 갱신이 안잘돼므로. 내부값을 복사해주는 방식으로.
	AcDbBlockTable* pTable;
	if (acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead)!=Acad::eOk) {
		return;
	}
	AcDbBlockTableRecord* pRec;
	if (pTable->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead)!=Acad::eOk) {	
		pTable->close();
		return;
	}
	pTable->close();
	AcDbBlockTableRecordIterator* pIter;
	if (pRec->newIterator(pIter)==Acad::eOk) {
		AcDbEntity *pEnt;
		AcDbDimension* pDim;
		for (pIter->start();!pIter->done(); pIter->step())
		{
			if (pIter->getEntity(pEnt, AcDb::kForRead)==Acad::eOk) {
				if (pEnt->isKindOf(AcDbDimension::desc())) {
					pEnt->upgradeOpen();
					pDim = AcDbDimension::cast(pEnt);
					struct resbuf *pRb = pDim->xData(_T("ACAD"));	
					pDim->setDimstyleData(pDim->dimensionStyle());

					if (pRb!=NULL) {				
						pDim->setXData(pRb);
						ads_relrb(pRb);
					}
				}					
				pEnt->close();
			}					
		}
		if (pIter)
			delete (pIter);		
		pRec->close();
	}

//-- by iknow... 2004.12.13 --//	refactoring...
#else
//#elif _R15_

	UpdateGraphics(AcDbDimension::desc());	// 15 는 UpdateGraphics 사용.

#endif
}


void UpdateGraphics(AcRxClass* aClass)	//  15이상 사용???
{
//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#ifndef _R14_
	acDocManager->lockDocument(acDocManager->curDocument(), AcAp::kWrite);
#endif

	AcDbBlockTable* pTable;
	if (acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead)!=Acad::eOk) {
		return;
	}
	AcDbBlockTableRecord* pRec;
	if (pTable->getAt(ACDB_MODEL_SPACE, pRec,AcDb::kForRead)!=Acad::eOk) {	
		pTable->close();
		return;
	}
	pTable->close();
	AcDbBlockTableRecordIterator* pIter;
	if (pRec->newIterator(pIter)==Acad::eOk) {
		AcDbEntity *pEnt;
		for (pIter->start();!pIter->done(); pIter->step())
		{
			if (pIter->getEntity(pEnt, AcDb::kForRead)==Acad::eOk) {
				if (pEnt->isKindOf(aClass)) {
					pEnt->upgradeOpen();
					pEnt->recordGraphicsModified();
				}					
				pEnt->close();
			}					
		}
		if (pIter)
			delete (pIter);		
		pRec->close();
	}
	actrTransactionManager->flushGraphics();

//-- by iknow... 2004.12.13 --//	refactoring...
#ifdef _ACR14
//#ifndef _R14_
	acDocManager->unlockDocument(acDocManager->curDocument());
#endif
}


enum ValueType
{
	kInteger = 1070,
	kString = 1000,
	kReal = 1040
};


// R14 전용 함수.. 
bool setDimvar(AcDbEntity *pEnt, int dxf, int iVal, double rVal, const TCHAR* pszVal)	
{
	TCHAR *sVal;	
	ValueType type;
    if (((dxf>70&&dxf<79) || (dxf>169&&dxf<179) || (dxf>269&&dxf<276) || (dxf>279&&dxf<289)))
	{
		type = kInteger;
	}
    else if ((dxf > 39 && dxf < 49) || (dxf > 139 && dxf < 148))
	{
		type = kReal;
	}
    else if ((dxf > 2 && dxf < 8))
	{
		type = kString;
		if (pszVal==NULL)			return false;
		sVal = _tcsdup(pszVal);	
		for (TCHAR* temp = sVal; *temp != _T('\0'); temp++)	
            *temp = _totupper(*temp);	
	}
	else
		return false;	

    if (!pEnt->isKindOf(AcDbDimension::desc())
			&& !pEnt->isKindOf(AcDbFcf::desc())
			&& !pEnt->isKindOf(AcDbLeader::desc()))	{
		return false;
    }

    struct resbuf *pRb = pEnt->xData(_T("ACAD"));	
    Adesk::Boolean override = Adesk::kFalse;

    if (pRb != NULL) {
        struct resbuf *pOneBack;
        for (struct resbuf *pTemp=pRb;pTemp!=NULL;pTemp=pTemp->rbnext)	{
            if ((pTemp->restype==kString) && !_tcscmp(pTemp->resval.rstring, _T("DSTYLE"))) {	
				// 오버라이드 됨
                override = Adesk::kTrue;
                pOneBack = pTemp;
                continue;
            }
            int notInThere;
            if (override && 
				(((pTemp->restype==kInteger) && (pTemp->resval.rint == dxf))
                || (notInThere = ((pTemp->restype == 1002) 
				&& (pTemp->resval.rstring[0] == _T('}'))))))	
			{
                if (notInThere) {
                    struct resbuf *pTemp2 = ads_newrb(kInteger);
                    pTemp2->resval.rint = dxf;
                    pTemp2->rbnext = ads_newrb(kInteger); // dummy restype for now
                    pOneBack->rbnext = pTemp2;
                    pTemp2->rbnext->rbnext = pTemp;
                    pTemp = pTemp2->rbnext;
                }
				else
                    pTemp = pTemp->rbnext;

				pTemp->restype = type;
                if (type==kInteger)
                    pTemp->resval.rint = iVal;
                else if (type == kReal)
                    pTemp->resval.rreal = rVal;
                else
					pTemp->resval.rstring = sVal;
                break;  // we're done with the loop so get out
            }
            pOneBack = pTemp;
        }
    }	
	else
	{	// xdata 없을때..

        if (type == kInteger)
			pRb = ads_buildlist(1001, _T("ACAD"), 1000, _T("DSTYLE"), 1002, _T("{"), 1070, dxf, type, iVal, 1002, _T("}"), RTNONE);	
        else if (type == kReal)
			pRb = ads_buildlist(1001, _T("ACAD"), 1000, _T("DSTYLE"), 1002, _T("{"), 1070, dxf, type, rVal, 1002, _T("}"), RTNONE);	
        else {
			pRb = ads_buildlist(1001, _T("ACAD"), 1000, _T("DSTYLE"), 1002, _T("{"), 1070, dxf, type, sVal, 1002, _T("}"), RTNONE);	
            free (sVal);  
        }
    }
    pEnt->setXData(pRb);
    ads_relrb(pRb);
	return true;
}

void dimpost(AcDbDimension* pDim, TCHAR* str)	
{
	AcDbObjectId styleId;
	AcDbDimStyleTableRecord *pRec;
	resbuf *xdata = pDim->xData(_T("ACAD"));	
	if (xdata==NULL) {
		styleId = pDim->dimensionStyle();		
		if (acdbOpenObject(pRec, styleId, AcDb::kForRead)!=Acad::eOk) {
			str=NULL;
			return;	
		}
		pRec->getDimpost(str);		
		pRec->close();
	}
	else {	// xdata 가 존재 할때..		
		pRec = new AcDbDimStyleTableRecord;
		if(pRec) {
			pDim->getDimstyleData(pRec);
			pRec->getDimpost(str);
			delete pRec;
		}
		else
			str=NULL;
	}
}
int dimdec(AcDbDimension* pDim)
{
	int val = 0;
	AcDbObjectId styleId;
	AcDbDimStyleTableRecord *pRec;
	resbuf *xdata = pDim->xData(_T("ACAD"));	
	if (xdata==NULL) {
		styleId = pDim->dimensionStyle();		
		if (acdbOpenObject(pRec, styleId, AcDb::kForRead)!=Acad::eOk)
			return val;	
		val = pRec->dimdec();
		pRec->close();
	}
	else {	// xdata 가 존재 할때..		
		pRec = new AcDbDimStyleTableRecord;
		if(pRec) {
			pDim->getDimstyleData(pRec);
			val = pRec->dimdec();
			delete pRec;
		}		
	}
	return val;
}

int dimzin(AcDbDimension* pDim)
{
	int val = 0;
	AcDbObjectId styleId;
	AcDbDimStyleTableRecord *pRec;
	resbuf *xdata = pDim->xData(_T("ACAD"));	
	if (xdata==NULL) {
		styleId = pDim->dimensionStyle();		
		if (acdbOpenObject(pRec, styleId, AcDb::kForRead)!=Acad::eOk)
			return val;	
		val = pRec->dimzin();
		pRec->close();
	}
	else {	// xdata 가 존재 할때..		
		pRec = new AcDbDimStyleTableRecord;
		if(pRec) {
			pDim->getDimstyleData(pRec);
			val = pRec->dimzin();
			delete pRec;
		}
	}
	return val;
}

int dimunit(AcDbDimension* pDim)
{
	int val = 0;
	AcDbObjectId styleId;
	AcDbDimStyleTableRecord *pRec;
	resbuf *xdata = pDim->xData(_T("ACAD"));	
	if (xdata==NULL) {
		styleId = pDim->dimensionStyle();		
		if (acdbOpenObject(pRec, styleId, AcDb::kForRead)!=Acad::eOk)
			return val;	
		val = pRec->dimunit();
		pRec->close();
	}
	else {	// xdata 가 존재 할때..		
		pRec = new AcDbDimStyleTableRecord;
		if(pRec) {
			pDim->getDimstyleData(pRec);
			val = pRec->dimunit();
			delete pRec;
		}
	}
	return val;
}
double dimlfac(AcDbDimension* pDim)
{
	double val = 0;
	AcDbObjectId styleId;
	AcDbDimStyleTableRecord *pRec;
	resbuf *xdata = pDim->xData(_T("ACAD"));	
	if (xdata==NULL) {
		styleId = pDim->dimensionStyle();		
		if (acdbOpenObject(pRec, styleId, AcDb::kForRead)!=Acad::eOk)
			return val;	
		val = pRec->dimlfac();
		pRec->close();
	}
	else {	// xdata 가 존재 할때..		
		pRec = new AcDbDimStyleTableRecord;
		if(pRec) {
			pDim->getDimstyleData(pRec);
			val = pRec->dimlfac();
			delete pRec;
		}		
	}
	return val;
}


//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리.
//Acad::ErrorStatus postToDb(AcDbEntity* ent)
//{
//    AcDbObjectId objId;
//    return postToDb(ent, objId);
//}
//
//
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId)
//{
//    Acad::ErrorStatus      es;
//    AcDbBlockTable*        pBlockTable;
//    AcDbBlockTableRecord*  pSpaceRecord;
//
//    if ((es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead))
//           != Acad::eOk) {
//        return es;
//    }
//
//    if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, 
//                                 pSpaceRecord,
//                                 AcDb::kForWrite)) != Acad::eOk) {
//        return es;
//    }
//
//    if ((es = pBlockTable->close()) != Acad::eOk) {
//        return es;
//    }
//
//    if ((es = pSpaceRecord->appendAcDbEntity(objId, ent)) != Acad::eOk) {
//        return es;
//    }
//
//    if ((es = pSpaceRecord->close()) != Acad::eOk) {
//        return es;
//    }
//
//    return ent->close();
//}

void CStringInsert(CString& string, int idx, TCHAR ch)	
{
	// 인서트...  012 ,  345,678
	int ln = string.GetLength();
	CString tmp = string ;
	string = tmp.Left(idx) + ch + tmp.Right(ln-idx);
}

void addComma2Num(CString& string)
{
	int scan, spt, ept, cpt, cn;
	scan = string.GetLength() - 1; // 스트링 길이를 구해 스캔 시작점지정..
	while (scan >= 0) { // 전체루프...

		if (string[scan] != _T('.')) { // 스캔한곳이 숫자이면...매스??? 작업시작...	
			ept = scan; // 끝..
			scan--;

			while(
				string[scan] == _T('0') ||	
				string[scan] == _T('1') ||	
				string[scan] == _T('2') ||	
				string[scan] == _T('3') ||	
				string[scan] == _T('4') ||	
				string[scan] == _T('5') ||	
				string[scan] == _T('6') ||	
				string[scan] == _T('7') ||	
				string[scan] == _T('8') ||	
				string[scan] == _T('9') ||	
				string[scan] == _T('.') ) {	

				if (string[scan] == _T('.'))	
					ept = scan - 1;
				scan--;
			}
			spt = scan; // 시작..		

			cn = (ept - spt -1) / 3;  // 시작과 끝나오면 ','삽입
			cpt = ept-2;
			while ( cn >= 1 ) {				
				CStringInsert(string, cpt, _T(','));	
				cn--;
				cpt = cpt - 3;
			}
			scan = spt - 1;
			spt = ept = cpt = cn = 0;
		}
		else 
			scan--;
	}
}

//-- by iknow... 2006.9.6 --// commonarx.lib 포함
//void runByFunctionAddr(const TCHAR* globalCmd)	
//{
//	AcRxFunctionPtr FunctionAddr;
//	FunctionAddr = acedRegCmds->lookupGlobalCmd(globalCmd)->functionAddr();
//	if (!FunctionAddr)
//		ads_printf(_T("%s 명령 수행 실패!"), globalCmd);	
//	else
//		FunctionAddr();
//}

// 텍스트로 콤보 선택하기.
int CStringArray2Combo(CComboBox& ctrl, CStringArray& strArr)
{
	ctrl.ResetContent();
	int len = strArr.GetSize();
	for (int i=0;i<len;i++)
		ctrl.AddString(strArr.GetAt(i));
	ctrl.SetCurSel(0);
	return len;
}



// 추가..
BOOL addToSymbolTableAndClose(AcDbSymbolTableRecord* symRec)
{
//	14용으로 수정.
    BOOL stat = FALSE;
    AcDbSymbolTable* symTbl = openSymbolTable(symRec->isA(), AcDb::kForWrite, acdbCurDwg());
    if (symTbl) {
        Acad::ErrorStatus es = symTbl->add(symRec);
        if (es == Acad::eOk) {
            stat = TRUE;
            symRec->close();
        }
        else {        
			//에러메시지 표시...
            delete symRec;
        }
        symTbl->close();
    }
    return(stat);
}

// 14용.
bool symbolExists(AcRxClass* symTblClass, LPCTSTR name)
{
	if (_tcslen(name))	
		return symbolExists(symTblClass, name, acdbCurDwg());
	return false;
}

// 14용.
bool symbolExists(AcRxClass* symTblClass, LPCTSTR name, AcDbDatabase* db)
{
	ASSERT(symTblClass != NULL);
	ASSERT(db != NULL);

    AcDbSymbolTable* symTbl;
    if ((symTbl = openSymbolTable(symTblClass, AcDb::kForRead, db)) == NULL)
        return false;

    bool symExists = symTbl->has(name);
    symTbl->close();
    return symExists;
}

// 14용 추가...
BOOL isPurgable(AcDbObjectId objId)
{
	AcDbObjectIdArray purgableIds;
	purgableIds.append(objId);

	if (acdbCurDwg()->purge(purgableIds) != Acad::eOk)
        return FALSE;

	if (purgableIds.contains(objId))
		return TRUE;
	return FALSE;
}

//14용. 수정...
AcDbObjectId getCurDimstyleId()
{
	return acdbCurDwg()->dimstyle();
}

CString getCurDimstyleName()
{
	CString dimName;
	symbolIdToName(getCurDimstyleId(), dimName);
	return dimName;
}

//14용. 추가..
CString getCurLayerName()
{
	CString dimName;
	symbolIdToName(getCurLayerId(), dimName);
	return dimName;
}

int getCurLayerColor()
{
	return layerId2Color(getCurLayerId());
}

int layerId2Color(AcDbObjectId LId)
{
	AcDbLayerTableRecord* lRec;
	if (acdbOpenObject(lRec, LId, AcDb::kForRead) != Acad::eOk)
		return 0;
	AcCmColor clr = lRec->color();	
	lRec->close();
	return clr.colorIndex();
}

//14용. 추가..
AcDbObjectId getCurLayerId()
{
	return acdbCurDwg()->clayer();
}

Acad::ErrorStatus objIdToEname(const AcDbObjectId& objId, ads_name& ent)
{
    Acad::ErrorStatus es = acdbGetAdsName(ent, objId);
    ASSERT(es == Acad::eOk);
    return es;
}

// LAYER, LTYPE, VIEW, STYLE, BLOCK, UCS, DIMSTYLE, VPORT
int loadSymTblRec2Combo(CComboBox& ctrl, TCHAR* Tbl)	
{
	struct resbuf *style, *tmp;
	ctrl.ResetContent();
	style =  ads_tblnext(Tbl, 1); //시작
	while (style) {
		for (tmp = style; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp) {
			ctrl.AddString(tmp->resval.rstring);
		}
		ads_relrb(style);
		style = ads_tblnext(Tbl, 0); //계속 찾기
	}
	ctrl.SetCurSel(0);
	return RTNORM;
}


// 콤보의 현재 텍스트 받아오기.
int getSelectCombo(CComboBox& ctrl, CString& Text)
{
	int index = ctrl.GetCurSel();
	if (index != CB_ERR)
		ctrl.GetLBText(index, Text);
	return index;
}

CString getSelectCombo(CComboBox& ctrl)
{
	CString Text;
	int index = ctrl.GetCurSel();
	if (index != CB_ERR)
		ctrl.GetLBText(index, Text);
	return Text;
}

// 텍스트로 콤보 선택하기.
//int setSelectCombo(CComboBox& ctrl, CString& Text)
int setSelectCombo(CComboBox& ctrl, LPCTSTR Text)
{
	int count = ctrl.GetCount();
	if (count == CB_ERR)
		return count;

	int index = ctrl.FindString(-1, Text);
	if (index == CB_ERR)
		ctrl.SetCurSel(0);	
	else
		ctrl.SetCurSel(index);
	return index;
}

// 심볼아뒤로 콤보 선택하기.
int setSelectCombo(CComboBox& ctrl, const AcDbObjectId& symbolId)
{
	CString symName;
	symbolIdToName(symbolId, symName);
	return setSelectCombo(ctrl, symName);
}


void reloadSymTblCmbo(CComboBox& ctrl, TCHAR* Tbl)	
{
	CString tmp = getSelectCombo(ctrl);
	loadSymTblRec2Combo(ctrl, Tbl);
	setSelectCombo(ctrl, tmp);
}



AcDbSymbolTableRecord* openSymbolTableRecord(AcRxClass* symTblClass, const TCHAR *strRec, AcDb::OpenMode mode)	
{
	AcDbSymbolTableRecord *pRec = NULL;
	AcDbSymbolTable *pTbl = openSymbolTable(symTblClass, AcDb::kForRead);
	if (pTbl)
	{
		pTbl->getAt(strRec, pRec, mode);
		pTbl->close();
	}
	return pRec;
}


Acad::ErrorStatus renameSymbol(AcRxClass* symTblClass, const TCHAR* strOld, const TCHAR* strNew)	
{
	Acad::ErrorStatus es = Acad::eInvalidInput;
	CString str(strNew);
	if (str.FindOneOf(_T("`*=|;:<>,\"?/\\")) != -1 || str == _T("")) // 직접 체크 해야함.	
		return es;

	AcDbSymbolTable *pTbl = openSymbolTable(symTblClass, AcDb::kForRead);
	if (pTbl==NULL)		return es;

	AcDbSymbolTableRecord *pRec;	
	es = pTbl->getAt(strOld, pRec, AcDb::kForWrite);
	pTbl->close();			//-- by iknow... 2003.06.20 --//

	if(es==Acad::eOk)	{
		es = pRec->setName(strNew);
		pRec->close();
	}
	return es;
}


Acad::ErrorStatus removeSymbol(AcRxClass* symTblClass, const TCHAR* strRem)	
{
	Acad::ErrorStatus es;
	AcDbObjectId idRem;
	if ((es=nameToSymbolId(symTblClass, strRem, idRem))==Acad::eOk)
	{
		if(isPurgable(idRem))	// 퍼지 가능 확인.
		{
			AcDbObject* pObj;
			if((es = acdbOpenObject(pObj, idRem, AcDb::kForWrite))==Acad::eOk)
			{
				pObj->erase();
				return pObj->close(); // 지운후에 닫기. //-- by iknow... 2003.06.20 --//
			}
		}
		else 
			es = Acad::eHandleInUse; // 사용중.....의미로..
	}
	return es;
}


Acad::ErrorStatus symbolIdToName(const AcDbObjectId& symbolId, CString& name)
{   
    AcDbSymbolTableRecord* tblRec;
    Acad::ErrorStatus es;
    es = acdbOpenObject(tblRec, symbolId, AcDb::kForRead);
    if (es == Acad::eOk)	{
        const TCHAR* locName;	
        tblRec->getName(locName);
        name = locName;
        tblRec->close();
    }
    else
        es = Acad::eInvalidInput;
    return es;
}


AcDbObjectId nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name)
{
	AcDbObjectId recordId;
	nameToSymbolId(symTblClass, name, recordId);
	return recordId;
}


Acad::ErrorStatus nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name,
								 AcDbObjectId& recordId)
{
	AcDbDatabase* pDb = acdbCurDwg();
	return nameToSymbolId(symTblClass, name, recordId, pDb);
}


Acad::ErrorStatus nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name,
								 AcDbObjectId& recordId, AcDbDatabase* db)
{
	ASSERT(symTblClass != NULL);
	ASSERT(db != NULL);

    AcDbSymbolTable* symTbl;
    if ((symTbl = openSymbolTable(symTblClass, AcDb::kForRead, db)) == NULL)
        return Acad::eInvalidInput;

    Acad::ErrorStatus es;
    es = symTbl->getAt(name, recordId);
    symTbl->close();
    return es;
}



AcDbSymbolTable* openSymbolTable(AcRxClass* symTblClass, AcDb::OpenMode mode)
{
	AcDbDatabase* pDb = acdbCurDwg();
	return openSymbolTable(symTblClass, mode, pDb);
}

AcDbSymbolTable* openSymbolTable(AcRxClass* symTblClass,
								 AcDb::OpenMode mode, AcDbDatabase* db)
{
	ASSERT(symTblClass != NULL);
	ASSERT(db != NULL);

    AcDbSymbolTable* symTbl = NULL;
    Acad::ErrorStatus es;

    if (symTblClass == AcDbBlockTableRecord::desc()) {
        AcDbBlockTable* blkTbl;
        es = db->getBlockTable(blkTbl, mode);
        symTbl = blkTbl;
    }
    else if (symTblClass == AcDbDimStyleTableRecord::desc()) {
        AcDbDimStyleTable* dimTbl;
        es = db->getDimStyleTable(dimTbl, mode);
        symTbl = dimTbl;
    }
    else if (symTblClass == AcDbLayerTableRecord::desc()) {
        AcDbLayerTable* layerTbl;
        es = db->getLayerTable(layerTbl, mode);
        symTbl = layerTbl;
    }
    else if (symTblClass == AcDbLinetypeTableRecord::desc()) {
        AcDbLinetypeTable* ltypeTbl;
        es = db->getLinetypeTable(ltypeTbl, mode);
        symTbl = ltypeTbl;
    }
    else if (symTblClass == AcDbTextStyleTableRecord::desc()) {
        AcDbTextStyleTable* textTbl;
        es = db->getTextStyleTable(textTbl, mode);
        symTbl = textTbl;
    }
    else if (symTblClass == AcDbRegAppTableRecord::desc()) {
        AcDbRegAppTable* appTbl;
        es = db->getRegAppTable(appTbl, mode);
        symTbl = appTbl;
    }
    else if (symTblClass == AcDbUCSTableRecord::desc()) {
        AcDbUCSTable* ucsTbl;
        es = db->getUCSTable(ucsTbl, mode);
        symTbl = ucsTbl;
    }
    else if (symTblClass == AcDbViewTableRecord::desc()) {
        AcDbViewTable* viewTbl;
        es = db->getViewTable(viewTbl, mode);
        symTbl = viewTbl;
    }
    else if (symTblClass == AcDbViewportTableRecord::desc()) {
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


// 신규 함수.
// 해당자릿수 하나 아래서 반올림
void roundString(CString& str, double val, int dec)
{
	double tmpVal = val;
	tmpVal *= pow((double)10, dec);	//-- by iknow... 2006.5.23 --// (double)
	tmpVal = floor(tmpVal + 0.5);
	tmpVal *= pow((double)10, -dec);

	CString i;
	i.Format(_T("0.%d"), dec);
	i = _T('%') + i + _T('f');
	str.Format(i, tmpVal);
	return;
}

void strByDimzin(CString& str, int zin)
{
	// 12 , 8 , 4 ;
	if (zin-8 >= 0) {		// 0 억제 루틴..
		if(str.Find(_T('.'))==-1)	
			return;
		while(str.GetAt(str.GetLength())==_T('0'))	
			str.SetAt(str.GetLength(), _T('\0'));	
		if(str.GetAt(str.GetLength())==_T('.'))	
			str.SetAt(str.GetLength(), _T('\0'));	
	}
	return;
}

double getArcLength(double rad, double ang) // 반지름, 오픈 각도.
{
	double len;
	AcGePoint3d ept;

	AcDbArc arc(AcGePoint3d(0,0,0), rad, 0, ang);	
	arc.getEndPoint(ept);
	if (arc.getDistAtPoint(ept, len) != Acad::eOk)
		return 1.0;
	return len;
}



COLORREF COLORREFonLayer(int layerClr, int Clr)
{
	COLORREF color;
	if (Clr == 0 || Clr == 256) //BYBLOCK or BYLAYER
		color = AcadRgb(layerClr); //layer color로 구하기....
	else
		color = AcadRgb(Clr);
	return color;
}

COLORREF dimCOLORREFonLayer(int layerClr, int Clr)
{
	COLORREF color;
	if (Clr == 256) //BYLAYER
		color = AcadRgb(layerClr); //layer color로 구하기....
	else if (Clr == 0) //BYBLOCK
		color = AcadRgb(7);
	else
		color = AcadRgb(Clr);
	return color;
}