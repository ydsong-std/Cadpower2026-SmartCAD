#include "stdafx.h"
#include "RG_select.h"


//----------------------------------------------------------------
// Entity Type의 DxfName을 가져온다.
//----------------------------------------------------------------
CString rg_getEntDxfName(int entType)
{
	CString sDxfName;
	switch(entType){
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

CString rg_getEntDxfName(AcDbObjectId entID)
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

//----------------------------------------------------------------
// Entity를 가져오기위한 Filter List를 만든다.
//----------------------------------------------------------------
void rg_makeFilter(RgRbList& rbList, RgIntArray& entArr)
{
	int CNT = entArr.Length();
	if (CNT==0 || CNT==1 && entArr[0]==ENT_TYPE)
		return;

	resbuf* tmpRb;
	tmpRb = acutNewRb(-4);
	acutNewString(_T("<or"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	CString sEntName=_T("");
	for (int in=0; in<entArr.Length(); in++){
		sEntName = rg_getEntDxfName(entArr[in]);
		if (!sEntName.IsEmpty()){
			TCHAR tempEntName[1024] = {0};
			_stprintf(tempEntName, _T("%s"), sEntName);
			tmpRb = acutNewRb(0);
			acutNewString(tempEntName, tmpRb->resval.rstring);
			rbList.addTail(tmpRb);
		}
	}

	tmpRb = acutNewRb(-4);
	acutNewString(_T("or>"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);
}

//----------------------------------------------------------------
// Entity를 가져오기위한 Filter List를 만든다.
//----------------------------------------------------------------
void rg_makeFilter(RgRbList& rbList, RgStringArray& blkNameArr)
{
	int CNT = blkNameArr.Length();
	if (CNT==0)
		return;

	resbuf* tmpRb;
	tmpRb = acutNewRb(-4);
	acutNewString(_T("<or"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	CString sBlkName=_T("");
	for (int in=0; in<blkNameArr.Length(); in++){
		sBlkName =blkNameArr[in];
		if (!sBlkName.IsEmpty()){
			tmpRb = acutNewRb(2);
			acutNewString(sBlkName.GetBuffer(), tmpRb->resval.rstring);
			rbList.addTail(tmpRb);
		}
	}

	tmpRb = acutNewRb(-4);
	acutNewString(_T("or>"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);
}

//----------------------------------------------------------------
// Entity를 가져오기위한 Filter List를 만든다.
//----------------------------------------------------------------
void rg_makeFilter(RgRbList& rbList, RgIntArray& entArr, RgStringArray& layArr)
{
	int CNT = layArr.Length();
	if (CNT==0){
		rg_makeFilter(rbList, entArr);
		return;
	}
	
	resbuf* tmpRb;

	tmpRb = acutNewRb(-4);
	acutNewString(_T("<and"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	rg_makeFilter(rbList, entArr);

	tmpRb = acutNewRb(-4);
	acutNewString(_T("<or"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	CString sLayName;
	for (int in=0; in<layArr.Length(); in++){
		sLayName = layArr[in];
		if (!sLayName.IsEmpty()){
			TCHAR tempLayName[1024] = {0};
			_stprintf(tempLayName, _T("%s"), sLayName);
			tmpRb = acutNewRb(8);
			acutNewString(tempLayName, tmpRb->resval.rstring);
			rbList.addTail(tmpRb);
		}
	}

	tmpRb = acutNewRb(-4);
	acutNewString(_T("or>"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	tmpRb = acutNewRb(-4);
	acutNewString(_T("and>"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);
}


//----------------------------------------------------------------
// Entity를 가져오기위한 Filter List를 만든다.
//----------------------------------------------------------------
void rg_makeFilter(RgRbList& rbList, RgStringArray& blkNameArr, RgStringArray& layArr)
{
	int CNT = layArr.Length();
	if (CNT==0){
		rg_makeFilter(rbList, blkNameArr);
		return;
	}

	resbuf* tmpRb;

	tmpRb = acutNewRb(-4);
	acutNewString(_T("<and"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	rg_makeFilter(rbList, blkNameArr);

	tmpRb = acutNewRb(-4);
	acutNewString(_T("<or"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	CString sLayName;
	for (int in=0; in<layArr.Length(); in++){
		sLayName = layArr[in];
		if (!sLayName.IsEmpty()){
			TCHAR tempLayName[1024] = {0};
			_stprintf(tempLayName, _T("%s"), sLayName);
			tmpRb = acutNewRb(8);
			acutNewString(tempLayName, tmpRb->resval.rstring);
			rbList.addTail(tmpRb);
		}
	}

	tmpRb = acutNewRb(-4);
	acutNewString(_T("or>"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);

	tmpRb = acutNewRb(-4);
	acutNewString(_T("and>"), tmpRb->resval.rstring);
	rbList.addTail(tmpRb);
}

BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, resbuf* filter, AcGePoint3dArray& apt)
{
	ads_point sp, ep;
	
	int result=RTERROR;
	switch(selMode){
		case _T('A'):    //--- All Select
			result = acedSSGet(_T("_A"), NULL, NULL, filter, pickset);
			break;
		case _T('C'):	 //--- Crossing Selection
			sp[0]=apt[0].x; sp[1]=apt[0].y; sp[2]=apt[0].z; ep[0]=apt[1].x, ep[1]=apt[1].y; ep[2]=apt[1].z;
			result = acedSSGet(_T("_C"), sp, ep, filter, pickset);
			break;
		case _T('W'):    //--- Window Selection
			sp[0]=apt[0].x; sp[1]=apt[0].y; sp[2]=apt[0].z; ep[0]=apt[1].x, ep[1]=apt[1].y; ep[2]=apt[1].z;
			result = acedSSGet(_T("_W"), sp, ep, filter, pickset);
			break;
		case _T('I'):    //--- Select in Selection Set
			result = acedSSGet(_T("_I"), NULL, NULL, filter, pickset);
			break;
		case _T('S'):    //--- User Select
			result = acedSSGet(_T("_"), NULL, NULL, filter, pickset);
			break;
		case _T('F'):    //--- Fence Selection
			{
				resbuf* ptList = RgRbList::ptArrayToResbuf(apt);
				if (ptList){
					result = acedSSGet(_T("_F"), ptList, NULL, filter, pickset);
					acutRelRb(ptList);
				}
			}
			break;
		default:
			return false;
	}

	if (result != RTNORM)
		return false;

	return true;
}

//----------------------------------------------------------------
// selMode, entArr, layeArr, apt를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, RgIntArray& entArr, RgStringArray& layArr, AcGePoint3dArray& apt)
{
    if (!pickset[0]==0L && pickset[1]==0L){
        acedSSFree(pickset);
        pickset[0] = pickset[1] = 0L;
	}

	RgRbList rbFilter;
	rg_makeFilter(rbFilter, entArr, layArr);
	resbuf* filter = rbFilter.data();

	return rg_getEntityList(pickset, selMode, filter, apt);
}

//----------------------------------------------------------------
// selMode, blkNameArr, layeArr, apt를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, RgStringArray& blkNameArr, RgStringArray& layArr, AcGePoint3dArray& apt)
{
	if (!pickset[0]==0L && pickset[1]==0L){
		acedSSFree(pickset);
		pickset[0] = pickset[1] = 0L;
	}

	RgRbList rbFilter;
	rg_makeFilter(rbFilter, blkNameArr, layArr);
	resbuf* filter = rbFilter.data();

	return rg_getEntityList(pickset, selMode, filter, apt);
}

//----------------------------------------------------------------
// selMode, entArr, layArr, p1, p2를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, RgIntArray& entArr, RgStringArray& layArr, AcGePoint3d p1, AcGePoint3d p2)
{
	AcGePoint3dArray apt;
	apt.append(p1);
	apt.append(p2);
	return rg_getEntityList(pickset, selMode, entArr, layArr, apt);
}

//----------------------------------------------------------------
// selMode, blkNameArr, layArr, p1, p2를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, RgStringArray& blkNameArr, RgStringArray& layArr, AcGePoint3d p1, AcGePoint3d p2)
{
	AcGePoint3dArray apt;
	apt.append(p1);
	apt.append(p2);
	return rg_getEntityList(pickset, selMode, blkNameArr, layArr, apt);
}

//----------------------------------------------------------------
// selMode, entMode, p1, p2를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, const int entMode, CString sLayName, AcGePoint3d p1, AcGePoint3d p2)
{
	RgIntArray entArr;
	entArr.Append(entMode);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntityList(pickset, selMode, entArr, layArr, p1, p2);
}

//----------------------------------------------------------------
// selMode, sBlkName, p1, p2를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, CString sBlkName, CString sLayName, AcGePoint3d p1, AcGePoint3d p2)
{
	RgStringArray blkNameArr;
	blkNameArr.Append(sBlkName);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntityList(pickset, selMode, blkNameArr, layArr, p1, p2);
}

//----------------------------------------------------------------
// selMode, entMode, apt를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, const int entMode, CString sLayName, AcGePoint3dArray& apt)
{
	RgIntArray entArr;
	entArr.Append(entMode);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntityList(pickset, selMode, entArr, layArr, apt);
}

//----------------------------------------------------------------
// selMode, sBlkName, apt를 활용한 Entity를 선택하여 pickset에 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntityList(ads_name pickset, TCHAR selMode, CString sBlkName, CString sLayName, AcGePoint3dArray& apt)
{
	RgStringArray blkNameArr;
	blkNameArr.Append(sBlkName);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntityList(pickset, selMode, blkNameArr, layArr, apt);
}

//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////

//----------------------------------------------------------------
// ssname을 AcDbObjectIdArray로 변환하여 가져온다.
//----------------------------------------------------------------
BOOL rg_ss2ObjectArray(ads_name ssname, AcDbObjectIdArray& objIdArr)
{
	objIdArr.removeAll();

	if (ssname[0]==0L && ssname[1]==0L)
		return FALSE;

	Adesk::Int32 sslen;
    if (acedSSLength(ssname, &sslen) != RTNORM)
        return FALSE;

    AcDbObjectId objId;
    ads_name ename;

	for (int in=0; in<sslen; in++){
		if (acedSSName(ssname, in, ename)==RTNORM && acdbGetObjectId(objId, ename)==Acad::eOk){
			objIdArr.append(objId);
		}
	}

	return TRUE;
}

//----------------------------------------------------------------
// p1, p2 영역에 selMode로 entModeArr의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr,AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, RgIntArray& entModeArr, RgStringArray& layArr)
{
	//AcDbObjectIdArray idArr;

	idArr.setLogicalLength(0);
	idArr.setGrowLength(50);

	ads_name eset;
	if (!rg_getEntityList(eset, selMode, entModeArr, layArr, p1, p2))
		return FALSE;

	rg_ss2ObjectArray(eset, idArr);
	acedSSFree(eset);

	return idArr.length()!=0;
}

//----------------------------------------------------------------
// p1, p2 영역에 selMode로 blkNameArr의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, RgStringArray& blkNameArr, RgStringArray& layArr)
{
	idArr.setLogicalLength(0);
	idArr.setGrowLength(50);

	ads_name eset;
	if (!rg_getEntityList(eset, selMode, blkNameArr, layArr, p1, p2))
		return FALSE;

	rg_ss2ObjectArray(eset, idArr);
	acedSSFree(eset);

	return idArr.length()!=0;
}

//----------------------------------------------------------------
// p1, p2 영역에 selMode로 entMode의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, const int entMode, CString sLayName)
{
	RgIntArray entModeArr;
	entModeArr.Append(entMode);
	
	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntList(idArr, p1,p2,selMode,entModeArr, layArr);
}

//----------------------------------------------------------------
// p1, p2 영역에 selMode로 sBlkName의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, CString sBlkName, CString sLayName)
{
	RgStringArray blkNameArr;
	blkNameArr.Append(sBlkName);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntList(idArr, p1,p2,selMode,blkNameArr, layArr);
}

//----------------------------------------------------------------
// entModeArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, RgIntArray& entModeArr, RgStringArray& layArr)
{
	AcGePoint3d p1,p2;
	return rg_getEntList(idArr, p1,p2,_T('S'),entModeArr, layArr);
}

//----------------------------------------------------------------
// blkNameArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, RgStringArray& blkNameArr, RgStringArray& layArr)
{
	AcGePoint3d p1,p2;
	return rg_getEntList(idArr, p1,p2,_T('S'),blkNameArr, layArr);
}

//----------------------------------------------------------------
// entMode의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, const int entMode, CString sLayName)
{
	RgIntArray entModeArr;
	entModeArr.Append(entMode);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntList(idArr, entModeArr, layArr);
}

//----------------------------------------------------------------
// sBlkName의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, CString sBlkName, CString sLayName)
{
	RgStringArray blkNameArr;
	blkNameArr.Append(sBlkName);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getEntList(idArr, blkNameArr, layArr);
}

//----------------------------------------------------------------
// 한점 pt에서 entMode의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, const int entMode, CString sLayName, double gapDist)
{
	if (gapDist==-1)
		gapDist = rg_GetViewSize()/rg_GetScreenHeight()*5;

	AcGePoint3d pmin, pmax;
	rg_rectPoint(pt, gapDist, pmin, pmax);

	return rg_getEntList(idArr, pmin, pmax, 'C', entMode, sLayName);
}

//----------------------------------------------------------------
// 한점 pt에서 sBlkName의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, CString sBlkName, CString sLayName, double gapDist)
{
	if (gapDist==-1)
		gapDist = rg_GetViewSize()/rg_GetScreenHeight()*5;

	AcGePoint3d pmin, pmax;
	rg_rectPoint(pt, gapDist, pmin, pmax);

	return rg_getEntList(idArr, pmin, pmax, 'C', sBlkName, sLayName);
}

//----------------------------------------------------------------
// 한점 pt에서 entModeArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, RgIntArray& entModeArr, RgStringArray& layArr, double gapDist)
{
	if (gapDist==-1)
		gapDist = rg_GetViewSize()/rg_GetScreenHeight()*5;

	AcGePoint3d pmin, pmax;
	rg_rectPoint(pt, gapDist, pmin, pmax);

	return rg_getEntList(idArr, pmin, pmax, 'C', entModeArr, layArr);
}

//----------------------------------------------------------------
// 한점 pt에서 entModeArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, RgStringArray& blkNameArr, RgStringArray& layArr, double gapDist)
{
	if (gapDist==-1)
		gapDist = rg_GetViewSize()/rg_GetScreenHeight()*5;

	AcGePoint3d pmin, pmax;
	rg_rectPoint(pt, gapDist, pmin, pmax);

	return rg_getEntList(idArr, pmin, pmax, 'C', blkNameArr, layArr);
}

//----------------------------------------------------------------
// 한점 pt에서 entMode의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, const int entMode, CString sLayName, double gapDist)
{
	AcDbObjectIdArray idArr;
	rg_getEntList(idArr, pt, entMode, sLayName, gapDist);
	if (idArr.length()==0)
		return NULL;

	AcDbObjectId objId;
	objId = idArr[0];

	return objId;
}

//----------------------------------------------------------------
// 한점 pt에서 sBlkName의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, CString sBlkName, CString sLayName, double gapDist)
{
	AcDbObjectIdArray idArr;
	rg_getEntList(idArr, pt, sBlkName, sLayName, gapDist);
	if (idArr.length()==0)
		return NULL;

	AcDbObjectId objId;
	objId = idArr[0];

	return objId;
}

//----------------------------------------------------------------
// 한점 pt에서 entModeArr의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, RgIntArray& entModeArr, RgStringArray& layArr, double gapDist)
{
	AcDbObjectIdArray idArr;
	rg_getEntList(idArr, pt, entModeArr, layArr, gapDist);

	if (idArr.length()==0)
		return NULL;

	AcDbObjectId objId;
	objId = idArr[0];

	return objId;
}

//----------------------------------------------------------------
// 한점 pt에서 entModeArr의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, RgStringArray& blkNameArr, RgStringArray& layArr, double gapDist)
{
	AcDbObjectIdArray idArr;
	rg_getEntList(idArr, pt, blkNameArr, layArr, gapDist);
	if (idArr.length()==0)
		return NULL;

	AcDbObjectId objId;
	objId = idArr[0];

	return objId;
}

AcDbObjectId rg_getEntity(CString sMessage, const int entMode, CString sLayName)
{
	ads_name en;
	ads_point pTo;
	AcDbObjectId eId;

	if(acedEntSel(sMessage.GetBuffer(), en, pTo)!=RTNORM) return eId;
	if(acdbGetObjectId(eId, en)!= Acad::eOk)  return eId;

	if(entMode != ENT_TYPE)
	{
		CString sDxfName = rg_getEntDxfName(entMode);
		CString sDxfEntName = rg_getEntDxfName(eId);
		if(sDxfName.CompareNoCase(sDxfEntName) != 0) return AcDbObjectId();
	}
	
	if(!sLayName.IsEmpty())
	{
		CString sLayerEnt = rg_GetEntLayer(eId);
		if(sLayName.CompareNoCase(sLayerEnt) != 0) return AcDbObjectId();
	}
	
	return eId;
}

//----------------------------------------------------------------
// entArr에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, RgIntArray& entArr, RgStringArray& layArr)
{
	AcGePoint3d ptmp;
	
	objIdArr.setGrowLength(0);
	objIdArr.setGrowLength(50);

	ads_name eset;
	if (!rg_getEntityList(eset, _T('A'), entArr, layArr, ptmp, ptmp))
		return FALSE;

	rg_ss2ObjectArray(eset, objIdArr);
	acedSSFree(eset);

	if(objIdArr.length()>0)
		return TRUE;

	return FALSE;
}

//----------------------------------------------------------------
// blkNameArr에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, RgStringArray& blkNameArr, RgStringArray& layArr)
{
	AcGePoint3d ptmp;
	
	objIdArr.removeAll();

	ads_name eset;
	if (!rg_getEntityList(eset, _T('A'), blkNameArr, layArr, ptmp, ptmp))
		return FALSE;

	rg_ss2ObjectArray(eset, objIdArr);
	acedSSFree(eset);

	if(objIdArr.length()>0)
		return TRUE;

	return FALSE;
}

//----------------------------------------------------------------
// entMode에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, const int entMode, CString sLayName)
{
	RgIntArray entArr;
	entArr.Append(entMode);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getAllEntity(objIdArr, entArr, layArr);
}

//----------------------------------------------------------------
// sBlkName에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, CString sBlkName, CString sLayName)
{
	RgStringArray blkNameArr;
	blkNameArr.Append(sBlkName);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getAllEntity(objIdArr, blkNameArr, layArr);
}

////----------------------------------------------------------------
//// entMode1, entMode2에 해당하는 모든 Entity를 가져온다.
////----------------------------------------------------------------
//AcDbObjectIdArray rg_getAllEntity(const int entMode1, const int entMode2, CString sLayName)
//{
//	RgIntArray entArr;
//	entArr.Append(entMode1);
//	entArr.Append(entMode2);
//
//	RgStringArray layArr;
//	if(!sLayName.IsEmpty())
//		layArr.Append(sLayName);
//
//	return rg_getAllEntity(entArr, layArr);
//}
//
////----------------------------------------------------------------
//// sBlkName1, sBlkName2에 해당하는 모든 Entity를 가져온다.
////----------------------------------------------------------------
//AcDbObjectIdArray rg_getAllEntity(CString sBlkName1, CString sBlkName2, CString sLayName)
//{
//	RgStringArray blkNameArr;
//	blkNameArr.Append(sBlkName1);
//	blkNameArr.Append(sBlkName2);
//
//	RgStringArray layArr;
//	if(!sLayName.IsEmpty())
//		layArr.Append(sLayName);
//
//	return rg_getAllEntity(blkNameArr, layArr);
//}

//----------------------------------------------------------------
// 현재 Selection Set에서 entArr에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getCSSEntity(AcDbObjectIdArray& idArr, RgIntArray& entArr, RgStringArray& layArr)
{
	AcGePoint3d ptmp;
	
	idArr.setLogicalLength(0);
	idArr.setGrowLength(50);

	ads_name eset;
	if (!rg_getEntityList(eset, _T('I'), entArr, layArr, ptmp, ptmp))
		return FALSE;

	rg_ss2ObjectArray(eset, idArr);
	acedSSFree(eset);

	return idArr.length()!=0;
}

//----------------------------------------------------------------
// 현재 Selection Set에서 entMode에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getCSSEntity(AcDbObjectIdArray& idArr, const int entMode, CString sLayName)
{
	RgIntArray entArr;
	entArr.Append(entMode);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getCSSEntity(idArr, entArr, layArr);
}

//----------------------------------------------------------------
// 현재 Selection Set에서 entMode1와 entMode2에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getCSSEntity(AcDbObjectIdArray& idArr, const int entMode1, const int entMode2, CString sLayName)
{
	RgIntArray entArr;
	entArr.Append(entMode1);
	entArr.Append(entMode2);

	RgStringArray layArr;
	if(!sLayName.IsEmpty())
		layArr.Append(sLayName);

	return rg_getCSSEntity(idArr, entArr, layArr);
}
