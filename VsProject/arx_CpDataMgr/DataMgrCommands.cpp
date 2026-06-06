//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include "DataMgrDlg.h"
#include "acestext.h" // acadErrorStatusText();
//#include "CpCoVariable.h"
//#include "swLock.h"


bool viewData(const TCHAR* pszFile);	
bool getData(const TCHAR* pszFile, const TCHAR* pszLayer);	
bool putData(const TCHAR* pszFile, const TCHAR* pszLayer);	


// This is command 'CPDATAMGR'
void DataMgr()
{
	// TODO: Implement the command
	ads_printf(_T("\n 자료 관리자.."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CpCoVariable varLastPath(_T("CpDataMgr\\LastPath"), false);	

	CAcModuleResourceOverride override;
	CDataMgrDlg dlg;
	if (varLastPath.Type()) _tcscpy(dlg.szPath, varLastPath);	
	dlg.DoModal();
	varLastPath = dlg.szPath;
	if (dlg.m_bRegen) {
	//	icedPostCommand("\x1B\x1B"); // Ctrl+C 두번한 것과 같다.
	//	icedPostCommand("regen ");
		/* ads_command(RTNONE); */ ; /* ads_command(RTNONE); */ ;
		ads_command(RTSTR, _T("_.regen"), RTNONE);	
	}

/*
	char kwd[16];
	ads_initget(0, "v g p");
	if (ads_getkword("\n보기(v)/가져오기(g)/내보내기(p) : ", kwd) != RTNORM) return;

	char szLayer[133];
	if (stricmp(kwd, "v")!=0) {
		if (ads_getstring(1, "\n이름 : ", szLayer) != RTNORM) return;
	}

	if (stricmp(kwd, "v")==0) viewData("e:\\data2.dwg");
	else if (stricmp(kwd, "g")==0) getData("e:\\data2.dwg", szLayer);
	else if (stricmp(kwd, "p")==0) putData("e:\\data2.dwg", szLayer);
*/
}
/*
bool viewData(const char* pszFile)
{
	try {
		Acad::ErrorStatus es;
	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

		es = extDatabase.readDwgFile(pszFile);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTable* pTable;
		es = extDatabase.getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbSymbolTableRecord* pRecord;
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			const char *name;
			pRecord->getName(name);
			ads_printf("\n%s", name);
			//free(name);

			pRecord->close();
		}

		delete pIter;
		pTable->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
		char buf[133];
		sprintf(buf, "에러 발생!! 'viewData' : %s", acadErrorStatusText(es));
		ads_alert(buf);
		return false;
	}
}
*/
bool viewData(const TCHAR* pszFile)	
{
	try {
		Acad::ErrorStatus es;
	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase *pDatabase = new AcDbDatabase(false, true); // for R15

		es = pDatabase->readDwgFile(pszFile);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTable* pTable;
		es = pDatabase->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbSymbolTableRecord* pRecord;
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			const TCHAR *name;	
			pRecord->getName(name);
			ads_printf(_T("\n%s"), name);	
			//free(name);

			pRecord->close();
		}

		delete pIter;
		pTable->close();
		delete pDatabase;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'viewData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}
/*
bool getData(const char* pszFile, const char* pszLayer)
{
	try {
		Acad::ErrorStatus es;
	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

		es = extDatabase.readDwgFile(pszFile);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTable* pTable;
		es = extDatabase.getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTableRecord* pRecord;
		es = pTable->getAt(pszLayer, pRecord, AcDb::kForRead);
		pTable->close();
		if (es != Acad::eOk) throw es;

		char *name;
		pRecord->getName(name);
		int nColor = AcDbLayerTableRecord::cast(pRecord)->color().colorIndex();
		pRecord->close();

		AcDbSymbolTableRecord* pNewRcd = new AcDbLayerTableRecord;
		pNewRcd->setName(name);
		AcCmColor color;
		color.setColorIndex(nColor);
		AcDbLayerTableRecord::cast(pNewRcd)->setColor(color);
		free(name);

		es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForWrite);
		if (es != Acad::eOk) { delete pNewRcd; throw es; }

		es = pTable->add(pNewRcd);
		pTable->close();
		if (es != Acad::eOk) { delete pNewRcd; throw es; }

		pNewRcd->close();

		return true;
	}
	catch (Acad::ErrorStatus es) {
		char buf[133];
		sprintf(buf, "에러 발생!! 'getData' : %s", acadErrorStatusText(es));
		ads_alert(buf);
		return false;
	}
}
*/
bool getData(const TCHAR* pszFile, const TCHAR* pszLayer)	
{
	try {
		Acad::ErrorStatus es;
	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

		es = extDatabase.readDwgFile(pszFile);
		if (es != Acad::eOk) throw es;

		AcDbBlockTable* pTable;
		es = extDatabase.getBlockTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbObjectId idBlkDef;
		es = pTable->getAt(pszLayer, idBlkDef);
		pTable->close();
		if (es != Acad::eOk) throw es;

		AcDbDatabase *pTempDb;
		es = extDatabase.wblock(pTempDb, idBlkDef);
		if (es != Acad::eOk) throw es;

		AcDbObjectId newblockId;
		es = acdbCurDwg()->insert(newblockId, pszLayer, pTempDb);
		delete pTempDb;
		if (es != Acad::eOk) throw es;

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'getData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}

bool putData(const TCHAR* pszFile, const TCHAR* pszLayer)	
{
	try {
		Acad::ErrorStatus es;

		AcDbSymbolTable* pTable;
		es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbSymbolTableRecord* pRecord;
		es = pTable->getAt(pszLayer, pRecord, AcDb::kForRead);
		pTable->close();
		if (es != Acad::eOk) throw es;

		TCHAR *name;	
		pRecord->getName(name);
		AcCmColor color = AcDbLayerTableRecord::cast(pRecord)->color();
		pRecord->close();

		AcDbSymbolTableRecord* pNewRcd = new AcDbLayerTableRecord;
		pNewRcd->setName(name);
		AcDbLayerTableRecord::cast(pNewRcd)->setColor(color);
		free(name);

	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

		es = extDatabase.readDwgFile(pszFile);
		if (es != Acad::eOk) { delete pNewRcd; throw es; }

		es = extDatabase.getLayerTable(pTable, AcDb::kForWrite);
		if (es != Acad::eOk) { delete pNewRcd; throw es; }

		es = pTable->add(pNewRcd);
		pTable->close();
		if (es != Acad::eOk) { delete pNewRcd; throw es; }

		pNewRcd->close();

		extDatabase.saveAs(pszFile);

		return true;
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];	
		_stprintf(buf, _T("에러 발생!! 'putData' : %s"), acadErrorStatusText(es));	
		ads_alert(buf);
		return false;
	}
}






