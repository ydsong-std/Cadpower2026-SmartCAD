//----------------------------------------------------------------
//
//  ColumnWallDrawProc.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.8
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_COLUMNWALLDRAWPROC_H_INCLUDED_
#define __CP8_COLUMNWALLDRAWPROC_H_INCLUDED_

void 
ColumnWallDrawProc(void);

Adesk::Boolean
IsPerColumnWall(const AcGePoint3d pt1, const AcGePoint3d pt2);

void
ColumnWallIntPoint(const AcGePoint3d pt1, const AcGePoint3d pt2, 
				   const kWallData dat, AcGePoint3dArray& ptArr);

void
SortPointArray(const AcGePoint3d bpt, AcGePoint3dArray& ptArr);

void
GetBreakColumnInfo(const AcGePoint3d pt1, const AcGePoint3d pt2, BreakColumnInfo& info);

void
FinishIntCalc(const BreakColumnInfo info, const kWallData dat, const WallOffsetPt off,
			  AcGePoint3d& pt1, AcGePoint3d& pt2, const Adesk::Boolean flag = Adesk::kFalse);

void
WallDrawRoutine(const kWallData dat, const WallOffsetPt off,
				AcDbObjectId& ExtFinId, AcDbObjectId& ExtWalUpId, AcDbObjectId& ExtWalDnId,
				AcDbObjectId& IntWalUpId, AcDbObjectId& IntWalDnId, AcDbObjectId& IntFinId);

extern void
JustifySetting(const kWallData dat, const JustifyStatus justifyType, Adesk::Int16& justify);

extern void
JustifyProc(const kWallData dat, JustifyStatus& justifyType, Adesk::Int16& justify);

extern void
LineWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2,
			   const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off);

extern AutoBreakStatus
IsWallPicked(const AcGePoint3d pt);

extern Adesk::Boolean
IsSameLayer(const AcDbObjectId objId1, const AcDbObjectId objId2);

#endif // __CP8_COLUMNWALLDRAWPROC_H_INCLUDED_