#ifndef __RG_ENTITY_H__
#define __RG_ENTITY_H__

bool			rg_IsValidObject(AcDbObjectId objID);
bool			rg_IsValidObject(ads_name objName);
bool			rg_IsValidObject(CString sHandle);
CString			rg_GetObjHandleStr(const AcDbObject* dbObj);
CString			rg_GetObjHandleStr(const AcDbObjectId& objId);	
AcDbObjectId	rg_GetObjectId(CString sHandle);
AcDbObjectId	rg_GetObjectId(ads_name entName);
bool			rg_GetEntName(AcDbObjectId entID, ads_name& entName);
CString			rg_GetEntDxfName(int entType);
CString			rg_GetEntDxfName(AcDbObjectId entID);
int				rg_EntType(CString sDxfName);
int				rg_EntType(AcDbEntity* pEnt);
int				rg_EntType(AcDbObjectId entID);

//----------------------------------------------------------------
// ObjectId에 해당하는 객체를 Open하여 AcDbObject로 리턴한다.
//----------------------------------------------------------------
AcDbObject*		rg_OpenObject(AcDbObjectId objID, BOOL bWritable, BOOL openErased=false);
//----------------------------------------------------------------
// ObjectId에 해당하는 객체를 Open하여 AcDbEntity로 리턴한다.
//----------------------------------------------------------------
AcDbEntity*		rg_OpenEntity(AcDbObjectId entID, BOOL bWritable, BOOL openErased=false);
//----------------------------------------------------------------
// pEnt의 layer, color, ltyle, ltscale을 설정한다.
//----------------------------------------------------------------
void			rg_SetEntity(AcDbEntity* pEnt, CString sLayer=_T(""), int iColor=-1, 
						 CString sLType=_T(""), double dLTScale=0.0);
//----------------------------------------------------------------
// pEnt의 layer, color, ltyle, ltscale을 db의 현재값으로 설정한다.
//----------------------------------------------------------------
void			rg_SetEntity(AcDbEntity* pEnt, AcDbDatabase* db);
//----------------------------------------------------------------
// EntId의 layer, color, ltyle, ltscale을 db의 현재값으로 설정한다.
//----------------------------------------------------------------
void			rg_SetEntity(AcDbObjectId EntId, AcDbDatabase* db);
//----------------------------------------------------------------
// entID에 해당하는 Entity를 삭제한다.
//----------------------------------------------------------------
bool			rg_EntDelete(AcDbObjectId entID);
//----------------------------------------------------------------
// ename에 해당하는 Entity를 삭제한다.
//----------------------------------------------------------------
bool			rg_EntDelete(ads_name ename);
//----------------------------------------------------------------
// entList에 해당하는 Entity들을 삭제한다.
//----------------------------------------------------------------
void			rg_EntDelete(AcDbObjectIdArray& entList);
//----------------------------------------------------------------
// EntID에 해당하는 Entity를 Explode하고 Explode된 EntityID 리스트(entitySet)를 가져온다.
//----------------------------------------------------------------
void			rg_Explode(AcDbObjectId EntId, AcDbVoidPtrArray& entitySet);
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void			rg_SetEntColor(AcDbObjectId EntId, int iColor);
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
int				rg_GetEntColor(AcDbObjectId EntId);
//----------------------------------------------------------------
// EntID에 해당하는 Entity의 레이어 이름을 가져온다.
//----------------------------------------------------------------
CString			rg_GetEntLayer(AcDbObjectId EntId);
//----------------------------------------------------------------
// EntID에 해당하는 Entity의 레이어 이름을 가져온다.
//----------------------------------------------------------------
CString			rg_GetEntLayer(AcDbEntity* pEnt);
//----------------------------------------------------------------
// entID에 해당하는 Entity를 highlight/unhighlight한다.
//----------------------------------------------------------------
void			rg_EntHighlight(AcDbObjectId entID, BOOL bHigh);
//----------------------------------------------------------------
// entList에 해당하는 Entity들을 highlight/unhighlight한다.
//----------------------------------------------------------------
void			rg_EntHighlight(AcDbObjectIdArray& entList, BOOL bHigh);
//----------------------------------------------------------------
// 라인 pEnt의 첫 좌표와 두번째 좌표를 가져온다.
//----------------------------------------------------------------
bool			rg_GetLine(AcDbLine* pEnt, AcGePoint3d& ps, AcGePoint3d& pe);
//----------------------------------------------------------------
// 라인 EntId의 첫 좌표와 두번째 좌표를 가져온다.
//----------------------------------------------------------------
bool			rg_GetLine(AcDbObjectId EntId, AcGePoint3d& ps, AcGePoint3d& pe);
//----------------------------------------------------------------
// 라인 pEnt의 첫 좌표와 두번째 좌표를 설정한다.
//----------------------------------------------------------------
bool			rg_SetLine(AcDbLine* pEnt, AcGePoint3d& ps, AcGePoint3d& pe);
//----------------------------------------------------------------
// 라인 EntId의 첫 좌표와 두번째 좌표를 설정한다.
//----------------------------------------------------------------
bool			rg_SetLine(AcDbObjectId EntId, AcGePoint3d& ps, AcGePoint3d& pe);
//----------------------------------------------------------------
// 폴리라인 Ent의 좌표들과 Bulge값들을 가져온다.
//----------------------------------------------------------------
bool			rg_GetPline(AcDbPolyline* pEnt, AcGePoint3dArray& apt, RgDoubleArray* apBulge = NULL);
//----------------------------------------------------------------
// 폴리라인 EntID의 좌표들과 Bulge값들을 가져온다.
//----------------------------------------------------------------
bool			rg_GetPline(AcDbObjectId EntId, AcGePoint3dArray& apt, RgDoubleArray* apBulge = NULL);
//----------------------------------------------------------------
// 블록 pEnt의 기준점과 블록 이름을 가져온다.
//----------------------------------------------------------------
bool			rg_GetBlock(AcDbBlockReference* pEnt, AcGePoint3d& pt, CString& sName);
//----------------------------------------------------------------
// 블록 pEnt의 기준점과 회전각도를 가져온다.
//----------------------------------------------------------------
bool			rg_GetBlock(AcDbBlockReference* pEnt, AcGePoint3d& pt, double& rotation);
//----------------------------------------------------------------
// 블록 EntId의 기준점과 블록 이름을 가져온다.
//----------------------------------------------------------------
bool			rg_GetBlock(AcDbObjectId EntId, AcGePoint3d& pt, CString& sName);
//----------------------------------------------------------------
// 블록 EntId의 기준점과 회전각도를 가져온다.
//----------------------------------------------------------------
bool			rg_GetBlock(AcDbObjectId EntId, AcGePoint3d& pt, double& rotation);
//----------------------------------------------------------------
// 블록 EntId의 블록 이름, 색상을 가져온다.
//----------------------------------------------------------------
bool			rg_GetBlock(AcDbObjectId EntId, CString& sName, int& iColor);

#endif
