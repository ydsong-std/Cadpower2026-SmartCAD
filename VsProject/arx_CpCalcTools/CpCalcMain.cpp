//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
// 
//	2002/02/08  by iknow
//
//
// Release 1 :
// Release 2 :
// ...
//////////////////////////////////////////////////////////////////////


#include "stdafx.h"

#include "arx.h"

#include "CpCalcMain.h"
#include "dbsymtb.h"		// 테이블레코드....
#include "adscodes.h"
#include "dbents.h"
#include "CPcalcDlg.h"
#include "OperationFunc.h"	//-- by iknow... 2004.02.12 --//

//-- by iknow... 2006.4.17 --//
//#include "postToDb.h"
#include "geassign.h"



int outOption;

CString dataStyle;
double dataHeight;
AcDbObjectId dataId;


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCpCalcMain::CCpCalcMain()
{

}

CCpCalcMain::~CCpCalcMain()
{

}

bool 
CCpCalcMain::startTextSelect()
{
	if(_dlg == NULL)	return false;	//-- by iknow... 2003.06.20 --//

	ads_name ssname;
	if (selectText(ssname) != true)
		return false;
	if (sendTextString(ssname) != RTNORM)
		return false;
	return true;
}

bool
CCpCalcMain::selectText(ads_name& ssname)
{
	if(_dlg == NULL)	return false;

	struct resbuf* filter;
	filter = ads_buildlist(-4, _T("<or"), RTDXF0, _T("TEXT"), RTDXF0, _T("MTEXT"), -4, _T("or>"), NULL);
	if (!filter) {
		ads_fail(_T(" Create to filter.\n"));
		return false;
	}	
	if (ads_ssget(NULL, NULL, NULL, filter, ssname) != RTNORM)
		return false;

	ads_relrb(filter);
	return true;
}

// '0'-'9', ',', '.'을 검사한다.
static bool IsNumber(LPCTSTR lpszInput)
{
	bool result = true;

	int nLength = ::lstrlen(lpszInput);
	for (int i=0; i<nLength; i++) {
		TCHAR temp = *(lpszInput+i);
		if (!_istdigit(temp) && temp != _T(',') && temp != _T('.')) result = false;
	}

	return result;
} // added by lado

int
CCpCalcMain::sendTextString(ads_name& ssname)
{
	int success;
	Adesk::Int32 count;
	success = ads_sslength(ssname, (Adesk::Int32*)&count);
	if (success != RTNORM) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return success;
	}
	if (count == 0) {
		if (!ads_name_nil(ssname)) ads_ssfree(ssname);
		return RTERROR;
	}

	int j = 0;
	ads_name ename;
	AcDbObjectId objId;
	for (int i=0; i<count; i++) { // 돌아 가면서. 찾아봄.
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(objId, ename) != Acad::eOk) {
			if (!ads_name_nil(ssname)) ads_ssfree(ssname);			
			return RTERROR;
		}
		// 텍스트의 내용 얻기..
		CString tmp = getTextString(objId);
//-- by iknow... 2003.12.31 --// 원상복구. 숫자 이외의 문자가 있을경우 수식처리에서 해당문자 제거. 
		if ( !tmp.IsEmpty() ) {
//		if (!tmp.IsEmpty() && IsNumber(tmp)) { // modified by lado
			if (j == 0) {
				// 오브젝트 아뒤 백업...
				dataId = objId;

				switch ( LastCharIs(_dlg->m_formula) ) {
				case NUMBER :
				case CLOSE :
				case COMMA :
				case DOT :
					tmp = _T('?') + tmp;
					break;
				default : // 기본적으로 안붙임...
					break;
				}
			}
			else
				tmp = _T('?') + tmp;
			_dlg->addstring(tmp);
			j++;			
		}		
//		_dlg->caretMove2End();
		_dlg->saveCaretPos();
	}
	if (!ads_name_nil(ssname)) ads_ssfree(ssname);	
	return RTNORM;
}

TCHAR* 
CCpCalcMain::getTextString(AcDbObjectId& objId)
{
	AcDbEntity *pEnt;
	TCHAR* pCh = NULL;
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead) != Acad::eOk)
		return pCh;

	if (pEnt -> isKindOf(AcDbText::desc()))  {// 텍스트이면...
		pCh = ((AcDbText* )pEnt) -> textString();
		pEnt -> close();
	}
	else { // Mtext이면..
		pCh = ((AcDbMText* )pEnt) -> contents();
		pEnt -> close();

		CString tmp(pCh);
		int ln = tmp.GetLength();
		int pos = tmp.ReverseFind(_T(';'));
		if (pos != -1)
			pCh = (LPTSTR)(LPCTSTR)tmp.Right(ln-pos-1);
		// 텍스트 필터링 모듈 추가....???
		//\f바탕체|b0|i0|c129|p17;7777\P7777\P여러 문자. M^2
	}
	return pCh;
}


