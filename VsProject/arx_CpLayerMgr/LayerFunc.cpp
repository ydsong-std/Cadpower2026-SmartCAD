/////////////////////////////////////////////////////////////////////////////
//
//	LayerFunc.cpp
//		- made by lado - 2002/02/20
//

#include "stdafx.h"
#include <aced.h>
#include <acestext.h>
#include "LayerSelDlg.h"
#include "LayerListDlg.h"
#include "AcExtensionModule.h"
#include "LayerFunc.h"

BOOL createLayer(AcDbObjectId& objectId, CString csName, Adesk::UInt16 nColor, TCHAR* szLinetype);	
bool ChangeLayer(TCHAR * layer);	

void MakeLayerList(int type, CStringList& sList);

/////////////////////////////////////////////////////////////////////////////
/*
void LayerOffset()
{
	ads_printf("\n>> Offset & Change Layer....");
	struct resbuf buf;

	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar("cmdecho", &buf);

	ads_getvar("clayer", &buf);
	CString CurLayer;
	CurLayer.Format("%s", buf.resval.rstring);
	free(buf.resval.rstring);

	ads_getvar("offsetdist", &buf);
	ads_real olddist = buf.resval.rreal;
	CString msg;
	if (olddist < 0)
		 msg.Format("\nEnter offset distance < Through > : ");
	else msg.Format("\nEnter offset distance or Through < %g > : ", olddist);
	
	ads_initget(RSG_OTHER, "Through");
	ads_real offsetdist;
	int rc = ads_getreal(msg, &offsetdist);
	if (rc == RTCAN || rc == RTERROR) return;
	if (offsetdist == 0) offsetdist = olddist;
	if (offsetdist < 0) rc = RTKWORD;

	ads_name ename, tname;
	ads_point pt, pt1;
	Acad::ErrorStatus es;
	msg = "\nSelect object to offset: ";
	while (ads_entsel(msg, ename, pt) == RTNORM) {
		if (ads_getpoint(pt, "\nSide to offset: ", pt1) != RTNORM) continue;
		if (rc == RTKWORD) offsetdist = ads_distance(pt, pt1);

		AcDbObjectId objId;
		AcDbEntity *pEnt=NULL;
		CString csLayerName;
		int status = ads_entsel("\nTarget layer의 entity를 선택하세요: ", tname, pt);
		if (status == RTCAN) continue;
		if (status == RTNORM) {
			es = acdbGetObjectId(objId, tname);
			if (es != Acad::eOk) {
				acrx_abort("Layer Offset Error : %s", acadErrorStatusText(es));
				return;
			}
			es = acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead);
			if (es != Acad::eOk) {
				acrx_abort("Layer Offset Error : %s", acadErrorStatusText(es));
				return;
			}
			csLayerName.Format(_T("%s"), pEnt->layer());	
			pEnt->close();
		} else {
			CAcModuleResourceOverride useThisDllResource;
			CLayerSelDlg dlg;
			int rc = dlg.DoModal();
			if (rc != IDOK) continue;
			csLayerName = dlg.m_csLayerName;
			//int iLayerColor = dlg.m_iLayerColor;
		}

		ads_command(RTSTR, _T("offset"),	
					RTREAL, offsetdist,
					RTENAME, ename,
					RTPOINT, pt1,
					RTSTR, _T(""),	
					RTNONE);
		ads_command(RTSTR, _T("change"),	
					RTSTR, _T("l"),	
					RTSTR, _T(""),	
					RTSTR, _T("p"),	
					RTSTR, _T("la"),	
					RTSTR, csLayerName, //RTSTR, CurLayer,
					RTSTR, _T("c"),	
					RTSTR, _T("bylayer"),	
					RTSTR, _T(""),	
					RTNONE);
	}

}
*/




