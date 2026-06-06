// made by lado

#include "stdafx.h"
#include "stdarx.h"
#include "Resource.h"
#include "WallOpenData.h"
#include "LibDlg.h"
#include "CallDlgFunc.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"

bool GetMyPath(TCHAR * strPath);	

CList<LAYERLIST*, LAYERLIST*> g_LayerList;

void AcadCmdView(BOOL status)
{
	struct resbuf rb;

	rb.restype = RTSHORT;
	rb.resval.rint = (status ? 1 : 0); //명령어 메세지가 보이게 하거나 안보이게한다.
	ads_setvar(_T("cmdecho"), &rb);	
}

bool initLayerList()
{
	AcDbLayerTable *pTable=NULL;
	if (acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("\n<*ERROR*> fail to open layer table."));	
		return false;
	}

	AcDbLayerTableIterator *pIter=NULL;
	if (pTable->newIterator(pIter) != Acad::eOk) {
		pTable->close();
		return false;
	}

	AcDbLayerTableRecord *pRecord=NULL;
	for (; !pIter->done(); pIter->step()) {
		if (pIter->getRecord(pRecord, AcDb::kForRead) != Acad::eOk) continue;

		TCHAR *name = NULL;	
		pRecord->getName(name);
		AcCmColor cm = pRecord->color();

		LAYERLIST *LL = new LAYERLIST;
		LL->Name =  name;		// x64...
		LL->ByLayer = cm.colorIndex();
		LL->ByBlock = 0;
		g_LayerList.AddTail(LL);

		free(name);
		pRecord->close();
	}

	delete pIter;
	pTable->close();

	return true;
}

int CallLibDlg(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int& LC	
	, BOOL& bSpec, double& specx, double& specy, BOOL& bDirect, double& scalex, double& scaley, double& angle
	, WALLOPENDATA& data, TCHAR* RelPoint, BOOL& bScreenScale, BOOL& bSingleScale)	
{
	int ret = 1;
	CAcModuleResourceOverride lado;

	CLibDlg dlg;
	
//-- by iknow... 2003.09.01 --//
	dlg.m_bLibMode = false;
	dlg.m_strINIPath = acpxDataLocation(8) + _T("\\CpBlockData.info");	

	if (_tcslen(FN) > 1) {	
		dlg.m_strWorkPath = FN;
		if (dlg.m_strWorkPath.Right(1) != _T("\\")) dlg.m_strWorkPath += _T("\\");	
	}

	//////////////Set Layer List////////////////////////////////
	if (!initLayerList()) return 0;

	///////////////Call Dialog/////////////////////////////
	if (dlg.DoModal() != IDOK) ret = 0;

	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) delete g_LayerList.GetNext(POS);
	g_LayerList.RemoveAll();
	if (ret == 0) return ret;

	_tcscpy(FN, dlg.m_strSelFileName);	
	_tcscpy(BN, dlg.m_strSelBlockName);	
	_tcscpy(ToName, dlg.m_strToName);	
	_tcscpy(LN, dlg.m_strLayer);	
	LC = dlg.m_nColorIndex;
	scalex = dlg.m_dScaleX;
	scaley = dlg.m_dScaleY;
	bDirect = dlg.m_bDirect;
	angle = (bDirect) ? dlg.m_dAngle : 0.0;

	bScreenScale = dlg.m_bScaleBatch;
	bSingleScale = dlg.m_bRatioBatch;
	
	if (dlg.m_bIntoWall) {
		data = dlg.m_WallOpenData;
		ret = 2;
	}
	if (dlg.m_bRelPoint) _tcscpy(RelPoint, dlg.m_strRelPoint);	
	else RelPoint[0] = _T('\0');	

	return ret;
}

