// made by lado

#include "StdAfx.h"
#include "StdArx.h"
#include "LibChgFunc.h"
#include "io.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "adslib.h"
//#include "adsdlg.h"
//#include "dbents.h"
//#include "swLock.h"
//#include "CpVersion.h"
//#include "CpCoVariable.h"

#include "BlockFunc.h"
#include "DataNaming.h"

void get_var_int(TCHAR *var, int& value);	
void set_var_int(TCHAR *var, int value);	
bool changeBlock(const AcDbObjectIdArray& idArr, int nCode);
bool findpath(const TCHAR* strBasePath, const TCHAR* strFile, TCHAR* strResult);	

void Library_Block_Change()
{
	int old;
	get_var_int(_T("highlight"), old);	
	set_var_int(_T("highlight"), 1);	

	ads_name ssname;
	struct resbuf *pRb = ads_buildlist(RTDXF0, _T("INSERT"), RTNONE);	
	//while (ads_ssget(NULL, NULL, NULL, pRb, ssname) == RTNORM) {
	if (ads_ssget(NULL, NULL, NULL, pRb, ssname) == RTNORM) {
		//ads_initget(1, "Simple Detail 3d");
		ads_initget(1, _T("Simple Detail"));	
		TCHAR buf[132];	
		//if (ads_getkword("\n Change to Simple/Detail/3d : ", buf) != RTNORM) {
		if (ads_getkword(_T("\n Change to Simple/Detail : "), buf) != RTNORM) {	
			ads_printf(_T("\n<*ERROR*> 입력이 올바르지 않습니다. 다시 시도하시기 바랍니다."));	
			//break;
			return;
		}

		int nCode;
		if (_tcsicmp(buf, _T("Simple")) == 0) nCode = 1;	
		else if (_tcsicmp(buf, _T("Detail")) == 0) nCode = 2;	
	//	else if (stricmp(buf, "3d") == 0) nCode = 3;
		else nCode = 0;

		Adesk::Int32 lCount;
		ads_name ename;
		AcDbObjectIdArray idarrBlk;
		ads_sslength(ssname, (Adesk::Int32*)&lCount);
		for (long i=0l; i<lCount; i++) {
			if (ads_ssname(ssname, i, ename) != RTNORM) continue;
			AcDbObjectId idEnt;
			if (acdbGetObjectId(idEnt, ename) != Acad::eOk) continue;
			idarrBlk.append(idEnt);
		}

		changeBlock(idarrBlk, nCode);

	}
	ads_relrb(pRb);
	ads_ssfree(ssname);

	set_var_int(_T("highlight"), old);	
}

void Detail_To_Simple()
{
	CDataNaming dn(acpxDataLocation(8)+_T("\\CpBlockData.info"));	
	CString wc = dn.GetSearchName(NULL, _T("D"), NULL, NULL, NULL);	

	//struct resbuf *pRb = ads_buildlist(RTDXF0, "INSERT", 2, "2@`-*", RTNONE);
	struct resbuf *pRb = ads_buildlist(RTDXF0, _T("INSERT"), 2, wc, RTNONE);	

	ads_name ssname;
	//while (ads_ssget(NULL, NULL, NULL, pRb, ssname) == RTNORM) {
	if (ads_ssget(NULL, NULL, NULL, pRb, ssname) == RTNORM) {
		long lCount;
		ads_name ename;
		AcDbObjectIdArray idarrBlk;
		ads_sslength(ssname, (Adesk::Int32*)&lCount);
		for (long i=0l; i<lCount; i++) {
			if (ads_ssname(ssname, i, ename) != RTNORM) continue;
			AcDbObjectId idEnt;
			if (acdbGetObjectId(idEnt, ename) != Acad::eOk) continue;
			idarrBlk.append(idEnt);
		}

		changeBlock(idarrBlk, 1);
	}
	ads_relrb(pRb);
	ads_ssfree(ssname);
}

void Simple_To_Detail()
{
	CDataNaming dn(acpxDataLocation(8)+_T("\\CpBlockData.info"));	
	CString wc = dn.GetSearchName(NULL, _T("S"), NULL, NULL, NULL);	

	//struct resbuf *pRb = ads_buildlist(RTDXF0, "INSERT", 2, "1@`-*", RTNONE);
	struct resbuf *pRb = ads_buildlist(RTDXF0, _T("INSERT"), 2, wc, RTNONE);	

	ads_name ssname;
	//while (ads_ssget(NULL, NULL, NULL, pRb, ssname) == RTNORM) {
	if (ads_ssget(NULL, NULL, NULL, pRb, ssname) == RTNORM) {
		long lCount;
		ads_name ename;
		AcDbObjectIdArray idarrBlk;
		ads_sslength(ssname, (Adesk::Int32*)&lCount);
		for (long i=0l; i<lCount; i++) {
			if (ads_ssname(ssname, i, ename) != RTNORM) continue;
			AcDbObjectId idEnt;
			if (acdbGetObjectId(idEnt, ename) != Acad::eOk) continue;
			idarrBlk.append(idEnt);
		}

		changeBlock(idarrBlk, 2);
	}
	ads_relrb(pRb);
	ads_ssfree(ssname);
}

