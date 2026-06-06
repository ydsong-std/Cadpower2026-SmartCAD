#include "stdafx.h"
#include "LeaderUiFunc.h"


#include "dbxutil.h"




#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif







//-- by iknow... 2007.5.3 --//  CommonArx AcSelection.h 사용..
////-----------------------------------------------------------------------------
//Acad::ErrorStatus selectEntity(AcDbObjectIdArray& idArray, ads_name selection, 
//							   AcRxClass* Desc)
//{
//	long length;
//	acedSSLength(selection, &length);
//	if(length == 0)	{
//		acedSSFree(selection);
//		return Acad::eInvalidInput;
//	}
//	ads_name entName;
//	AcDbObjectId oId;
//	AcDbEntity* pEnt;
//	Acad::ErrorStatus es;
//	long rejected = 0;
//	for(long i=0; i<length; i++) {
//		acedSSName(selection, i, entName);
//		acdbGetObjectId(oId, entName);
//		es = acdbOpenAcDbEntity(pEnt, oId, AcDb::kForRead);
//		if(es != Acad::eOk) {
//			acedSSFree(selection);
//			return es;
//		}
//		if(pEnt->isKindOf(Desc))
//			idArray.append(oId);
//		else
//			rejected++;
//		pEnt->close();
//	}
//	if(rejected > 0)
//		acutPrintf(_T("%d 개의 객체가 필터처리 되었습니다!\n"), rejected); 
//	acedSSFree(selection);
//	if(idArray.length() == 0)
//		return Acad::eInvalidInput;
//	return Acad::eOk;
//}
//
//Acad::ErrorStatus selectEntity(AcDbObjectIdArray& idArray,  AcRxClass* Desc)
//{
//	ads_name selection;
//	int rc = acedSSGet(NULL, NULL, NULL, NULL, selection);
//	if(rc != RTNORM)
//		return Acad::eInvalidInput;
//	return selectEntity(idArray, selection, Desc);
//}
//
//Acad::ErrorStatus getEntitySelection(AcDbObjectIdArray& idArray, AcRxClass* Desc)
//{
//	ads_name ss;
//	int ret = acedSSGet(_T("_I"), NULL, NULL, NULL, ss);  
//	Acad::ErrorStatus es;
//	if(ret != RTNORM) {
//		es = selectEntity(idArray, Desc);
//		if(es == Acad::eInvalidInput) {
//			acutPrintf(_T("객체가 선택되지 않았습니다!\n")); 
//			return es;
//		}
//		if(es != Acad::eOk)
//			return es;
//	}
//	else {
//		es = selectEntity(idArray, ss, Desc);
//		if(es == Acad::eInvalidInput) { 
//			acutPrintf(_T("객체가 선택되지 않았습니다!\n")); 
//			return es;
//		}			
//		if(es != Acad::eOk)
//			return es;
//	}
//	return Acad::eOk;
//}

//-----------------------------------------------------------------------------

AcGeVector3d psmsXvector()
{
    if(inPaperSpace())
		return acdbHostApplicationServices()->workingDatabase()->pucsxdir();
	return acdbHostApplicationServices()->workingDatabase()->ucsxdir();
}


AcGeVector3d psmsYvector()
{
    if(inPaperSpace())
		return acdbHostApplicationServices()->workingDatabase()->pucsydir();
	return acdbHostApplicationServices()->workingDatabase()->ucsydir();
}

AcGeVector3d psmsZvector()
{
	AcGeVector3d xVec, yVec, zVec;
    if(inPaperSpace()) {
      xVec = acdbHostApplicationServices()->workingDatabase()->pucsxdir();
      yVec = acdbHostApplicationServices()->workingDatabase()->pucsydir();
    } else {
      xVec = acdbHostApplicationServices()->workingDatabase()->ucsxdir();
      yVec = acdbHostApplicationServices()->workingDatabase()->ucsydir();
    }
    zVec = xVec.crossProduct(yVec);
	return zVec;
}

bool inPaperSpace()
{
    return (getIntSysVar(_T("TILEMODE")) == 0) && (getIntSysVar(_T("CVPORT")) == 1); 
}

