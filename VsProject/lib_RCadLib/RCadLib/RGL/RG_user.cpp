#include "stdafx.h"
#include "RG_user.h"

//----------------------------------------------------------------
// UCS좌표를 WCS좌표로 바꾼다.
//----------------------------------------------------------------
int rg_transU2W(const ads_point p1, ads_point p2)
{
	struct resbuf wcs,ucs;
	wcs.restype     = RTSHORT;
	wcs.resval.rint = 0;
	ucs.restype     = RTSHORT;
	ucs.resval.rint = 1;
	return acedTrans(p1, &ucs, &wcs, 0, p2);
}

//----------------------------------------------------------------
// WCS좌표를 UCS좌표로 바꾼다.
//----------------------------------------------------------------
int rg_transW2U(const ads_point p1, ads_point p2)
{
	struct resbuf wcs,ucs;
	wcs.restype     = RTSHORT;
	wcs.resval.rint = 0;
	ucs.restype     = RTSHORT;
	ucs.resval.rint = 1;
	return acedTrans(p1, &wcs, &ucs, 0, p2);
}

//----------------------------------------------------------------
// 입력상태를 가져온다.
//----------------------------------------------------------------
int rg_getInputState(int stat, RgStringArray* pCmdList)
{
	switch(stat){
		case RTCAN:		return -3;
		case RTNONE:	return -2;
		case RTNORM:	return -1;
		case RTKWORD:	break;
	}
	if (!pCmdList)
		return -1;

	//--- key Word 일경우
	TCHAR sopt[50] = {0};
	if (acedGetInput(sopt)!=RTNORM)
		return -3;

	CString kw = sopt;
	int icnt = pCmdList->Length();
	for(int in=0; in<icnt; in++){
		if (kw == pCmdList->At(in))
			return (in);
	}
	return -3;
}

//----------------------------------------------------------------
// keyWord String을 만든다.
//----------------------------------------------------------------
CString rg_makeKeyWord(RgStringArray* pCmdList)
{
	CString sKeyWord = _T("");
	if (!pCmdList)
		return sKeyWord;

	int icnt = pCmdList->Length();
	for(int i=0; i<icnt; i++){
		sKeyWord += _T(" ");
		sKeyWord += pCmdList->At(i);
	}

	return	(sKeyWord.Right(sKeyWord.GetLength()-1));
}

//----------------------------------------------------------------
// 사용자로부터 점을 입력받는다. -1 : 성공, -2: Enter, -3: 취소/실패, 0 ~ : cmdList의 Index 
//----------------------------------------------------------------
int rg_getPoint(TCHAR ctype, ads_point p_get, ads_point p_base, 
				LPCTSTR lpMessage, RgStringArray* pCmdList)
{
	int initFlag = 0;      //RSG_NONULL;    //--- NULL을 입력 못하게
	if (ctype==_T('l')) initFlag += RSG_DASH;   //---- 점선 드래그
	acedInitGet(initFlag, rg_makeKeyWord(pCmdList));

	int stat;
	switch(ctype){
		case _T('l'):
		case _T('L'):
			rg_transW2U(p_base, p_base);
			stat = acedGetPoint(p_base, lpMessage, p_get);
			break;
		case _T('B'):
			rg_transW2U(p_base, p_base);
			stat = acedGetCorner(p_base, lpMessage, p_get);
			break;
		default:
			stat = acedGetPoint(NULL, lpMessage, p_get);
			break;
	}

	rg_transU2W(p_get, p_get);

	if (pCmdList){
		int ret = rg_getInputState(stat, pCmdList);
		return ret;
	}
	else if (stat == RTNORM)
		return -1;
	else if (stat == RTNONE)
		return -2;

	return -3;
}

//----------------------------------------------------------------
// 사용자로부터 점을 입력받는다.
//----------------------------------------------------------------
int rg_getPoint(AcGePoint3d& pt, LPCTSTR sMessage, RgStringArray* pCmdList)
{
	return rg_getPoint(_T(' '), asDblArray(pt), asDblArray(AcGePoint3d()), sMessage, pCmdList);
}

