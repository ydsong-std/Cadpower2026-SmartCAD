#include "stdafx.h"
#include "cadmath.h"
//#include "adslib.h"
#include "geassign.h"

//0-360이내의 각도로 환산
void normalizeAngle(double& angle)
{
	do {
		if (angle >= 360) angle -= 360;
		else if (angle < 0) angle += 360;
	} while (angle < 0 || angle > 360);
}

//0-2*PI이내의 radian으로 환산
void normalizeRadian(double& radian)
{
	double PI2 = PI*2;
	TCHAR tmp[2][20];	// Unicode 2006.05
	_stprintf(tmp[0], _T("%.5lf"), PI2);	// Unicode 2006.05
	do {
		_stprintf(tmp[1], _T("%.5lf"), radian);	// Unicode 2006.05
		if (radian > PI2) radian -= PI2;
		else if (_tcsicmp(tmp[0], tmp[1])==0) radian = 0;	// Unicode 2006.05
		else if (radian < 0) radian += PI2;
	} while (radian < 0 || radian > PI2);
}

/**************************************************************
Input 
	LA : last angle 
	spt : start point (WCS)
	ept : end point (WCS)
Output
	cpt : center point (WCS)
***************************************************************/
void getArcCenter(double LA, AcGePoint3d spt, 
				  AcGePoint3d ept, 
				  AcGePoint3d& cpt)
{
	double ang1, ang2, ang, dang;
	ang1 = RTD(LA) + 90;
	normalizeAngle(ang1);
	ads_point us, ue, l2, l3;
	_wc2uc(asDblArray(spt), us, 0);
	_wc2uc(asDblArray(ept), ue, 0);
	ads_polar(us, DTR(ang1), 1000, l2);
	ang = ads_angle(us, ue);
	ang2 = 90 + 2*RTD(ang) - RTD(LA);
	normalizeAngle(ang2);
	ads_polar(ue, DTR(ang2), 1000, l3);

	dang = RTD(ang) - ang1;
	normalizeAngle(dang);
	if (dang == 0.0 || dang == 180.0) { //ex) LA(0) ang(90 | 270)
		AcGeVector3d vSpt, vEpt, vCpt;
		vSpt = asVec3d(asDblArray(spt));
		vEpt = asVec3d(asDblArray(ept));
		vCpt = (vSpt + vEpt) / 2;
		cpt.set(vCpt.x, vCpt.y, vCpt.z);
		//double length = (spt - ept).length();
		//ads_polar(asDblArray(spt), ang, length/2, asDblArray(cpt));
	} else {
		if (dang == 90.0) //ex) LA(0) ang(180)
			ads_polar(ue, DTR(ang2)-0.0001, 1000, l3);
		else if (dang == 270.0)
			ads_polar(ue, DTR(ang2)+0.0001, 1000, l3);
		ads_inters(us, l2, ue, l3, 0, asDblArray(cpt));
		_uc2wc(asDblArray(cpt), asDblArray(cpt), 0);
	}
}

// transform world point p into ucs point q
Adesk::Boolean _wc2uc(ads_point p, ads_point q, Adesk::Boolean vec)
{
    struct resbuf rbfrom, rbto;
    int status;

    rbfrom.restype = RTSHORT;
    rbto.restype = RTSHORT;
    rbfrom.resval.rint = 0;     // from world
    rbto.resval.rint = 1;       // to ucs
    status = ads_trans(p, &rbfrom, &rbto, vec, q);
    if (status != RTNORM)
        return FALSE;
    return TRUE;
}

Adesk::Boolean _wc2uc(AcGePoint3d p, AcGePoint3d& q, Adesk::Boolean vec)
{
    return _wc2uc(asDblArray(p), asDblArray(q), vec);
}


// Transform world point p into ecs point q defined by extrusion norm
Adesk::Boolean _wc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
{
    struct resbuf rbfrom, rbto;
    int status;

    rbfrom.restype = RTSHORT;
    rbfrom.resval.rint = 0;             // from world

    rbto.restype = RT3DPOINT;
    rbto.resval.rpoint[X] = norm[X];    // to ecs
    rbto.resval.rpoint[Y] = norm[Y];
    rbto.resval.rpoint[Z] = norm[Z];

    status = ads_trans(p, &rbfrom, &rbto, vec, q);
    if (status != RTNORM)
        return FALSE;
    return TRUE;
}