int CallFormDlg(TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int& LC	
	, BOOL& bSpec, double& specx, double& specy, BOOL& bDirect, double& scalex, double& scaley, double& angle
	, TCHAR* RelPoint)	
{
	int ret = 1;
	CAcModuleResourceOverride lado;

	CLibDlg dlg;

//-- by iknow... 2003.09.01 --//
	dlg.m_bLibMode = true;
	dlg.m_strINIPath = acpxDataLocation(8) + _T("\\CpBlockData.info");	

//-- by iknow... 2003.10.13 --//
	dlg.m_strCode = _T("M-dr/fm");	
	int nIndex = dlg.m_strCode.Find(_T('/'));	
	while (nIndex >= 0) {
		dlg.m_strCode.SetAt(nIndex, _T('\\'));	
		nIndex = dlg.m_strCode.Find(_T('/'));	
	}

	if (_tcslen(FN) > 1) {	
		dlg.m_strWorkPath = FN;
		if (dlg.m_strWorkPath.Right(1) != _T("\\")) dlg.m_strWorkPath += _T("\\");	
	}

	//////////////Set Layer List////////////////////////////////
	if (!initLayerList()) return 0;

//	dlg.SetWindowText("DwgForm Manager"); // 이거 안되네..
//	dlg.GetDlgItem(IDC_TREE_DIR)->EnableWindow(FALSE);
	dlg.m_bFormDlg = TRUE;
	///////////////Call Dialog/////////////////////////////
	if (dlg.DoModal() != IDOK) ret = 0;

	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) delete g_LayerList.GetNext(POS);
	g_LayerList.RemoveAll();
	if (ret == 0) return ret;

	_tcscpy(FN, dlg.m_strSelFileName);	
	_tcscpy(BN, dlg.m_strSelBlockName);	
	_tcscpy(ToName, dlg.m_strToName);	
	_tcscpy(LN, dlg.m_strLayer);	
	LC = dlg.m_nColorIndex;
	bDirect = dlg.m_bDirect;
	scalex = dlg.m_dScaleX;
	scaley = dlg.m_dScaleY;
	angle = (bDirect) ? dlg.m_dAngle : 0.0;
	if (dlg.m_bRelPoint) _tcscpy(RelPoint, dlg.m_strRelPoint);	
	else RelPoint[0] = _T('\0');	

	return ret;
}

int CallLibDlgWithCode(const TCHAR* pszCode, TCHAR FN[_MAX_PATH], TCHAR BN[64], TCHAR ToName[64], TCHAR LN[256], int& LC	
			, BOOL& bSpec, double& specx, double& specy, BOOL& bDirect, double& scalex, double& scaley, double& angle
			, WALLOPENDATA& data, TCHAR* RelPoint)	
{
	int ret = 1;
	CAcModuleResourceOverride lado;

	CLibDlg dlg;
	
//-- by iknow... 2003.09.01 --//
	dlg.m_bLibMode = true;
	dlg.m_strINIPath = acpxDataLocation(8) + _T("\\CpBlockData.info");	

	if (pszCode && _tcslen(pszCode) > 0) {	
		dlg.m_strCode = pszCode;
		int nIndex = dlg.m_strCode.Find(_T('/'));	
		while (nIndex >= 0) {
			dlg.m_strCode.SetAt(nIndex, _T('\\'));	
			nIndex = dlg.m_strCode.Find(_T('/'));	
		}
	}
	else dlg.m_strCode = _T("(none)");	

	if (_tcslen(FN) > 1) {	
		dlg.m_strWorkPath = FN;
		if (dlg.m_strWorkPath.Right(1) != _T("\\")) dlg.m_strWorkPath += _T("\\");	
	}

	//////////////Set Layer List////////////////////////////////
	if (!initLayerList()) return 0;

	///////////////Call Dialog/////////////////////////////
	if (dlg.DoModal() != IDOK) ret = 0;

	POSITION POS = g_LayerList.GetHeadPosition();
	while (POS) delete g_LayerList.GetNext(POS);
	g_LayerList.RemoveAll();
	if (ret == 0) return ret;

	_tcscpy(FN, dlg.m_strSelFileName);	
	_tcscpy(BN, dlg.m_strSelBlockName);	
	_tcscpy(ToName, dlg.m_strToName);	
	_tcscpy(LN, dlg.m_strLayer);	
	LC = dlg.m_nColorIndex;
	bDirect = dlg.m_bDirect;
	scalex = dlg.m_dScaleX;
	scaley = dlg.m_dScaleY;
	angle = (bDirect) ? dlg.m_dAngle : 0.0;
	if (dlg.m_bIntoWall) {
		data = dlg.m_WallOpenData;
		ret = 2;
	}
	if (dlg.m_bRelPoint) _tcscpy(RelPoint, dlg.m_strRelPoint);	
	else RelPoint[0] = _T('\0');	

	return ret;
}
