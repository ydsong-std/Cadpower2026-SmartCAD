
// UTIL.CPP 
//
// DESCRIPTION:
//
// This file contains utility routines needed for implementing 
// rx sample app - POLY.

#include "stdafx.h"

#include "assert.h"
#include "math.h"
#include "adslib.h"

#include "gepnt3d.h"
#include "gearc2d.h"
#include "gearc3d.h"

#include "dbspline.h"
#include "dbents.h"
#include "dbsymtb.h"
#include "acestext.h"
#include "geassign.h"

//#include "poly.h"

#include "maarx.h"

// Return integer part of number.  Truncates towards 0 

maarx::maarx()
{
}

maarx::~maarx()
{
}

double 
maarx::aint(double x)
{
    long l;

    // Note that this routine cannot handle the full floating point
    // number range.  This function should be in the machine-dependent
    // floating point library!

    l = long(x);
    if ((int) (-0.5) != 0 && l < 0)
        l++;
    x = l;
    return x;
}


// Range reduce angle to 0 <= angle < 2 * PI 

double 
maarx::rx_fixangle(double angle)
{
    return angle - (2 * 3.14159265358979323846) * aint((angle / (2 * 3.14159265358979323846)) -
                     (angle < 0.0));
}

void 
maarx::rx_fixindex(int& index, int maxIndex)
{
    if (index > maxIndex)
	index -= maxIndex;

    if (index < 0)
	index += maxIndex;
}

//
// The following six routines map points and vectors among
// combinations of world, user, and entity coordinate systems.
// 
// In all cases, the Boolean "vec" should be true if the conversion
// is supposed to treat the arguments as vectors, false if they
// are to be treated as points.
//



// transform world point p into ucs point q

Adesk::Boolean 
maarx::rx_wc2uc(ads_point p, ads_point q, Adesk::Boolean vec)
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
#ifdef DEBUG
    ads_printf(_T(/* NT */"world (%f, %f, %f) maps to ucs (%f, %f, %f)\n"),	
        p[X], p[Y], p[Z], q[X], q[Y], q[Z]);
#endif
    return TRUE;
}


// Transform world point p into ecs point q defined by extrusion norm

Adesk::Boolean 
maarx::rx_wc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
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
#ifdef DEBUG
    ads_printf(_T(/* NT */"world (%f, %f, %f) maps to ecs (%f, %f, %f)\n"),	
        p[X], p[Y], p[Z], q[X], q[Y], q[Z]);
#endif
    return TRUE;
}


// Transform ucs point p into world point q

Adesk::Boolean 
maarx::rx_uc2wc(ads_point p, ads_point q, Adesk::Boolean vec)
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
#ifdef DEBUG
    ads_printf(_T(/* NT */"ucs (%f, %f, %f) maps to world (%f, %f, %f)\n"),	
        p[X], p[Y], p[Z], q[X], q[Y], q[Z]);
#endif
    return TRUE;
}


// Transform ucs point p into ecs point q defined by extrusion vec

Adesk::Boolean 
maarx::rx_uc2ec(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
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
#ifdef DEBUG
    ads_printf(_T(/* NT */"ucs (%f, %f, %f) maps to ecs (%f, %f, %f)\n"),	
        p[X], p[Y], p[Z], q[X], q[Y], q[Z]);
#endif
    return TRUE;
}


// Transform ecs point p defined by extrusion norm into world point q

Adesk::Boolean 
maarx::rx_ec2wc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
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
#ifdef DEBUG
    ads_printf(_T(/* NT */"ecs (%f, %f, %f) maps to world (%f, %f, %f)\n"),	
        p[X], p[Y], p[Z], q[X], q[Y], q[Z]);
#endif
    return TRUE;
}


// Transform ecs point p defined by extrusion norm into ucs point q

Adesk::Boolean 
maarx::rx_ec2uc(ads_point p, ads_point q, ads_point norm, Adesk::Boolean vec)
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
#ifdef DEBUG
    ads_printf(_T(/* NT */"ecs (%f, %f, %f) maps to ucs (%f, %f, %f)\n"),	
        p[X], p[Y], p[Z], q[X], q[Y], q[Z]);
#endif
    return TRUE;
}


// Create a matrix reflecting current ucs

