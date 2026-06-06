//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
//#include "IsActiveCmd.h"
#include "Resource.h"
#include "BlockMgrDlg.h"
#include "BlockFunc.h"
//#include "swLock.h"
#include "ModAttDlg.h"
#include "Utility.h"
//#include "CpVersion.h"
#include "ImportFunc.h"
#include "TableFunc.h"
#include "BlockModFunc.h"
#include "ImportFunc.h"

/////////////////////////////////////////////////////////////////////////////
//
//	for BlockMgr command...
//
/////////////////////////////////////////////////////////////////////////////

CBlockMgrDlg *pDlg = NULL;

BOOL startDialog();
BOOL endDialog();

// This is command 'CPBLOCKMGR'
void BlockMgr()
{
	// TODO: Implement the command

	ads_printf(_T("\n>> BlockMgr"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName) || isActiveCmd(_T("_BlockInsert"), DwgName)) {  
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	if (!pDlg) {
		if (!startDialog()) 
			ads_printf(_T("\n명령을 실행할 수 없습니다."));  
	}
	else {
		if (!endDialog())
			ads_printf(_T("\n명령을 실행할 수 없습니다."));  
	}

	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);
}

BOOL startDialog()
{
	CAcModuleResourceOverride useThisDllResource; // for R15...

	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;

	if (!hwndAcad) {
		AfxMessageBox(_T("Unable to locate AutoCAD parent window."));  
		return FALSE;
	}

	CWnd* pWnd = CWnd::FromHandle(hwndAcad);
	if ((pDlg = new CBlockMgrDlg(pWnd)) == NULL) {
		AfxMessageBox(_T("Unable to allocate a Dialog.") );  
		return FALSE;
	}

	int bSuccess = pDlg->Create(IDD_DIALOG_MAIN, pWnd);
	if (!bSuccess)
		ads_printf(_T("\n다이얼로그를 생성할 수 없습니다."));  
	else pDlg->ShowWindow(SW_SHOW);

	return bSuccess ? TRUE : FALSE;
}

BOOL endDialog()
{
	::SendMessage(acedGetAcadFrame()->m_hWnd, WM_SETFOCUS, 0L, 0L);

	if (pDlg) {
		BOOL bOk = pDlg->DestroyWindow();
		if (bOk) {
			pDlg = NULL;
			return TRUE;
		}
	}

	return FALSE;
}

// This is command 'CPBLOCKINSERT'
void CpBlockInsert()
{
	// TODO: Implement the command
	if (!pDlg) return;
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
/* // 이걸 할 경우 document가 둘 이상일 때 이상한 현상이 벌어진다.
	CString DwgName;
	if (isActiveCmd(DwgName) || isActiveCmd("BlockMgr", DwgName)) {
		DwgName.MakeUpper();
		ads_printf("\n도면 [%s]에서 이미 사용중입니다.", DwgName);
		return;
	}
*/
	int nIndex = pDlg->m_lcBlock.GetNextItem(-1, LVNI_SELECTED);
	while (nIndex >= 0) {
		TCHAR buf[128];  
		_tcscpy(buf, pDlg->m_lcBlock.GetBlockName(nIndex));  

		struct resbuf rb;
		rb.restype = RTSHORT;
		rb.resval.rint = 1;
		ads_setvar(_T("CMDECHO"), &rb);  
  
		if (ads_command(RTSTR, _T("-insert"), RTSTR, buf,  
			RTSTR, PAUSE, RTSTR, PAUSE, RTSTR, PAUSE, RTNONE) != RTNORM)
			break;
		
		rb.resval.rint = 0;
		ads_setvar(_T("CMDECHO"), &rb);  

		nIndex = pDlg->m_lcBlock.GetNextItem(nIndex, LVNI_SELECTED);
	}
}

int CpSSGet(const TCHAR* strPrompt, AcDbObjectIdArray& idArray)  
{
	ads_printf(strPrompt);

	ads_name ssname, ename;
	int ret = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (ret != RTNORM) return ret;

	while (!idArray.isEmpty()) idArray.removeLast();

	Adesk::Int32 count;
	AcDbObjectId idObj;
	ads_sslength(ssname, (Adesk::Int32*)&count);

	for (long i=0l; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(idObj, ename) != Acad::eOk) return RTERROR;

		idArray.append(idObj);
	}

	acedPostCommandPrompt();
	return ret;
}