void LayerOffset()
{
	//-- by iknow... 2005.11.30 --//
	ads_printf(_T("\n>> 도면층 변경하여 간격 띄우기...."));	

	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_getvar(_T("offsetdist"), &buf);	
	ads_real olddist = buf.resval.rreal;
	CString msg;
	if (olddist < 0)
		msg.Format(_T("\n>> 간격띄우기 거리 입력 : "));	
	else 
		msg.Format(_T("\n>> 간격띄우기 거리 입력 < %g > : "), olddist);	

	ads_initget(RSG_OTHER, _T("Through"));	
	ads_real offsetdist;
	int rc = GetDist(NULL, msg, &offsetdist);
	if (rc == RTCAN || rc == RTERROR)
		return;
	if (offsetdist == 0 || rc==RTNONE)
		offsetdist = olddist;
	if (offsetdist < 0) 
		rc = RTKWORD;

	TCHAR strLayer[40];	
	if (!ChangeLayer(strLayer)) return;

	ads_name ename;
	//	long old = ename[1]; // 이게 뭐지...?
	ads_point pt, pt1;
	msg = _T("\n>> 간격띄우기할 객체 선택 또는 [레이어 변경(C)] : ");	
	ads_initget(0, _T("C"));	
	int rc2 = EntSel(msg, ename, pt);
	while (rc2 != RTCAN && rc2 != RTERROR) {
		if (rc2 == RTKWORD) 
		{ 
			ChangeLayer(strLayer); 
			goto shit; 
		}
		if (GetPoint(pt, _T("\n>> 간격띄우기할 방향 지정 : "), pt1) != RTNORM)	
			continue;
		if (rc == RTKWORD) 
			offsetdist = ads_distance(pt, pt1);

		ads_command(RTSTR, _T("offset"),	
			RTREAL, offsetdist,
			RTENAME, ename,
			RTPOINT, pt1,
			RTSTR, _T(""),	
			RTNONE);

		ads_command(RTSTR, _T("change"),	
			RTSTR, _T("l"),	
			RTSTR, _T(""),	
			RTSTR, _T("p"),	
			RTSTR, _T("la"),	
			RTSTR, strLayer,
			RTSTR, _T("c"),	
			RTSTR, _T("bylayer"),	
			RTSTR, _T(""),	
			RTNONE);

shit: // 미치겠다... 흐...
		ads_initget(0, _T("C"));	
		rc2 = EntSel(msg, ename, pt);
	}

//	ads_printf("\n>> Change Layer & Offset....");
//
//	struct resbuf buf;
//	buf.restype = RTSHORT;
//	buf.resval.rint = 0;
//	ads_setvar("cmdecho", &buf);
//	
//	ads_getvar("offsetdist", &buf);
//	ads_real olddist = buf.resval.rreal;
//	CString msg;
//	if (olddist < 0)
//		 msg.Format("\nEnter offset distance < Through > : ");
//	else msg.Format("\nEnter offset distance or Through < %g > : ", olddist);
//	
//	ads_initget(RSG_OTHER, "Through");
//	ads_real offsetdist;
//	int rc = ads_getreal(msg, &offsetdist);
//	if (rc == RTCAN || rc == RTERROR) return;
//	if (offsetdist == 0) offsetdist = olddist;
//	if (offsetdist < 0) rc = RTKWORD;
//
//	char strLayer[40];
//	if (!ChangeLayer(strLayer)) return;
//
//	ads_name ename;
////	long old = ename[1]; // 이게 뭐지...?
//	ads_point pt, pt1;
//	msg = "\n<Select object to offset>/CHange layer: ";
//	ads_initget(0, "CH");
//	int rc2 = ads_entsel(msg, ename, pt);
//	while (rc2 != RTCAN && rc2 != RTERROR) {
//		if (rc2 == RTKWORD) { ChangeLayer(strLayer); goto shit; }
//		if (ads_getpoint(pt, "\nSide to offset: ", pt1) != RTNORM) continue;
//		if (rc == RTKWORD) offsetdist = ads_distance(pt, pt1);
//	
//		ads_command(RTSTR, "offset",
//					RTREAL, offsetdist,
//					RTENAME, ename,
//					RTPOINT, pt1,
//					RTSTR, "",
//					RTNONE);
//
//		ads_command(RTSTR, "change",
//					RTSTR, "l",
//					RTSTR, "",
//					RTSTR, "p",
//					RTSTR, "la",
//					RTSTR, strLayer,
//					RTSTR, "c",
//					RTSTR, "bylayer",
//					RTSTR, "",
//					RTNONE);
//
//		shit: // 미치겠다... 흐...
//		ads_initget(0, "CH");
//		rc2 = ads_entsel(msg, ename, pt);
//	}
}

// LayerOffset() - modified by lado - 2002/02/20