Adesk::Boolean 
maarx::rx_ucsmat(AcGeMatrix3d& mat)
{
    AcGeVector3d x, y, z;
    AcGePoint3d t;

    struct resbuf rb;
    int status;

    mat.setToIdentity();

// CT!  Translate the next string ONLY if AutoCAD system variables
//      are translated

    status = ads_getvar(_T("UCSORG"), &rb);	
    if (status != RTNORM)
        return FALSE;
    if(rb.restype != RT3DPOINT)
        ads_printf(_T("UCSORG not a point.\n"));	
    t[X] = rb.resval.rpoint[X];
    t[Y] = rb.resval.rpoint[Y];
    t[Z] = rb.resval.rpoint[Z];

// CT!  Translate the next string ONLY if AutoCAD system variables
//      are translated

    status = ads_getvar(_T("UCSXDIR"), &rb);	
    if (status != RTNORM)
        return FALSE;
    if(rb.restype != RT3DPOINT)
        ads_printf(_T("UCSXDIR not a point.\n"));	
    x[X] = rb.resval.rpoint[X];
    x[Y] = rb.resval.rpoint[Y];
    x[Z] = rb.resval.rpoint[Z];

// CT!  Translate the next string ONLY if AutoCAD system variables
//      are translated

    status = ads_getvar(_T("UCSYDIR"), &rb);	
    if (status != RTNORM)
        return FALSE;
    if(rb.restype != RT3DPOINT)
        ads_printf(_T("UCSYDIR not a point.\n"));	
    y[X] = rb.resval.rpoint[X];
    y[Y] = rb.resval.rpoint[Y];
    y[Z] = rb.resval.rpoint[Z];

    z = x.crossProduct(y);

    mat.setCoordSystem(t, x, y, z);

    return TRUE;
}


//*************************************************************************
// Database related utility routines 
//*************************************************************************
//

// - WARNING
// 항상 동적으로 만들어 져야만 AcDbDatabase에 추가 된다.
// 그냥 변수로 만들면 안된다.
// AcDbLine *pLine = new AcDbLine(asPnt3d(sp), asPnt3d(ep));
//
//
Acad::ErrorStatus 
maarx::postToDb(AcDbEntity* ent)
//
//  Append specified entity to current space of current drawing.
//
{
    AcDbObjectId objId;

    return postToDb(ent, objId);
}


Acad::ErrorStatus 
maarx::postToDb(AcDbEntity* ent, AcDbObjectId& objId)
{

    Acad::ErrorStatus      es;
    AcDbBlockTable*        pBlockTable;
    AcDbBlockTableRecord*  pSpaceRecord;

    if ((es = acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForWrite))
           != Acad::eOk) {
        return es;
    }

    if ((es = pBlockTable->getAt(ACDB_MODEL_SPACE, 
                                 pSpaceRecord,
                                 AcDb::kForWrite)) != Acad::eOk) {
		pBlockTable->close(); // iknow 수정.
        return es;
    }

    if ((es = pBlockTable->close()) != Acad::eOk) {
        return es;
    }

    if ((es = pSpaceRecord->appendAcDbEntity(objId, ent)) != Acad::eOk) {
		pSpaceRecord->close();
		pBlockTable->close(); // iknow 수정.
        return es;
    }

    if ((es = pSpaceRecord->close()) != Acad::eOk) {
        return es;
    }

    return ent->close();
}



Acad::ErrorStatus 
maarx::rx_scanPline(AcDb2dPolyline*        pline,
             AcGePoint3dArray&      points,
             AcGeDoubleArray&       bulges)
{
    Acad::ErrorStatus es = Acad::eOk;

    AcDb2dVertex*  vert   = NULL;
    AcDbObjectId   vId;

    AcDbObjectIterator *vIter;
    vIter = pline->vertexIterator();

    for (; !vIter->done(); vIter->step()) {
	vId = vIter->objectId();

	AOK(pline->openVertex(vert, vId, AcDb::kForWrite));

	points.append(vert->position());
	bulges.append(vert->bulge());
    }

    delete vIter;
    
    return es;
}


