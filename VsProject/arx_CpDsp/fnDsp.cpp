// fnDsp.cpp: implementation of the fnDsp class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "fnDsp.h"
#include "Dlg_Main1.h"
#include "dbpl.h"
#include "previewCtrl.h"
#include "dbents.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

///////////////////////////////////////////////////////////////////////
// Global Function
bool GetDB(AcDbDatabase *&pDataBase)
{
	AcDbDatabase* pDb = acDocManager->curDocument()->database();
	AcDbDatabase* pWkDb = acdbHostApplicationServices()->workingDatabase();
	assert(pWkDb == pDb);
	AcDbDatabase* pCurDb = curDoc()->database();
	assert(pCurDb == pDb);

	pDataBase = pDb;
	return true;
}

//-- by iknow... 2004.12.13 --//	refactoring...
bool postToDb_(AcDbEntity* ent, AcDbObjectId& objId)
{

    AcDbBlockTable*        pBlockTable;
    AcDbBlockTableRecord*  pSpaceRecord;
	Acad::ErrorStatus	es;

    if ((es = acdbHostApplicationServices()->workingDatabase()->
           getSymbolTable(pBlockTable, AcDb::kForRead))
           != Acad::eOk) {
        return false;
    }

    if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, 
                                 pSpaceRecord,
                                 AcDb::kForWrite)) != Acad::eOk) {
        return false;
    }

    if ((es = pBlockTable->close()) != Acad::eOk) {
        return false;
    }

    if ((es = pSpaceRecord->appendAcDbEntity(objId, ent)) != Acad::eOk) {
        return false;
    }

    if ((es = pSpaceRecord->close()) != Acad::eOk) {
        return false;
    }

    ent->close();
	return true;
}


//-- by iknow... 2004.12.13 --//	refactoring...
bool postToDb_(AcDbEntity* ent)
//
//  Append specified entity to current space of current drawing.
//
{
    AcDbObjectId objId;
    return postToDb_(ent, objId);
    //return postToDbLock(ent, objId);
}
void Mk_Polyline(const AcGePoint3dArray &vertices, bool bClose)
{
//    acutPrintf(_T("\nTesting make of AcDbPolyline..."));

    //AcGePoint3dArray vertices;
    int ptCount = vertices.length();
	if(ptCount ==0 ) return;

    AcDbPolyline* pline = new AcDbPolyline(ptCount);    // optimized to know how many verts

    // append all the vertices (as 2D)
    Acad::ErrorStatus es;
    AcGePoint2d pt;
    for (int i=0;i<ptCount;i++) {
        pt.set(vertices[i].x, vertices[i].y);    // squash Z's in the current plane
        es = pline->addVertexAt(i, pt);
        if (es != Acad::eOk)
		{
			delete pline;
            return;
		}
    }

    // set elevation of pline from elevation of first point's Z (as does PLINE command)
    pline->setElevation(vertices[0].z);
    pline->setDatabaseDefaults();
	pline->setClosed(bClose);
	postToDb_(pline);
}


bool Mk_Text(const AcGePoint3d &pt, double height, double rotation, AcDbObjectId style, 
						AcDb::TextHorzMode hMode, AcDb::TextVertMode vMode, const CString &txt, AcDbObjectId &retTxtId)
{
	AcDbText *pText = new AcDbText(pt, txt, style, height, rotation);
	/*pText->setHorizontalMode(AcDb::kTextCenter);
	pText->setVerticalMode(AcDb::kTextVertMid);*/
	pText->setHorizontalMode(hMode);
	pText->setVerticalMode(vMode);
	pText->setAlignmentPoint(pt);

	// 2002-01-08, mania
	// HorizontalMode/VerticalMode를 사용하게 되면 position()은 0,0,0이 되버리고
	// AlignmentPoint()이 text의 rectangle의 적용점에 따른 삽입점으로 이용된다.
	// 이점에 주의해야 한다.
	
	/*pText->setPosition(pt);
	pText->setDatabaseDefaults();
	pText->setAlignmentPoint(pt);
	pText->setNormal(AcGeVector3d(0,0,1));
    text->setDatabaseDefaults();
    text->setPosition(prPos.value());
    text->setHeight(prHeight.value());
    text->setRotation(prRot.value());
    text->setTextString(prText.value());*/

	
	if(!postToDb_((AcDbEntity *) pText))
	{
		retTxtId = NULL; //pText->objectId();
		return false;
	}
	retTxtId = pText->objectId();
	return true;
}

