// AreaCalc.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include "AreaDlg.h"
#include "area.h"
#include "AcExtensionModule.h"
#include "ConfigDlg.h"
#include "GfxPopupMenu.h"
#include "register.h"
//#include "AreaJoin.h"
#include "utility.h"


#include "DragEntity.h"



//-- by iknow... 2004.12.13 --//	refactoring...
//#include "swlock.h"
//#include "isActiveCmd.h"
//#include "CpVersion.h" // added by lado


HWND	  hWndACAD = NULL;
CAreaDlg *pDlg = NULL;
//HKEY      g_hRegistryKey = HKEY_CURRENT_USER; // blocked by lado
//char     *g_szSection = "SOFTWARE\\NCP\\CP\\Arx\\CpAreaCalc"; // blocked by lado


BOOL startDialog();
BOOL endDialog();
// This function is defined in aced library (but not mentioned in header files).


extern tDoubleLinkList<tAREA>	m_AreaList;
extern AcDbObjectIdArray		m_ObjectArray;

typedef struct t_obj {
	AcDbObjectId objectId;
	BOOL		 isInside;
	CString		 className;
} tOBJ;
tDoubleLinkList<tOBJ> m_AddObjList;
tDoubleLinkList<tOBJ> m_SubObjList;


AcDbObjectId gmCurLayerId;
AcDbObjectId gmCurStyleId;
Adesk::Int16 gmCurOsmode;



///////////////////////////////////////////////////////////////////////////
//void AreaCalcMainFunc()
extern "C" void AreaCalc()
{
	ads_printf(_T("\n>> AreaCalc"));  

	if (!LOCK_OK())	//-- by iknow... 2006.1.26 --//
	{
		LOCK_ERROR_MSG(6);
		return;
	}
	
	CString DwgName;
	if (isActiveCmd(DwgName) || isActiveCmd(_T("_PointingArea"), DwgName)
		|| isActiveCmd(_T("_DrawAreaBox"), DwgName)) {
			DwgName.MakeUpper();
			ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);
			return;
	}
	
	if (!pDlg) {
		if (!startDialog()) ads_printf(_T(" >>명령을 실행할 수 없습니다. \n"));
	}
	else pDlg->ShowWindow(SW_SHOW);
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();
}


/////////////////////////////////////////////////////////////////////////
BOOL startDialog()
{
	CAcModuleResourceOverride useThisDllResource;
	
	HWND hwndAcad = acedGetAcadFrame()->m_hWnd;
	
	acedGetAcadDwgView()->SetFocus();
	//[20120719]JGKang_오토캐드2013 useoldcommandline 환경변수 추가시 
	//acedGetAcadDockCmdLine 함수가 NULL을 반환하는 버그 때문에 방식을 변경
	//acedGetAcadDockCmdLine()->PostMessage(WM_SETFOCUS, 0L, 0L);
	acedGetAcadDwgView()->SetFocus();

	if (!hwndAcad) {
		AfxMessageBox(_T("Unable to locate AutoCAD parent window."));
		return FALSE;
	}

	gmCurLayerId = acdbCurDwg()->clayer();
	gmCurStyleId = acdbCurDwg()->textstyle();
	VarGetShort(_T("OSMODE"), (int&)gmCurOsmode);	//-- by iknow... 2006.5.9 --// gmCurOsmode = acdbCurDwg()->osmode();

	//gRegister.Initialize(g_hRegistryKey, g_szSection);
	gRegister.Initialize(HKEY_CURRENT_USER, acpxProductKey()+_T("\\CpAreaCalc")); // modified by lado
	gConfig.Initialize();

	acdbCurDwg()->setClayer(gmCurLayerId);
	acdbCurDwg()->setTextstyle(gmCurStyleId);
	VarSetShort(_T("OSMODE"), gmCurOsmode);		//-- by iknow... 2006.5.9 --//	acdbCurDwg()->setOsmode(gmCurOsmode);

	CWnd* pWnd = CWnd::FromHandle(hwndAcad);
	if ((pDlg = new CAreaDlg(pWnd)) == NULL) {
		AfxMessageBox(_T("Unable to allocate a Dialog.") );
		return FALSE;
	}

	BOOL bSuccess = pDlg->Create(pWnd);
	if (!bSuccess) ads_printf(_T("\n>> 다이얼로그를 생성할 수 없습니다."));
	else pDlg->ShowWindow(SW_SHOW);

	return bSuccess ? TRUE : FALSE;

}
/////////////////////////////////////////////////////////////////////////
BOOL endDialog()
{
	m_AddObjList.FreeAll();
	m_SubObjList.FreeAll();
	m_AreaList.FreeAll();

	while(m_ObjectArray.isEmpty() != Adesk::kTrue) m_ObjectArray.removeFirst();

	if (!pDlg) return TRUE;

	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);

	BOOL bOk = pDlg->DestroyWindow();
	delete pDlg;
	pDlg = NULL;

	acdbCurDwg()->setClayer(gmCurLayerId);
	acdbCurDwg()->setTextstyle(gmCurStyleId);
	VarSetShort(_T("OSMODE"), gmCurOsmode);	//-- by iknow... 2006.5.9 --//	acdbCurDwg()->setOsmode(gmCurOsmode);

	return bOk;

}