int getIntSysVar(TCHAR* pszVarName) 
{   
    struct resbuf rb;
    acedGetVar(pszVarName,&rb);
    return(rb.resval.rint);
}

bool setIntSysVar(TCHAR* pszVarName, int val) 
{   
    struct resbuf rb;
    rb.restype = RTSHORT;
    rb.resval.rint = val;
    return (acedSetVar(pszVarName,&rb) == RTNORM);
}


// commonfunc 로 대체.
////-----------------------------------------------------------------------------
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId)
//{
//
//    Acad::ErrorStatus      es;
//    AcDbBlockTable*        pBlockTable;
//    AcDbBlockTableRecord*  pSpaceRecord;
//	AcDbDatabase* pDb = acDocManager->curDocument()->database();
//	AcDbDatabase* pWkDb = acdbHostApplicationServices()->workingDatabase();
//	assert(pWkDb == pDb);
//	AcDbDatabase* pCurDb = curDoc()->database();
//	assert(pCurDb == pDb);
//	acDocManager->lockDocument(curDoc(), AcAp::kWrite);
//
//
//    if ((es = pDb->getSymbolTable(pBlockTable, AcDb::kForRead)) != Acad::eOk) {
//        return es;
//    }
//
//    if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, 
//                                 pSpaceRecord,
//                                 AcDb::kForWrite)) != Acad::eOk) {
//		acDocManager->unlockDocument(curDoc());
//        return es;
//    }
//
//    if ((es = pBlockTable->close()) != Acad::eOk) {
//		acDocManager->unlockDocument(curDoc());
//        return es;
//    }
//
//    if ((es = pSpaceRecord->appendAcDbEntity(objId, ent)) != Acad::eOk) {
//		acDocManager->unlockDocument(curDoc());
//        return es;
//    }
//
//    if ((es = pSpaceRecord->close()) != Acad::eOk) {
//		acDocManager->unlockDocument(curDoc());
//        return es;
//    }
//
//	es =  ent->close();
//	acDocManager->unlockDocument(curDoc());
//	return es;
//}
//
//
//Acad::ErrorStatus postToDb(AcDbEntity* ent)
//{
//    AcDbObjectId objId;
//
//    return postToDb(ent, objId);
//}


void midPoint(const AcGePoint3d spt, const AcGePoint3d ept,
			  AcGePoint3d& mpt)
{
	mpt.x = (spt.x + ept.x) / 2.0;
	mpt.y = (spt.y + ept.y) / 2.0;
	mpt.z = (spt.z + ept.z) / 2.0;
}


