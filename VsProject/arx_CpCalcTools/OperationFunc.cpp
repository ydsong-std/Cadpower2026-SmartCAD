
#include "stdafx.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"
//#include "profilefunc.h"

#include "OperationFunc.h"

//-- by iknow... 2006.4.17 --//
//#include "postToDb.h"

#include "float.h"
#include "Utility.h"


extern int CheckFunction();

const TCHAR inifile[] = _T("CPCFG.info");		//-- by iknow... 2003.11.07 --//
const TCHAR section[] = _T("CalcTools");


void OperationAdd()
{
	ads_printf(_T("\n선택된 숫자의 합을 구하여 문자로 삽입합니다."));

	if (CheckFunction() != RTNORM)		return;

	OperationProc(_T("+"));
}

void OperationSub()
{
	ads_printf(_T("\n선택된 숫자의 차를 구하여 문자로 삽입합니다."));

	if (CheckFunction() != RTNORM)		return;

	OperationProc(_T("-"));
}

void OperationMul()
{
	ads_printf(_T("\n선택된 숫자의 곱을 구하여 문자로 삽입합니다."));

	if (CheckFunction() != RTNORM)		return;

	OperationProc(_T("*"));
}

void OperationDiv()
{
	ads_printf(_T("\n선택된 숫자의 몫을 구하여 문자로 삽입합니다."));

	if (CheckFunction() != RTNORM)		return;

	OperationProc(_T("/"));
}

void OperationProc(const TCHAR* pszOperator)
{
	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };
	AcDbObjectIdArray idArray;
	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)		return;	

	int i;
	CString strForm, strNum;
	int len = idArray.length();
	double* pFarr = new double[len];	
	for(i=0;i<len;i++) {
		GetTextString(idArray.at(i), strNum);
		RemoveChar(strNum, _T(','));
		if (strNum.IsEmpty()) {
			delete []pFarr;
			ads_printf(_T("\n 입력된 숫자가 바르지 않습니다."));
			return;
		}
		pFarr[i]=_tstof(strNum);
		strForm += strNum;
		strForm += pszOperator;
	}
	strForm = strForm.Mid(0, strForm.GetLength()-1);

	int prec;   
	CString strPath = acpxDataLocation(8) + _T("\\") + inifile;	
	_LoadPro(section, _T("CPLUPREC"), prec, 0, strPath);

	double result=pFarr[0];
	for(i=1;i<len;i++)
	{
		if		(!_tcscmp(pszOperator, _T("+")))	result += pFarr[i];
		else if (!_tcscmp(pszOperator, _T("-")))	result -= pFarr[i];	
		else if (!_tcscmp(pszOperator, _T("*"))) //-- by iknow... 2005.12.9 --// 0.505*1.49=0.7524 로 나오는 오류 수정...
		{		 
			int nPval = prec+1;
			result *= pFarr[i];
			result *= pow(10.0, nPval);	//-- by iknow... 2006.5.9 --//
			for (int j=0;j<nPval;j++)
				result /= pow(10.0, 1);	//-- by iknow... 2006.5.9 --//
		}
		else if (!_tcscmp(pszOperator, _T("/"))) //-- by iknow... 2005.12.9 --// 0.505*1.49=0.7524 로 나오는 오류 수정...
		{
			int nPval = prec+1;
			result /= pFarr[i];
			result *= pow(10.0, nPval);	//-- by iknow... 2006.5.9 --//
			for (int j=0;j<nPval;j++)
				result /= pow(10.0, 1);	//-- by iknow... 2006.5.9 --//
		}
		//else if (!strcmp(pszOperator, "*"))	result *= pFarr[i];
		//else if (!strcmp(pszOperator, "/"))	result /= pFarr[i];
	}
	delete []pFarr;

	ads_point pnt;
	ads_initget(RSG_OTHER, _T("0 1 2 3 4 5 6 7 8 9"));

	CString strMsg, strTag, strResult;
	strTag.Format(_T("%%.%df"), prec);
	result = CheckDoubleError(result, prec);
	strResult.Format(strTag, result);
	ads_printf(_T("\n%s=%s"), strForm, strResult);
	strMsg.Format(_T("\n계산값 삽입점 지정 또는 [소수점 자리수 입력 <%d>] : "), prec);
	int ret = GetPoint(NULL, strMsg, pnt);

	if		(ret==RTCAN)	return;
	else if (ret==RTNORM)	;
	else if	(ret==RTKWORD) {	
		TCHAR kwd[16]=_T("\0");
		if (ads_getinput(kwd)!=RTNORM)		return;
		prec = _ttoi(kwd);
		strTag.Format(_T("%%.%df"), prec);
		result = CheckDoubleError(result, prec);
		strResult.Format(strTag, result);
		ads_printf(_T("\n%s=%s"), strForm, strResult);
		ret = GetPoint(NULL, _T("\n계산값 삽입점 지정 : "), pnt);
		if (ret!=RTNORM)	return;
	}
	else	return;

	strTag.Format(_T("%%.%df"), prec);
	result = CheckDoubleError(result, prec);
	strResult.Format(strTag, result);
	_SavePro(section, _T("CPLUPREC"), prec, strPath);

	AcDbEntity *pFrom, *pTo;
	if(acdbOpenObject(pFrom, idArray.at(0), AcDb::kForRead)!= Acad::eOk)	return;
	pTo = AcDbEntity::cast(pFrom->clone());
	pFrom->close();