/*
///////////////////////////////////////////////////////////////////////////
void AreaCalcSubFunc()
{
	if (!pDlg) {
		ads_printf(" >>명령을 실행할 수 없습니다. \n");
		return;
	}

	CString className;
	int rc;
    ads_name ename;
    AcGePoint3d pt;
	BOOL bCheck;
	AcDbObjectId ObjectId;
	AcDbEntity *pEnt;
	m_AddObjList.FreeAll();
	m_SubObjList.FreeAll();
	
	do 
	{
		rc = ads_entsel("\n>> 면적을 계산할 polyline객체를 선택하세요 : ", ename, asDblArray(pt));
		if (rc != RTNORM) break;
		acdbGetObjectId(ObjectId, ename);

		bCheck = TRUE;
		AcDbObject *pObj;
		acdbOpenObject(pObj, ObjectId, AcDb::kForRead);

		if ((pObj->isKindOf(AcDbPolyline::desc()) != Adesk::kTrue) &&	//LWPOLYLINE
			(pObj->isKindOf(AcDb3dPolyline::desc()) != Adesk::kTrue) && //POLYLINE
			(pObj->isKindOf(AcDbCircle::desc()) != Adesk::kTrue))		//CIRCLE
		{
			ads_printf(">> 선택한 것은 polyline이 않입니다.! \n");
			bCheck = FALSE;
		}
		pObj->close();
		
		if (bCheck)
		{
			// Display popup menu
			CGfxPopupMenu cMenu;
			CString menuString;

			cMenu.CreatePopupMenu();
			menuString = "면적 추가 (Add Area)";
			cMenu.AppendMenu(MF_STRING, ID_ADD, menuString);
			menuString = "면적 공제 (Subtrect Area)";
			cMenu.AppendMenu(MF_STRING, ID_SUBTRECT, menuString);
			cMenu.LoadToolBarResource(IDR_LISTMENUBMP);
			cMenu.RemapMenu(&cMenu);
			POINT point;
			::GetCursorPos(&point);
			DWORD menuId = cMenu.TrackPopupMenu(TPM_LEFTALIGN|TPM_RIGHTBUTTON|TPM_RETURNCMD, 
				point.x, point.y, acedGetAcadDwgView());
			cMenu.DestroyMenu();

			acdbOpenAcDbEntity(pEnt, ObjectId, AcDb::kForRead);
			className = pEnt->isA()->name();
			pEnt->close();

			if (menuId == ID_ADD) {
				tOBJ *pObject = new tOBJ;
				pObject->objectId = ObjectId;
				pObject->className = className;
				m_AddObjList.Add(pObject);
			}
			else if (menuId == ID_SUBTRECT) {
				tOBJ *pObject = new tOBJ;
				pObject->objectId = ObjectId;
				pObject->className = className;
				m_SubObjList.Add(pObject);
			}

		}

	} while (rc == RTNORM);

	//면적계산할 Entity가 없으면 Return
	if (m_AddObjList.Count() == 0) return;

	tOBJ *pObj1 = m_AddObjList.Top();
	tOBJ *pObj2 = m_AddObjList.CurNextPtr();
	AreaJoinProc(pObj1->objectId, pObj2->objectId);

	m_AddObjList.FreeAll();
	m_SubObjList.FreeAll();

	return;
	//////////////////////////////////////////////////

	
	gArea.ClearVertexList();
	m_AreaList.FreeAll();

	if (!gArea.DoAreaCalc(ObjectId, 1)) return;

	///////////////////
	double sum = 0;
	tAREA *pArea = m_AreaList.Top();
	while (pArea)
	{
		sum = sum + pArea->area;
		pArea = m_AreaList.Next();
	}
	if (sum > 0) {
		tAREA *pAreaSum = new tAREA;
		if (pAreaSum != NULL)
		{
			pAreaSum->name.Empty();
			pAreaSum->no = 0;
			pAreaSum->objectId = AcDbObjectId::kNull;
			pAreaSum->string = _T("합계"); 
			pAreaSum->area = sum;
			m_AreaList.Add(pAreaSum);
		}
	}
	ads_printf(_T(">> 합계면적 : %f M2 \n"), sum);  

	pDlg->m_ListCtrl.DeleteAllItems();
	int count = m_AreaList.Count();
	pDlg->m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) pDlg->m_ListCtrl.InsertItemEx(t,t);
	///////////////////////////////
	

}
*/
//////////////////////////////////////////////////////////////////////////////
void GetPointingBoundaryMain()
{
	if (!pDlg) {
		ads_printf(_T(">>명령을 실행할 수 없습니다. \n"));
		return;
	}

	m_AddObjList.FreeAll();
	m_SubObjList.FreeAll();

	int rc, rcLayer, rcResult, rcPoint;
	ads_name oldname, enameTarget, poly, hatch, sshatch;
	AcGePoint3d pt;
	Acad::ErrorStatus es;
	AcDbObjectId objectIdTarget;
	CString csLayerName;
	CString classNameTarget;

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &rb);

	//-- by iknow... 2006.5.9 --//
	int nOsmode;
	VarGetShort(_T("OSMODE"), nOsmode);
	VarSetShort(_T("OSMODE"), 0);
	//Adesk::Int16 osmode;
	//osmode = acdbCurDwg()->osmode();
	//acdbCurDwg()->setOsmode(0);
	//
	rcLayer = EntSel(_T("\n면적 Boundary를 생성할 Layer객체를 선택하세요: "), 
		enameTarget, asDblArray(pt));
	if (rcLayer != RTNORM) return;

	{
		es = acdbGetObjectId(objectIdTarget, enameTarget);
		if (es != Acad::eOk) return;

		AcDbEntity *pEntity;
		es = acdbOpenAcDbEntity(pEntity, objectIdTarget, AcDb::kForRead);
		if (es != Acad::eOk) return;
		TCHAR *layerName = pEntity->layer();
		csLayerName = layerName;
		free(layerName);
		classNameTarget = pEntity->isA()->name();
		pEntity->close();
	}

	ads_printf(_T("\n[ %s ] layer를 Target으로 boundary를  생성 합니다.\n"), csLayerName);

	DWORD menuId;
	int count = 0;
	CString msg;
	ads_ssadd(NULL, NULL, sshatch);
	do 
	{
		if (count == 0) msg = _T("\r면적 계산할 부분 내부점 Point:\n");
		else msg = _T("\r다음 면적 계산할 부분 내부점 Point:\n");

		rcPoint = GetPoint(NULL, msg, asDblArray(pt));
		if (rcPoint != RTNORM) break;

		if (count == 0) menuId = ID_ADD;
		else {
			// Display popup menu
			CGfxPopupMenu cMenu;
			CString menuString;
			cMenu.CreatePopupMenu();
			menuString = _T("면적 추가 (Add Area)");
			cMenu.AppendMenu(MF_STRING, ID_ADD, menuString);
			menuString = _T("면적 공제 (Subtrect Area)");
			cMenu.AppendMenu(MF_STRING, ID_SUBTRECT, menuString);
			cMenu.LoadToolBarResource(IDR_LISTMENUBMP);
			cMenu.RemapMenu(&cMenu);
			POINT point;
			::GetCursorPos(&point);
			menuId = cMenu.TrackPopupMenu(TPM_LEFTALIGN|TPM_RIGHTBUTTON|TPM_RETURNCMD, 
				point.x, point.y, acedGetAcadDwgView());
			cMenu.DestroyMenu();
		}

		ads_entlast(oldname);

		CreateLayer(gConfig.m_sLayerBoundary, gConfig.m_iColorBoundary);
		if (rcLayer == RTNORM)
		{
			struct resbuf eb;
			eb.restype = 8;
			eb.resval.rstring = csLayerName.GetBuffer(csLayerName.GetLength());
			eb.rbnext = NULL;

			ads_name sset;
			rc = ads_ssget(_T("X"), NULL, NULL, &eb, sset);
			if (rc != RTNORM) return;

			rcResult = ads_command(RTSTR, _T("-boundary"),
				RTSTR, _T("A"),	//Advanced option
				RTSTR, _T("I"), //Island detection
				RTSTR, _T("N"), //No
				RTSTR, _T("N"), //Nearest
				RTSTR, _T("O"),	//Object type
				RTSTR, _T("P"),	//Polyline
				RTSTR, _T("B"),	//Boundary set
				RTSTR, _T("N"), //New
				RTPICKS, sset,
				RTSTR, _T(""),
				RTSTR, _T("X"), //Exit
				RTPOINT, asDblArray(pt),
				RTSTR, _T(""),
				RTNONE);

			ads_ssfree(sset);
		}
		else {
			rcResult = ads_command(RTSTR, _T("-boundary"),
				RTSTR, _T("A"),	//Advanced option
				RTSTR, _T("I"), //Island detection
				RTSTR, _T("N"), //No
				RTSTR, _T("N"), //Nearest
				RTSTR, _T("O"),	//Object type
				RTSTR, _T("P"),	//Polyline
				RTSTR, _T("X"), //Exit
				RTPOINT, asDblArray(pt),
				RTSTR, _T(""),
				RTNONE);
		}

		if (rcResult != RTNORM) {
			ads_printf(_T(">> Boundary create fail........\n"));
			return;
		}

		AcDbObjectId objectId;
		ads_name_clear(poly);
		rc = ads_entlast(poly);
		if (rc != RTNORM) return;
		if (ads_name_equal(poly, oldname) == 1)
		{
			//entity name이 같으면
			if (classNameTarget.CompareNoCase(_T("AcDbPolyline")) != 0) {
				AfxMessageBox(_T("Boundary를 생성할 수 없습니다."));
				return;
			}
			//선택한것이 polyline이므로 그polyline으로 면적계산.
			ads_name_set(enameTarget, poly);
		}
		else {
			acdbGetObjectId(objectId, poly);
			m_ObjectArray.append(objectId);
		}

		es = acdbGetObjectId(objectId, poly);
		if (es != Acad::eOk) return;

		AcDbEntity *pEntity;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
		if (es != Acad::eOk) return;

		AcDbExtents EntExt;
		pEntity->getGeomExtents(EntExt);

		CString csLayer, polyClassName;
		polyClassName = pEntity->isA()->name();
		TCHAR *layerName = pEntity->layer();
		csLayer = layerName;
		free(layerName);
		pEntity->close();

		//if (csLayer.CompareNoCase("AREABOUNDARY") != 0) return;
		if (polyClassName.CompareNoCase(_T("AcDbPolyline")) != 0) {
			if (classNameTarget.CompareNoCase(_T("AcDbPolyline")) != 0) return;
			//처음선택한것이 polyline이므로 처음선택한 polyline으로 면적계산한다.
			ads_name_set(enameTarget, poly);
			acdbGetObjectId(objectId, poly);
			polyClassName = _T("AcDbPolyline");
		}

		//double scale = acdbCurDwg()->ltscale();
		double scale = EntExt.minPoint().distanceTo(EntExt.maxPoint()) / 50;

		ads_command(RTSTR, _T("_hatch"),
			RTSTR, _T("ansi31"),
			RTREAL, scale,
			RTREAL, dtr(0),
			RTENAME, poly,
			RTSTR, _T(""),
			RTNONE);
		ads_entlast(hatch);

		if (menuId == ID_ADD) {
			tOBJ *pObject = new tOBJ;
			pObject->objectId = objectId;
			pObject->className = polyClassName;
			m_AddObjList.Add(pObject);
		}
		else if (menuId == ID_SUBTRECT) {
			tOBJ *pObject = new tOBJ;
			pObject->objectId = objectId;
			pObject->className = polyClassName;
			m_SubObjList.Add(pObject);
		}
		ads_ssadd(hatch, sshatch, sshatch);

		/*
		char result[125];
		ads_initget(RSG_OTHER, "Yes No");
		rc = ads_getkword("\r>> 면적 Boundary가 바르게 지정되었습니까.? Y/N : <Yes> " , result);

		if ((rc == RTNONE && strlen(result) == 0) ||
		(rc == RTNORM && result[0] == 'Y')) 
		{
		if (menuId == ID_ADD) {
		tOBJ *pObject = new tOBJ;
		pObject->objectId = objectId;
		pObject->className = polyClassName;
		m_AddObjList.Add(pObject);
		}
		else if (menuId == ID_SUBTRECT) {
		tOBJ *pObject = new tOBJ;
		pObject->objectId = objectId;
		pObject->className = polyClassName;
		m_SubObjList.Add(pObject);
		}
		ads_ssadd(hatch, sshatch, sshatch);
		}
		else {
		ads_command(RTSTR, "_erase", RTENAME, hatch, RTSTR, "", RTNONE);
		ads_command(RTSTR, "_erase", RTENAME, poly, RTSTR, "", RTNONE);
		}
		*/

		count++;

	} while (rcPoint == RTNORM);

	//hatch entity를 지운다.
	Adesk::Int32 maxl;
	ads_sslength(sshatch, &maxl);
	if (maxl > 0) ads_command(RTSTR, _T("_erase"), RTPICKS, sshatch, RTSTR, _T(""), RTNONE);
	ads_ssfree(sshatch);

	//면적계산할 Entity가 없으면 Return
	if (m_AddObjList.Count() == 0) {
		m_SubObjList.FreeAll();
		return;
	}

	tOBJ *pObject = m_AddObjList.Top();
	while (pObject)
	{
		gArea.ClearVertexList();
		gArea.DoAreaCalc(pObject->objectId, 1);
		pObject = m_AddObjList.Next();
	}
	pObject = m_SubObjList.Top();
	while (pObject)
	{
		gArea.ClearVertexList();
		gArea.DoAreaCalc(pObject->objectId, -1);
		pObject = m_SubObjList.Next();
	}

	///////////////////
	tAREA *pArea = m_AreaList.Bottom();
	if (pArea) {
		//최하단에 있는 합계면적을 지운다.
		if (pArea->no == -1) m_AreaList.FreeCur();
	}

	count = 0;
	double sum = 0;
	double total = 0;
	pArea = m_AreaList.Top();
	while (pArea)
	{
		if (pArea->no == 0) {
			total = total + pArea->area;
			sum = 0;
			count++;
		}
		else sum = sum + pArea->area;
		pArea = m_AreaList.Next();
	}

	if (sum > 0) {
		tAREA *pAreaSum = new tAREA;
		if (pAreaSum != NULL)
		{
			pAreaSum->name.Empty();
			pAreaSum->no = 0;
			pAreaSum->objectId = AcDbObjectId::kNull;
			pAreaSum->string.Empty();

			if (gConfig.m_bRoundUpSumArea) 
				pAreaSum->area = RoundUp(sum, gConfig.m_iDigitSumArea);
			else pAreaSum->area = RoundDn(sum, gConfig.m_iDigitSumArea);
			
			m_AreaList.Add(pAreaSum);
			total = total + pAreaSum->area;
		}
	}
	ads_printf(_T(">> 소계면적 : %f M2 \n"), sum);

	if (count > 0 && total > 0) {
		tAREA *pAreaTotal = new tAREA;
		if (pAreaTotal != NULL)
		{
			pAreaTotal->name.Empty();
			pAreaTotal->no = -1;
			pAreaTotal->objectId = AcDbObjectId::kNull;
			pAreaTotal->string.Empty();
			pAreaTotal->area = total;
			m_AreaList.Add(pAreaTotal);
			ads_printf(_T(">> 합계면적 : %f M2 \n"), total);
		}
	}

	pDlg->m_ListCtrl.DeleteAllItems();
	count = m_AreaList.Count();
	pDlg->m_ListCtrl.SetItemCount(count);
	for (int t = 0; t < count; t++) pDlg->m_ListCtrl.InsertItemEx(t,t);
	///////////////////////////////

	m_AddObjList.FreeAll();
	m_SubObjList.FreeAll();

	VarSetShort(_T("OSMODE"), nOsmode);	//-- by iknow... 2006.5.9 --//	acdbCurDwg()->setOsmode(osmode);
}

