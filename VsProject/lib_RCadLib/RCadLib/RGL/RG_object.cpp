#include "stdafx.h"

bool rg_IsValidObject(AcDbObjectId objID)
{
	AcDbObject* pObj;
	if((pObj = rg_OpenObject(objID, false, false)) != NULL)
	{
		pObj->close();
		return true;
	}

	return false;
}

bool rg_IsValidObject(ads_name objName)
{
	AcDbObjectId objID;
	if (acdbGetObjectId(objID, objName)==Acad::eOk)
	{
		return rg_IsValidObject(objID);
	}

	return false;
}

bool rg_IsValidObject(CString sHandle)
{
	AcDbObjectId objId = rg_GetObjectId(sHandle);
	if(objId.isNull()) return false;

	return rg_IsValidObject(objId);
}

CString rg_GetObjHandleStr(const AcDbObject* dbObj)
{
	ASSERT(dbObj != NULL);

    AcDbHandle handle;
    dbObj->getAcDbHandle(handle);

	TCHAR tmpStr[256]={0};
    handle.getIntoAsciiBuffer(tmpStr);
    return tmpStr;	
}

CString rg_GetObjHandleStr(const AcDbObjectId& objId)
{
	if(objId.isNull()) return _T("");

	TCHAR tmpStr[256]={0};
	objId.handle().getIntoAsciiBuffer(tmpStr);
	return tmpStr;
}

AcDbObjectId rg_GetObjectId(ads_name entName)
{
	AcDbObjectId objId;
	if(acdbGetObjectId(objId, entName) != Acad::eOk)
		return NULL;

	return objId;
}

AcDbObjectId rg_GetObjectId(CString sHandle)
{
	if(sHandle.IsEmpty())
		return NULL;
	
	ads_name eName;
	if(acdbHandEnt(sHandle.GetBuffer(), eName) != RTNORM)
		return NULL;
	
	return rg_GetObjectId(eName);
}

bool rg_GetEntName(AcDbObjectId entID, ads_name& entName)
{
	if (acdbGetAdsName(entName, entID)==Acad::eOk)
		return true;
	return false;
}

CString rg_GetEntDxfName(int entType)
{
	CString sDxfName;
	switch(entType)
	{
		case PNT_TYPE : sDxfName= "LINE"; break;
		case LIN_TYPE : sDxfName= "LINE"; break;
		case ARC_TYPE : sDxfName= "POINT"; break;
		case CIR_TYPE : sDxfName= "CIRCLE"; break;
		case PLN_TYPE : sDxfName= "POLYLINE"; break;
		case PLW_TYPE : sDxfName= "LWPOLYLINE"; break;
		case SPL_TYPE : sDxfName= "SPLINE"; break;
		case TXT_TYPE : sDxfName= "TEXT"; break;
		case BLK_TYPE : sDxfName= "INSERT"; break;
		case HAT_TYPE : sDxfName= "HATCH"; break;
		case GRP_TYPE : sDxfName= "GROUP"; break;
	}

	return sDxfName;
}

CString rg_GetEntDxfName(AcDbObjectId entID)
{
	AcDbEntity* pEnt = rg_OpenEntity(entID, false, true);
	if (!pEnt)
		return _T("");

	AcRxObject* obj = (AcRxObject*)pEnt;
	AcRxClass* rxClass = obj->isA();
	if (rxClass == NULL){
		pEnt->close();
		return _T("");
	}

	CString dxfName = obj->isA()->dxfName();
	pEnt->close();

	return  dxfName;
}

int rg_EntType(CString sDxfName)
{
	if (sDxfName==_T("LINE"))
		return LIN_TYPE;
	else if (sDxfName==_T("ARC"))
		return ARC_TYPE;
	else if (sDxfName==_T("CIRCLE"))
		return CIR_TYPE;
	else if (sDxfName==_T("POLYLINE"))
		return PLN_TYPE;
	else if (sDxfName==_T("LWPOLYLINE"))
		return PLW_TYPE;
	else if (sDxfName==_T("SPLINE"))
		return SPL_TYPE;
	else if (sDxfName==_T("TEXT"))
		return TXT_TYPE;
	else if (sDxfName==_T("INSERT"))
		return BLK_TYPE;

	return ENT_TYPE;
}

int rg_EntType(AcDbObjectId entID)
{
	AcDbEntity* pEnt = rg_OpenEntity(entID, false, true);
	if (!pEnt)
		return -1;

	int type = rg_EntType(pEnt);
	pEnt->close();
	return type;
}

