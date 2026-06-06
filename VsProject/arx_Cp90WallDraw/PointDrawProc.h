//----------------------------------------------------------------
//
//  PointDrawProc.h
// 
//  Author		: Lim seok woo
//  Date		: 1998.9.21
//  Description : 
//
//----------------------------------------------------------------

#ifndef __CP8_POINTDRAWPROC_H_INCLUDED_
#define __CP8_POINTDRAWPROC_H_INCLUDED_

// Possible states
enum GrclearState { 
	ON = 1,
	OFF = 2 
};

void 
PointDrawProc(void);

void
RedrawWallRubberLine(GrclearState state);
void 
ProcessMsViewport(Adesk::Int16 cvp, AcDbBlockTable* pBlockTable, GrclearState state);
void
GrclearPspace(AcDbIntArray& vports, AcDbBlockTable* pBlockTable, GrclearState state);
void
GrclearMspace(AcDbBlockTable* pBlockTable, GrclearState state);

void
JustifySetting(const kWallData dat, const JustifyStatus justifyType, Adesk::Int16& justify);

void
JustifyProc(const kWallData dat, JustifyStatus& justifyType, Adesk::Int16& justify);

void
RubberWallDraw(const kWallData dat, const CObList* pPickList, 
			   const Adesk::Boolean bCreate = Adesk::kFalse, 
			   const Adesk::Boolean bCap = Adesk::kFalse,
			   const Adesk::Boolean bClose = Adesk::kFalse,
			   const AutoBreakType nAutoBreak = kNoAutoBreak);

void
OneRubberWallDraw(const kWallData dat, const CObList* pPickList, 
				  const Adesk::Boolean bCreate,
				  const Adesk::Boolean bCap,
				  const AutoBreakType nAutoBreak);

void
TwoRubberWallDraw(const kWallData dat, const CObList* pPickList, 
				  const Adesk::Boolean bCreate,
				  const Adesk::Boolean bCap,
				  const Adesk::Boolean bClose,
				  const AutoBreakType nAutoBreak);

void
MoreRubberWallDraw(const kWallData dat, const CObList* pPickList, 
				   const Adesk::Boolean bCreate,
				   const Adesk::Boolean bCap,
				   const Adesk::Boolean bClose,
				   const AutoBreakType nAutoBreak);

void
LineWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2,
			   const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off);

void
ArcWallOffset(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3,
			  const kWallData dat, const Adesk::Int16 justify, WallOffsetPt& off);

void
LineWallRubberDraw(const kWallData dat, const WallOffsetPt off, const CObList* pPickList,
				   const Adesk::Boolean bCreate,
				   const Adesk::Boolean bCap,
				   const AutoBreakType nAutoBreak);

void
LineWallOneCap(const kWallData dat, const WallOffsetPt off, 
			   const AcDbObjectId ExtFinId, const AcDbObjectId ExtWalId,
			   const AcDbObjectId IntWalId, const AcDbObjectId IntFinId);

void
LineWallOneCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbObjectId objId, 
					const AcGePoint3d tpt1, const AcGePoint3d tpt2,
					const CString FinLayer, const Adesk::Int16 FinColor,
					const Adesk::Boolean bToggle);

void
LineWallOneCapProc2(const kWallData dat, 
					const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					AcDbObjectId ExtFinId, AcDbObjectId IntFinId,
					const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
					const CString IntFinLayer, const Adesk::Int16 IntFinColor);

void
LineWallOneCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth,
					AcDbObjectId ExtWalId, AcDbObjectId IntWalId,
					const CString WalLayer, const Adesk::Int16 WalColor);

void
LineWallMoreCap(const Adesk::Boolean bFront, const kWallData dat, 
				const AcDbObjectId ExtFinId,
				const AcDbObjectId ExtWalUpId, const AcDbObjectId ExtWalDnId,
				const AcDbObjectId IntWalUpId, const AcDbObjectId IntWalDnId,
				const AcDbObjectId IntFinId);

void
LineWallMoreCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					 const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbLine* pLine, 
					 const AcGePoint3d tpt1, const AcGePoint3d tpt2,
					 const CString FinLayer, const Adesk::Int16 FinColor,
					 const Adesk::Boolean bToggle, const Adesk::Boolean bFront);

void
LineWallMoreCapProc2(const kWallData dat, 
					 const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					 const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					 AcDbLine* pLine1, AcDbLine* pLine2,
					 const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
					 const CString IntFinLayer, const Adesk::Int16 IntFinColor,
					 const Adesk::Boolean bFront);

void
LineWallMoreCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2,
					 const AcGePoint3d bpt3, const AcGePoint3d bpt4,
					 const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth, 
					 AcDbLine* pLine1, AcDbLine* pLine2,
					 const CString WalLayer, const Adesk::Int16 WalColor,
					 const Adesk::Boolean bFront);

void
ArcWallRubberDraw(const kWallData dat, const WallOffsetPt off, const CObList* pPickList,
				  const Adesk::Boolean bCreate,
				  const Adesk::Boolean bCap,
				  const AutoBreakType nAutoBreak);