// nCode
//	1 : to Simple
//	2 : to Detail
bool changeBlock(const AcDbObjectIdArray& idArr, int nCode)
{
	//if (idArr.length() <= 0 || nCode < 1 || nCode > 3) return false;
	if (idArr.length() <= 0 || nCode < 1 || nCode > 2) return false;

	CDataNaming dn(acpxDataLocation(8)+_T("\\CpBlockData.info"));	
	dn.ReadData();

	TCHAR* libpath = NULL;	
	CpCoVariable varLibPath(_T("Block&Library\\LibPath"));	
	if (varLibPath.Type()) libpath = _tcsdup(varLibPath);	

	for (int i=0; i<idArr.length(); i++) {
		TCHAR buf[64];	
		AcDbObjectId idTemp;
		if (!GetBlockDefName(idArr[i], idTemp, buf)) continue;
	/*
		if (buf[0] == '0' + nCode) continue;
		strcat(buf, ".dwg");

		if (!findpath(acpxDataLocation(9), buf, result)) continue;

		buf[0] = '0' + nCode;
		char *chr;
		if (nCode == 3) chr = " dpe";
		else if (buf[1] == 'd' || buf[1] == 'D') chr = " pe";
		else chr = " ";

		char temp[_MAX_PATH];
		int nCount = strlen(chr);
		for (int j=0; j<nCount; j++) {
			if (chr[j] != ' ') buf[1] = chr[j];
			sprintf(temp, "%s%s", result, buf);
			if (_access(temp, 0) != -1) break;
		}
		if (j==nCount) {
			ads_printf("\n>> %d번째 선택 블록에 대한 대체 블록을 찾을 수 없습니다.", i);
			continue;
		}
		
		strcat(result, buf);
	*/
		CString view, detail, class1, class2, _tmain;	
		if (!dn.GetFromFileName(buf, view, detail, class1, class2, _tmain)) continue;	

		CString detailNew;
		switch (nCode) {
		case 1 : detailNew = _T("S"); break;	
		case 2 : detailNew = _T("D"); break;	
		}
		if (detailNew.CompareNoCase(detail)==0) continue;
		else detail = detailNew;

		CString result = dn.GenFileName(libpath, view, detail, class1, class2, _tmain);	

		if (_taccess(result, 0) == -1) {	
			ads_printf(_T("\n>> %d번째 선택 블록에 대한 대체 블록을 찾을 수 없습니다."), i);	
			continue;
		}

		if (!ImportDwgAsBlock(result, NULL, idTemp)) continue;

		AcDbBlockReference* pBlkRef;
		if (acdbOpenObject(pBlkRef, idArr[i], AcDb::kForWrite) != Acad::eOk) continue;
		pBlkRef->setBlockTableRecord(idTemp);
		pBlkRef->close();
	}

	if (libpath) free(libpath);

	return true;
}

// having trailing backslash...
bool findpath(const TCHAR* strBasePath, const TCHAR* strFile, TCHAR* strResult)	
{
	TCHAR buf[_MAX_PATH];	
	struct _tfinddata_t c_file;	
	if (strBasePath[_tcslen(strBasePath)-1] == _T('\\')) _stprintf(buf, _T("%s*"), strBasePath);	
	else _stprintf(buf, _T("%s\\*"), strBasePath);	

	long hFile = _tfindfirst(buf, &c_file);	
	if (hFile == -1L) return false;

	bool ret = false;
	buf[_tcslen(buf)-1] = _T('\0');	
	do {
		if (c_file.attrib == _A_SUBDIR && c_file.name[0] != _T('.')) {	
			_tcscat(buf, c_file.name);	
			if (findpath(buf, strFile, strResult)) { ret = true; break; }
			else buf[_tcslen(buf)-_tcslen(c_file.name)] = _T('\0');	
		}
		else if (_tcsicmp(c_file.name, strFile)==0) {	
			//sprintf(strResult, "%s%s", buf, c_file.name);
			_tcscpy(strResult, buf);	
			ret = true;
			break;
		}
	} while (_tfindnext(hFile, &c_file) == 0);	

	_findclose(hFile);

	return ret;
}

void get_var_int(TCHAR *var, int& value)	
{
	struct resbuf rb;

	ads_getvar(var, &rb);
	value = rb.resval.rint;
}

void set_var_int(TCHAR *var, int value)	
{
	struct resbuf rb;

	rb.restype = RTSHORT;
	rb.resval.rint = (short)value;
	ads_setvar(var, &rb);
}