int CpEntSel(const TCHAR* strPrompt, AcDbObjectId& idSel)  
{
	ads_printf(strPrompt);

	ads_name ename;
	ads_point pt;
	int ret = EntSel(NULL, ename, pt);
	if (ret != RTNORM) return ret;

	if (acdbGetObjectId(idSel, ename) != Acad::eOk) return RTERROR;

	acedPostCommandPrompt();
	return ret;
}

void CpButtonPickFrom()
{
	if (!pDlg) return;

	pDlg->UpdateData(TRUE);
	AcDbObjectIdArray idArray;
	pDlg->ShowWindow(SW_HIDE);
	int ret = CpSSGet(_T("교체될 블록 정의 선택..."), idArray);  
	pDlg->ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		int count = idArray.length();
		for (int i=0; i<count; i++) {
			TCHAR buf[128]; 
			AcDbObjectId idBlkDef;
			if (GetBlockDefName(idArray[i], idBlkDef, buf) &&
				!pDlg->m_idArrRPLFrom.contains(idBlkDef)) {
				pDlg->m_idArrRPLFrom.append(idBlkDef);
				if (!pDlg->m_strRPLFrom.IsEmpty()) pDlg->m_strRPLFrom += _T(";"); 
				pDlg->m_strRPLFrom += buf;
			}
		}

		pDlg->OnRadioCommon();
	}

	pDlg->UpdateData(FALSE);
}

void CpButtonPickTo()
{
	if (!pDlg) return;

	pDlg->UpdateData(TRUE);

	AcDbObjectId idObj;
	pDlg->ShowWindow(SW_HIDE);
	int ret = CpEntSel(_T("교체할 블록 정의 선택..."), idObj); 
	pDlg->ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		TCHAR buf[128]; 
		AcDbObjectId idBlkDef;
		if (GetBlockDefName(idObj, idBlkDef, buf)) {
			pDlg->m_strRPLTo = buf;
			pDlg->m_idRPLTo = idBlkDef;
		}

		pDlg->OnRadioCommon();
	}

	pDlg->UpdateData(FALSE);
}

void CpButtonSelBR()
{
	if (!pDlg) return;

	pDlg->UpdateData(TRUE);

	AcDbObjectIdArray idArray;
	pDlg->ShowWindow(SW_HIDE);
	int ret = CpSSGet(_T("변경될 블록 참조 선택..."), idArray); 
	pDlg->ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		pDlg->m_nSelCnt = idArray.length();
		pDlg->m_idArrChgFrom = idArray;

		pDlg->OnRadioCommon();
	}

	pDlg->UpdateData(FALSE);
}

void CpButtonPick3()
{
	if (!pDlg) return;

	pDlg->UpdateData(TRUE);

	AcDbObjectId idObj;
	pDlg->ShowWindow(SW_HIDE);
	int ret = CpEntSel(_T("변경할 블록 정의 선택..."), idObj); 
	pDlg->ShowWindow(SW_SHOW);

	if (ret == RTNORM) {
		TCHAR buf[128]; 
		AcDbObjectId idBlkDef;
		if (GetBlockDefName(idObj, idBlkDef, buf)) {
			pDlg->m_strChgTo = buf;
			pDlg->m_idChgTo = idBlkDef;
		}

		pDlg->OnRadioCommon();
	}

	pDlg->UpdateData(FALSE);
}

AcDbObjectIdArray idarrBlkDef;

void CpButtonDrawTable()
{
	if (!pDlg) return;
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
	// Draw Table...
	bool ret = DrawBlockLegend(idarrBlkDef, pDlg->m_idTextStyle, pDlg->m_strTextLayer, 
					pDlg->m_dTextHeight, pDlg->m_nTextColor,
					pDlg->m_strLineLayer, pDlg->m_nLineColor,
					(bool)pDlg->m_bNested);

	while (!idarrBlkDef.isEmpty()) idarrBlkDef.removeLast();
}

/////////////////////////////////////////////////////////////////////////////
//
//	for Other commands...
//
/////////////////////////////////////////////////////////////////////////////