int rg_EntType(AcDbEntity* pEnt)
{
	AcRxObject* obj = (AcRxObject*)pEnt;
	AcRxClass* rxClass = obj->isA();
	if (rxClass == NULL)
		return -1;

	int entType = rg_EntType(obj->isA()->dxfName());
	return entType;
}

//----------------------------------------------------------------
// ObjectId에 해당하는 객체를 Open하여 AcDbObject로 리턴한다.
//----------------------------------------------------------------
AcDbObject* rg_OpenObject(AcDbObjectId entID, BOOL bWritable, BOOL openErased)
{
	AcDbObject*	pObj;
	AcDb::OpenMode openMode = (bWritable ? AcDb::kForWrite : AcDb::kForRead);

	if (acdbOpenObject(pObj, entID, openMode) != Acad::eOk)
		return NULL;
	return pObj;
}

//----------------------------------------------------------------
// ObjectId에 해당하는 객체를 Open하여 AcDbEntity로 리턴한다.
//----------------------------------------------------------------
AcDbEntity* rg_OpenEntity(AcDbObjectId entID, BOOL bWritable, BOOL openErased)
{
	return ((AcDbEntity*)rg_OpenObject(entID, bWritable, openErased));
}

//----------------------------------------------------------------
// pEnt의 layer, color, ltyle, ltscale 설정한다.
//----------------------------------------------------------------
void rg_SetEntity(AcDbEntity* pEnt, CString sLayer, int iColor, CString sLType, double dLTScale)
{
	AcDbDatabase* db = acdbCurDwg();
	if (!db) return;
	
	if(sLayer == _T(""))
		sLayer = rg_GetSymbolTableRecordName(db->clayer());
	if(iColor == -1)
		iColor = db->cecolor().colorIndex();
	if(sLType == _T(""))
		sLType = rg_GetSymbolTableRecordName(db->celtype());
	if(dLTScale == 0.0)
		dLTScale = db->celtscale();

	AcCmColor color;
    color.setColorIndex(iColor);

	pEnt->setColor(color);
	pEnt->setLayer(sLayer);
	pEnt->setLinetype(sLType);
	pEnt->setLinetypeScale(dLTScale);
}

//----------------------------------------------------------------
// pEnt의 layer, color, ltyle, ltscale을 db의 현재값으로 설정한다.
//----------------------------------------------------------------
void rg_SetEntity(AcDbEntity* pEnt, AcDbDatabase* db)
{
	if (!db || !pEnt) return;

    AcCmColor color;
    color.setColorIndex(db->cecolor().colorIndex());

	pEnt->setColor(color);
	pEnt->setLayer(rg_GetSymbolTableRecordName(db->clayer()));
	pEnt->setLinetype(rg_GetSymbolTableRecordName(db->celtype()));
	pEnt->setLinetypeScale(db->celtscale());
}
//----------------------------------------------------------------
// EntId의 layer, color, ltyle, ltscale을 db의 현재값으로 설정한다.
//----------------------------------------------------------------
void rg_SetEntity(AcDbObjectId EntId, AcDbDatabase* db)
{
	AcDbEntity* pEnt = rg_OpenEntity(EntId, true);
	rg_SetEntity(pEnt, db);
	pEnt->close();
}

//----------------------------------------------------------------
// entID에 해당하는 Entity를 삭제한다.
//----------------------------------------------------------------
bool rg_EntDelete(AcDbObjectId entID)
{
	AcDbEntity* pEntity = rg_OpenEntity(entID, true);
	if (pEntity){

		rg_LockEnable();

		pEntity->erase();
		pEntity->close();

		rg_LockDisable();
		
		return true;
	}
	return false;
}

//----------------------------------------------------------------
// ename에 해당하는 Entity를 삭제한다.
//----------------------------------------------------------------
bool rg_EntDelete(ads_name ename)
{
	AcDbObjectId entID;
	if (acdbGetObjectId(entID, ename)==Acad::eOk)
		return rg_EntDelete(entID);
	return false;
}

//----------------------------------------------------------------
// entList에 해당하는 Entity들을 삭제한다.
//----------------------------------------------------------------
void rg_EntDelete(AcDbObjectIdArray& entList)
{
	long CNT = entList.length();
	for (long in=0; in<CNT; in++)
		rg_EntDelete(entList[in]);
}

