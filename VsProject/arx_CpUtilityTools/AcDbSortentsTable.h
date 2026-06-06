#ifndef ACDB_SORTTAB_H
#define ACDB_SORTTAB_H 1
//
// $Header: /sedona/develop/db/api/inc/sorttab.h 5     2/18/97 7:31p Olling $
//
// (C) Copyright 1993-1996 by Autodesk, Inc.
//
// The information contained herein is confidential, proprietary
// to Autodesk,  Inc.,  and considered a trade secret as defined
// in section 499C of the penal code of the State of California.
// Use of  this information  by  anyone  other  than  authorized
// employees of Autodesk, Inc.  is granted  only under a written
// non-disclosure agreement,  expressly  prescribing  the  scope
// and manner of such use.
//
// CREATED BY: Peter Janson, October, 1995
//
// DESCRIPTION:
//
// Sortents table API class
//

#include "dbmain.h"

class AcDbImpSortentsTable;

class AcDbSortType
{
public:
	enum{
		kMoveToBottom = 0,
		kMoveToTop = 1,
		kMoveBelow = 2,
		kMoveAbove = 3
	};
};

class AcDbSortentsTable : public AcDbObject
{

public:

    ACRX_DECLARE_MEMBERS(AcDbSortentsTable);

    				        AcDbSortentsTable();
    virtual 			    ~AcDbSortentsTable();

    Adesk::Boolean		    sortAs(AcDbObjectId, AcDbHandle&) const;
    Acad::ErrorStatus		_tremove(AcDbObjectId); 

    Acad::ErrorStatus		moveToBottom(AcDbObjectIdArray& ar);
    Acad::ErrorStatus		moveToTop(AcDbObjectIdArray& ar); 
    Acad::ErrorStatus		moveBelow(AcDbObjectIdArray& ar, AcDbObjectId target);
    Acad::ErrorStatus		moveAbove(AcDbObjectIdArray& ar, AcDbObjectId target);

    Acad::ErrorStatus		swapOrder(AcDbObjectId, AcDbObjectId);

    Acad::ErrorStatus		setBlockId(AcDbObjectId);
    AcDbObjectId		    blockId() const;

    // Overridden AcDbObject members
    //
    virtual Acad::ErrorStatus	applyPartialUndo(AcDbDwgFiler*, AcRxClass*);
    virtual Acad::ErrorStatus	dwgInFields(AcDbDwgFiler*);
    virtual Acad::ErrorStatus	dwgOutFields(AcDbDwgFiler*) const;
    virtual Acad::ErrorStatus	dxfInFields(AcDbDxfFiler*);
    virtual Acad::ErrorStatus	dxfOutFields(AcDbDxfFiler*) const;

private:

    AcDbImpSortentsTable*	mpImpObj;
};

#endif // ACDB_SORTTAB_H