Acad::ErrorStatus 
maarx::rx_scanPline(AcDb3dPolyline* pline, AcGePoint3dArray& points)
{
    Acad::ErrorStatus es = Acad::eOk;

    AcDb3dPolylineVertex*  vert   = NULL;
    AcDbObjectId           vId;

    AcDbObjectIterator *vIter;
    vIter = pline->vertexIterator();

    for (; !vIter->done(); vIter->step()) {
	vId = vIter->objectId();

	AOK(pline->openVertex(vert, vId, AcDb::kForWrite));

	points.append(vert->position());
    }

    delete vIter;
    
    return es;
}


Acad::ErrorStatus 
maarx::rx_makeArc(const AcGePoint3d    pt1, 
           const AcGePoint3d    pt2, 
                 double         bulge,
           const AcGeVector3d   entNorm,
                 AcGeCircArc3d& arc)
{
    Acad::ErrorStatus es = Acad::eOk;

    // The points that are coming in are in ECS. These are actually
    // 2d points, may be with an elevation in the z coord.
    //
    // Therefore, let's create a 2d arc from these values and transform
    // the relevant data of the arc for creating a 3d arc.

    AcGeCircArc2d arc2d;
    AcGePoint2d p1, p2;

    assert(fabs(pt1[Z] - pt2[Z]) < 1.0e-10);

    p1.set(pt1[X], pt1[Y]); p2.set(pt2[X], pt2[Y]);
    arc2d.set(p1, p2, bulge);

    AcGePoint3d center((arc2d.center())[X], (arc2d.center())[Y], pt1[Z]);
    AcGePoint3d startPnt((arc2d.startPoint())[X], 
                         (arc2d.startPoint())[Y], pt1[Z]);
    AcGePoint3d endPnt((arc2d.endPoint())[X], (arc2d.endPoint())[Y], pt1[Z]);

    // If the arc is CW, flip the normal.

    AcGeVector3d norm;

    if (arc2d.startAng() > arc2d.endAng()) {
	norm.set(0, 0, -1);
    } else {
	norm.set(0, 0, 1);
    }

    double incAng = fabs(arc2d.endAng() - arc2d.startAng());

    // Transform all the data to WCS.

    rx_ec2wc(asDblArray(center), asDblArray(center), asDblArray(entNorm), 
							    Adesk::kFalse);
    rx_ec2wc(asDblArray(startPnt), asDblArray(startPnt), asDblArray(entNorm), 
							    Adesk::kFalse);
    rx_ec2wc(asDblArray(endPnt), asDblArray(endPnt), asDblArray(entNorm), 
							    Adesk::kFalse);
    rx_ec2wc(asDblArray(norm), asDblArray(norm), asDblArray(entNorm), 
							    Adesk::kTrue);

    arc.set(center, norm, norm.perpVector(),
	(startPnt - center).length(), 0, incAng);

    return es;
}


// Given the name of a text style, look up that name and
// return the db id of the TextStyleTableRecord.
//
Acad::ErrorStatus 
maarx::rx_getTextStyleId(const TCHAR         *styleName,	
                        AcDbDatabase *db,
                        AcDbObjectId &styleId)
{
    AcDbTextStyleTable *pStyleTable;
    Acad::ErrorStatus es = db->getTextStyleTable(
                              pStyleTable, AcDb::kForRead);
    if (es == Acad::eOk) {
        es = pStyleTable->getAt(styleName, styleId, Adesk::kFalse);
        pStyleTable->close();
    }
	pStyleTable->close(); //iknow 추가.
    return es;
}


// Get an AcGiTextStyle from an AcDbTextStyleTableRecord.
// Try to map as many characteristics as we can.
//
Acad::ErrorStatus
maarx::rx_getTextStyle(AcGiTextStyle &newStyle, AcDbObjectId styleId)
{
    AcDbTextStyleTableRecord *oldStyle;
    Acad::ErrorStatus es = acdbOpenAcDbObject((AcDbObject *&)oldStyle,
                             styleId, AcDb::kForRead);
    if (es == Acad::eOk) {
        TCHAR *tmpStr;	
        if ((es = oldStyle->fileName(tmpStr)) != Acad::eOk) {
            oldStyle->close();
            return es;
        }
        newStyle.setFileName(tmpStr);
        delete tmpStr;

        if ((es = oldStyle->bigFontFileName(tmpStr)) != Acad::eOk) {
            oldStyle->close();
            return es;
        }
        newStyle.setBigFontFileName(tmpStr);
        delete tmpStr;

        newStyle.setTextSize(oldStyle->textSize());
        newStyle.setXScale(oldStyle->xScale());
        newStyle.setObliquingAngle(oldStyle->obliquingAngle());

        oldStyle->close();
        newStyle.loadStyleRec();
    }
    return es;
}

