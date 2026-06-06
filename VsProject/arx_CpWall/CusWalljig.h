#ifndef __CUSTOM_WALL_JIG_H
#define __CUSTOM_WALL_JIG_H

#include <adslib.h>
#include <dbjig.h>
#include <dbelipse.h>
#include <aced.h>
#include <geassign.h>
#include <dbents.h>

#include "cusWall.h"

// THE FOLLOWING CODE APPEARS IN THE SDK DOCUMENT.

class CCusWallJig : public AcEdJig
//
// This class allows the user to create an ellipse by
// picking it's center point and then dragging to select the
// desired major axis and minor axis lengths.  During the
// drag operations, the user will be able to visually see
// what the ellipse looks like at any time.
//
{
public:
	void setUserPos(double userpos);
	void setAlignment(int align);
    CCusWallJig(CCusWall *pWall, const AcGePoint3d&, const AcGeVector3d&);
    void doIt();
    virtual DragStatus sampler();
    virtual Adesk::Boolean update();
    virtual AcDbEntity* entity() const;

private:
	CCusWall *mWall;
	AcGeVector3d mNormal;
	double mLastAng;
	int mAlignment;
	double mUserPos;
	BOOL mIsArc;
    AcGePoint3d msPt, mePt, mtempPt;
};

extern double g_LastAngle;

#endif