//-- by iknow... 2004.11.19 --//	
	AcDbText* pText = AcDbText::cast(pTo);
	if (pText) {
		AcDbText* pText = AcDbText::cast(pTo);
		pText->setHorizontalMode(AcDb::kTextLeft);
		pText->setVerticalMode(AcDb::kTextBase);
		pText->setPosition(asPnt3d(pnt));
		pText->setAlignmentPoint(AcGePoint3d(0,0,0));
		SetTextString(pText, strResult);
	}
	AcDbMText* pMText = AcDbMText::cast(pTo);
	if (pMText) {
//		pMText->setHorizontalMode(AcDb::kTextLeft);
//		pMText->setVerticalMode(AcDb::kTextBottom);
		pMText->setAttachment(AcDbMText::kBottomLeft);
		pMText->setLocation(asPnt3d(pnt));
		SetTextString(pMText, strResult);
	}
	postToDb(pTo);


//	if (pTo->isKindOf(AcDbText::desc()))  {
//		AcDbText* pText = AcDbText::cast(pTo);
//		pText->setPosition(asPnt3d(pnt));
//		pText->setVerticalMode(AcDb::kTextBase);
//		SetTextString(pText, strResult);
//	} else {
//		AcDbMText* pMText = AcDbMText::cast(pTo);
//		pMText->setLocation(asPnt3d(pnt));
//		SetTextString(pMText, strResult);
//	}
//	postToDb(pTo);
}


void M2ConvPy()
{
	ads_printf(_T("\n선택된 숫자를 ㎡ 에서 평 으로 환산하여 바꿉니다."));

	if (CheckFunction() != RTNORM)		return;

	CString strMsg, strTag;
	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };

	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)		return;

	int nFactor;	// 평 환산계수 구하기.  
	CString fpath = acpxDataLocation(8) + _T("\\") + inifile;	
	_LoadPro(_T("AreaPy"), _T("FACTOR"), nFactor, 0, fpath);

	int prec;	// 자리수  
	_LoadPro(section, _T("CPLUPREC"), prec, 0, fpath);	
	strMsg.Format(_T("\n 환산값의 소수점 자리수 입력 <%d>"), prec);	
	if (ads_getint(strMsg, &prec)==RTCAN)	return;
	strTag.Format(_T("%%.%df"), prec);
	_SavePro(section, _T("CPLUPREC"), prec, fpath);	

	CString strText;
	int len = idArray.length();
	for(int i=0;i<len;i++) {
		GetTextString(idArray.at(i), strText);
		RemoveChar(strText, _T(','));
		if(nFactor==0)
			strText.Format(strTag, _tstof(strText) * 0.3025);			
		else
			strText.Format(strTag, _tstof(strText) / 3.3058);			
		SetTextString(idArray.at(i), strText);
	}
}

