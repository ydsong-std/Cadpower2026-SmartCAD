// CpLayerMgr.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "AcExtensionModule.h"
#include "LayerMgrDlg.h"
#include "GfxPopupMenu.h"
#include <rxmfcapi.h>
#include <adslib.h>
#include <dbmain.h>
#include <dbsymtb.h>
#include <gemat3d.h>
#include <math.h>
#include <geplane.h>
#include <aced.h>
#include <acgi.h>
#include <acestext.h>

//#include "swlock.h"

//#include "LayerSelDlg.h" // blocked by lado
#include "LayerListDlg.h"
#include "LayerFunc.h" // added by lado
#include <actrans.h>	//-- by iknow... 2004.02.13 --//


//static HWND hWndACAD = NULL; // blocked by lado
CLayerMgrDlg* pDlg = NULL;

BOOL startDialog();
BOOL endDialog();

//This function is defined in aced library (but not mentioned in header files).
	

/////////////////////////////////////////////////////////////////////////
void LayerMgr()
{
	ads_printf(_T("\n>> Layer Manager..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	if (!pDlg) 
	{
		if (!startDialog()) 
			ads_printf(_T("\n명령을 실행할 수 없습니다."));	
	}
	else 
	{
		//pDlg->ShowWindow(SW_SHOW);
		endDialog(); // modified by lado
		return;
	}

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
}

/////////////////////////////////////////////////////////////////////////
BOOL startDialog()
{
	CAcModuleResourceOverride useThisDllResource;

	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;

	if (!hwndAcad) {
		AfxMessageBox(_T("Unable to locate SmartCAD parent window."));	
		return FALSE;
	}

	CWnd* pWnd = CWnd::FromHandle(hwndAcad);
	if ((pDlg = new CLayerMgrDlg(pWnd)) == NULL) {
		AfxMessageBox(_T("Unable to allocate a Dialog.") );	
		return FALSE;
	}

	int bSuccess = pDlg->Create(pWnd);
	if (!bSuccess)
		ads_printf(_T("\n다이얼로그를 생성할 수 없습니다."));	
	else {
		pDlg->ShowWindow(SW_SHOW);
	}
		
	return bSuccess ? TRUE : FALSE;

}
/////////////////////////////////////////////////////////////////////////
BOOL endDialog()
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

	if (pDlg) {
		int bOk = pDlg->DestroyWindow();
		delete pDlg;
		pDlg = NULL;
		return TRUE;
	}
	return TRUE;

}
///////////////////////////////////////////////////////////////////////////
void MakeLayerList(int type, CStringList& sList)
{
	///////////////////Make Layer List///////////////////////////////////////////
	Acad::ErrorStatus es;
	AcDbLayerTable* pTable;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	AcDbLayerTableIterator* pIter;
	es = pTable->newIterator(pIter);
	if (es != Acad::eOk) {
		pTable->close();
		return;	
	}
	pTable->close();

	TCHAR* szName;	
	CString csLayerName;
	AcDbLayerTableRecord* pRecord;

	for( ; !pIter->done(); pIter->step()) {
		es = pIter->getRecord(pRecord, AcDb::kForRead);
		if (es != Acad::eOk) {
			delete pIter;
			return;
		}
		pRecord->getName(szName);
		csLayerName = szName;
		free(szName);

		switch (type) {
		case LAYER_CURRENT :
		case LAYER_ENTITY_ERASE : // added by lado
			sList.AddTail(csLayerName);
			break;
		case LAYER_EXCEPT_OFF :
		case LAYER_OFF :
			if (pRecord->isOff() == Adesk::kFalse) 
				sList.AddTail(csLayerName);
			break;
		case LAYER_ON : 
			if (pRecord->isOff() == Adesk::kTrue) 
				sList.AddTail(csLayerName);
			break;
		case LAYER_THAW :
			if (pRecord->isFrozen() == Adesk::kTrue) 
				sList.AddTail(csLayerName);
			break;
		case LAYER_EXCEPT_FREEZE :
		case LAYER_FREEZE :
			if (pRecord->isFrozen() == Adesk::kFalse) 
				sList.AddTail(csLayerName);
			break;
		case LAYER_LOCK :
			if (pRecord->isLocked() == Adesk::kFalse)
				sList.AddTail(csLayerName);
			break;
		case LAYER_UNLOCK :
			if (pRecord->isLocked() == Adesk::kTrue)
				sList.AddTail(csLayerName);
			break;
		}
		pRecord->close();
	}
	delete pIter;
}
/////////////////////////////////////////////////////////////////////////////

void EntGraphicsUpdate(const AcDbObjectId& idLayer)
{
	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	AcDbBlockTableRecord* pRecord;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForRead);
	pTable->close();
	if (es != Acad::eOk) return;

	AcDbBlockTableRecordIterator* pIter;
	es = pRecord->newIterator(pIter);
	if (es != Acad::eOk) { pRecord->close(); return; }

	AcDbEntity* pEnt;
	for (; !pIter->done(); pIter->step()) {
		es = pIter->getEntity(pEnt, AcDb::kForRead);
		if (es != Acad::eOk) continue;

		if (pEnt->layerId() == idLayer) {
			pEnt->upgradeOpen();
			pEnt->recordGraphicsModified();
		}
		pEnt->close();
	}

	delete pIter;
	pRecord->close();
} // added by lado