bool ModifyTextInBlock(const TCHAR* pszTitle, AcDbObjectId& idBlkRef) 
{
	int ret;
	ads_name ename;
	ads_point pt;
	ads_matrix xform;
	struct resbuf *rbRes = NULL;
	TCHAR prompt[32]; 
	_stprintf(prompt, _T("\n수정할 %s 선택 : "), pszTitle); 

	while (1) {
		ads_initget(0, _T(" ")); 
		ret = NEntSelP(prompt, ename, pt, 0, xform, &rbRes);
		if (rbRes) {
			acdbGetObjectId(idBlkRef, rbRes->resval.rlname);
			ads_relrb(rbRes);
			rbRes = NULL;
		}

		if (ret == RTCAN || ret == RTKWORD) return false;
		else if (ret == RTNORM) break;

		ads_printf(_T("\n>> 잘못된 선택. 다시 시도하십시요.")); 
	}

	int nBlockColor = 0;
	{
		ads_point pt2 = {pt[0]+0.1, pt[1]+0.1, pt[2]};
		ads_name en, ssname;
		AcDbObjectId idEnt;
		ret = ads_ssget(NULL, pt, pt2, NULL, ssname);
		if (ads_ssname(ssname, 0, en) != RTNORM) { ads_ssfree(ssname); return false; }
		ads_ssfree(ssname);
		if (acdbGetObjectId(idEnt, en) != Acad::eOk) return false;

		AcDbEntity* pEnt;
		if (acdbOpenObject(pEnt, idEnt, AcDb::kForRead) != Acad::eOk) return false;
		nBlockColor = (int)pEnt->colorIndex();
		pEnt->close();
	}

	AcDbObjectId idObj;
	if (acdbGetObjectId(idObj, ename) != Acad::eOk) return false;

	AcDbEntity *pEnt;
	AcDbText *pText = NULL;
	AcDbMText *pMText = NULL;
	if (acdbOpenAcDbEntity(pEnt, idObj, AcDb::kForWrite) != Acad::eOk) return false;
	if (pEnt->isKindOf(AcDbText::desc())) pText = AcDbText::cast(pEnt);
	else if (pEnt->isKindOf(AcDbMText::desc())) pMText = AcDbMText::cast(pEnt);
	else {
	//	ads_alert(pEnt->isA()->name()); // for debug
		ads_printf(_T("\n>> 잘못된 선택. 다시 시도하십시요.")); 
		pEnt->close();
		return true;
	}

	CAcModuleResourceOverride override; // for R15...

	CModAttDlg dlg;
	_stprintf(prompt, _T("%s 수정"), pszTitle); 
	dlg.m_strTitle = prompt;	//-- by iknow... 2006.7.5 --//
	if (pText) {
		dlg.m_idStyle = pText->textStyle();
		TCHAR *layer = pText->layer(); dlg.m_strLayer = layer; free(layer); 
		dlg.m_nColor = pText->colorIndex();
		dlg.m_nBlockColor = nBlockColor;
		dlg.m_dHeight = pText->height();
		TCHAR *string = pText->textString(); dlg.m_strString = string; free(string); 
		dlg.m_dRotation = RTD(pText->rotation());		//-- by iknow... 2007.5.4 --//
		dlg.m_dWidthFactor = pText->widthFactor();
		dlg.m_dOblique = pText->oblique();
		TCHAR buf[16]; 
		if (GenJustify(pText->horizontalMode(), pText->verticalMode(), buf))
			dlg.m_strJustify = buf;
	} else {
		dlg.m_idStyle = pMText->textStyle();
		TCHAR *layer = pMText->layer(); dlg.m_strLayer = layer; free(layer); 
		dlg.m_nColor = pMText->colorIndex();
		dlg.m_dHeight = pMText->textHeight();
		TCHAR *string = pMText->contents(); dlg.m_strString = string; free(string); 
		dlg.m_dRotation = RTD(pMText->rotation());		//-- by iknow... 2007.5.4 --//
		TCHAR buf[16]; 
		if (GenJustifyM(pMText->attachment(), buf))
			dlg.m_strJustify = buf;
		dlg.m_bMText = TRUE;
	}

	if (dlg.DoModal() != IDOK) {
		pEnt->close();
		return true;
	}

	CreateLayer(dlg.m_strLayer, dlg.m_nColor);
	if (pText) {
		AcGePoint3d ptBase = pText->alignmentPoint();
		if (ptBase == AcGePoint3d::kOrigin) ptBase = pText->position();

		pText->setTextStyle(dlg.m_idStyle);
		pText->setLayer(dlg.m_strLayer);
		pText->setColorIndex(dlg.m_nColor);
		pText->setHeight(dlg.m_dHeight);
		pText->setTextString(dlg.m_strString);
		pText->setRotation(DTR(dlg.m_dRotation));	//-- by iknow... 2007.5.4 --//
		pText->setWidthFactor(dlg.m_dWidthFactor);
		pText->setOblique(dlg.m_dOblique);
		enum AcDb::TextHorzMode eHorzMode;
		enum AcDb::TextVertMode eVertMode;
		if (ExtractJustify(dlg.m_strJustify, eHorzMode, eVertMode)) {
			pText->setHorizontalMode(eHorzMode);
			pText->setVerticalMode(eVertMode);

			pText->setPosition(ptBase);
			pText->setAlignmentPoint(ptBase);
		}
	} else {
		pMText->setTextStyle(dlg.m_idStyle);
		pMText->setLayer(dlg.m_strLayer);
		pMText->setColorIndex(dlg.m_nColor);
		pMText->setTextHeight(dlg.m_dHeight);
		pMText->setContents(dlg.m_strString);
		pMText->setRotation(DTR(dlg.m_dRotation));	//-- by iknow... 2007.5.4 --//
		enum AcDbMText::AttachmentPoint eAttach;
		if (ExtractJustifyM(dlg.m_strJustify, eAttach))
			pMText->setAttachmentMovingLocation(eAttach);
	}

	// Attribute인 경우 ads_nentselp()에서 block reference의 id를 잡아내지 못한다.
	if (pEnt->isKindOf(AcDbAttribute::desc())) idBlkRef = pEnt->ownerId();

	pEnt->close();

	return true;
}