Acad::ErrorStatus
maarx::rx_makeSpline(const AcGePoint3dArray&  pts,
			              AcDbSpline*&       pSpline)
{
    Acad::ErrorStatus es = Acad::eOk;

    AcGeDoubleArray knots, weights;
    for (int i = 0; i < pts.length(); i++) {
        weights.append(1.0);
    }

    getUniformKnots(pts.length(), 1, 0, knots);

    pSpline = new AcDbSpline(1, Adesk::kFalse, Adesk::kFalse,
                                Adesk::kFalse, pts, knots, weights);
 
    return es;
}

Acad::ErrorStatus
maarx::getUniformKnots(int numCtrlPts, int degree, int form, AcGeDoubleArray& knots)
{
    Acad::ErrorStatus ecode = Acad::eOk;
    int i, nspans;

    nspans = numCtrlPts - degree; 

    knots.setLogicalLength(nspans + (2*degree) + 1);

    double dt = 1.0; // (tn - t0) / n. Usually tn = n and t0 = 0

    for (i = 0; i < degree; i++) {
        if (form == 2) {
            knots[i] = -(degree - i) * dt;
        } else { 
            knots[i] = 0.0;
	}
    }

    knots[degree] = 0.0;
    for (i = degree + 1; i < nspans + degree + 1; i++) {
        knots[i] = knots[i - 1] + dt; 
    }

    for (i = 1; i <= degree; i++) {
        if (form == 2) {
            knots[nspans + degree + i] = 
		knots[nspans + degree] + i * dt;
        } else {
            knots[nspans + degree + i] = knots[nspans + degree]; 
	}
    }

    return ecode;
}



//*************************************************************************
// Database related utility routines
//*************************************************************************

Acad::ErrorStatus
maarx::errorPrint(Acad::ErrorStatus es, CString msg)
{
	//if(es != Acad::eOk);
	//msg.Format(_T("%s"), msg);	???
	ads_printf(_T("\n Error: %s"), msg.GetBuffer(msg.GetLength()));		
	return es;
}

//////////////////////////////////////////////////////////////////////////////
// SETVAR Function 
//
void
maarx::set_var_char(TCHAR *var, TCHAR *value)	
{
    struct resbuf rb;

    rb.restype = RTSTR;
    rb.resval.rstring = (TCHAR *)malloc(sizeof(TCHAR[20]));	
    _tcscpy(rb.resval.rstring,value);	
    ads_setvar(var, &rb);
    free(rb.resval.rstring);
}

void
maarx::GetVarStr(const CString &var, CString &value)
{
	struct resbuf rb;
	CString dname;
	int ess = ads_getvar(var, &rb);
	if (ess == RTNORM)
/*		ads_printf("\n GetVarStr --> %s ",	rb.resval.rstring);
	else
		ads_printf("\n GetVarStr --> ERROR ",	rb.resval.rstring);		
*/
	value = rb.resval.rstring;
	else
	value = _T("");	
}

void
maarx::set_var_int(TCHAR *var, int value)	
{
    struct resbuf rb;

    rb.restype = RTSHORT;
    rb.resval.rint = (short)value; // Must short
    ads_setvar(var, &rb);
}

void
maarx::set_color(short set_color)
{
    if(set_color > 256)
       set_color = 256;
    switch(set_color)
    {
      case 0:   ads_command(RTSTR, _T("color"), RTSTR, _T("byblock"), RTNONE);	
		        break;
      case 256: ads_command(RTSTR, _T("color"), RTSTR, _T("bylayer"), RTNONE);	
		        break;
      default:  //com_rtstart(set_color, 0, 0, 0, 0, 0); 
				//ads_command(RTSTR, "color", RTSTR,s1 , RTNONE);
                //com_rtsend();
		        break;
    }
}