//----------------------------------------------------------------
// EntID에 해당하는 Entity를 Explode하고 Explode된 EntityID 리스트(entitySet)를 가져온다.
//----------------------------------------------------------------
void rg_Explode(AcDbObjectId EntId, AcDbVoidPtrArray& entitySet)
{
	AcDbObject* obj = rg_OpenObject(EntId, true, true);
	if (obj)
	{
		rg_LockEnable();

		AcDbEntity* pEnt = AcDbEntity::cast(obj);
		pEnt->explode(entitySet);
		obj->close();

		rg_LockDisable();
	}
}

void rg_SetEntColor(AcDbObjectId EntId, int iColor)
{
	AcDbObject* obj = rg_OpenObject(EntId, true, true);
	if (obj)
	{
		rg_LockEnable();

		AcDbEntity* pEnt = AcDbEntity::cast(obj);
		if(pEnt)
		{
			pEnt->setColorIndex(iColor);
		}

		obj->close();
	
		rg_LockDisable();
	}
}

int  rg_GetEntColor(AcDbObjectId EntId)
{
	int iColor = AcCmEntityColor::kACIbyLayer;

	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	if (obj)
	{
		rg_LockEnable();

		AcDbEntity* pEnt = AcDbEntity::cast(obj);
		if(pEnt)
		{
			iColor = pEnt->colorIndex();
		}

		obj->close();

		rg_LockDisable();
	}

	return iColor;
}

//----------------------------------------------------------------
// EntID에 해당하는 Entity의 레이어 이름을 가져온다.
//----------------------------------------------------------------
CString rg_GetEntLayer(AcDbObjectId EntId)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	AcDbEntity* pEnt = AcDbEntity::cast(obj);

	CString sLayer = rg_GetEntLayer(pEnt);
	
	obj->close();

	return sLayer;
}

//----------------------------------------------------------------
// pEnt에 해당하는 Entity의 레이어 이름을 가져온다.
//----------------------------------------------------------------
CString rg_GetEntLayer(AcDbEntity* pEnt)
{
	bool ret=true;
	
	CString strString;
	TCHAR* lpszNewString = pEnt->layer();
	strString.Format(_T("%s"), lpszNewString);
	acutDelString(lpszNewString);

	return strString;
}

//----------------------------------------------------------------
// entID에 해당하는 Entity를 highlight/unhighlight한다.
//----------------------------------------------------------------
void rg_EntHighlight(AcDbObjectId entID, BOOL bHigh)
{
	ads_name ename;
	if (acdbGetAdsName(ename, entID)==Acad::eOk)
		return;

	rg_LockEnable();

	int mode = (bHigh ? 3 : 4);
	ads_redraw(ename, mode);

	rg_LockDisable();
}

//----------------------------------------------------------------
// entList에 해당하는 Entity들을 highlight/unhighlight한다.
//----------------------------------------------------------------
void rg_EntHighlight(AcDbObjectIdArray& entList, BOOL bHigh)
{
	long CNT = entList.length();
	for (long in=0; in<CNT; in++)
		rg_EntHighlight(entList[in], bHigh);
}

//----------------------------------------------------------------
// 라인 pEnt의 첫 좌표와 두번째 좌표를 가져온다.
//----------------------------------------------------------------
bool rg_GetLine(AcDbLine* pEnt, AcGePoint3d& ps, AcGePoint3d& pe)
{
	if (!pEnt) return false;

	ps = pEnt->startPoint();
	pe = pEnt->endPoint();

	return true;
}
//----------------------------------------------------------------
// 라인 EntId의 첫 좌표와 두번째 좌표를 가져온다.
//----------------------------------------------------------------
bool rg_GetLine(AcDbObjectId EntId, AcGePoint3d& ps, AcGePoint3d& pe)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	if (obj->isKindOf(AcDbLine::desc())){
		AcDbLine* pEnt = AcDbLine::cast(obj);
		rg_GetLine(pEnt, ps, pe);
	}
	else ret=false;
	obj->close();

	return ret;
}
//----------------------------------------------------------------
// 라인 pEnt의 첫 좌표와 두번째 좌표를 설정한다.
//----------------------------------------------------------------
bool rg_SetLine(AcDbLine* pEnt, AcGePoint3d& ps, AcGePoint3d& pe)
{
	if (!pEnt) return false;

	pEnt->setStartPoint(ps);
	pEnt->setEndPoint(pe);

	return true;
}