//
// 두점을 기준으로 한 p3의 위치 찾기...
//
//
//                ┃              ┃
//                ┃     －１     ┃
//    －３        ┃              ┃       －４
//                ３              ４
//              p1┃            p2┃
//  ━━━１━━━╋━━━０━━━╋━━━２━━━━
//                ┃              ┃
//                ５              ６
//    －５        ┃              ┃       －６
//                ┃     －２     ┃
//                ┃              ┃
//
int positionOnLine(const AcGePoint3d pt1, const AcGePoint3d pt2,
				   const AcGeVector3d normal, AcGePoint3d pt3)
{
	AcGeVector3d Vec1 = AcGeVector3d(pt3 - pt1);
	AcGeVector3d Vec2 = AcGeVector3d(pt3 - pt2);

	AcGeVector3d V1 = AcGeVector3d(Vec1).normalize();
	AcGeVector3d V2 = AcGeVector3d(Vec2).normalize();

	AcGeVector3d ri = AcGeVector3d(pt2 - pt1).normalize();
	AcGeVector3d up = AcGeVector3d(normal).crossProduct(AcGeVector3d(ri)).normalize();
	AcGeVector3d dn = AcGeVector3d(up).negate().normalize();
	AcGeVector3d le = AcGeVector3d(ri).negate().normalize();

	AcGeVector3d pxV1 = Vec1.orthoProject(up);  // x축(가정)에 투영된 벡터값.
	AcGeVector3d pxV2 = Vec2.orthoProject(up);

	AcGeVector3d pyV1 = Vec1.orthoProject(le);  // y축(가정)에 투영된 벡터값.
	AcGeVector3d pyV2 = Vec2.orthoProject(le);

	if (pt1 == pt3 || pt2 == pt3) // 기준점과 일치할 경우.
		return 0;
	//-- by iknow... 2006.6.28 --//
	if (-V1 == V2)	return 0;
	//if (AcGeVector3d(V1).negate() == V2)	return 0;

	if (Vec1.length() < Vec2.length() && V1 == V2)
		return 1;

	if (Vec1.length() > Vec2.length() && V1 == V2)
		return 2;

	if (V1 == up)
		return 3;

	if (V2 == up)
		return 4;

	if (V1 == dn)
		return 5;

	if (V2 == dn)
		return 6;

	//-- by iknow... 2006.6.28 --//
	if (pyV1.normal() == up && -pxV1.normal() == pxV2.normal())		return -1;
	if (pyV1.normal() == dn && -pxV1.normal() == pxV2.normal())		return -2;
	if (pyV1.normal() == up && Vec1.length() < Vec2.length())		return -3;
	if (pyV1.normal() == up && Vec1.length() > Vec2.length())		return -4;
	if (pyV1.normal() == dn && Vec1.length() < Vec2.length())		return -5;
	if (pyV1.normal() == dn && Vec1.length() > Vec2.length())		return -6;
	else	return -7;
	//if (AcGeVector3d(pyV1).normalize() == up &&
	//	AcGeVector3d(pxV1).negate().normalize() == AcGeVector3d(pxV2).normalize())
	//	return -1;
	//if (AcGeVector3d(pyV1).normalize() == dn &&
	//	AcGeVector3d(pxV1).negate().normalize() == AcGeVector3d(pxV2).normalize())
	//	return -2;
	//if (AcGeVector3d(pyV1).normalize() == up &&
	//	Vec1.length() < Vec2.length())
	//	return -3;
	//if (AcGeVector3d(pyV1).normalize() == up &&
	//	Vec1.length() > Vec2.length())
	//	return -4;
	//if (AcGeVector3d(pyV1).normalize() == dn &&
	//	Vec1.length() < Vec2.length())
	//	return -5;
	//if (AcGeVector3d(pyV1).normalize() == dn &&
	//	Vec1.length() > Vec2.length())
	//	return -6;
	//else
	//	return -7; // 에러...
	//
}




int split(const CString str, const CString delim, CStringArray &strarray)
{	
	CString result;
	int startpos=0;
	int endpos;
	while ((endpos = str.Find(delim,startpos)) != -1){
		result = str.Mid(startpos,endpos-startpos);
		strarray.Add(result);
		startpos = endpos+delim.GetLength();
	};
	result = str.Mid(startpos,str.GetLength()-startpos);
	strarray.Add(result);
	return strarray.GetSize();
}

Adesk::Boolean intersPt(const AcGePoint3d spt1, const AcGePoint3d ept1,
						const AcGePoint3d spt2, const AcGePoint3d ept2,
						AcGePoint3d& ipt) 
{
	AcGeLine3d line1, line2;
	line1.set(spt1, ept1);
	line2.set(spt2, ept2);
	return line1.intersectWith(line2, ipt);
}


// 점1 점2 ... 주어진 점이 점1.2선 안에 있는지.
bool oneLine(const AcGePoint3d pt1, const AcGePoint3d pt2,
							 const AcGePoint3d pt3)
{
	AcGeVector3d Vec1 = AcGeVector3d(pt3 - pt1);
	AcGeVector3d Vec2 = AcGeVector3d(pt3 - pt2);
	if (pt1 == pt3 || pt2 == pt3)
		return true;
	if ((Vec1.negate()).normalize() == Vec2.normalize())
		return true;
	return false;
}


// 점1 점2 ... 주어진 점이 점1.2선상 1방향 밖에 있는지.
bool externPt1(const AcGePoint3d pt1, const AcGePoint3d pt2,
							   const AcGePoint3d pt3)
{
	AcGeVector3d Vec1 = AcGeVector3d(pt3 - pt1);
	AcGeVector3d Vec2 = AcGeVector3d(pt3 - pt2);
	if (Vec1.length() < Vec2.length() && Vec1.normalize() == Vec2.normalize())
		return true;
	return false;
}