void maarx::markPrint(AcGePoint3d pt, double width)
{
	AcGePoint3d pt1, pt2;
	pt1.x = pt.x + width/2;
	pt1.y = pt.y - width/2;
	pt2.x = pt.x - width/2;
	pt2.y = pt.y + width/2;
	ads_command(RTSTR, _T("line"),	
		RTPOINT, asDblArray(pt1), 
		RTPOINT, asDblArray(pt1),
		RTNONE);

	pt1.x = pt.x + width/2;
	pt1.y = pt.y + width/2;
	pt2.x = pt.x - width/2;
	pt2.y = pt.y - width/2;
	ads_command(RTSTR, _T("line"),	
		RTPOINT, asDblArray(pt1), 
		RTPOINT, asDblArray(pt1),
		RTNONE);
}


CString maarx::getDwgName()
{
	CString dname;
	resbuf rb;

    int ess = ads_getvar(_T("dwgname"), &rb);	
    if (ess == RTNORM)
		ads_printf(_T("DwgLoadReactor: drawing %s was loaded.\n"),	
            rb.resval.rstring);
    else
        ads_printf (_T("Unable to obtain drawing name in openComplete call\n"));	

	dname = rb.resval.rstring;
	return dname;
}


bool maarx::enameToObjectIdArray(const ads_name &ss, long &lLeng, AcDbObjectIdArray &arrId)
{
	// init data
	Adesk::Int32 lLengTemp = 0;
	//if(!arrId.isEmpty()) 
	//	arrId.removeSubArray(0, arrId.length());
	while (!arrId.isEmpty()) arrId.removeLast(); // modified by lado

    AcDbObjectId objId;
    ads_name ent;

	if(ads_sslength(ss, &lLengTemp) != RTNORM){
		ads_printf(_T("\n[ERROR] ename에 Entity가 없습니다."));	
		return false;
	}

    for (long i=0L; i<lLengTemp; i++)
	{
        if(ads_ssname(ss, i, ent) == RTNORM)
		{
			if (acdbGetObjectId(objId, ent)== Acad::eOk)
				arrId.append(objId);
		}
    }
	lLeng = lLengTemp;
	return true;
}

bool maarx::selectCrossingPolygon(const AcGePoint3dArray& ptArray,
								  const resbuf* filter,
								  AcDbObjectIdArray &objArr)
{
	ads_name ss;
	long length = 0;

    resbuf* ptList = ptArrayToResbuf(ptArray);
    if (ptList == NULL) {
        return false;
    }

    if(ads_ssget(_T("CP"), ptList, NULL, NULL, ss) != RTNORM){
		ads_printf(_T("\n[ERROR] 선택한 영역에 Entity가 없습니다."));	
		return false;
	}
    ads_relrb(ptList);

	if(!enameToObjectIdArray(ss, length, objArr))
	{
		ads_ssfree(ss);
		ads_printf(_T("\n[ERROR] ename으로부터 ObjectId를 받아낼 수 없습니다."));	
		return false;
	}

	ads_ssfree(ss);
	return true;
}


/////////////////////////////////////////////////////////////////////

void
maarx::copyAdsPt(ads_point pt1, ads_point pt2)
{
    pt1[0] = pt2[0];
    pt1[1] = pt2[1];
    pt1[2] = pt2[2];
}



//*********************************************************************
//**
//**  ptArrayToResbuf:
//**      convert an array of 3d points to a resbuf chain
//**  of 3d points.  Used to pass to selection set functions.
//**
//**  **jma
//**
//******************************************

resbuf*
maarx::ptArrayToResbuf(const AcGePoint3dArray& ptArray)
{
    resbuf* ptList = NULL;        // overall list
    resbuf* lastRb = NULL;        // place holder to end of list
    resbuf* rb;
    int len = ptArray.length();
    for (int i=0;i<len;i++) {
        if ((rb = ads_newrb(RT3DPOINT)) == NULL) {
            ads_relrb(ptList);
            return NULL;
        }
        copyAdsPt(rb->resval.rpoint, asDblArray(ptArray.at(i)));
        if (ptList == NULL) {
            ptList = rb;
            lastRb = rb;
        }
        else {
            lastRb->rbnext = rb;
            lastRb = rb;
        }
    }
    return ptList;

}