void LayerChange()
{
	ads_printf(_T("\n>> Layer Change...."));	

	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_printf(_T("\nLayer를 변경할 entity를 선택하세요: "));	
	ads_name ss, ename;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ss);
	if (rc != RTNORM) return;

	Adesk::Int32 length;
	ads_sslength(ss, &length);
	if (length == 0L) {
		ads_ssfree(ss);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	AcDbObjectId SourceLayerId;
	ads_point pt;

	rc = EntSel(_T("\nTarget layer의 entity를 선택하세요: "), ename, pt);	
	if (rc == RTNORM) {
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) return;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
		if (es != Acad::eOk) return;
		SourceLayerId = pEntity->layerId();
		pEntity->close();
		if (SourceLayerId == AcDbObjectId::kNull) return;
	}
	else {
		CAcModuleResourceOverride useThisDllResource;
		CLayerSelDlg dlg;
		int rc = dlg.DoModal();
		if (rc != IDOK) return;
		CString csLayerName = dlg.m_csLayerName;
		int iLayerColor = dlg.m_iLayerColor;

		AcDbLayerTable* pTable;
		es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) return;
		es = pTable->getAt(csLayerName, SourceLayerId);
		pTable->close();
		if (es != Acad::eOk) {
			if (!createLayer(SourceLayerId, csLayerName, iLayerColor, _T("Continuous")))	
				return;
		}
	}

	for (int i = 0L; i < length; i++)
	{
		ads_ssname(ss, i, ename);
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) return;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
		if (es != Acad::eOk) return;
		pEntity->setLayer(SourceLayerId);
		pEntity->close();
	}

	ads_ssfree(ss);

}

void CurLayerChangeOffset() // added by lado - 2002/02/20
{
//-- by iknow... 2005.11.30 --//
	ads_printf(_T("\n>> 현재 도면층으로 간격 띄우기..."));	
	struct resbuf buf;

	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_getvar(_T("clayer"), &buf);	
	CString CurLayer;
	CurLayer =  buf.resval.rstring;	
	free(buf.resval.rstring);

	ads_getvar(_T("offsetdist"), &buf);	
	ads_real olddist = buf.resval.rreal;
	CString msg;
	if (olddist < 0)
		msg.Format(_T("\n>> 간격띄우기 거리 입력 : "));	
	else 
		msg.Format(_T("\n>> 간격띄우기 거리 입력 < %g > : "), olddist);	

	ads_initget(RSG_OTHER, _T("Through"));	
	ads_real offsetdist;
	int rc = GetDist(NULL, msg, &offsetdist);
	if (rc == RTCAN || rc == RTERROR)
		return;
	if (offsetdist==0 || rc == RTNONE) 
		offsetdist=olddist;
	if (offsetdist < 0) 
		rc = RTKWORD;

	ads_command(RTSTR,_T("_.undo"), RTSTR, _T("_group"), RTNONE);	

	ads_name ename;
	ads_point pt, pt1;
	msg = _T("\n>> 간격띄우기할 객체 선택 : ");	
	while (EntSel(msg, ename, pt) == RTNORM)
	{
		if (GetPoint(pt, _T("\n>> 간격띄우기할 방향 지정 : "), pt1) == RTNORM)	
		{
			if (rc == RTKWORD) offsetdist = ads_distance(pt, pt1);
			ads_command(RTSTR, _T("offset"),	
				RTREAL, offsetdist,
				RTENAME, ename,
				RTPOINT, pt1,
				RTSTR, _T(""),	
				RTNONE);
			ads_command(RTSTR, _T("change"),	
				RTSTR, _T("l"),	
				RTSTR, _T(""),	
				RTSTR, _T("p"),	
				RTSTR, _T("la"),	
				RTSTR, CurLayer,
				RTSTR, _T(""),	
				RTNONE);
		}
		else break;
	}

	ads_command(RTSTR, _T("_.undo"), RTSTR, _T("_end"), RTNONE);	

	//ads_printf("\n>> Current Layer Change Offset..");
	//struct resbuf buf;

	//buf.restype = RTSHORT;
	//buf.resval.rint = 0;
	//ads_setvar("cmdecho", &buf);

	//ads_getvar("clayer", &buf);
	//CString CurLayer;
	//CurLayer.Format("%s", buf.resval.rstring);
	//free(buf.resval.rstring);

	//ads_getvar("offsetdist", &buf);
	//ads_real olddist = buf.resval.rreal;
	//CString msg;
	//if (olddist < 0)
	//	 msg.Format("\n>> Enter offset distance < Through > : ");
	//else msg.Format("\n>> Enter offset distance or Through < %g > : ", olddist);
	//
	//ads_initget(RSG_OTHER, "Through");
	//ads_real offsetdist;
	//int rc = ads_getreal(msg, &offsetdist);
	//if (rc == RTCAN || rc == RTERROR) return;
	//if (offsetdist == 0) offsetdist = olddist;
	//if (offsetdist < 0) rc = RTKWORD;

	//ads_command(RTSTR,"_.undo", RTSTR, "_group", RTNONE);

	//ads_name ename;
	//ads_point pt, pt1;
	//msg = "\n>> Select object to offset : ";
	//while (ads_entsel(msg, ename, pt) == RTNORM)
	//{
	//	if (ads_getpoint(pt, "\n>> Side to offset : ", pt1) == RTNORM)
	//	{
	//		if (rc == RTKWORD) offsetdist = ads_distance(pt, pt1);
	//		ads_command(RTSTR, "offset",
	//					RTREAL, offsetdist,
	//					RTENAME, ename,
	//					RTPOINT, pt1,
	//					RTSTR, "",
	//					RTNONE);
	//		ads_command(RTSTR, "change",
	//					RTSTR, "l",
	//					RTSTR, "",
	//					RTSTR, "p",
	//					RTSTR, "la",
	//					RTSTR, CurLayer,
	//					RTSTR, "",
	//					RTNONE);
	//	}
	//	else break;
	//}

	//ads_command(RTSTR, "_.undo", RTSTR, "_end", RTNONE);
}