Acad::ErrorStatus ptOffset(const AcGePoint3d& opt, const AcGeVector3d& off,
						   const int num, AcGePoint3dArray& nArr)
{
	AcGePoint3d tmp = opt;
	for (int i = 0;i < num;i++)	{ 
		nArr.append(tmp); // setall 로 초기화 하지 말것....???
		tmp = tmp + off;
	}
	return Acad::eOk;
}

Acad::ErrorStatus ptArrayOffset(const AcGePoint3dArray& oArr,
								AcGePoint3dArray& nArr,
								AcGeVector3d offset)
{
	nArr = oArr;
	for (int i = 0;i < oArr.length();i++) {
// 에러보정 방법 찾을것.
//		if(!nArr.isValid(i))
//			return Acad::eNotApplicable;
		AcGePoint3d npt = oArr.at(i) + offset;
		nArr.setAt(i, npt);
	}
	return Acad::eOk;
}



AcDbObjectId getCurDimstyleId()
{
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();
	return pDb->dimstyle();
}


CString getCurDimstyleName()
{
	CString dimName;
	symbolIdToName(getCurDimstyleId(), dimName);
	return dimName;
}


// LAYER, LTYPE, VIEW, STYLE, BLOCK, UCS, DIMSTYLE, VPORT
void getArraySymTblRec(CStringArray& arr, TCHAR* Tbl) 
{
	struct resbuf *style, *tmp;
	CString str;
	style =  ads_tblnext(Tbl, 1); //시작
	while (style) {
		for (tmp = style; tmp != NULL; tmp = tmp->rbnext) {
			if (tmp->restype == 2) break; //Symbol Name type == 2
		}
		if (tmp) {
			str = tmp->resval.rstring;
			arr.Add(str);
		}
		ads_relrb(style);
		style = ads_tblnext(Tbl, 0); //계속 찾기
	}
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
int setSelectCombo(CComboBox& ctrl, CString& Text)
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



Acad::ErrorStatus symbolIdToName(const AcDbObjectId& symbolId, CString& name)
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


AcDbObjectId nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name)
{
	AcDbObjectId recordId;
	nameToSymbolId(symTblClass, name, recordId);
	return recordId;
}