//----------------------------------------------------------------
// 라인 EntId의 첫 좌표와 두번째 좌표를 설정한다.
//----------------------------------------------------------------
bool rg_SetLine(AcDbObjectId EntId, AcGePoint3d& ps, AcGePoint3d& pe)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, true);
	if (obj->isKindOf(AcDbLine::desc())){
		AcDbLine* pEnt = AcDbLine::cast(obj);
		rg_SetLine(pEnt, ps, pe);
	}
	else ret=false;
	obj->close();

	return ret;
}

//----------------------------------------------------------------
// 폴리라인 pEnt의 좌표들과 Bulge값들을 가져온다.
//----------------------------------------------------------------
bool rg_GetPline(AcDbPolyline* pEnt, AcGePoint3dArray& apt, RgDoubleArray* apBulge)
{
	if (!pEnt) return false;

	AcGePoint3d ps;
	double bulge;
	int icnt = pEnt->numVerts();
	for (int in=0; in<icnt; in++)
	{
		pEnt->getPointAt(in, ps); 
		apt.append(ps);

		if (apBulge){
			pEnt->getBulgeAt(in, bulge);
			apBulge->Append(bulge);
		}
	}

	if (pEnt->isClosed() && apt[0]!=apt[apt.length()-1])
		apt.append(apt[0]);

	return true;
}

//----------------------------------------------------------------
// 폴리라인 EntID의 좌표들과 Bulge값들을 가져온다.
//----------------------------------------------------------------
bool rg_GetPline(AcDbObjectId EntId, AcGePoint3dArray& apt, RgDoubleArray* apBulge)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	if(!obj) return false;

	if (obj->isKindOf(AcDbPolyline::desc())){
		AcDbPolyline* pEnt = AcDbPolyline::cast(obj);
		rg_GetPline(pEnt, apt, apBulge);
	}
	else ret=false;
	obj->close();

	return ret;
}

//----------------------------------------------------------------
// 블록 pEnt의 기준점과 블록 이름을 가져온다.
//----------------------------------------------------------------
bool rg_GetBlock(AcDbBlockReference* pEnt, AcGePoint3d& pt, CString& sName)
{
	if (!pEnt) return false;

	pt = pEnt->position();

	AcDbObjectId objID = pEnt->blockTableRecord();
	sName = rg_GetSymbolTableRecordName(objID);

	return true;
}

//----------------------------------------------------------------
// 블록 EntId의 기준점과 블록 이름을 가져온다.
//----------------------------------------------------------------
bool rg_GetBlock(AcDbBlockReference* pEnt, AcGePoint3d& pt, double& rotation)
{
	if (!pEnt) return false;

	pt = pEnt->position();
	rotation = pEnt->rotation();

	return true;
}

//----------------------------------------------------------------
// 블록 EntId의 기준점과 블록 이름을 가져온다.
//----------------------------------------------------------------
bool rg_GetBlock(AcDbObjectId EntId, AcGePoint3d& pt, CString& sName)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	if (obj->isKindOf(AcDbBlockReference::desc())){
		AcDbBlockReference* pEnt = AcDbBlockReference::cast(obj);
		rg_GetBlock(pEnt, pt, sName);
	}
	else ret=false;
	obj->close();

	return ret;
}

//----------------------------------------------------------------
// 블록 EntId의 기준점과 블록 이름을 가져온다.
//----------------------------------------------------------------
bool rg_GetBlock(AcDbObjectId EntId, AcGePoint3d& pt, double& rotation)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	if (obj->isKindOf(AcDbBlockReference::desc())){
		AcDbBlockReference* pEnt = AcDbBlockReference::cast(obj);
		rg_GetBlock(pEnt, pt, rotation);
	}
	else ret=false;
	obj->close();

	return ret;
}

//----------------------------------------------------------------
// 블록 EntId의 블록 이름, 색상을 가져온다.
//----------------------------------------------------------------
bool rg_GetBlock(AcDbObjectId EntId, CString& sName, int& iColor)
{
	bool ret=true;
	AcDbObject* obj = rg_OpenObject(EntId, false, true);
	if (obj->isKindOf(AcDbBlockReference::desc())){
		AcDbBlockReference* pEnt = AcDbBlockReference::cast(obj);

		AcGePoint3d pt;
		rg_GetBlock(pEnt, pt, sName);
		iColor = pEnt->colorIndex();
	}
	else ret=false;
	obj->close();

	return ret;
}