void PyConvM2()
{	
	ads_printf(_T("\n선택된 숫자를 평 에서 ㎡ 으로 환산하여 바꿉니다."));

	if (CheckFunction() != RTNORM)		return;

	CString strMsg, strTag;
	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };

	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)		return;

	int nFactor;	// 평 환산계수 구하기.   
	CString fpath = acpxDataLocation(8) + _T("\\") + inifile;	
	_LoadPro(_T("AreaPy"), _T("FACTOR"), nFactor, 0, fpath);

	int prec;	// 자리수   
	_LoadPro(section, _T("CPLUPREC"), prec, 0, fpath);	
	strMsg.Format(_T("\n 환산값의 소수점 자리수 입력 <%d>"), prec);	
	if (ads_getint(strMsg, &prec)==RTCAN)	return;
	strTag.Format(_T("%%.%df"), prec);
	_SavePro(section, _T("CPLUPREC"), prec, fpath);	

	CString strText;
	int len = idArray.length();
	for(int i=0;i<len;i++) {
		GetTextString(idArray.at(i), strText);
		RemoveChar(strText, _T(','));
		if(nFactor==0)
			strText.Format(strTag, _tstof(strText) / 0.3025);			
		else
			strText.Format(strTag, _tstof(strText) * 3.3058);			
		SetTextString(idArray.at(i), strText);
	}
}

void CommaAddSub()
{	
	ads_printf(_T("\n선택된 숫자에서 , 를 추가 혹은 제거 합니다."));

	if (CheckFunction() != RTNORM)		return;

	CString strMsg, strTag;
	AcDbObjectIdArray idArray;

	//-- by iknow... 2007.5.3 --//
	AcRxClass* pDesc[] = { AcDbText::desc(),
						   AcDbMText::desc(),
						   NULL };

	Acad::ErrorStatus es = GetEntitySelection(idArray, pDesc);
	if(es != Acad::eOk)		return;

	int prec;	// 자리수   
	CString fpath = acpxDataLocation(8) + _T("\\") + inifile;	
	_LoadPro(section, _T("CPLUPREC"), prec, 0, fpath);

	strMsg.Format(_T("\n 결과값의 소수점 자리수 입력 <%d>"), prec);	
	if (ads_getint(strMsg, &prec)==RTCAN)	return;
	if (prec < 0) return;
	strTag.Format(_T("%%.%df"), prec);
	_SavePro(section, _T("CPLUPREC"), prec, fpath);	

	CString strText;
	int len = idArray.length();

	bool bHaveSep = false;
	GetTextString(idArray.at(0), strText);	// 첫 문자를 기준으로 함.
	if (strText.Find(_T(','))!=-1)		bHaveSep = true;

	for(int i=0;i<len;i++)
	{		
		GetTextString(idArray.at(i), strText);
		RemoveChar(strText, _T(','));
		strText.Format(strTag, _tstof(strText));
		if (!bHaveSep)
			InsertComma(strText);
		SetTextString(idArray.at(i), strText);
	}
}

bool GetTextString(AcDbObjectId objId, CString& rStr)
{
	AcDbEntity	*pEnt;
	if (acdbOpenObject(pEnt, objId, AcDb::kForRead)!= Acad::eOk)		return false;
	bool ok = GetTextString(pEnt, rStr);
	pEnt->close();
	return ok;
}

bool GetTextString(const AcDbEntity* pEnt, CString& rStr)	//????
{
	if(!pEnt || !pEnt->isReadEnabled())		return false;

	int nStart, nEnd;
	TCHAR *pszBuf=NULL;
	if (pEnt->isKindOf(AcDbText::desc()))  {
		AcDbText* pText = AcDbText::cast(pEnt);
		pszBuf = pText->textString();
		if (pszBuf) {
			rStr = pszBuf;
			free(pszBuf);
		}
	} else if(pEnt->isKindOf(AcDbMText::desc())) {
		AcDbMText* pMText = AcDbMText::cast(pEnt);
		pszBuf = pMText->contents();
		if (pszBuf) {
			rStr = pszBuf;
			free(pszBuf);
			if ((nStart=rStr.Find(_T(';')))!=-1)
				rStr = rStr.Mid(nStart+1);
			if ((nEnd=rStr.Find(_T("\\f")))!=-1)
				rStr = rStr.Mid(0, nEnd);
			if ((nEnd=rStr.Find(_T('}')))!=-1)
				rStr = rStr.Mid(0, nEnd);
		}
	}
	else
		return false;
	return true;
}

bool SetTextString(AcDbObjectId objId, const TCHAR* pszStr)
{
	if(!pszStr)		return false;

	AcDbEntity	*pEnt;
	if (acdbOpenObject(pEnt, objId, AcDb::kForWrite)!= Acad::eOk)		return false;
	bool ok = SetTextString(pEnt, pszStr);
	pEnt->close();
	return ok;
}