//----------------------------------------------------------------
// 새로운 레이어를 생성한다.
//----------------------------------------------------------------
BOOL createLayer(AcDbObjectId& objectId, CString csName, Adesk::UInt16 nColor, TCHAR* szLinetype)	
{

	AcDbLayerTable* pTable;
	Acad::ErrorStatus es;
	es = acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return FALSE;
	es = pTable->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es));	
	}

	AcDbLayerTableRecord* pLayerTblRcd = new AcDbLayerTableRecord;
	if (pLayerTblRcd == NULL) return FALSE;

	es = pLayerTblRcd->setName(csName);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		return FALSE;
	}
	
	AcDbLayerTable* pLayerTbl;
	es = acdbCurDwg()->getLayerTable(pLayerTbl, AcDb::kForWrite);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		return FALSE;
	}

	AcCmColor cmColor;
	cmColor.setColorIndex(nColor);
	pLayerTblRcd->setColor(cmColor);

	AcDbLinetypeTable* pLinetypeTbl;
	es = acdbCurDwg()->getLinetypeTable(pLinetypeTbl, AcDb::kForRead);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es2));	
		}
		return FALSE;
	}

	AcDbObjectId ltypeObjId;
	es = pLinetypeTbl->getAt(szLinetype, ltypeObjId);
	if (es != Acad::eOk) {
		delete pLayerTblRcd;
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es2));	
		}
		return FALSE;
	}

	pLayerTblRcd->setLinetypeObjectId(ltypeObjId);

	es = pLayerTbl->add(objectId, pLayerTblRcd);
	if (es != Acad::eOk) {
		Acad::ErrorStatus es2 = pLayerTbl->close();
		if (es2 != Acad::eOk) {
			acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es2));			
		}
		delete pLayerTblRcd;
		return FALSE;
	}
	
	es = pLayerTbl->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es));	
		return FALSE;
	}

	es = pLayerTblRcd->close();
	if (es != Acad::eOk) {
		acrx_abort(_T("On Layer Create Error : %s"), acadErrorStatusText(es));	
		return FALSE;
	}

	return TRUE;

}

bool ChangeLayer(TCHAR * layer)	
{
	Acad::ErrorStatus es;
	ads_name tname;
	ads_point pt;
	AcDbObjectId objId;
	AcDbEntity *pEnt=NULL;
	CString csLayerName;

	int status = EntSel(_T("\nTarget layer의 entity를 선택하세요: "), tname, pt);	
	if (status == RTCAN) return false;
	if (status == RTNORM) {
		es = acdbGetObjectId(objId, tname);
		if (es != Acad::eOk) {
			acrx_abort(_T("Layer Offset Error : %s"), acadErrorStatusText(es));	
			return false;
		}
		es = acdbOpenAcDbEntity(pEnt, objId, AcDb::kForRead);
		if (es != Acad::eOk) {
			acrx_abort(_T("Layer Offset Error : %s"), acadErrorStatusText(es));	
			return false;
		}
		csLayerName =  pEnt->layer();	
		pEnt->close();
	}
	else {
		CAcModuleResourceOverride useThisDllResource;
		CLayerSelDlg dlg;
		int rc = dlg.DoModal();
		if (rc != IDOK) return false;
		csLayerName = dlg.m_csLayerName;
	}

	_tcscpy(layer, csLayerName);	
	return true;
}

/////////////////////////////////////////////////////////////////////////////////