void
ArcWallOneCap(const kWallData dat, const WallOffsetPt off, 
			  const AcDbObjectId ExtFinId, const AcDbObjectId ExtWalId,
			  const AcDbObjectId IntWalId, const AcDbObjectId IntFinId);

void
ArcWallOneCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
				   const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbObjectId objId, 
				   const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
				   const CString FinLayer, const Adesk::Int16 FinColor,
				   const Adesk::Boolean bToggle);

void
ArcWallOneCapProc2(const kWallData dat, 
				   const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3, 
				   const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6, 
				   AcDbObjectId ExtFinId, AcDbObjectId IntFinId,
				   const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
				   const CString IntFinLayer, const Adesk::Int16 IntFinColor);

void
ArcWallOneCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
				   const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
				   const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth,
				   AcDbObjectId ExtWalId, AcDbObjectId IntWalId,
				   const CString WalLayer, const Adesk::Int16 WalColor);

void
ArcWallMoreCap(const Adesk::Boolean bFront, const kWallData dat, const WallOffsetPt off,
			   const AcDbObjectId ExtFinId,
			   const AcDbObjectId ExtWalUpId, const AcDbObjectId ExtWalDnId,
			   const AcDbObjectId IntWalUpId, const AcDbObjectId IntWalDnId,
			   const AcDbObjectId IntFinId);

void
ArcWallMoreCapProc1(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
					const Adesk::Int16 finWidth, const Adesk::Int16 walWidth, AcDbObjectId objId, 
					const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
					const CString FinLayer, const Adesk::Int16 FinColor,
					const Adesk::Boolean bToggle, const Adesk::Boolean bFront);

void
ArcWallMoreCapProc2(const kWallData dat, 
					const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3, 
					const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6, 
					AcDbObjectId ExtFinId, AcDbObjectId IntFinId,
					const CString ExtFinLayer, const Adesk::Int16 ExtFinColor,
					const CString IntFinLayer, const Adesk::Int16 IntFinColor,
					const Adesk::Boolean bFront);

void
ArcWallMoreCapProc3(const AcGePoint3d bpt1, const AcGePoint3d bpt2, const AcGePoint3d bpt3,
				    const AcGePoint3d bpt4, const AcGePoint3d bpt5, const AcGePoint3d bpt6,
					const Adesk::Int16 ExtWidth, const Adesk::Int16 IntWidth,
					AcDbObjectId ExtWalId, AcDbObjectId IntWalId,
					const CString WalLayer, const Adesk::Int16 WalColor,
					const Adesk::Boolean bFront);

void
LineLineClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			  const WallPickNode* pNode1, const WallPickNode* pNode2,
			  const AcDbObjectId prevExtFinId,
			  const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			  const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			  const AcDbObjectId prevIntFinId,
			  const AcDbObjectId nextExtFinId,
			  const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			  const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			  const AcDbObjectId nextIntFinId);

void
LineArcClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			 const WallPickNode* pNode1, const WallPickNode* pNode2,
			 const AcDbObjectId prevExtFinId,
			 const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			 const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			 const AcDbObjectId prevIntFinId,
			 const AcDbObjectId nextExtFinId,
			 const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			 const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			 const AcDbObjectId nextIntFinId);

void
ArcLineClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			 const WallPickNode* pNode1, const WallPickNode* pNode2,
			 const AcDbObjectId prevExtFinId,
			 const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			 const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			 const AcDbObjectId prevIntFinId,
			 const AcDbObjectId nextExtFinId,
			 const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			 const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			 const AcDbObjectId nextIntFinId);

void
ArcArcClose(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
			const WallPickNode* pNode1, const WallPickNode* pNode2,
			const AcDbObjectId prevExtFinId,
			const AcDbObjectId prevExtWalUpId, const AcDbObjectId prevExtWalDnId,
			const AcDbObjectId prevIntWalUpId, const AcDbObjectId prevIntWalDnId,
			const AcDbObjectId prevIntFinId,
			const AcDbObjectId nextExtFinId,
			const AcDbObjectId nextExtWalUpId, const AcDbObjectId nextExtWalDnId,
			const AcDbObjectId nextIntWalUpId, const AcDbObjectId nextIntWalDnId,
			const AcDbObjectId nextIntFinId);

void
LineLineIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				  WallIntersPt& ipt);

void
LineArcIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				 WallIntersPt& ipt);

void
ArcLineIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				 WallIntersPt& ipt);

void
ArcArcIntersect(const kWallData dat, const WallOffsetPt off1, const WallOffsetPt off2,
				WallIntersPt& ipt, ArcArcInfo& info);

AutoBreakStatus
IsWallPicked(const AcGePoint3d pt);

void
GetBreakWallInfo(const AcGePoint3d pt1, const AcGePoint3d pt2, BreakWallInfo& info);

Adesk::Boolean
IsSameLayer(const AcDbObjectId objId1, const AcDbObjectId objId2);

Adesk::Boolean
IsWallExist(const CObList* pPickList);

#endif // __CP8_POINTDRAWPROC_H_INCLUDED_