/////////////////////////////////////////////////////////////////////////////
void ChangeLayerStatus(int type, CStringList& sList, bool bPrint = true)
{
	Acad::ErrorStatus es;
	POSITION POS;
	AcDbLayerTable *pTable;
	AcDbLayerTableRecord *pRecord;
	CString csLayerName;
	////////////Change status of layers with CStringList /////////////////////////
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return;

	POS = sList.GetHeadPosition();
	AcDbObjectId objId;
	while (POS) {
		csLayerName = sList.GetNext(POS);
		if (pTable->getAt(csLayerName, objId) != Acad::eOk) { // modified by lado
			pTable->close();
			return;
		}
		if (type == LAYER_CURRENT) {
			acdbCurDwg()->setClayer(objId);
			if (pDlg) {
				pDlg->ModifyDwgLayerList(objId);
			}
			if(bPrint) ads_printf(_T("\nCurrent Layer is [%s]."), csLayerName); // modified by lado	
			break;
		} else {
			es = acdbOpenObject(pRecord, objId, AcDb::kForWrite);
			if (es != Acad::eOk) {
				pTable->close();
				return;
			}
			switch (type) {
			case LAYER_EXCEPT_OFF :
			case LAYER_OFF :
				pRecord->setIsOff(Adesk::kTrue);
				if(bPrint) ads_printf(_T("\n[%s] layer is Off."), csLayerName);	
				break;
			case LAYER_ON : 
				pRecord->setIsOff(Adesk::kFalse);
				if(bPrint) ads_printf(_T("\n[%s] layer is On."), csLayerName);	
				break;
			case LAYER_THAW :
				pRecord->setIsFrozen(Adesk::kFalse);
				if(bPrint) ads_printf(_T("\n[%s] layer is Thawed."), csLayerName);	
				break;
			case LAYER_EXCEPT_FREEZE :
			case LAYER_FREEZE :
				//pRecord->setIsFrozen(Adesk::kTrue);
				//ads_printf("\n[%s] layer is Frozen.", csLayerName);
				// begin-lado
				if (pRecord->setIsFrozen(Adesk::kTrue) == Acad::eOk) 
					if(bPrint) ads_printf(_T("\n[%s] layer is Frozen."), csLayerName);	
				else 
					if(bPrint) ads_printf(_T("\n[%s] layer cannot be Frozen!!"), csLayerName);	
				// end-lado - modified by lado - 2002/02/20
				break;
			case LAYER_LOCK :
				pRecord->setIsLocked(Adesk::kTrue);
				if(bPrint) ads_printf(_T("\n[%s] layer is Locked."), csLayerName);	

				break;
			case LAYER_UNLOCK :
				pRecord->setIsLocked(Adesk::kFalse);
				if(bPrint) ads_printf(_T("\n[%s] layer is Unlocked."), csLayerName);	
				break;
			}

			pRecord->close();
		}
	}
	pTable->close();

	if(type == LAYER_LOCK || type == LAYER_UNLOCK)
	{
		resbuf prelaylock, laylock;
		acedGetVar(_T("LAYLOCKFADECTL"), &prelaylock);
		laylock = prelaylock;
		laylock.resval.rint = 0;
		acedSetVar(_T("LAYLOCKFADECTL"), &laylock);
		acedSetVar(_T("LAYLOCKFADECTL"), &prelaylock);
	}

//-- by iknow... 2004.02.13 --//
//	R14에서는 recordGraphicsModified 함수사용시 일부 엔티티가 열려서 종료되는 문제로. 사용 불가 
//	R15 블록의 경우 갱신 안됌... icedPostCommand("regen ");  으로 원래대로 복구.
	if ((type == LAYER_THAW || type == LAYER_UNLOCK) && sList.GetCount())
		icedPostCommand(_T("regen"));	

//		//acedUpdateDisplay(); // 'redraw'와 같은 효과인 듯...
}
///////////////////////////////////////////////////////////////////////////////
void CallLayerListDlg(int type)
{
	//////////////////Set Title///////////////////////////////////////////////
	CString title;
	switch (type) {
	case LAYER_CURRENT :
		title = _T("Layer Current");
		break;
	case LAYER_OFF :
		title = _T("Layer Off");
		break;
	case LAYER_EXCEPT_OFF :
		title = _T("Layer Except Off");
		break;
	case LAYER_ON : 
		title = _T("Layer On");
		break;
	case LAYER_THAW :
		title = _T("Layer Thaw");
		break;
	case LAYER_FREEZE :
		title = _T("Layer Freeze");
		break;
	case LAYER_EXCEPT_FREEZE :
		title = _T("Layer Except Freeze");
		break;
	case LAYER_LOCK :
		title = _T("Layer Lock");
		break;
	case LAYER_UNLOCK :
		title = _T("Layer Unlock");
		break;
	}
	CStringList sList, nList;

	MakeLayerList(type, sList); //작업할 레이어 생성

	if (sList.GetCount()==0) {
		AfxMessageBox(_T("작업에 해당되는 레이어들이 없습니다."), MB_ICONSTOP);	
		return;
	}
	/////////////Display Dialog//////////////////////////////////////////////
	CAcModuleResourceOverride useThisDllResource;
	CLayerListDlg LayerListDlg;
	CString csLayerName;
	LayerListDlg.Set(title, type);
	LayerListDlg.SetStringList(sList);
	if (LayerListDlg.DoModal()!=IDOK) return;
	nList.RemoveAll();
	LayerListDlg.GetStringList(nList);
	POSITION POS;
	switch (type) {
	case LAYER_EXCEPT_OFF :
	case LAYER_EXCEPT_FREEZE :
		POS = nList.GetHeadPosition();
		while (POS) {
			POSITION fPOS;
			fPOS = sList.Find(nList.GetNext(POS));
			if (fPOS) sList.RemoveAt(fPOS);
		}
		ChangeLayerStatus(type, sList);
		break;
	default :
		ChangeLayerStatus(type, nList);
		if(type == LAYER_UNLOCK){
			ChangeLayerStatus(LAYER_OFF, nList, false);
			ChangeLayerStatus(LAYER_ON, nList, false);
		}
		break;
	}
}
///////////////////////////////////////////////////////////////////////////
void SelectLayer(int type)
{
	ads_name ename, sname;

	ads_printf(_T("\nPress [ENTER] or [SPACE BAR] then display dialog box..."));	
	
	int rc = ads_ssget(NULL, NULL, NULL, NULL, sname);
	if (rc == RTCAN) return;
	if (rc != RTNORM) {
		CallLayerListDlg(type);
		return;
	}

	Adesk::Int32 length;
	ads_sslength(sname, &length);
	if (length == 0L) {
		ads_ssfree(sname);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId, layerId;
	AcDbEntity *pEntity=NULL;
	AcDbLayerTable* pTable=NULL;
	TCHAR *layerName=NULL;	
	CStringList sList, nList;
	for (int i = 0L; i < length; i++)
	{
		ads_ssname(sname, i, ename);
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) {
			ads_ssfree(sname);
			return;
		}
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
		if (es != Acad::eOk) {
			ads_ssfree(sname);
			return;
		}
		layerName = pEntity->layer();
		layerId = pEntity->layerId();
		pEntity->close();
		if (!nList.Find(layerName))
			nList.AddTail(layerName);
		free(layerName);
	}
	ads_ssfree(sname);	
	POSITION POS;
	switch (type) {
	case LAYER_EXCEPT_OFF :
	case LAYER_EXCEPT_FREEZE :
		MakeLayerList(type, sList);
		if (sList.GetCount()==0) return;
		POS = nList.GetHeadPosition();
		while (POS) {
			POSITION fPOS;
			fPOS = sList.Find(nList.GetNext(POS));
			if (fPOS) sList.RemoveAt(fPOS);
		}
		ChangeLayerStatus(type, sList);
		break;
	default :
		ChangeLayerStatus(type, nList);
		break;
	}
}
///////////////////////////////////////////////////////////////////////////
void LayerCur() 
{
	ads_name ename;
	ads_point pt;
	CString msg;
	
	ads_printf(_T("\n>> Current Layer Select..."));	

	ads_printf(_T("\nPress [ENTER] or [SPACE BAR] then display dialog box..."));	
	msg = _T("\n현재 레이어를 지정할 객체를 선택 하세요. : ");	
	int rc = EntSel(msg, ename, pt);
	if (rc == RTCAN) return;
	if (rc != RTNORM) {
		CallLayerListDlg(LAYER_CURRENT);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId;
	es = acdbGetObjectId(objectId, ename);
	if (es != Acad::eOk) return;

	AcDbEntity *pEntity;
	es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
	if (es != Acad::eOk) return;

	TCHAR *layerName = pEntity->layer();	
	msg.Format(_T("현재 레이어를 [ %s ]로 하였습니다.\n"), layerName);	
	free(layerName);
	
	AcDbObjectId layerId;
	layerId = pEntity->layerId();
	pEntity->close();
	
	if (layerId == AcDbObjectId::kNull) return;
	
	acdbCurDwg()->setClayer(layerId);
	if (pDlg) {
		pDlg->ModifyDwgLayerList(layerId);
	}

	ads_printf(msg);
}
///////////////////////////////////////////////////////////////////////////
void LayerOff() 
{
	ads_printf(_T("\n>> Layer Off........."));	
	SelectLayer(LAYER_OFF);
}
/////////////////////////////////////////////////
void LayerExceptOff() 
{
	ads_printf(_T("\n>> Layer Except Off........."));	
	SelectLayer(LAYER_EXCEPT_OFF);
}
///////////////////////////////////////////////////////////////////////////
void LayerOn()
{
	ads_printf(_T("\n>> Layer On........"));	

	CallLayerListDlg(LAYER_ON);
}
void LayerThaw()
{
	ads_printf(_T("\n>> Layer Thaw...."));	

	CallLayerListDlg(LAYER_THAW);
}
void LayerUnLock()
{
	ads_printf(_T("\n>> Layer Unlock....."));	

	CallLayerListDlg(LAYER_UNLOCK);
}
///////////////////////////////////////////////////////////////////////////
void LayerFreeze() 
{
	ads_printf(_T("\n>> Layer Freeze...."));	

	SelectLayer(LAYER_FREEZE);
}
void LayerExceptFreeze() 
{
	ads_printf(_T("\n>> Layer Except Freeze...."));	

	SelectLayer(LAYER_EXCEPT_FREEZE);
}
///////////////////////////////////////////////////////////////////////////
void LayerLock() 
{
	ads_printf(_T("\n>> Layer Lock...."));	
	
	SelectLayer(LAYER_LOCK);
}
/////////////////////////////////////////////////////////////////////////
void LayerRegen()
{
	icedPostCommand(_T("regen"));	
}






