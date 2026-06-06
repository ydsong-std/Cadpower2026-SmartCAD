
#include "stdafx.h"
#include "cmdreactor.h"
#include <dbsymtb.h>

#include <fstream>	//-- by iknow... 2006.5.12 --//	#include <fstream.h>



extern void sendCommandToAutoCAD(CString cmd);

void CCmdReactor::dwgFileOpened(AcDbDatabase* pDwg, const TCHAR* fileName) 
{
	if (FindNonExistTextStyle()) 
	{
		icedPostCommand(_T("_TextConv"));
		//sendCommandToAutoCAD(_T("CpTextConv ")); 
	}
}


//////////////////////////////////////////////////////////////////////
BOOL CCmdReactor::FindNonExistTextStyle()
{
	Acad::ErrorStatus es;
	AcDbTextStyleTable* pTable;
	bool bold, italic;
	Charset charset;
	Autodesk::AutoCAD::PAL::FontUtils::FontPitch pitch;
	Autodesk::AutoCAD::PAL::FontUtils::FontFamily family;
	bool bTrueTypeFont;
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT]; 
	int count1 = 0;
	int count2 = 0;

	es = acdbCurDwg()->getTextStyleTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return false;
	
	AcDbTextStyleTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		if (pTable->close() != Acad::eOk) { 
            acrx_abort(_T("더 이상 작업을 진행할 수 없습니다.")); 
        }
		return false;
	}

	AcDbTextStyleTableRecord* pRecord;	
	TCHAR* szName = NULL; 
	TCHAR* szUniFont = NULL; 
	TCHAR* szBigFont = NULL; 
	TCHAR* szTrueType = NULL; 
	for( ;!pIter->done();pIter->step())
	{
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk)
		{
			delete pIter;
			if (pTable->close() != Acad::eOk)
			{
				acrx_abort(_T("더 이상 작업을 진행할 수 없습니다."));  
			}
			return false;
		}
		
		es = pRecord->getName(szName);
		if (es != Acad::eOk) {
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				acrx_abort(_T("더 이상 작업을 진행할 수 없습니다.")); 
			} 
			return false;
		}

		es = pRecord->fileName(szUniFont);
		if (es != Acad::eOk) {
			free(szName);
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				acrx_abort(_T("더 이상 작업을 진행할 수 없습니다."));  
			} 
			return false;
		}

		bTrueTypeFont = false;
		pRecord->font(szTrueType, bold, italic, charset, pitch, family);
		if (szTrueType != NULL) {
			if (_tcslen(szTrueType) > 0) { 
				bTrueTypeFont = true;
			}
		}

		es = pRecord->bigFontFileName(szBigFont);
		if (es != Acad::eOk) {
			free(szName);
			free(szUniFont);
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				acrx_abort(_T("더 이상 작업을 진행할 수 없습니다."));  
			}
			return false;
		}
		
		// 폰트가 기존파일에 있는지 check.
		int exist1 = 0;
		int exist2 = 0;
		if (!bTrueTypeFont) {
			_tsplitpath(szUniFont, drive, dir, fname, ext); 
			exist1 = FindFontFile(fname);
			if (!exist1) count1++;
		}
		if (_tcslen(szBigFont) > 0) { 
			_tsplitpath(szBigFont, drive, dir, fname, ext); 
			exist2 = FindFontFile(fname);
			if (!exist2) count2++;
		}

		es = pRecord->close();
		if (es != Acad::eOk) {
			free(szName);
			free(szUniFont);
			if (szBigFont) free(szBigFont);
			delete pIter;
			if (pTable->close() != Acad::eOk) {
				acrx_abort(_T("더 이상 작업을 진행할 수 없습니다."));  
			}
			return false;
		}

		free(szName);
		if (szUniFont != NULL) free(szUniFont);
		if (szTrueType != NULL) free(szTrueType);
		if (szBigFont != NULL) free(szBigFont);

		szName = NULL;
		szUniFont = NULL;
		szBigFont = NULL;
		szTrueType = NULL;
	}

	delete pIter;
	if (pTable->close() != Acad::eOk) {
		acrx_abort(_T("더 이상 작업을 진행할 수 없습니다.")); 
		return false;
    }

	if ((count1 > 0) || (count2 > 0)) return true;

	return false;
}

/////////////////////////////////////////////////////////////////////////
BOOL CCmdReactor::FindFontFile(TCHAR *FontName) 
{
	struct resbuf rb;
	TCHAR *ps, *buf, folder[_MAX_PATH] = {0};
	char str[80], ch;	//-- by iknow... 2006.5.9 --//	데이터 파일은 ASCII

	CString path, fTitle;
	int exist = 0;

	ads_getvar(_T("ACADPREFIX"), &rb); 
	buf = (TCHAR *)malloc(_tcslen(rb.resval.rstring) + 5); 
	_tcscpy(buf, rb.resval.rstring); 
	_tcscat(buf, _T(";")); 
	ads_free(rb.resval.rstring);
	
	ps = _tcstok(buf, _T(";")); 
	while (ps != NULL) 
	{
		_tcscpy(folder, ps); 
		if (folder[_tcslen(folder)-1] != _T('\\')) _tcscat(folder, _T("\\")); 
		path = folder;
		path += FontName;
		path += _T(".shx"); 

		CFileFind ff;
		BOOL ok = ff.FindFile(path);
		if (ok)
		{
			ifstream fin;
			fin.open(path);
			if (fin.good()) {
				fin.get(str, 80).get(ch);
				fin.close();
				if (strstr(_strlwr(str), "unifont") != NULL) exist = 1;
				if (strstr(_strlwr(str), "bigfont") != NULL) exist = 2;
			} 
		}
		ff.Close();
		if (exist) break;
		ps = _tcstok(NULL, _T(";")); 
	}
	ads_free(buf);
	
	return(exist);

}