Adesk::Boolean _wc2ec(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec)
{
    return _wc2ec(asDblArray(p), asDblArray(q), asDblArray(norm), vec);
}


// Transform ucs point p into world point q
Adesk::Boolean _uc2wc(ads_point p, ads_point q, Adesk::Boolean vec)
{
    struct resbuf rbfrom, rbto;
    int status;

    rbfrom.restype = RTSHORT;
    rbto.restype = RTSHORT;
    rbfrom.resval.rint = 1;     // from ucs
    rbto.resval.rint = 0;       // to world
    status = ads_trans(p, &rbfrom, &rbto, vec, q);
    if (status != RTNORM)
        return FALSE;
    return TRUE;
}

Adesk::Boolean _uc2wc(AcGePoint3d p, AcGePoint3d& q, Adesk::Boolean vec)
{
    return _uc2wc(asDblArray(p), asDblArray(q), vec);
}


// Transform ucs point p into ecs point q defined by extrusion vec
Adesk::Boolean _uc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
{
    struct resbuf rbfrom, rbto;
    int status;

    rbfrom.restype = RTSHORT;
    rbfrom.resval.rint = 1;             // from ucs

    rbto.restype = RT3DPOINT;
    rbto.resval.rpoint[X] = norm[X];    // to ecs
    rbto.resval.rpoint[Y] = norm[Y];
    rbto.resval.rpoint[Z] = norm[Z];

    status = ads_trans(p, &rbfrom, &rbto, vec, q);
    if (status != RTNORM)
        return FALSE;
    return TRUE;
}

Adesk::Boolean _uc2ec(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec)
{
    return _uc2ec(asDblArray(p), asDblArray(q), asDblArray(norm), vec);
}


// Transform ecs point p defined by extrusion norm into world point q
Adesk::Boolean _ec2wc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
{
    struct resbuf rbfrom, rbto;
    int status;

    rbfrom.restype = RT3DPOINT;
    rbfrom.resval.rpoint[X] = norm[X];  // from ecs
    rbfrom.resval.rpoint[Y] = norm[Y];
    rbfrom.resval.rpoint[Z] = norm[Z];

    rbto.restype = RTSHORT;
    rbto.resval.rint = 0;               // to world

    status = ads_trans(p, &rbfrom, &rbto, vec, q);
    if (status != RTNORM)
        return FALSE;
    return TRUE;
}

Adesk::Boolean _ec2wc(AcGePoint3d p, AcGePoint3d& q, AcGeVector3d norm, Adesk::Boolean vec)
{
	return _ec2wc(asDblArray(p), asDblArray(q), asDblArray(norm), vec);
}

// Transform ecs point p defined by extrusion norm into ucs point q
Adesk::Boolean _ec2uc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
{
    struct resbuf rbfrom, rbto;
    int status;

    rbfrom.restype = RT3DPOINT;
    rbfrom.resval.rpoint[X] = norm[X];  // from ecs
    rbfrom.resval.rpoint[Y] = norm[Y];
    rbfrom.resval.rpoint[Z] = norm[Z];

    rbto.restype = RTSHORT;
    rbto.resval.rint = 1;               // to ucs

    status = ads_trans(p, &rbfrom, &rbto, vec, q);
    if (status != RTNORM)
        return FALSE;
    return TRUE;
}

Adesk::Boolean _ec2uc(AcGePoint3d p, AcGePoint3d q, AcGeVector3d norm, Adesk::Boolean vec)
{
	return _ec2uc(asDblArray(p), asDblArray(q), asDblArray(norm), vec);
}

void perpendicular(ads_point spt, ads_point ept, ads_point& rpt)
{
	ads_point tmppt;
	ads_real radian = ads_angle(spt, ept);
	radian += PI/2; //+90도
	ads_polar(rpt, radian, 1000, tmppt);
	ads_inters(spt, ept, rpt, tmppt, 0, rpt);
}