Acad::ErrorStatus nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name,
								 AcDbObjectId& recordId)
{
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();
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
	AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();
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


BOOL setSymbolName(AcDbSymbolTableRecord* newRec, LPCTSTR newName)
{
    Acad::ErrorStatus es;
    es = newRec->setName(newName);
    if (es != Acad::eOk) {
        newRec->close();
    }
    return(es);
}


//-- by iknow... 2006.7.3 --//
int indexOfKeyWord(const TCHAR* keyWord, const TCHAR* initList) 
{
    const TCHAR* spaceAfterKW = NULL; 
    const TCHAR* tmpPtr       = NULL; 
    const TCHAR* kwPosition   = NULL; 
    int i = 0;

    // Set the tmpPtr to the character after the first underscore. This
    // will be the start of the non-translated strings. 
    // acedGetInput() returns English!
    //
    // Bypass the const'ness of initList.
    tmpPtr = _tcsstr(initList, *&(initList)); 
    kwPosition = _tcsstr(tmpPtr, keyWord); 

    while(spaceAfterKW < kwPosition) {
        spaceAfterKW = _tcsstr(tmpPtr, _T(" ")); 
        if (spaceAfterKW == NULL || spaceAfterKW > kwPosition) 
            break;
        tmpPtr = spaceAfterKW + 1;
        i++;
    }
    return i;
}


// 대입한 비율로 실제 길이나누기.
// 길이가 길어도 되는지 확인요...
AcGeDoubleArray dividedByRatio(AcGeDoubleArray ratio, double total)
{
	AcGeDoubleArray rslt;
	double tmp = 0.0;

	int len = ratio.length();

	int i=0;	//-- by iknow... 2006.7.3 --// vc8 for scope
	for (i=0;i<len;i++)
		tmp += ratio.at(i);

	if (tmp == 0) // 에러방지..
		return rslt;

	tmp = total / tmp;  // 최소단위당 값을 tmp에.
	for (i=0;i<len;i++)
		rslt.setAt(i, tmp * ratio.at(i));
	
	tmp = 0.0; // 보정..  나눠진 값을 tmp에.
	for (i=0;i<len;i++)
		tmp += rslt.at(i);
	if (total != tmp) {
		tmp = total - tmp;
		rslt.setAt(0, rslt.at(0) + tmp);
	}
	return rslt;
}


// 추가기능..
AcGePlane getUcsPlane()
{
	AcDbDatabase * pDb = acdbHostApplicationServices()->workingDatabase();
	ASSERT(pDb != NULL);
	return getUcsPlane(pDb);
}

AcGePlane getUcsPlane(AcDbDatabase* db)
{
	ASSERT(db != NULL);

    AcGeMatrix3d m;

	if (acdbUcsMatrix(m, db)) {
		AcGePoint3d origin;
		AcGeVector3d xDir, yDir, zDir;

		m.getCoordSystem(origin, xDir, yDir, zDir);
		AcGePlane ucsPlane(origin, xDir, yDir);
		return ucsPlane;
	}
	else {
		ASSERT(0);
        AcGePlane ucsPlane(AcGePoint3d::kOrigin, AcGeVector3d::kIdentity);
        return ucsPlane;
	}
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

BOOL VarGetString(const TCHAR *sym, LPTSTR str) 
{
   struct resbuf rbb;
   if(ads_getvar(sym,&rbb)!=RTNORM)
	   return FALSE;
   _stprintf(str, _T("%s"), rbb.resval.rstring); 
   free(rbb.resval.rstring);
   return TRUE;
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

void UpdateGraphics(AcRxClass* aClass)
{
	AcDbEntity *pEntity;
	AcDbBlockTable *pTable;
	AcDbBlockTableRecord* pRecord;

#ifndef _ACAD_VER_R14_
	acDocManager->lockDocument(acDocManager->curDocument(), AcAp::kWrite);	
#endif// _ACAD_VER_R14_

	AcDbDatabase* pDb = acdbCurDwg();
	if (pDb->getBlockTable(pTable, AcDb::kForRead)==Acad::eOk) {
		if (pTable->getAt(ACDB_MODEL_SPACE, pRecord,AcDb::kForRead)==Acad::eOk){
			AcDbBlockTableRecordIterator* pIter;
			if (pRecord->newIterator(pIter)==Acad::eOk) {
				for (pIter->start();!pIter->done(); pIter->step()) {
					if (pIter->getEntity(pEntity, AcDb::kForWrite) == Acad::eOk) {
						if (pEntity->isKindOf(aClass))
							pEntity->recordGraphicsModified();						
						pEntity->close();
					}
				}
				if (pIter)
					delete (pIter);
			}
			pRecord->close();
		}
		pTable->close();
	}	
	actrTransactionManager->flushGraphics();

#ifndef _ACAD_VER_R14_
	acDocManager->unlockDocument(acDocManager->curDocument());
#endif// _ACAD_VER_R14_
}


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



Acad::ErrorStatus renameSymbol(AcRxClass* symTblClass, const TCHAR* strOld, const TCHAR* strNew) 
{
	Acad::ErrorStatus es;
	CString str(strNew);
	if (str.FindOneOf(_T("`*=|;:<>,\"?/\\")) != -1 || str == _T("")) // 직접 체크 해야함.   
		return Acad::eInvalidInput;

	AcDbSymbolTable *pTbl = openSymbolTable(symTblClass, AcDb::kForWrite);
	if (pTbl)
	{		
		AcDbSymbolTableRecord *pRec;
		if ((es=pTbl->getAt(strOld, pRec, AcDb::kForWrite))==Acad::eOk)
		{
			if ((es=pRec->setName(strNew))==Acad::eOk)
			{
				pTbl->close();
				pRec->close();
				return es;
			}
			pRec->close();
		}
		pTbl->close();
	}
	else
		es=Acad::eInvalidInput;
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
				return pObj->close(); // 지운후에 닫기.
				return Acad::eOk; // ???
			}
		}
		else 
			es = Acad::eHandleInUse; // 사용중.....의미로..
	}
	return es;
}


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