CHRTYPE
CCpCalcMain::LastCharIs(CString str)
{
	return charIs(str.GetAt(str.GetLength()));
}


CHRTYPE 
CCpCalcMain::charIs(TCHAR ch)
{
	switch (ch) {
	case _T('0') :
	case _T('1') :
	case _T('2') :
	case _T('3') :
	case _T('4') :
	case _T('5') :
	case _T('6') :
	case _T('7') :
	case _T('8') :
	case _T('9') :	return NUMBER;
	case _T('+') :	return PLUS;
	case _T('-') :	return MINUS;
	case _T('x') :
	case _T('X') :
	case _T('*') :	return TIME;	//		곱셈 확장.
	case _T('/') :	return DIVIDE;
	case _T('(') :	return OPEN;
	case _T(')') :	return CLOSE;
	case _T(',') :	return COMMA;
	case _T('.') :	return DOT;
	case _T('?') :	return QUESTION;
	case _T('=') :	return EQUAL;
	default :	return UNKNOWN_C;
	}
}


CString
CCpCalcMain::remComma2Num(CString string)
{
	CString left, right, tmp;
	tmp = string;
	while (tmp.Find(_T(',')) != -1) {
		left = right = tmp;
		int ln = tmp.GetLength();
		int num = tmp.Find(_T(','));
		tmp = left.Left(num) + right.Right(ln-num-1);
	}
	return tmp;
}