//----------------------------------------------------------------
// 사용자로부터 Angle값을 입력받는다.
//----------------------------------------------------------------
int	rg_getAngleTo(double& rval, LPCTSTR sMessage, AcGePoint3d pBase)
{
	int stat;
	int initFlag = RSG_DASH;   //---- 점선 드래그
	acedInitGet(initFlag, NULL);

	ads_point p_base;
	p_base[0] = pBase.x; p_base[1] = pBase.y; p_base[2] = pBase.z;

	rg_transW2U(p_base, p_base);
	stat = acedGetAngle(p_base, sMessage, &rval);		

	if(stat == RTNONE)
		return 1;
	else if(stat != RTNORM)
		return 0;

	return -1;
}

//----------------------------------------------------------------
// 사용자로부터 라인 형태의 두번째 점을 입력받는다.
//----------------------------------------------------------------
int rg_getPointTo(AcGePoint3d& pt, LPCTSTR sMessage, AcGePoint3d pBase, RgStringArray* pCmdList)
{
	return rg_getPoint(_T('L'), asDblArray(pt), asDblArray(pBase), sMessage, pCmdList);
}

//----------------------------------------------------------------
// 사용자로부터 박스 형태의 두번째 점을 입력받는다.
//----------------------------------------------------------------
int rg_getPointBox(AcGePoint3d& pt, LPCTSTR sMessage, AcGePoint3d pBase, RgStringArray* pCmdList)
{
	return rg_getPoint(_T('B'), asDblArray(pt), asDblArray(pBase), sMessage, pCmdList);
}

//----------------------------------------------------------------
// 사용자로부터 문자열을 입력받는다.
//----------------------------------------------------------------
int rg_getString(CString& sget, LPCTSTR sMessage,  BOOL bAllowSpaces)
{
	TCHAR val[512] = {0};
	int result = acedGetString(bAllowSpaces, (TCHAR*)sMessage, val);

	if (result == RTNORM)
	{
		sget = val;
		return -1;
	}
	else
		return 0;
}

//----------------------------------------------------------------
// 사용자로부터 KeyWord를 입력받는다.
//----------------------------------------------------------------
BOOL rg_getKeyWord(CString& sget, TCHAR* keyword, LPCTSTR sMessage)
{
	TCHAR sopt[132] = {0};
	acedInitGet(0, keyword);

	switch (acedGetKword(sMessage, sopt)) 
	{
	case RTKWORD: acedGetInput(sopt);
	case RTCAN: return false;
	default:
		break;
	} 
	sget = sopt;
	sget.MakeLower();

	return true;
}

//----------------------------------------------------------------
// 사용자로부터 double값을 입력받는다.
//----------------------------------------------------------------
BOOL rg_getReal(double& rval, LPCTSTR lpMessage, double rDefValue)
{
	int result = acedGetReal(lpMessage, &rval);

	if (result == RTNORM){
		return -1;
	}else if(result == RTNONE){
		rval = rDefValue;
		return -1;	
	}else
		return 0;
}

//----------------------------------------------------------------
// 사용자로부터 int값을 입력받는다.
//----------------------------------------------------------------
BOOL rg_getInt(int& ival, LPCTSTR lpMessage, int iDefValue)
{
	int result = acedGetInt(lpMessage, &ival);

	if (result == RTNORM){
		return -1;
	}else if(result == RTNONE){
		ival = iDefValue;
		return -1;	
	}
	else
		return 0;
}


AcDbObjectId rg_getSelectEntity(LPCTSTR sMessage, LPCTSTR lpsGroup, LPCTSTR lpXsubj, RgIntArray eModeArr, int* retVal)
{
	AcDbObjectId EntId;

	if (!lpsGroup && !lpXsubj && (eModeArr.Length()==1 && eModeArr[0]==ENT_TYPE))
	{
		ads_name ename;
		ads_point pt;
		CString smsg = sMessage;

		if (smsg.IsEmpty()) smsg = _T("\nSelect an entity: ");
		int ret = acedEntSel(smsg, ename, pt);
		if(retVal != NULL) *retVal = ret;
		if (ret==RTCAN || ret==RTNONE){
			return NULL;
		}
		else if (ret!=RTNORM)
			return NULL;

		return rg_GetObjectId(ename);;
	}
	else
	{
		return EntId;
	}
}

AcDbObjectId rg_getSelectEntity(LPCTSTR sMessage, int* retVal, LPCTSTR lpsGroup, LPCTSTR lpXsubj, int entMode)
{
	RgIntArray eModeArr;
	eModeArr.Append(entMode);
	return rg_getSelectEntity(sMessage, lpsGroup, lpXsubj, eModeArr, retVal);
}