void ModifyTextInBlock2()
{
	int ret;
	ads_name ssname;
	ret = ads_ssget(_T(":N"), NULL, NULL, NULL, ssname); 
	if (ret != RTNORM) return;

	Adesk::Int32 count;
	ads_sslength(ssname, (Adesk::Int32*)&count);
	ads_name ename;
	AcDbObjectId idObj;
	for (long i=0l; i<count; i++) {
		ads_ssname(ssname, i, ename);
		if (acdbGetObjectId(idObj, ename) != Acad::eOk) return;

		AcDbEntity *pEnt;
		if (acdbOpenAcDbEntity(pEnt, idObj, AcDb::kForWrite) != Acad::eOk) return;
		ads_printf(_T("\n>> %s"), pEnt->isA()->name()); 
		pEnt->close();
	}
}

// This is command 'CPMODIFYATTRIBUTE'
void ModifyAttribute()
{
	// TODO: Implement the command
	ads_printf(_T("\nModify Attribute...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	TCHAR kwd[8]; 
	ads_initget(0, _T("B S")); 
	int ret = ads_getkword(_T("\n<속성 문자 선택(S)>/블록 참조 선택(B) :"), kwd); 
	if (ret == RTNONE) _tcscpy(kwd, _T("S")); 
	else if (ret != RTNORM) return;

	bool bUpdate = false;
	AcDbObjectId idForm;
//-- by iknow... 2006.7.5 --// PMSUPPORT 기능 제거..
//	GetDefaultForm(idForm);
	AcDbObjectId idBlkRef;
	if (_tcsicmp(kwd, _T("B")) == 0) { 
		ads_name ename;
		ads_point pt;
		if (EntSel(_T("\n속성 문자를 수정할 블록 참조 선택 : "), ename, pt) != RTNORM) return; 

		if (acdbGetObjectId(idBlkRef, ename) != Acad::eOk) return;

		CallAttrDlg(idBlkRef.asOldId());
	}
	else if (_tcsicmp(kwd, _T("S")) == 0) { 
		if (!ModifyTextInBlock(_T("속성"), idBlkRef)) return; // 한번만 수행..  
		// if (idBlkRef != AcDbObjectId::kNull && idForm == idBlkRef) bUpdate = true;
	}

	ads_command(RTSTR, _T("regen"), RTNONE);
	//if (bUpdate && AfxMessageBox(_T("도면 정보를 갱신하시겠습니까?"), MB_YESNO|MB_ICONQUESTION) == IDYES)  
	//	ads_command(RTSTR, _T("UpdateDwgProps"), RTNONE);
//
}

// This is command 'CPMODIFYBLOCKTEXT'
void ModifyBlockText()
{
	// TODO: Implement the command
	ads_printf(_T("\nModify Block Text...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	AcDbObjectId idBlkRef;
	if (!ModifyTextInBlock(_T("블록 문자"), idBlkRef)) return; // 한번만 수행..   

	ads_command(RTSTR, _T("regen"), RTNONE); 
}

bool EraseOneAtt();
bool EraseAttFromBlock();

// This is command 'CPERASEATTRIBUTE'
void EraseAttribute()
{
	// TODO: Implement the command
	ads_printf(_T("\nErase Attribute...")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

	TCHAR kwd[8]; 
	ads_initget(0, _T("B S")); 
	int ret = ads_getkword(_T("\n<속성 문자 선택(S)>/블록 참조 선택(B) :"), kwd); 
	if (ret == RTNONE) _tcscpy(kwd, _T("S")); 
	else if (ret != RTNORM) return;

	if (_tcsicmp(kwd, _T("B")) == 0) EraseAttFromBlock(); 
	else if (_tcsicmp(kwd, _T("S")) == 0) EraseOneAtt(); 
}

bool EraseOneAtt()
{
	ads_point pt;
	ads_name ename;
	ads_matrix xform;
	struct resbuf *rbRes = NULL;

	bool bUpdate = false;
	AcDbObjectId idForm;
	GetDefaultForm(idForm);

	while (1) {
		ads_initget(0, _T(" ")); 
		int ret = NEntSelP(_T("\n삭제할 속성 문자 선택 : "), ename, pt, 0, xform, &rbRes);  
		if (rbRes) {
		//	if (rbRes->resval.rlname[0] == idForm.asOldId()) bUpdate = true;
			ads_relrb(rbRes);
			rbRes = NULL;
		}

		if (ret == RTCAN || ret == RTKWORD) return false;
		else if (ret != RTNORM) {
			ads_printf(_T("\n>> 잘못된 선택. 다시 시도하십시요.")); 
			continue;
		}

		AcDbObjectId idObj;
		if (acdbGetObjectId(idObj, ename) != Acad::eOk) return false;

		AcDbEntity *pEnt;
		if (acdbOpenAcDbEntity(pEnt, idObj, AcDb::kForWrite) != Acad::eOk) return false;
		if (pEnt->isKindOf(AcDbAttribute::desc())) {
			if (pEnt->ownerId() == idForm) bUpdate = true;
			//pEnt->erase();
			AcDbAttribute::cast(pEnt)->setTextString(_T("")); 
		}
		else ads_printf(_T("\n>> 잘못된 선택. 다시 시도하십시요.")); 
		pEnt->close();
	}

	if (bUpdate && AfxMessageBox(_T("도면 정보를 갱신하시겠습니까?"), MB_YESNO|MB_ICONQUESTION) == IDYES) 
		ads_command(RTSTR, _T("_UpdateDwgProps"), RTNONE); 

	return true;
}

bool EraseAttFromBlock()
{
	ads_name ssname, ename;
	ads_printf(_T("\n속성 문자를 소거할 블록 참조 선택...")); 
	int ret = ads_ssget(NULL, NULL, NULL, NULL, ssname);
	if (ret != RTNORM) return false;

	bool bUpdate = false;
	AcDbObjectId idForm;
	GetDefaultForm(idForm);

	long length = 0l;
	ads_sslength(ssname, (Adesk::Int32*)&length);
	for (long i=0l; i<length; i++) {
		if (ads_ssname(ssname, i, ename) != RTNORM) return false;

		AcDbObjectId idObj;
		if (acdbGetObjectId(idObj, ename) != Acad::eOk) return false;
		if (idObj == idForm) bUpdate = true;

		AcDbEntity *pEnt;
		if (acdbOpenAcDbEntity(pEnt, idObj, AcDb::kForWrite) != Acad::eOk) return false;
		if (pEnt->isKindOf(AcDbBlockReference::desc())) {
			AcDbBlockReference *pBlkRef = AcDbBlockReference::cast(pEnt);
			AcDbObjectIterator *pIter = pBlkRef->attributeIterator();

			for (pIter->start(); !pIter->done(); pIter->step()) {
				AcDbAttribute *pAtt;
				if (pBlkRef->openAttribute(pAtt, pIter->objectId(), AcDb::kForWrite) != Acad::eOk)
					continue;
				//pAtt->erase();
				pAtt->setTextString(_T("")); 
				pAtt->close();
			}

			delete pIter;
		}
		pEnt->close();
	}

	if (bUpdate && AfxMessageBox(_T("도면 정보를 갱신하시겠습니까?"), MB_YESNO|MB_ICONQUESTION) == IDYES) 
		ads_command(RTSTR, _T("_UpdateDwgProps"), RTNONE); 

	return true;
}

// This is command 'CPBLOCKMODIFY'
void BlockModify()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Block Modify..")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}

	Block_Modify();
}

// This is command 'CPBLOCKEXPLODEMODIFY'
void BlockExplodeModify()
{
	// TODO: Implement the command
	ads_printf(_T("\n>> Block Explode Modify..")); 

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName); 
		return;
	}
	
	Block_Explode_Modify();
}

