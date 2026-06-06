// made by lado

#include "stdafx.h"
#include "stdarx.h"
#include "UtilFunc.h"

extern "C" HINSTANCE _hdllInstance;

//-- by iknow... 2004.03.02 --//	버그 수정하여 별도 파일로 분리.
//Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId)
//{
//    Acad::ErrorStatus      es;
//    AcDbBlockTable*        pBlockTable;
//    AcDbBlockTableRecord*  pSpaceRecord;
//
//	es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
//	if (es != Acad::eOk) return es;
//
//	es = pBlockTable->getAt(ACDB_MODEL_SPACE, pSpaceRecord, AcDb::kForWrite);
//	pBlockTable->close();
//	if (es != Acad::eOk) return es;
//
//    es = pSpaceRecord->appendAcDbEntity(objId, ent);
//	pSpaceRecord->close();
//
//	return es;
//}


bool ExtractJustify(const TCHAR* strJustify, enum AcDb::TextHorzMode &eHorzMode, enum AcDb::TextVertMode &eVertMode)
{
	if (_tcsstr(strJustify, _T("Top"))) eVertMode = AcDb::kTextTop;
	else if (_tcsstr(strJustify, _T("Middle")) && _tcslen(strJustify)>6) eVertMode = AcDb::kTextVertMid;
	else if (_tcsstr(strJustify, _T("Bottom"))) eVertMode = AcDb::kTextBottom;
	else eVertMode = AcDb::kTextBase;

	if (_tcsstr(strJustify, _T("Left"))) eHorzMode = AcDb::kTextLeft;
	else if (_tcsstr(strJustify, _T("Center"))) eHorzMode = AcDb::kTextCenter;
	else if (_tcsstr(strJustify, _T("Right"))) eHorzMode = AcDb::kTextRight;
	else if (_tcsstr(strJustify, _T("Align"))) eHorzMode = AcDb::kTextAlign;
	else if (_tcsstr(strJustify, _T("Fit"))) eHorzMode = AcDb::kTextFit;
	else if (_tcsicmp(strJustify, _T("Middle")) == 0) eHorzMode = AcDb::kTextMid;
	else return false;

	return true;
}

bool GenJustify(enum AcDb::TextHorzMode eHorzMode, enum AcDb::TextVertMode eVertMode, TCHAR* strJustify)
{
	if (eVertMode == AcDb::kTextTop) _tcscpy(strJustify, _T("Top "));
	else if (eVertMode == AcDb::kTextVertMid) _tcscpy(strJustify, _T("Middle "));
	else if (eVertMode == AcDb::kTextBottom) _tcscpy(strJustify, _T("Bottom "));
	else _tcscpy(strJustify, _T(""));

	if (eHorzMode == AcDb::kTextLeft) _tcscat(strJustify, _T("Left"));
	else if (eHorzMode == AcDb::kTextCenter) _tcscat(strJustify, _T("Center"));
	else if (eHorzMode == AcDb::kTextRight) _tcscat(strJustify, _T("Right"));
	else if (eHorzMode == AcDb::kTextAlign) _tcscat(strJustify, _T("Align"));
	else if (eHorzMode == AcDb::kTextFit) _tcscat(strJustify, _T("Fit"));
	else if (eHorzMode == AcDb::kTextMid) _tcscat(strJustify, _T("Middle"));
	else return false;

	return true;
}

bool GetSysVar(const TCHAR* name, TCHAR* result)
{
	TCHAR realname[20];
	_tcscpy(realname, name);

	struct resbuf rb;
	if (ads_getvar(realname, &rb) != RTNORM) return false;
	if (rb.restype != RTSTR) return false;
	_tcscpy(result, rb.resval.rstring);
	free(rb.resval.rstring);

	return true;
}

// trailing back slash...
bool GetMyPath(TCHAR* strPath)
{
	TCHAR strFileName[_MAX_PATH];
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return false;
	// DLL에서 INSTANCE Handle과 MODULE Handle은 동일하다.

	TCHAR Drive[_MAX_DRIVE];
	TCHAR Path[_MAX_PATH];
	TCHAR Filename[_MAX_FNAME];
	TCHAR Ext[_MAX_EXT];
	_tsplitpath(strFileName, Drive, Path, Filename, Ext);

	_tcscpy(strPath, Drive);
	_tcscat(strPath, Path);
	return true;
}
