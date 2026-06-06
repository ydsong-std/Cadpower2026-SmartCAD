#ifndef __RG_GROUP_H__
#define __RG_GROUP_H__

 AcDbObjectId		rg_makeGroup(AcDbObjectIdArray& EntIdArr, LPCTSTR lpsGrpName, CString& sName);
 AcDbObjectId		rg_makeGroup(AcDbObjectIdArray& EntIdArr, LPCTSTR lpsGrpName=NULL);
 CString			rg_getGroupName(AcDbObjectId GroupId);
 void				rg_getGroupEntList(AcDbObjectId GroupId, AcDbObjectIdArray& EntIdArr);
 void				rg_GroupEntDelete(AcDbObjectId GroupId);
 void				rg_GroupEntAppend(AcDbObjectId GroupId, AcDbObjectIdArray& EntIdArr);

#endif
