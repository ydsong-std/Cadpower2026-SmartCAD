// LeaderJigSpline.h: interface for the LeaderJigSpline class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEADERJIGSPLINE_H__31D1C806_F7F0_408A_A3ED_13799801A6AC__INCLUDED_)
#define AFX_LEADERJIGSPLINE_H__31D1C806_F7F0_408A_A3ED_13799801A6AC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LeaderJig.h"

class LeaderJigSpline : public LeaderJig  
{
public:
	LeaderJigSpline();
	virtual ~LeaderJigSpline();

    virtual AcDbObjectId	doIt();
    virtual DragStatus		sampler();
    virtual Adesk::Boolean	update();
};

#endif // !defined(AFX_LEADERJIGSPLINE_H__31D1C806_F7F0_408A_A3ED_13799801A6AC__INCLUDED_)