bool maarx::selectOneEnt(const CString &prompt, AcDbObjectId &objId)
{
	ads_name ename;
	ads_point pt;
	if(EntSel(prompt, ename, pt) != RTNORM)
	{
		ads_printf(_T("\n[ERROR] Entity가 선택되지 않았습니다."));	
		return false;
	}
	
	if(acdbGetObjectId(objId, ename) != Acad::eOk)
	{
		ads_printf(_T("\n[ERROR] Entity의 ObjectId를 받아내지 못했습니다."));	
		return false;
	}
	return true;
}

// 00-03-08, mania
// Entity의 Object ID를 주면 ByLayer의 Color값을 반환한다.
bool maarx::GetObjectColorByLayer(int &nCol, const AcDbObjectId &layerId)
{
	Acad::ErrorStatus es ;
	AcDbObject	*pObj;
	AcDbLayerTable *pTable ;
	AcDbLayerTableRecord *pLayerRecord;
	AcCmColor	cmColor;


	if ( (es =acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead)) == Acad::eOk ) {

		if(acdbOpenAcDbObject(pObj, layerId, AcDb::kForRead) != Acad::eOk)
		{
			pTable->close();
			return false;
		}

		pLayerRecord = AcDbLayerTableRecord::cast(pObj);
		if(pLayerRecord)
		{
			cmColor = pLayerRecord->color();
			nCol = cmColor.colorIndex();
		}
	}
	pObj->close();
	pTable->close();
	return true;
}

// 00-03-08, mania
// Entity의 Object ID를 주면 Disp에 사용된 Color를 반환한다.
// cCol : 현재 보이는 Color
// nFlagCol : ByBlock = 0, ByLayer = 256, ByEntity = 1~255
// entObjId : Entity ObjectID
bool maarx::GetObjectColor(int &nCol, int &nFlagCol, const AcDbObjectId &entObjId)
{
/*	Acad::ErrorStatus es ;
	AcDbObject	*pObj;
	AcDbLayerTable *pTable ;
	AcDbLayerTableRecord *pLayerRecord;
	AcCmColor	cmColor;


	if ( (es =acdbCurDwg()->getLayerTable(pTable, AcDb::kForRead)) == Acad::eOk ) {

		if(acdbOpenAcDbObject(pObj, layerId, AcDb::kForRead) != Acad::eOk)
		{
			pTable->close();
			return false;
		}

		pLayerRecord = AcDbLayerTableRecord::cast(pObj);
		if(pLayerRecord)
		{
			cmColor = pLayerRecord->color();
			nCol = cmColor.colorIndex();
		}
	}

	pTable->close();*/
	return true;
}

bool maarx::IsInsertedBlockTable(const CString &stBlockName)
{
	const TCHAR *pTmpChar;	
	CString	stTmpName;
	AcDbBlockTable	*pBlockTable = NULL;
	AcDbBlockTableRecord	*pBlockRecord = NULL;
	AcDbBlockTableIterator	*pBlockIter = NULL;

	if(acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) {
		return false;
	}
	if(pBlockTable->newIterator(pBlockIter) != Acad::eOk)
	{
		pBlockTable->close();
		return false;
	}


	for(; !pBlockIter->done(); pBlockIter->step())
	{
		if(pBlockIter->getRecord(pBlockRecord, AcDb::kForRead) != Acad::eOk)
		{
			delete pBlockIter;
			pBlockTable->close();
			return false;
		}
		pBlockRecord->getName(pTmpChar);
		stTmpName =  pTmpChar;		// x64...
		if(stTmpName.Compare(stBlockName) == 0)
		{
			pBlockRecord->close();
			delete pBlockIter;
			pBlockTable->close();
			return true;
		}
	}
	delete pBlockIter;
	pBlockRecord->close(); // iknow 수정.
	pBlockTable->close();
	return false;
}

