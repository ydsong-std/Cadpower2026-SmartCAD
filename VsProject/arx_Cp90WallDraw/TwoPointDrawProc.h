//----------------------------------------------------------------
//
//  TwoPointDrawProc.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.10.7
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_TWOPOINTDRAWPROC_H_INCLUDED_
#define __CP8_TWOPOINTDRAWPROC_H_INCLUDED_

void 
TwoPointDrawProc(void);

void
GetWallEntityPoint(const AcGePoint3d bpt, AcGePoint3d& spt, AcGePoint3d& ept);

extern void
JustifySetting(const kWallData dat, const JustifyStatus justifyType, Adesk::Int16& justify);

extern void
JustifyProc(const kWallData dat, JustifyStatus& justifyType, Adesk::Int16& justify);

extern void
TwoRubberWallDraw(const kWallData dat, const CObList* pPickList, 
				  const Adesk::Boolean bCreate,
				  const Adesk::Boolean bCap,
				  const Adesk::Boolean bClose,
				  const AutoBreakType nAutoBreak);

extern void
MoreRubberWallDraw(const kWallData dat, const CObList* pPickList, 
				   const Adesk::Boolean bCreate,
				   const Adesk::Boolean bCap,
				   const Adesk::Boolean bClose,
				   const AutoBreakType nAutoBreak);

extern AutoBreakStatus
IsWallPicked(const AcGePoint3d pt);

extern Adesk::Boolean
IsWallExist(const CObList* pPickList);

#endif // __CP8_TWOPOINTDRAWPROC_H_INCLUDED_