bool Mk_TextEx(const AcGePoint3d &pt, double height, double rotation, AcDbObjectId style, 
						AcDb::TextHorzMode hMode, AcDb::TextVertMode vMode, const CString &txt)
{
	AcDbObjectId id;
	return Mk_Text(pt, height, rotation, style, hMode, vMode, txt, id);
}

bool Ly_GetLayerId(LPCTSTR lpctLayerName, AcDbObjectId &retLayerId)
{
	AcDbDatabase	*pDb;
	if(!GetDB(pDb))	return false;

	AcDbLayerTable *pLayerTbl;
    pDb->getSymbolTable(pLayerTbl, AcDb::kForRead);

    AcDbLayerTableIterator *pLayerIterator;
    pLayerTbl->newIterator(pLayerIterator);

    AcDbLayerTableRecord *pLayerTableRec;
    const TCHAR *pLayerName;	
    for (; !pLayerIterator->done(); pLayerIterator->step()) {
        pLayerIterator->getRecord(pLayerTableRec, AcDb::kForRead);
        pLayerTableRec->getName(pLayerName);
        pLayerTableRec->close();
		if(_tcscmp(pLayerName, lpctLayerName) == 0)	
		{
			delete pLayerIterator;
			pLayerTbl->close();	
			retLayerId = pLayerTableRec->objectId();
			return true;
		}
    }
    delete pLayerIterator;
    pLayerTbl->close();	
	return false;
}

bool Ly_SetCLayer(LPCTSTR lpctName)
{
	AcDbObjectId layerId;
	if(!Ly_GetLayerId(lpctName, layerId)) return false;
	if(acdbCurDwg()->setClayer(layerId) != Acad::eOk) return false;
	return true;
}

bool Ly_GetLayerName(const AcDbObjectId &layerId, CString &layerName)
{
	AcDbDatabase	*pDb;
	if(!GetDB(pDb))	return false;

	AcDbLayerTable *pLayerTbl;
    pDb->getSymbolTable(pLayerTbl, AcDb::kForRead);

    AcDbLayerTableIterator *pLayerIterator;
    pLayerTbl->newIterator(pLayerIterator);

    AcDbLayerTableRecord *pLayerTableRec;
    const TCHAR *pLayerName;	
    for (; !pLayerIterator->done(); pLayerIterator->step()) {
        pLayerIterator->getRecord(pLayerTableRec, AcDb::kForRead);
        pLayerTableRec->getName(pLayerName);
        pLayerTableRec->close();
		if(layerId == pLayerTableRec->objectId())
		{
			delete pLayerIterator;
			pLayerTbl->close();	
			layerName =  pLayerName;		// x64...
			return true;
		}
    }
    delete pLayerIterator;
    pLayerTbl->close();	
	return false;
}

bool Ly_GetCLayer(CString &layerName)
{
	AcDbObjectId layerId = NULL;
	layerId = acdbCurDwg()->clayer();
	if(layerId == NULL) return false;
	if(!Ly_GetLayerName(layerId, layerName)) return false;
	return true;
}

bool SetColorIndex(AcDbObjectId oid, int idxCol)
{
	AcDbEntity *pEnt;
	if(acdbOpenObject(pEnt, oid, AcDb::kForWrite) != Acad::eOk) return false;
	pEnt->setColorIndex(idxCol);
	pEnt->close();
	return true;
}