void AllByLayerColor()
{
	ads_printf(_T("\n>> 모든 Entity의 색을 ByLayer로 변경..."));	
	
	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_printf(_T("\n변경할 entity를 선택하세요 : "));	
	ads_name ss, ename;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ss);
	if (rc != RTNORM) return;

	Adesk::Int32 length;
	ads_sslength(ss, &length);
	if (length == 0L) {
		ads_ssfree(ss);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	for (int i = 0L; i < length; i++)
	{
		ads_ssname(ss, i, ename);
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) return;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
		if (es != Acad::eOk) return;
		pEntity->setColorIndex(AcCmEntityColor::kACIbyLayer);
		pEntity->close();
	}
	
	ads_ssfree(ss);

	//Acad::ErrorStatus      es;
    //AcDbBlockTable*        pBlockTable;
    //AcDbBlockTableRecord*  pSpaceRecord;

    //if ((es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead)) != Acad::eOk) 
    //    return;
    //if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, 
    //                             pSpaceRecord,
    //                             AcDb::kForWrite)) != Acad::eOk) return;
    //if ((es = pBlockTable->close()) != Acad::eOk) return;
	//AcDbBlockTableRecordIterator* pIter;
	//if ((es = pSpaceRecord->newIterator(pIter)) != Acad::eOk) {
	//	pSpaceRecord->close();
	//	return;
	//}

	//AcDbEntity *pEnt;
	//for (; !pIter->done(); pIter->step()) {
	//	es = pIter->getEntity(pEnt, AcDb::kForWrite);
	//	if (es != Acad::eOk) continue;
	//	pEnt->setColorIndex(256);
	//	pEnt->close();
	//}
	//delete pIter;
	//pSpaceRecord->close();
}

void AllByLayerLineType()
{
	ads_printf(_T("\n>> 모든 Entity의 선종류를 ByLayer로 변경..."));	
	
	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_printf(_T("\n변경할 entity를 선택하세요 : "));	
	ads_name ss, ename;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ss);
	if (rc != RTNORM) return;

	Adesk::Int32 length;
	ads_sslength(ss, &length);
	if (length == 0L) {
		ads_ssfree(ss);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	for (int i = 0L; i < length; i++)
	{
		ads_ssname(ss, i, ename);
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) return;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
		if (es != Acad::eOk) return;
		pEntity->setLinetype(_T("ByLayer"));
		pEntity->close();
	}
	
	ads_ssfree(ss);
}

void AllByLayerLineWeight()
{
	ads_printf(_T("\n>> 모든 Entity의 선가중치를 ByLayer로 변경..."));	
	
	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_printf(_T("\n변경할 entity를 선택하세요 : "));	
	ads_name ss, ename;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ss);
	if (rc != RTNORM) return;

	Adesk::Int32 length;
	ads_sslength(ss, &length);
	if (length == 0L) {
		ads_ssfree(ss);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	for (int i = 0L; i < length; i++)
	{
		ads_ssname(ss, i, ename);
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) return;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
		if (es != Acad::eOk) return;
		pEntity->setLineWeight(AcDb::kLnWtByLayer);
		pEntity->close();
	}
	
	ads_ssfree(ss);
}

void AllByLayerProp()
{
	ads_printf(_T("\n>> 모든 Entity의 속성(색상, 선종류, 선가중치)을 ByLayer로 변경..."));	
	
	struct resbuf buf;
	buf.restype = RTSHORT;
	buf.resval.rint = 0;
	ads_setvar(_T("cmdecho"), &buf);	

	ads_printf(_T("\n변경할 entity를 선택하세요 : "));	
	ads_name ss, ename;
	int rc = ads_ssget(NULL, NULL, NULL, NULL, ss);
	if (rc != RTNORM) return;

	Adesk::Int32 length;
	ads_sslength(ss, &length);
	if (length == 0L) {
		ads_ssfree(ss);
		return;
	}

	Acad::ErrorStatus es;
	AcDbObjectId objectId;
	AcDbEntity *pEntity;
	for (int i = 0L; i < length; i++)
	{
		ads_ssname(ss, i, ename);
		es = acdbGetObjectId(objectId, ename);
		if (es != Acad::eOk) return;
		es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForWrite);
		if (es != Acad::eOk) return;
		pEntity->setColorIndex(AcCmEntityColor::kACIbyLayer);
		pEntity->setLinetype(_T("ByLayer"));
		pEntity->setLineWeight(AcDb::kLnWtByLayer);
		pEntity->close();
	}
	
	ads_ssfree(ss);
}