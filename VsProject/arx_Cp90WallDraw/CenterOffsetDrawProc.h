//----------------------------------------------------------------
//
//  CenterOffsetDrawProc.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.9.21
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_CENTEROFFSETDRAWPROC_H_INCLUDED_
#define __CP8_CENTEROFFSETDRAWPROC_H_INCLUDED_

void 
CenterOffsetDrawProc(void);

Adesk::Boolean
IsObjectExist(const CObList* pPickList, const AcDbEntity* pEnt, const AcDbObjectId objId);

extern void
JustifySetting(const kWallData dat, const JustifyStatus justifyType, Adesk::Int16& justify);

extern void
LineWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2,
			   const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off);

extern void
ArcWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
			  const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off);

extern void
LineWallRubberDraw(const kWallData dat, const WallOffsetPt off, const CObList* pPickList,
				   const Adesk::Boolean bCreate,
				   const Adesk::Boolean bCap,
				   const AutoBreakType nAutoBreak);

extern void
ArcWallRubberDraw(const kWallData dat, const WallOffsetPt off, const CObList* pPickList,
				  const Adesk::Boolean bCreate,
				  const Adesk::Boolean bCap,
				  const AutoBreakType nAutoBreak);

#endif // __CP8_CENTEROFFSETDRAWPROC_H_INCLUDED_