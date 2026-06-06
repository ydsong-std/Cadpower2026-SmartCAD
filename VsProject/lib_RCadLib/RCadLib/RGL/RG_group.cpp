#include "stdafx.h"
//#include "..\\RG_Header.h"
//#include "RG_dwgfiler.h"

/* System변수 : PICKSTYLE 를 false로 놓으면 개별로 선택할수 있다.*/

//--- Anonymous Group 만들기
//    sName : 만들어진 그룹이름

AcDbObjectId rg_makeGroup(AcDbObjectIdArray& EntIdArr, LPCTSTR lpsGrpName, CString& sName)
{
	AcDbGroup       *pGroup = new AcDbGroup;
	AcDbObjectId	groupObjectId;
	AcDbDictionary  *pGroupDict = NULL;

	sName = lpsGrpName;
	if (!lpsGrpName) //--- Anonymous
		sName = _T("*"); //  "$COSPEC$";

	acdbCurDwg()->getGroupDictionary(pGroupDict, AcDb::kForWrite);
	pGroupDict->setAt(sName, pGroup, groupObjectId);
	pGroupDict->close();

	for (int in=0; in<EntIdArr.length(); in++)
		pGroup->append(EntIdArr[in]);
	if (!lpsGrpName)
	{
		pGroup->setAnonymous();
		sName = pGroup->name();
	}

	groupObjectId = pGroup->objectId();
	pGroup->close();

	return groupObjectId;
}

//--- Named Group 만들기

AcDbObjectId rg_makeGroup(AcDbObjectIdArray& EntIdArr, LPCTSTR lpsGrpName)
{
	CString sName;
	return rg_makeGroup(EntIdArr, lpsGrpName, sName);
}

//--- Group에 걸려있는 엔터티의 리스트를 얻는다.

void rg_getGroupEntList(AcDbObjectId GroupId, AcDbObjectIdArray EntIdArr)
{
	AcDbObject* pObj = rg_OpenObject(GroupId, false, true);
	if (pObj->isKindOf(AcDbGroup::desc())){
		AcDbGroup* pGroup = AcDbGroup::cast(pObj);
		if (pGroup)
			pGroup->allEntityIds(EntIdArr);
		}
	pObj->close();
}

//--- Group의 이름을 얻는다.

CString	rg_getGroupName(AcDbObjectId GroupId)
{
	CString sName;

	AcDbObject* pObj = rg_OpenObject(GroupId, false, true);
	if (pObj->isKindOf(AcDbGroup::desc())){
		AcDbGroup* pGroup = AcDbGroup::cast(pObj);
		if (pGroup)
			sName = pGroup->name();
		}
	pObj->close();

	return sName;
}

//--- Group에 걸려 있는 엔터티를 삭제한다.

void rg_GroupEntDelete(AcDbObjectId GroupId)
{
	AcDbObject* pObj = rg_OpenObject(GroupId, true);
	if (pObj->isKindOf(AcDbGroup::desc())){
		AcDbGroup* pGroup = AcDbGroup::cast(pObj);
		if (pGroup){
			AcDbObjectIdArray ids;
			pGroup->allEntityIds(ids);

			pGroup->clear();
			for (int in=0; in<ids.length(); in++)
				rg_EntDelete(ids[in]);
			}
		}
	pObj->close();
}

//--- Group에 엔터티를 추가한다.

void rg_GroupEntAppend(AcDbObjectId GroupId, AcDbObjectIdArray& EntIdArr)
{
	AcDbObject* pObj = rg_OpenObject(GroupId, true);
	if (pObj->isKindOf(AcDbGroup::desc())){
		AcDbGroup* pGroup = AcDbGroup::cast(pObj);
		if (pGroup)
			pGroup->append(EntIdArr);
		}
	pObj->close();
}