//void GetPointingBoundary()
void CpPointingArea()
{
	AcDbObjectId objId = acdbCurDwg()->clayer();
	GetPointingBoundaryMain();
	acdbCurDwg()->setClayer(objId);
}

///////////////////////////////////////////////////////////////////////
void DrawAreaBoxFuncMain()
{
	if (!pDlg) {
		ads_printf(_T(">>명령을 실행할 수 없습니다. \n"));
		return;
	}

	if (m_AreaList.Count() == 0) {
		ads_printf(_T(">>면적 목록이 없습니다. \n"));
		return;
	}

	struct resbuf rb;
	rb.restype = RTSHORT;
	rb.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &rb);

	//-- by iknow... 2006.5.9 --//
	int nOsmode;
	VarGetShort(_T("OSMODE"), nOsmode);
	VarSetShort(_T("OSMODE"), 0);
	//Adesk::Int16 osmode;
	//osmode = acdbCurDwg()->osmode();
	//acdbCurDwg()->setOsmode(0);
	//
	pDlg->HideDialog();
	AcGePoint3d pt;
	int rc;
	rc = GetPoint(NULL, _T("\n면적표를 그릴 위치에 포인팅하세요. : "), asDblArray(pt));
	if (rc != RTNORM) {
		pDlg->ShowWindow(SW_SHOW);
		return;
	}

	tAREA *pArea;
	double cw[5], w, h;
	TCHAR nos[8];
	AcGePoint3d p1, p2, t0, t1, t2, t3, t4, qt;
	AcDbObjectId objId;
	double textH = gArea.m_Scale * gConfig.m_dTextHeight;
	double textW = gConfig.m_dTextWidth;

	CreateTextStyle(gConfig.m_sUniFont, gConfig.m_sBigFont);
	// Shell의 크기를 계산한다. -----------------------------------------
	GetTextSize(_T("실명"), textH, textW, w, h);
	cw[0] = w;

	_stprintf(nos, _T("%d"), m_AreaList.Count());
	GetTextSize(nos, textH, textW, w, h);
	cw[1] = w + h * 2;
	GetTextSize(_T("번호"), textH, textW, w, h);
	if (w + h * 2 > cw[1]) cw[1] = w + h * 2;

	cw[2] = 0.0;
	pArea = m_AreaList.Top();
	while (pArea) 
	{
		if (!pArea->name.IsEmpty()) {
			GetTextSize(pArea->name.GetBuffer(pArea->name.GetLength()),
				textH, textW, w, h);
			if (w > cw[0]) cw[0] = w;
		}
		if (!pArea->string.IsEmpty()) {
			GetTextSize(pArea->string.GetBuffer(pArea->string.GetLength()),
				textH, textW, w, h);
			if (w > cw[2]) cw[2] = w;
		}
		pArea = m_AreaList.Next();
	}
	cw[0] = cw[0] + h * 2;
	cw[2] = cw[2] + h * 2;
	GetTextSize(_T("계 산 식"), textH, textW, w, h);
	if (w + h * 2 > cw[2]) cw[2] = w + h * 2;

	double area;
	CString fm, cs, cspy;

	cw[3] = 0.0;
	pArea = m_AreaList.Top();
	while (pArea) 
	{
		if (pArea->no == 0 || pArea->no == -1) {
			if (gConfig.m_bRoundUpSumArea) 
				area = RoundUp(pArea->area, gConfig.m_iDigitSumArea);
			else area = RoundDn(pArea->area, gConfig.m_iDigitSumArea);
			fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea);
			cs.Format(fm, area); 
		}
		else {
			if (gConfig.m_bRoundUpArea) 
				area = RoundUp(pArea->area, gConfig.m_iDigitArea);
			else area = RoundDn(pArea->area, gConfig.m_iDigitArea);
			fm.Format(_T("%%.%df"), gConfig.m_iDigitArea);
			cs.Format(fm, area);
		}
		GetTextSize(cs.GetBuffer(cs.GetLength()), textH, textW, w, h);
		if (w > cw[3]) cw[3] = w;
		pArea = m_AreaList.Next();
	}
	cw[3] = cw[3] + h * 2;
	GetTextSize(_T("면적(M2)"), textH, textW, w, h);
	if (w + h * 2 > cw[3]) cw[3] = w + h * 2;

	cw[4] = 0.0;
	pArea = m_AreaList.Bottom();
	fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea);
	area = pArea->area * 0.3025;
	if (gConfig.m_bRoundUpSumArea) 
		area = RoundUp(area, gConfig.m_iDigitSumArea);
	else area = RoundDn(area, gConfig.m_iDigitSumArea);
	cs.Format(fm, area);
	GetTextSize(cs.GetBuffer(cs.GetLength()), textH, textW, w, h);
	if (w > cw[4]) cw[4] = w;
	GetTextSize(_T("면적(평)"), textH, textW, w, h);
	if (w + h * 2 > cw[4]) cw[4] = w + h * 2;

	// Box의 전체 폭
	w = cw[0] + cw[1] + cw[2] + cw[3] + cw[4];
	// Box의 한줄 높이
	double hRow = h * 2.0;

	ads_name ename, sset;
	ads_ssadd(NULL, NULL, sset);

	p1 = pt;
	ads_polar(asDblArray(p1), dtr(0.0), w, asDblArray(p2));
	CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[0]/2.0, asDblArray(t0));
	ads_polar(asDblArray(t0), dtr(270), hRow/2.0, asDblArray(t0));
	CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
	CreateText(objId, _T("실명"), t0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[0]+cw[1]/2.0, asDblArray(t1));
	ads_polar(asDblArray(t1), dtr(270), hRow/2.0, asDblArray(t1));
	CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);
	CreateText(objId, _T("번호"), t1, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[0]+cw[1]+h, asDblArray(t2));
	ads_polar(asDblArray(t2), dtr(270), hRow/2.0, asDblArray(t2));
	CreateText(objId, _T("계 산 식"), t2, textH, 0, AcDb::kTextLeft, AcDb::kTextVertMid);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0), cw[0]+cw[1]+cw[2]+cw[3]-h, asDblArray(t3));
	ads_polar(asDblArray(t3), dtr(270), hRow/2.0, asDblArray(t3));
	CreateText(objId, _T("면적(M2)"), t3, textH, 0, AcDb::kTextRight, AcDb::kTextVertMid);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0), w-h, asDblArray(t4));
	ads_polar(asDblArray(t4), dtr(270), hRow/2.0, asDblArray(t4));
	CreateText(objId, _T("면적(평)"), t4, textH, 0, AcDb::kTextRight, AcDb::kTextVertMid);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	pArea = m_AreaList.Top();
	while (pArea)
	{
		ads_polar(asDblArray(p1), dtr(270), hRow, asDblArray(p1));
		ads_polar(asDblArray(p2), dtr(270), hRow, asDblArray(p2));
		ads_polar(asDblArray(t0), dtr(270), hRow, asDblArray(t0));
		ads_polar(asDblArray(t1), dtr(270), hRow, asDblArray(t1));
		ads_polar(asDblArray(t2), dtr(270), hRow, asDblArray(t2));
		ads_polar(asDblArray(t3), dtr(270), hRow, asDblArray(t3));
		ads_polar(asDblArray(t4), dtr(270), hRow, asDblArray(t4));

		CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
		CreateLine(objId, p1, p2);
		ads_entlast(ename);
		ads_ssadd(ename, sset, sset);

		CreateLayer(gConfig.m_sLayerText, gConfig.m_iColorText);

		if (!pArea->name.IsEmpty()) {
			CreateText(objId, pArea->name, t0, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
		}

		if (pArea->no == 0) {
			CreateText(objId, _T("소계"), t1, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
		}
		else if (pArea->no == -1) {
			CreateText(objId, _T("합계"), t1, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
		}
		else {
			_stprintf(nos, _T("%d"), pArea->no);
			CreateText(objId, nos, t1, textH, 0, AcDb::kTextCenter, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
		}

		if (!pArea->string.IsEmpty()) {
			CreateText(objId, pArea->string, t2, textH, 0, AcDb::kTextLeft, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
		}

		if (pArea->no == 0 || pArea->no == -1) {
			if (gConfig.m_bRoundUpSumArea) 
				area = RoundUp(pArea->area, gConfig.m_iDigitSumArea);
			else area = RoundDn(pArea->area, gConfig.m_iDigitSumArea);
			fm.Format(_T("%%.%df"), gConfig.m_iDigitSumArea);
			cs.Format(fm, area);
			CreateText(objId, cs, t3, textH, 0, AcDb::kTextRight, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
			//
			area = pArea->area * 0.3025;
			if (gConfig.m_bRoundUpSumArea) 
				area = RoundUp(area, gConfig.m_iDigitSumArea);
			else area = RoundDn(area, gConfig.m_iDigitSumArea);
			cspy.Format(fm, area);
			CreateText(objId, cspy, t4, textH, 0, AcDb::kTextRight, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);

		}
		else {
			if (gConfig.m_bRoundUpArea) 
				area = RoundUp(pArea->area, gConfig.m_iDigitArea);
			else area = RoundDn(pArea->area, gConfig.m_iDigitArea);
			fm.Format(_T("%%.%df"), gConfig.m_iDigitArea);
			cs.Format(fm, area);
			CreateText(objId, cs, t3, textH, 0, AcDb::kTextRight, AcDb::kTextVertMid);
			ads_entlast(ename);
			ads_ssadd(ename, sset, sset);
		}

		pArea = m_AreaList.Next();
	}

	ads_polar(asDblArray(p1), dtr(270), hRow, asDblArray(p1));
	ads_polar(asDblArray(p2), dtr(270), hRow, asDblArray(p2));
	CreateLayer(gConfig.m_sLayerLine, gConfig.m_iColorLine);
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	// 수직선 그리기
	double hh = ads_distance(asDblArray(p1), asDblArray(pt));
	CreateLine(objId, p1, pt);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(pt), dtr(0.0), cw[0], asDblArray(p1));
	ads_polar(asDblArray(p1), dtr(270), hh, asDblArray(p2));
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[1], asDblArray(p1));
	ads_polar(asDblArray(p2), dtr(0.0), cw[1], asDblArray(p2));
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[2], asDblArray(p1));
	ads_polar(asDblArray(p2), dtr(0.0), cw[2], asDblArray(p2));
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[3], asDblArray(p1));
	ads_polar(asDblArray(p2), dtr(0.0), cw[3], asDblArray(p2));
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	ads_polar(asDblArray(p1), dtr(0.0), cw[4], asDblArray(p1));
	ads_polar(asDblArray(p2), dtr(0.0), cw[4], asDblArray(p2));
	CreateLine(objId, p1, p2);
	ads_entlast(ename);
	ads_ssadd(ename, sset, sset);

	DragEntitiesProc(sset, asDblArray(pt), NORMAL_CURSOR, DRAG_MOVE);

	ads_ssfree(sset);

	VarSetShort(_T("OSMODE"), nOsmode);	//-- by iknow... 2006.5.9 --//	acdbCurDwg()->setOsmode(osmode);

	m_AreaList.FreeAll();
	while(m_ObjectArray.isEmpty() != Adesk::kTrue) 
		m_ObjectArray.removeFirst();

	pDlg->ShowWindow(SW_SHOW);
	pDlg->m_ListCtrl.DeleteAllItems();
}

//void DrawAreaBoxFunc()
void CpDrawAreaBox()
{
	AcDbObjectId objId = acdbCurDwg()->clayer();
	DrawAreaBoxFuncMain();
	acdbCurDwg()->setClayer(objId);
}