CString
CCpCalcMain::addComma2Num(CString string)
{
	int scan, spt, ept, cpt, cn;
	scan = string.GetLength() - 1; // 스트링 길이를 구해 스캔 시작점지정..
	while (scan >= 0) { // 전체루프...

		if (charIs(string[scan]) == NUMBER) { // 스캔한곳이 숫자이면...매스 작업시작...
			ept = scan; // 끝..
			scan--;
			//-- by iknow... 2006.6.11 --//	(scan>=0) &&  추가...
			while ((scan>=0) && (charIs(string[scan]) == NUMBER || charIs(string[scan]) == DOT)) 
			{
				if (charIs(string[scan]) == DOT)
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
	return string;


	//int scan, spt, ept, cpt, cn;
	//scan = string.GetLength() - 1; // 스트링 길이를 구해 스캔 시작점지정..
	//while (scan >= 0) { // 전체루프...

	//	if (charIs(string[scan]) == NUMBER) { // 스캔한곳이 숫자이면...매스 작업시작...
	//		ept = scan; // 끝..
	//		scan--;
	//		while (charIs(string[scan]) == NUMBER || charIs(string[scan]) == DOT) 
	//		{
	//			if (charIs(string[scan]) == DOT)
	//				ept = scan - 1;
	//			scan--;
	//		}
	//		spt = scan; // 시작..		

	//		cn = (ept - spt -1) / 3;  // 시작과 끝나오면 ','삽입
	//		cpt = ept-2;
	//		while ( cn >= 1 ) {				
	//			CStringInsert(string, cpt, _T(','));
	//			cn--;
	//			cpt = cpt - 3;
	//		}
	//		scan = spt - 1;
	//		spt = ept = cpt = cn = 0;
	//	}
	//	else 
	//		scan--;
	//}
	//return string;
}


int 
CCpCalcMain::CStringInsert(CString& string, int idx, TCHAR ch)
{
	// 인서트...  012 ,  345,678
	int ln = string.GetLength();

	CString tmp = string ;

	string = tmp.Left(idx) + ch + tmp.Right(ln-idx);

	return 0;
}

void CCpCalcMain::startTextOut()	//-- by iknow... 2004.02.12 --//
{
	if(_dlg == NULL)	return;
	_dlg->UpdateData(TRUE);  // 출력전 데이터 동기화....

	ads_point pt1;
	if (getTextPoint(pt1) != RTNORM)	return;

	CString cnt = getContents();
	if (cnt.IsEmpty())					return;

	AcDbObjectId tId;
	AcDbEntity *pFrom, *pTo;

	if (getTextAttributes()) {  // 속성을 지정해서 사용..
		AcDbText* pText = new AcDbText;
		if (hasTxtStyle(dataStyle, tId))
			pText->setTextStyle(tId);
		pText->setPosition(asPnt3d(pt1));
		pText->setHeight(dataHeight);
		pTo = AcDbEntity::cast(pText);
	} else {
		if(acdbOpenObject(pFrom, dataId, AcDb::kForRead)!= Acad::eOk)	return;
		pTo = AcDbEntity::cast(pFrom->clone());
		pFrom->close();
//-- by iknow... 2004.11.19 --//
		AcDbText* pText = AcDbText::cast(pTo);
		if (pText) {
			AcDbText* pText = AcDbText::cast(pTo);
			pText->setHorizontalMode(AcDb::kTextLeft);
			pText->setVerticalMode(AcDb::kTextBase);
			pText->setPosition(asPnt3d(pt1));
			pText->setAlignmentPoint(AcGePoint3d(0,0,0));
		}
		AcDbMText* pMText = AcDbMText::cast(pTo);
		if (pMText) {
//			pMText->setHorizontalMode(AcDb::kTextLeft);
//			pMText->setVerticalMode(AcDb::kTextBottom);
		    pMText->setAttachment(AcDbMText::kBottomLeft);
			pMText->setLocation(asPnt3d(pt1));
		}
//		if (pTo->isKindOf(AcDbText::desc()))  {
//			AcDbText* pText = AcDbText::cast(pTo);
//			pText->setVerticalMode(AcDb::kTextBase);
//			pText->setPosition(asPnt3d(pt1));
//		} else {
//			AcDbMText* pMText = AcDbMText::cast(pTo);
//			pMText->setLocation(asPnt3d(pt1));
//		}
		
	}
	SetTextString(pTo, cnt);
	postToDb(pTo);
}

//void 
//CCpCalcMain::startTextOut()
//{
//	if(_dlg == NULL)	return;
//
//	ads_point pt1;
//	if (getTextPoint(pt1) != RTNORM)		return;
//
//	AcDbText* pText = new AcDbText;
//	_dlg->UpdateData(TRUE);  // 출력하기전 데이터 동기화....
//
//	if (!getTextAttributes()) { // 자동 스타일일때....
//		AcDbEntity* pEnt;
//		if (acdbOpenObject(pEnt, dataId, AcDb::kForRead)==Acad::eOk) {
//			if (pEnt->isKindOf(AcDbMText::desc()) )
//				pText->setHeight( ((AcDbMText* )pEnt)->textHeight() );
//			else
//				pText->copyFrom(pEnt);
//		} else {
//			pText -> setHeight(dataHeight);
//			AcDbObjectId tId;
//			if (hasTxtStyle(dataStyle, tId)) {
//				pText -> setTextStyle(tId);
//			}
//		}
//	}
//	else {  // 지정해서 사용일때..
//		pText -> setHeight(dataHeight);
//		AcDbObjectId tId;
//		if (hasTxtStyle(dataStyle, tId)) {
//			pText -> setTextStyle(tId);
//		}
//	}
//	CString cnt = getContents();
//	if (cnt.IsEmpty()) {
//		AfxMessageBox("출력할 텍스트 내용이 없습니다!     ");
//		delete pText;
//		return;
//	}
//	pText -> setTextString((LPCTSTR)cnt);
//	pText -> setPosition(asPnt3d(pt1));
//	postToDb(pText);
//}


// 자동 스타일이면. 마지막 엔티티의 속성을 카피..
// 지정해서 사용..  스타일과. 크기값을..(현재레이어에. 붙이기.)
bool CCpCalcMain::getTextAttributes()  
{
	_dlg->UpdateData(TRUE);
	if(_dlg->m_chk_style) { // 스타일 지정의 경우. copyFrom
		_dlg -> cmb_txtstyle.GetWindowText(dataStyle);
		dataHeight = _dlg -> m_txtheight;
		return true;
	}
	else {
		dataHeight = 3;
		dataStyle = _T("");
		return false;
	}
}

BOOL
CCpCalcMain::hasTxtStyle(CString txtstyle, AcDbObjectId &tId)
{
	Acad::ErrorStatus es;
	AcDbDatabase* pDb;
	pDb = acdbCurDwg();
	AcDbTextStyleTable* pTable;
	es = pDb->getTextStyleTable(pTable,AcDb::kForRead);
	if (es != Acad::eOk)
		return FALSE;

	es = pTable->getAt((LPCTSTR)txtstyle, tId);
	if (es != Acad::eOk) {
		pTable->close();
		return FALSE;
	}

	es = pTable->close();
	if (es != Acad::eOk)
		return FALSE;
	return TRUE;
}

CString 
CCpCalcMain::getContents()
{
	CString cnt;
	switch (outOption) {
	case 0 : // 수식+결과값 출력..  
		cnt = _dlg->m_formula + _T('=') + _dlg->m_result;
		break;
	case 1 : // 결과값만 출력.
		cnt =  _dlg->m_result;
		break;
	case 2 : // 수식값 출력..
		cnt = _dlg->m_formula;
		break;
	default :
		cnt = _dlg->m_formula + _T('=') + _dlg->m_result;
		break;
	}
	outOption = 0; // 한번 사용후 다시 초기화...
	return cnt;
}


int
CCpCalcMain::getTextPoint(ads_point pt1)
{
	int status;
	TCHAR kwd[10];

	ads_printf(_T("\n>> 계산값 출력 위치지정.....")); // 안내문장.....
	bool loop = true;

	while(loop) {	

		ads_initget(RSG_OTHER, _T("A F"));
		status = GetPoint(NULL, _T("\n계산값 출력위치 지정  또는, 모두(A)/수식(F) : "), pt1);
		if(_dlg == NULL)	return RTCAN;

//	outOption : 0 -> All , outOption : 1 -> Result,  outOption : 2 -> Formula
		switch (status) {
			case RTCAN : return status;
		    case RTNORM :

				outOption = 1;
				loop = false;
				break;

			case RTKWORD : status = ads_getinput(kwd);
				loop = false;
				if (status != RTNORM)	continue;

				if (_tcsicmp(kwd, _T("A")) == 0) {
					status = GetPoint(NULL, _T("\n수식+결과값 출력위치 지정 : "), pt1);
					if(_dlg == NULL)	return RTCAN;
					outOption = 0;
				}

				else if (_tcsicmp(kwd, _T("F")) == 0) {
					status = GetPoint(NULL, _T("\n수식 출력위치 지정 : "), pt1);
					if(_dlg == NULL)	return RTCAN;
					outOption = 2;
				}

				break;
			default :
				ads_printf(_T("\n<*WARNING*> 입력값이 바르지 않습니다!")); // 안내문장.....
				continue;
		}
	}
	return status;
}

//-- by iknow... 2004.01.15 --//
//Acad::ErrorStatus
//CCpCalcMain::Post2Db(AcDbEntity * newEnt)
//{
//	Acad::ErrorStatus es;
//	ASSERT(newEnt != NULL);
//
//	AcDbBlockTable* pBlockTable;
//	es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	
//	AcDbBlockTableRecord* pBlkRec;
//	es = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlkRec, AcDb::kForWrite);
//	if (es != Acad::eOk)
//		return es;
//
//	es = pBlockTable->close();
//	if (es != Acad::eOk)
//		return es;
//
//	AcDbObjectId oId;
//	es = pBlkRec->appendAcDbEntity(oId, newEnt);
//	if (es != Acad::eOk) {
//		pBlkRec->close();
//		newEnt->close();
//		return es;
//	}
//
//	es = pBlkRec->close();
//	if (es != Acad::eOk) {
//		newEnt->close();
//		return es;
//	}
//
//	return newEnt->close();
//}
//
//Acad::ErrorStatus
//CCpCalcMain::Post2Db(AcDbEntity * newEnt, AcDbObjectId & oId)
//{
//	Acad::ErrorStatus es;
//	ASSERT(newEnt != NULL);
//
//	AcDbBlockTable* pBlockTable;
//	es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	
//	AcDbBlockTableRecord* pBlkRec;
//	es = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlkRec, AcDb::kForWrite);
//	if (es != Acad::eOk)
//		return es;
//
//	es = pBlockTable->close();
//	if (es != Acad::eOk)
//		return es;
//
//	es = pBlkRec->appendAcDbEntity(oId, newEnt);
//	if (es != Acad::eOk) {
//		pBlkRec->close();
//		newEnt->close();
//		return es;
//	}
//
//	es = pBlkRec->close();
//	if (es != Acad::eOk) {
//		newEnt->close();
//		return es;
//	}
//
//	return newEnt->close();
//}

//-- by iknow... 2004.03.09 --//
bool CCpCalcMain::remCharacter(CString& string, int nType)
{
	CString lh, rh;
	int index = string.GetLength();
	while (index>0) {
		if(charIs(string[index-1])==nType) {
			lh = string.Left(index-1);
			rh = string.Mid(index);
			string = lh + rh;			
		}
		index--;
	}
	return true;
}
//CString CCpCalcMain::remUnknownChar(CString string)
//{
//	int ln = string.GetLength(); 
//	for (int i=0; i<ln ; i++) {
//		if (CCpCalcMain::charIs(string[i]) == UNKNOWN_C) {
//			string.SetAt(i,'\0'); 
//			ln = string.GetLength();
//			string = string.Left(i) + string.Right(ln-i-1);
//			i--;
//		}
//	}
//	return string;
//}


