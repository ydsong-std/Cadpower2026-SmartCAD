#ifndef __RG_SELECT_H__
#define __RG_SELECT_H__

//----------------------------------------------------------------
// ssname을 AcDbObjectIdArray로 변환하여 가져온다.
//----------------------------------------------------------------
BOOL rg_ss2ObjectArray(ads_name ssname, AcDbObjectIdArray& objIdArr);
//----------------------------------------------------------------
// p1, p2 영역에 selMode로 entModeArr의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr,AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, RgIntArray& entModeArr, RgStringArray& layArr);
//----------------------------------------------------------------
// p1, p2 영역에 selMode로 blkNameArr의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, RgStringArray& blkNameArr, RgStringArray& layArr);
//----------------------------------------------------------------
// p1, p2 영역에 selMode로 entMode의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, const int entMode, CString sLayName=_T(""));
//----------------------------------------------------------------
// p1, p2 영역에 selMode로 sBlkName의 Entity들를 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d& p1, AcGePoint3d& p2, TCHAR selMode, CString sBlkName, CString sLayName=_T(""));
//----------------------------------------------------------------
// entModeArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, RgIntArray& entModeArr, RgStringArray& layArr);
//----------------------------------------------------------------
// blkNameArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, RgStringArray& blkNameArr, RgStringArray& layArr);
//----------------------------------------------------------------
// entMode의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, const int entMode, CString sLayName=_T(""));
//----------------------------------------------------------------
// sBlkName의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, CString sBlkName, CString sLayName=_T(""));
//----------------------------------------------------------------
// 한점 pt에서 entMode의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, const int entMode, CString sLayName=_T(""), double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 sBlkName의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, CString sBlkName, CString sLayName=_T(""), double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 entModeArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, RgIntArray& entModeArr, RgStringArray& layArr, double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 blkNameArr의 Entity들을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
BOOL rg_getEntList(AcDbObjectIdArray& idArr, AcGePoint3d pt, RgStringArray& blkNameArr, RgStringArray& layArr, double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 entMode의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, const int entMode, CString sLayName=_T(""), double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 sBlkName의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, CString sBlkName, CString sLayName=_T(""), double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 entModeArr의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, RgIntArray& entModeArr, RgStringArray& layArr, double gapDist=-1);
//----------------------------------------------------------------
// 한점 pt에서 blkNameArr의 Entity을 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(AcGePoint3d pt, RgStringArray& blkNameArr, RgStringArray& layArr, double gapDist=-1);
//----------------------------------------------------------------
// acedEntSel()을 사용하여 Entity를 사용자 선택으로 가져온다.
//----------------------------------------------------------------
AcDbObjectId rg_getEntity(CString sMessage, const int entMode, CString sLayName);

//----------------------------------------------------------------
// entArr에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, RgIntArray& entArr, RgStringArray& layArr);
//----------------------------------------------------------------
// blkNameArr에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, RgStringArray& blkNameArr, RgStringArray& layArr);
//----------------------------------------------------------------
// entMode에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, const int entMode, CString sLayName=_T(""));
//----------------------------------------------------------------
// sBlkName에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getAllEntity(AcDbObjectIdArray& objIdArr, CString sBlkName, CString sLayName=_T(""));
//----------------------------------------------------------------
// 현재 Selection Set에서 entArr에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getCSSEntity(AcDbObjectIdArray& idArr, RgIntArray& entArr, RgStringArray& layArr);
//----------------------------------------------------------------
// 현재 Selection Set에서 entMode에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getCSSEntity(AcDbObjectIdArray& idArr, const int entMode, CString sLayName=_T(""));
//----------------------------------------------------------------
// 현재 Selection Set에서 entMode에 해당하는 모든 Entity를 가져온다.
//----------------------------------------------------------------
BOOL rg_getCSSEntity(AcDbObjectIdArray& idArr, CString sBlkName, CString sLayName=_T(""));
#endif