bool GetLastEntity(AcDbObjectId &objId)
{
	// Get outline object.
	ads_name last;
	if(acdbEntLast(last) != RTNORM)
	{
		acutPrintf(_T("\n[ERROR]Last entity gain error"));	
		return false;
	}
    if(acdbGetObjectId(objId, last) != Acad::eOk)
	{
		acutPrintf(_T("\n[ERROR]ename to objectId error"));	
		acedSSFree(last);
		return false;
	}
	acedSSFree(last); // entlast는 하나만 잡기 때문에 해도 되고 안해도 된다.

	return true;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

fnDsp::fnDsp()
{

}

fnDsp::~fnDsp()
{

}

void fnDsp::Run()
{
	Init();
	
    CAcModuleResourceOverride resOverride;
    Dlg_Main dlg(CWnd::FromHandle(adsw_acadMainWnd()));
	if(dlg.DoModal() != IDOK)
		return;
	

	// 2. 화면에 한점을 받는다.
//	ads_point baseCen = {0.0, 0.0, 0.0};
//	ads_getpoint(NULL, "\n삽입점 지정: ", baseCen);


	// 0. Set Layer
	Ly_SetCLayer(dlg.m4_sSymbolLayer);

	// 1. Draw Polyline
	CpDbList *pList = dlg.mc1_preview.GetObjList();
	if(!pList) return;
	POSITION pos = pList->GetHeadPosition();
	if(!pos) return;
	AcGePoint3dArray ptArr;
	CString sCurLayer;
	while(pos)
	{
		CpDbPoint *pDbPt = (CpDbPoint *) pList->GetNext(pos);
		CpGePoint2d gePt = pDbPt->GetOrigin();

		// Adjust Move
		//AcGePoint3d pt(gePt.x+baseCen[0], gePt.y+baseCen[1], 0);
		AcGePoint3d pt(gePt.x, gePt.y, 0);
		ptArr.append(pt);
	}

	// 처음 Layer이름을 담아둔다.
	Ly_GetCLayer(sCurLayer);
	Ly_SetCLayer(dlg.m4_sSymbolLayer);
	Mk_Polyline(ptArr, true);

	if(dlg.m_symcolor >= 1 && dlg.m_symcolor <= 255)
	{
		AcDbObjectId oid;
		if(!GetLastEntity(oid))
		{
			Ly_SetCLayer(sCurLayer);
			return;
		}
		if(!SetColorIndex(oid, _ttoi(dlg.m3_sSymbolColorName)))	
		{
			Ly_SetCLayer(sCurLayer);
			return;
		}
	}


	// 1.1 Explode Polyline
	if(dlg.m4_nObjectType == 1){
		ads_name last;
		AcDbObjectId oId;
		AcDbEntity *pEnt;
		if(ads_entlast(last) != RTNORM){
			Ly_SetCLayer(sCurLayer);
			return;
		}
		if(acdbGetObjectId(oId, last) != Acad::eOk){
			ads_ssfree(last);
			Ly_SetCLayer(sCurLayer);
			return;
		}
		if(acdbOpenObject(pEnt, oId, AcDb::kForWrite) != Acad::eOk){
			ads_ssfree(last);
			Ly_SetCLayer(sCurLayer);
			return;
		}
		AcDbVoidPtrArray voArr;
		if(pEnt->explode(voArr) != Acad::eOk){
			ads_ssfree(last);
			pEnt->close();
			Ly_SetCLayer(sCurLayer);
			return;
		}

		for(int i=0; i<voArr.length(); i++){
			postToDb_((AcDbEntity *) voArr.at(i));
		}
		pEnt->close();

		ads_ssfree(last);
	}


	// 2. 치수 및 좌표 그리기
	// 2.0 Set Layer
	Ly_SetCLayer(dlg.m4_sTextLayer);

	// 2-1 Set Style
	// 2-2 Point Number
	// 2-1 Position Coordination
	if(dlg.mc1_preview.GetDispCfg() & PreviewCtrl::DISP_POINTMARK ||
		dlg.mc1_preview.GetDispCfg() & PreviewCtrl::DISP_POINTNUMBER){
		pList = dlg.mc1_preview.GetObjList();
		if(!pList){
			Ly_SetCLayer(sCurLayer);
			return;
		}
		POSITION pos = pList->GetHeadPosition();
		if(!pos){
			Ly_SetCLayer(sCurLayer);
			return;
		}
		int i=0;
		while(pos){
			CpDbPoint *pDbPt = (CpDbPoint *) pList->GetNext(pos);
			CpGePoint2d gePt = pDbPt->GetOrigin();
			AcGePoint3d pt(gePt.x, gePt.y, 0);
			CString sTxt, sTemp;
			if(dlg.mc1_preview.GetDispCfg() & PreviewCtrl::DISP_POINTMARK){
				sTemp.Format(_T("p%d"), ++i);	
				sTxt += sTemp;
			}
			if(dlg.mc1_preview.GetDispCfg() & PreviewCtrl::DISP_POINTNUMBER){
				sTemp.Format(_T("(%.2f,%.2f)"), pt.x, pt.y);	
				sTxt += sTemp;
			}
			Mk_TextEx(pt, dlg.m2_nTextHeight, 0,
				AcDbObjectId::kNull, AcDb::kTextLeft,
				AcDb::kTextBase, sTxt);
		}
	}

	// 원래 Layer로 환원한다.
	Ly_SetCLayer(sCurLayer);
	Finish();
}

void fnDsp::Init()
{

}

void fnDsp::Finish()
{

}