bool maarx::IsInsertedBlockReference(const CString &stBlockName)
{
	CString stTmpName;
	AcDbEntity	*pEnt = NULL;
	AcDbBlockReference	*pBlockRef = NULL;
	AcDbBlockTable	*pBlockTable = NULL;
	AcDbBlockTableRecord	*pBlockRecord = NULL;
	AcDbBlockTableIterator	*pBlockIter = NULL;
	AcDbBlockTableRecordIterator *pBlockRecordIter	= NULL;

	if(acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) {
		return false;
	}
	if(pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockRecord, AcDb::kForRead) != Acad::eOk)
	{
		pBlockTable->close();
		return false;
	}

	pBlockTable->close();


	if(pBlockRecord->newIterator(pBlockRecordIter) != Acad::eOk) 
	{
		pBlockRecord->close();
		return false;
	}
	for(; !pBlockRecordIter->done(); pBlockRecordIter->step())
	{
		if(pBlockRecordIter->getEntity(pEnt, AcDb::kForRead) != Acad::eOk)
		{
			delete pBlockRecordIter;
			pBlockRecord->close();
			return false;
		}
		if( !pEnt->isKindOf(AcDbBlockReference::desc()) )
		{
			pEnt->close();
			continue;
		}
		pBlockRef = AcDbBlockReference::cast(pEnt);
		stTmpName = GetBlockName(pBlockRef->blockTableRecord());
		if(stTmpName.Compare(stBlockName) == 0)
		{
			pEnt->close(); /*casted : pBlockRef*/	
			delete pBlockRecordIter;
			pBlockRecord->close();
			return true;
		}
		pEnt->close(); /*casted : pBlockRef*/	
	}
	delete pBlockRecordIter;
	pBlockRecord->close();
	return false;
}

CString maarx::GetBlockName(const AcDbObjectId &objId)
{
	AcDbBlockTableRecord	*pBlockRecord = NULL;
	const TCHAR *pChar = NULL;	
	CString	stBlockName;

	if(acdbOpenObject(pBlockRecord, objId, AcDb::kForRead) != Acad::eOk)
	{
		ads_printf(_T("\n>>[ERROR] Block Record를 열 수 없습니다."));	
		return _T("");		
	}

	pBlockRecord->getName(pChar);
	pBlockRecord->close();

	stBlockName =  pChar;		// x64...
	return stBlockName;
}

bool maarx::GetBlockRecordId(const CString &stBlockName, AcDbObjectId &objId)
{
	AcDbBlockTable	*pBlockTable = NULL;
	AcDbBlockTableIterator	*pBlockIter	= NULL;
	AcDbBlockTableRecord	*pBlockRecord = NULL;
	if(acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead) != Acad::eOk) {
		ads_printf(_T("\n>>[ERROR] Symbol Table을 얻을 수 없습니다."));	
		return false;
	}
	if(pBlockTable->newIterator(pBlockIter) != Acad::eOk)
	{
		ads_printf(_T("\n>>[ERROR] Iterator를 획들할 수 없습니다."));	
		pBlockTable->close();
		return false;
	}


	for(; !pBlockIter->done(); pBlockIter->step())
	{
		if(pBlockIter->getRecord(pBlockRecord, AcDb::kForRead) != Acad::eOk)
		{
			ads_printf(_T("\n>>[ERROR] Block Record를 얻을 수 없습니다."));	
			delete pBlockIter;
			pBlockTable->close();
			return false;
		}
		const TCHAR *pChar = NULL;	
		CString stTmpName;
		pBlockRecord->getName(pChar);
		stTmpName =  pChar;		// x64...

//		if(stTmpName.Left(0) != "*")
		if((stTmpName[0] != _T('*')))	// modified by iknow	
		{
//			if(stTmpName.Compare(stBlockName))
			if(!stTmpName.Compare(stBlockName))	// modified by iknow
			{
				objId = pBlockRecord->objectId();

				pBlockRecord->close();
				delete pBlockIter;
				pBlockTable->close();
				return true;
			}
		}
		pBlockRecord->close();
	}		
	delete pBlockIter;
	pBlockRecord->close();
	pBlockTable->close();

	objId = NULL;
	return false;
}

void maarx::RedrawObjIdArr(const AcDbObjectIdArray &idArr, int mode)
{
	ads_name ename;
	for(long i=0; i<idArr.length(); i++)
	{
		acdbGetAdsName(ename, idArr.at(i));
		ads_redraw(ename, mode);		
	}
}