bool SetTextString(AcDbEntity* pEnt, const TCHAR* pszStr)
{
	if(!pEnt || !pEnt->isWriteEnabled() || !pszStr)		return false;

	CString strBuf;
	TCHAR *pszBuf=NULL;
	if (pEnt->isKindOf(AcDbText::desc()))  {
		AcDbText* pText = AcDbText::cast(pEnt);
		pText->setTextString(pszStr);
	} else if(pEnt->isKindOf(AcDbMText::desc())) {
		AcDbMText* pMText = AcDbMText::cast(pEnt);
		pszBuf = pMText->contents();
		if(pszBuf) {
			strBuf = pszBuf;
			free(pszBuf);
			int nStart = strBuf.Find(_T(';'));
			if (nStart)
				strBuf = strBuf.Left(nStart+1);
			strBuf = strBuf + pszStr + _T("}");
			pMText->setContents(strBuf);
		}
	}
	else
		return false;
	return true;
}

bool RemoveChar(CString& rStr, TCHAR ch)	// for VC++ 5.0
{
	int pos;
	CString buf1, buf2;
	while((pos=rStr.Find(ch))!=-1) {	
		buf1 = rStr.Mid(0, pos);
		buf2 = rStr.Mid(pos+1);
		rStr = buf1 + buf2;
	}
	return true;
}


bool InsertChar(CString& rStr, int nIdx, TCHAR ch)
{
	if (nIdx > rStr.GetLength())	return false;

	CString buf1, buf2;
	buf1 = rStr.Mid(0, nIdx);
	buf2 = rStr.Mid(nIdx);
	rStr = buf1 + ch + buf2;
	return true;
}

bool InsertComma(CString& rStr)
{
	int len = rStr.GetLength();
	if (len<=0)		return false;

	int pos;
	if((pos=rStr.Find(_T('.')))==-1) // . 소수 아래가 없을때는 끝으로.
		pos = len;
	while(1) {
		if (pos<=3)		break;
		pos -= 3;
		InsertChar(rStr, pos, _T(','));			
	}
	return true;
}




//-- by iknow... 2007.5.3 --// CommonArx AcSelection 사용...
//
//
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection)
//{
//	long length;
//	ads_sslength(selection, &length);
//	if(length == 0)	{
//		ads_ssfree(selection);
//		return Acad::eInvalidInput;
//	}
//	ads_name entName;
//	AcDbObjectId oId;
//	AcDbEntity* pEnt;
//	Acad::ErrorStatus es;
//	long rejected = 0;
//	for(long i=0; i<length; i++) {
//		ads_ssname(selection, i, entName);
//		acdbGetObjectId(oId, entName);
//		es = acdbOpenAcDbEntity(pEnt, oId, AcDb::kForRead);
//		if(es != Acad::eOk) {
//			//ads_ssfree(selection);	//-- by iknow... 2007.5.3 --//
//			return es;
//		}
//		if(pEnt->isKindOf(AcDbText::desc()) || pEnt->isKindOf(AcDbMText::desc()))
//			idArray.append(oId);
//		else
//			rejected++;
//		pEnt->close();
//	}
//	if(rejected > 0)
//		ads_printf(_T("%d 개의 객체가 필터처리 되었습니다!\n"), rejected);
//	//ads_ssfree(selection);	//-- by iknow... 2007.5.3 --//
//	if(idArray.length() == 0)
//		return Acad::eInvalidInput;
//	return Acad::eOk;
//}
//
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray)
//{
//	ads_name selection;
//	int rc = ads_ssget(NULL, NULL, NULL, NULL, selection);
//	if(rc != RTNORM)
//		return Acad::eInvalidInput;
//	return SelectEntity(idArray, selection);
//}
//
//Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray)
//{
//	ads_name ss;
//	int ret = ads_ssget(_T("_I"), NULL, NULL, NULL, ss); 
//	Acad::ErrorStatus es;
//	if(ret != RTNORM) {
//		es = SelectEntity(idArray);
//		if(es == Acad::eInvalidInput) {
//			ads_printf(_T("객체가 선택되지 않았습니다!\n"));
//			return es;
//		}
//		if(es != Acad::eOk)
//			return es;
//	}
//	else {
//		es = SelectEntity(idArray, ss);
//		if(es == Acad::eInvalidInput) {
//			ads_printf(_T("객체가 선택되지 않았습니다!\n"));
//			return es;
//		}			
//		if(es != Acad::eOk)
//			return es;
//	}
//	return Acad::eOk;
//}
