//----------------------------------------------------------------
//
//  rxUtils.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib utility module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

ads_point __rxBasePt;
ads_point __rxNextPt;
ads_matrix __rxMatrix;

int rxDragMove(ads_point pt,ads_matrix mat);
int rxDragScale(ads_point pt,ads_matrix mat);
int rxDragRotateX(ads_point pt,ads_matrix mat);
int rxDragRotateY(ads_point pt,ads_matrix mat);
int rxDragRotateZ(ads_point pt,ads_matrix mat);

void rxIdentInit(ads_matrix id);
void rxDragMatIdent(ads_matrix matrix);
void rxDragSubVec(ads_point pt1,ads_point pt2,ads_point dp);
ads_real rxDragFabsv(ads_point pt);
ads_real rxDragDist(ads_point p1, ads_point p2);
void rxDragMatIxlate(ads_point vec, ads_matrix result);
void rxDragMatRot(ads_real angle, int axis, ads_matrix m);
void rxDragMatScale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m);
void rxDragMatXPt(ads_matrix mat, ads_point pin, ads_point pout);
void rxDragMatXVec(ads_matrix mat, ads_point pin, ads_point pout);
void rxDragMatXMat(ads_matrix mata, ads_matrix matb, ads_matrix matout);

//----------------------------------------------------------------
// Function : rxUtils::getPoint
//----------------------------------------------------------------
// 문자열을 화면에 보여주고 임의의 점(ptTo)를 입력받는다.
//----------------------------------------------------------------
int 
rxUtils::getPoint(TCHAR* pMsg, AcGePoint2d& ptTo)
{
    int rc;
    ads_point pt;

    if ((rc = ads_getpoint(NULL, pMsg, pt)) == RTNORM) {
        rc = rxUtils::ucsToWcs(pt, pt);
        ptTo[X] = pt[X];
        ptTo[Y] = pt[Y];
    }

    return rc;
}

//----------------------------------------------------------------
// Function : rxUtils::getPoint
//----------------------------------------------------------------
// 문자열을 화면에 보여주고 주어진 점(ptFrom)에서 임의의 
// 점(ptTo)을 입력받는다.
//----------------------------------------------------------------
int 
rxUtils::getPoint(AcGePoint2d& ptFrom, TCHAR* pMsg, AcGePoint2d& ptTo) 
{
    int rc;
    ads_point pt1= {ptFrom.x, ptFrom.y, 0.0}, pt2;

    if ((rc = rxUtils::wcsToUcs(pt1, pt2)) == RTNORM
        && (rc = ads_getpoint(pt1, pMsg, pt2)) == RTNORM) 
    {
        rc = rxUtils::ucsToWcs(pt2, pt2);
        ptTo.x = pt2[X];
        ptTo.y = pt2[Y];
    }

    return rc;
}

//----------------------------------------------------------------
// Function : rxUtils::getPoint
//----------------------------------------------------------------
// 문자열을 화면에 보여주고 임의의 점(ptTo)를 입력받는다.
//----------------------------------------------------------------
int 
rxUtils::getPoint(TCHAR* pMsg, AcGePoint3d& ptTo)
{
    int rc;
    ads_point pt;

    if ((rc = ads_getpoint(NULL, pMsg, pt)) == RTNORM) {
        rc = rxUtils::ucsToWcs(pt, pt);
        ptTo[X] = pt[X];
        ptTo[Y] = pt[Y];
        ptTo[Z] = pt[Z];
    }

    return rc;
}

//----------------------------------------------------------------
// Function : rxUtils::getPoint
//----------------------------------------------------------------
// 문자열을 화면에 보여주고 주어진 점(ptFrom)에서 임의의 
// 점(ptTo)을 입력받는다.
//----------------------------------------------------------------
int 
rxUtils::getPoint(AcGePoint3d& ptFrom, TCHAR* pMsg, AcGePoint3d& ptTo) 
{
    int rc;
    ads_point pt1= {ptFrom.x, ptFrom.y, ptFrom.z}, pt2;

    if ((rc = rxUtils::wcsToUcs(pt1, pt2)) == RTNORM
        && (rc = ads_getpoint(pt1, pMsg, pt2)) == RTNORM) 
    {
        rc = rxUtils::ucsToWcs(pt2, pt2);
        ptTo.x = pt2[X];
        ptTo.y = pt2[Y];
        ptTo.z = pt2[Z];
    }

    return rc;
}

//----------------------------------------------------------------
// Function : rxUtils::getDist
//----------------------------------------------------------------
// 문자열을 화면에 보여주고 거리를 입력받는다.
//----------------------------------------------------------------
int 
rxUtils::getDist(TCHAR* pMsg, double& dist)
{
	return ads_getdist(NULL, pMsg, &dist);
}

//----------------------------------------------------------------
// Function : rxUtils::getDist
//----------------------------------------------------------------
// 문자열을 화면에 보여주고 주어진 점(ptFrom)에서 거리를 입력받는다.
//----------------------------------------------------------------
int 
rxUtils::getDist(AcGePoint3d& ptFrom, TCHAR* pMsg, double& dist)
{
	return ads_getdist(asDblArray(ptFrom), pMsg, &dist);
}

//----------------------------------------------------------------
// Function : rxUtils::convert2d
//----------------------------------------------------------------
// AcGePoint3d 좌표를 AcGePoint2d 좌표로 변환한다.
//----------------------------------------------------------------
AcGePoint2d
rxUtils::convert2d(const AcGePoint3d& pt)
{
	return asPnt2d(asDblArray(pt));
}

//----------------------------------------------------------------
// Function : rxUtils::getZUcs
//----------------------------------------------------------------
// UCS X 좌표를 retrieve한다.
//----------------------------------------------------------------
void
rxUtils::getXUcs(const AcDbDatabase* pDb, AcGeVector3d& v)
{
    AcGeVector3d y = pDb->pucsxdir();
    AcGeVector3d z = pDb->pucsydir();
    v = y.crossProduct(z);
    v.normalize();
}

//----------------------------------------------------------------
// Function : rxUtils::getZUcs
//----------------------------------------------------------------
// UCS Y 좌표를 retrieve한다.
//----------------------------------------------------------------
void
rxUtils::getYUcs(const AcDbDatabase* pDb, AcGeVector3d& v)
{
    AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d z = pDb->pucsydir();
    v = x.crossProduct(z);
    v.normalize();
}

//----------------------------------------------------------------
// Function : rxUtils::getZUcs
//----------------------------------------------------------------
// UCS Z 좌표를 retrieve한다.
//----------------------------------------------------------------
void
rxUtils::getZUcs(const AcDbDatabase* pDb, AcGeVector3d& v)
{
    AcGeVector3d x = pDb->pucsxdir();
    AcGeVector3d y = pDb->pucsydir();
    v = x.crossProduct(y);
    v.normalize();
}

//----------------------------------------------------------------
// Function : rxUtils::wcsToUcs
//----------------------------------------------------------------
// WCS 좌표를 UCS 좌표로 변환해 준다.
//----------------------------------------------------------------
int
rxUtils::wcsToUcs(ads_point pt1, ads_point pt2, Adesk::Boolean vec)
{
    struct resbuf wcs, ucs;

    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    
	ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;

    return ads_trans(pt1, &wcs, &ucs, vec, pt2);
}

//----------------------------------------------------------------
// Function : rxUtils::wcsToEcs
//----------------------------------------------------------------
// WCS 좌표를 ECS 좌표로 변환해 준다.
//----------------------------------------------------------------
int
rxUtils::wcsToEcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec)
{
    struct resbuf wcs, ecs;

    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    
	ecs.restype     = RT3DPOINT;
	ecs.resval.rpoint[X] = norm[X];
	ecs.resval.rpoint[Y] = norm[Y];
	ecs.resval.rpoint[Z] = norm[Z];    

    return ads_trans(pt1, &wcs, &ecs, vec, pt2);
}

//----------------------------------------------------------------
// Function : rxUtils::ucsToWcs
//----------------------------------------------------------------
// UCS 좌표를 WCS 좌표로 변환해 준다.
//----------------------------------------------------------------
int
rxUtils::ucsToWcs(ads_point pt1, ads_point pt2, Adesk::Boolean vec)
{
    struct resbuf ucs, wcs;

	ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;
    
	wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;    

    return ads_trans(pt1, &ucs, &wcs, vec, pt2);
}

//----------------------------------------------------------------
// Function : rxUtils::ucsToEcs
//----------------------------------------------------------------
// UCS 좌표를 ECS 좌표로 변환해 준다.
//----------------------------------------------------------------
int
rxUtils::ucsToEcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec)
{
    struct resbuf ucs, ecs;

    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;
	
	ecs.restype		= RT3DPOINT;
	ecs.resval.rpoint[X] = norm[X];
	ecs.resval.rpoint[Y] = norm[Y];
	ecs.resval.rpoint[Z] = norm[Z];

    return ads_trans(pt1, &ucs, &ecs, vec, pt2);
}

//----------------------------------------------------------------
// Function : rxUtils::ecsToWcs
//----------------------------------------------------------------
// ECS 좌표를 WCS 좌표로 변환해 준다.
//----------------------------------------------------------------
int
rxUtils::ecsToWcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec)
{
	struct resbuf ecs, wcs;

	ecs.restype		= RT3DPOINT;
	ecs.resval.rpoint[X] = norm[X];
	ecs.resval.rpoint[Y] = norm[Y];
	ecs.resval.rpoint[Z] = norm[Z];

	wcs.restype		= RTSHORT;
	wcs.resval.rint	= 0;

	return ads_trans(pt1, &ecs, &wcs, vec, pt2);
}

//----------------------------------------------------------------
// Function : rxUtils::ecsToUcs
//----------------------------------------------------------------
// ECS 좌표를 UCS 좌표로 변환해 준다.
//----------------------------------------------------------------
int
rxUtils::ecsToUcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec)
{
	struct resbuf ecs, ucs;

	ecs.restype		= RT3DPOINT;
	ecs.resval.rpoint[X] = norm[X];
	ecs.resval.rpoint[Y] = norm[Y];
	ecs.resval.rpoint[Z] = norm[Z];

	ucs.restype		= RTSHORT;
	ucs.resval.rint = 1;

	return ads_trans(pt1, &ecs, &ucs, vec, pt2);
}

//----------------------------------------------------------------
// Function : rxUtils::errorMsg
//----------------------------------------------------------------
// 해당 에러 메시지를 보여준다.
//----------------------------------------------------------------
void
rxUtils::errorMsg(Acad::ErrorStatus msgId)
{
	if (msgId != Acad::eOk)
		ads_printf(_T("\nARX_ERROR: %s"), acadErrorStatusText(msgId));
}

//----------------------------------------------------------------
// Function : rxUtils::errorAlert
//----------------------------------------------------------------
// 해당 에러 메시지를 Alert 박스에 보여준다.
//----------------------------------------------------------------
void
rxUtils::errorAlert(Acad::ErrorStatus msgId)
{
	CString str;

	if (msgId != Acad::eOk){
		str.Format(_T("ARX ERROR: %s"), acadErrorStatusText(msgId));
		rxUtils::alertBox(str);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::errorStr
//----------------------------------------------------------------
// 해당 에러 문자열을 리턴해 준다.
//----------------------------------------------------------------
const TCHAR*
rxUtils::errorStr(Acad::ErrorStatus msgId)
{
	return(acadErrorStatusText(msgId));
}

//----------------------------------------------------------------
// Function : rxUtils::stubMsg
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::stubMsg(LPCTSTR msg)
{
	ads_printf(_T("\nNot Implemented Yet: %s"), msg);
}

//----------------------------------------------------------------
// Function : rxUtils::findStandardAcadFile
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::findStandardAcadFile(LPCTSTR fileToFind, CString& foundFile)
{
	CString str;
	TCHAR tmpFile[512];

	ASSERT(fileToFind != NULL);
	ASSERT(foundFile != NULL);

	if (ads_findfile(fileToFind, tmpFile) != RTNORM) {
		str.Format(_T("Could not find standard AutoCAD file \"%s\"."), fileToFind);
		rxUtils::alertBox(str);
		return(Acad::eInvalidInput);
	}
	else {
		foundFile = tmpFile;
		return(Acad::eOk);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::selectEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbEntity*
rxUtils::selectEntity(LPCTSTR prompt, AcDb::OpenMode openMode)
{
	int rc;
	ads_name ent;
	ads_point pt;

	if (prompt)
		rc = ads_entsel(prompt, ent, pt);
	else
		rc = ads_entsel(_T("\n>> Select an entity: "), ent, pt);

	if (rc != RTNORM){
		//ads_printf(_T("\nNothing selected."));
		return(NULL);
	}
	return(rxUtils::openAcDbEntity(ent, openMode));
}

//----------------------------------------------------------------
// Function : rxUtils::selectEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::selectEntity(LPCTSTR prompt, AcDbObjectId& objId)
{
	int rc;
	ads_name ent;
	ads_point pt;

	if (prompt)
		rc = ads_entsel(prompt, ent, pt);
	else
		rc = ads_entsel(_T("\n>> Select an entity: "), ent, pt);

	if (rc != RTNORM){
		//ads_printf(_T("\nNothing selected."));
		return(0);
	}
	Acad::ErrorStatus es;
	es = acdbGetObjectId(objId, ent);
	if (es != Acad::eOk){
		errorMsg(es);
		return(FALSE);
	}
	else
		return(TRUE);
}

//----------------------------------------------------------------
// Function : rxUtils::selectEntityOrObject
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::selectEntityOrObject(AcDbObjectId& objId)
{
	rxCmdPromptEntity prEnt(_T(">> Select an entity (or RETURN for Handle)"), NULL);
	prEnt.setAllowNone(TRUE);
	rxCmdPrompt::Status stat = prEnt.getEntity();

	if (stat == rxCmdPrompt::kNone) {
		rxCmdPromptString prHandle(_T("Handle of database object"), FALSE);
		if (prHandle.getString() == rxCmdPrompt::kOk) {
			if (rxUtils::handleStrToObjId(prHandle.value(), objId) != Acad::eOk) {
				rxUtils::alertBox(_T("Couldn't find that handle!"));
				return(FALSE);
			}
			return(TRUE);
		}
		return(FALSE);
	}
	else if (stat == rxCmdPrompt::kOk) {
		objId = prEnt.objectId();
		return(TRUE);
	}
	else {
		return(FALSE);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::ptToStr (3D)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::ptToStr(const AcGePoint3d& pt, CString& str, int unit, int prec)
{
	TCHAR xstr[100], ystr[100], zstr[100];

	ads_rtos(pt.x, unit, prec, xstr);
	ads_rtos(pt.y, unit, prec, ystr);
	ads_rtos(pt.z, unit, prec, zstr);

	str.Format(_T("(%s, %s, %s)"), xstr, ystr, zstr);
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::ptToStr (2D)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::ptToStr(const AcGePoint2d& pt, CString& str, int unit, int prec)
{
	TCHAR xstr[100], ystr[100];

	ads_rtos(pt.x, unit, prec, xstr);
	ads_rtos(pt.y, unit, prec, ystr);

	str.Format(_T("(%s, %s)"), xstr, ystr);
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::vectorToStr (3D)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::vectorToStr(const AcGeVector3d& vec, CString& str, int unit, int prec)
{
	TCHAR xstr[100], ystr[100], zstr[100];

	ads_rtos(vec.x, unit, prec, xstr);
	ads_rtos(vec.y, unit, prec, ystr);
	ads_rtos(vec.z, unit, prec, zstr);

	str.Format(_T("(%s, %s, %s)"), xstr, ystr, zstr);
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::vectorToStr (2D)
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::vectorToStr(const AcGeVector2d& vec, CString& str, int unit, int prec)
{
	TCHAR xstr[100], ystr[100];

	ads_rtos(vec.x, unit, prec, xstr);
	ads_rtos(vec.y, unit, prec, ystr);

	str.Format(_T("(%s, %s)"), xstr, ystr);
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::angleToStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::angleToStr(const double angle, CString& str, int unit, int prec)
{
	TCHAR tmpStr[100];

	ads_angtos(angle, unit, prec, tmpStr);
	str = tmpStr;
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::doubleToStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::doubleToStr(const double realVal, CString& str, int unit, int prec)
{
	TCHAR tmpStr[100];

	ads_rtos(realVal, unit, prec, tmpStr);
	str = tmpStr;
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::intToStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::intToStr(const int intVal, CString& str)
{
	str.Format(_T("%d"), intVal);
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::booleanToStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::booleanToStr(BOOL b, CString& str)
{
	if (b == TRUE)
		str = _T("True");
	else
		str = _T("False");
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::colorToStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::colorToStr(int color, CString& str, BOOL convertStandard)
{
	color = abs(color);

	ASSERT((color >= 0) && (color <= 256));

	if (color == rxDefs::kByBlock)
		str = _T("BYBLOCK");
	else if (color == rxDefs::kByLayer)
		str = _T("BYLAYER");
	else if (convertStandard) {
		if (color == rxDefs::kRed)
			str = _T("RED");
		else if (color == rxDefs::kYellow)
			str = _T("YELLOW");
		else if (color == rxDefs::kGreen)
			str = _T("GREEN");
		else if (color == rxDefs::kCyan)
			str = _T("CYAN");
		else if (color == rxDefs::kBlue)
			str = _T("BLUE");
		else if (color == rxDefs::kMagenta)
			str = _T("MAGENTA");
		else if (color == rxDefs::kWhite)
			str = _T("WHITE");
		else
			intToStr(color, str);
	}
	else
		intToStr(color, str);

	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::objToHandleStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::objToHandleStr(const AcDbObject* obj, CString& str)
{
	ASSERT(obj != NULL);

	AcDbHandle handle;

	obj->getAcDbHandle(handle);
	TCHAR tmpStr[256];
	handle.getIntoAsciiBuffer(tmpStr);
	str = tmpStr;
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::objToEnameStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::objToEnameStr(const AcDbObject* obj, CString& str)
{
	ASSERT(obj != NULL);

	ads_name ent;
	acdbGetAdsName(ent, obj->objectId());
	str.Format(_T("%lx"), ent[0]);
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::objToClassStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::objToClassStr(const AcRxObject* obj)
{
	ASSERT(obj != NULL);

	return(obj->isA()->name());
}

//----------------------------------------------------------------
// Function : rxUtils::grdrawPline
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::grdrawPline(const AcGePoint3dArray& pts, BOOL close, BOOL hilite)
{
	int len;
	if ((len = pts.length()) == 0)
		return;

	int color;
	if (hilite)
		color = 6;
	else
		color = 7;

	for (int i=1;i<len;i++)
		ads_grdraw(asDblArray(pts.at(i-1)), asDblArray(pts.at(i)), color, 0);

	if (close)
		ads_grdraw(asDblArray(pts.at(0)), asDblArray(pts.at(len-1)), color, 0);
}

//----------------------------------------------------------------
// Function : rxUtils::grdrawLine
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::grdrawLine(const AcGePoint3d pt1, const AcGePoint3d pt2, BOOL hilite)
{
	int color;
	if (hilite)
		color = 6;
	else
		color = 7;

	ads_grdraw(asDblArray(pt1), asDblArray(pt2), color, 0);
}

//----------------------------------------------------------------
// Function : rxUtils::grdrawArc
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::grdrawArc(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3, BOOL hilite)
{
	AcGePoint3d cpt, spt, ept;
    double arad, ang1, ang2, sang = 0.0, eang = 0.0, dang;

	int color;
	if (hilite)
		color = 6;
	else
		color = 7;

	rxGeo::arcInfo(pt1, pt2, pt3, cpt, arad);

    ang1 = rxGeo::angle(cpt, pt1);
    ang2 = rxGeo::angle(cpt, pt3);

	if (rxGeo::checkSide(pt1, pt3, pt2) == rxGeo::kLeftSide) {
		sang = ang2;
		eang = ang1;
		spt = pt3;
	}
	else if (rxGeo::checkSide(pt1, pt3, pt2) == rxGeo::kRightSide) {
		sang = ang1;
		eang = ang2;
		spt = pt1;
    }

    if (eang < sang) 
		eang += 2 * PI_;
    
	dang = sang;

    for(;;) {
        dang += PI_ /18;
        if (dang >= eang) 
			break;
		rxGeo::polar(cpt, dang, arad, ept);
		ads_grdraw(asDblArray(spt), asDblArray(ept), color, 0);
		spt = ept;
    }
	rxGeo::polar(cpt, eang, arad, ept);
	ads_grdraw(asDblArray(spt), asDblArray(ept), color, 0);
}

//----------------------------------------------------------------
// Function : rxUtils::stuffAcadCmdLine
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::stuffAcadCmdLine(const CString& str)
{
	if (str.IsEmpty())
		return;

	CWnd* docWnd = acedGetAcadTextCmdLine();
	ASSERT(docWnd != NULL);
	if (docWnd == NULL)
		return;

	int len = str.GetLength();
	for (int i=0;i<len;i++)
		docWnd->PostMessage(WM_CHAR, (TCHAR)str[i] , 0);

	docWnd->PostMessage(WM_CHAR, VK_RETURN, 0);
}

//----------------------------------------------------------------
// Function : rxUtils::clearAcadCmdLine
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::clearAcadCmdLine()
{
	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
	acedGetAcadTextCmdLine()->PostMessage(WM_CHAR, VK_ESCAPE, 0);
}

//----------------------------------------------------------------
// Function : rxUtils::getPlinePointArrayFromUser
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getPlinePointArrayFromUser(AcGePoint3dArray& vertices)
{
	int i = 0;

	rxCmdPromptPoint prPoint(_T("Point"), NULL);
	prPoint.setAllowNone(TRUE);
	while(prPoint.getPoint() == rxCmdPrompt::kOk){
		vertices.append(prPoint.value());
		if (i > 0)
			ads_grdraw(asDblArray(vertices[i-1]), asDblArray(vertices[i]), -1, 0);
		i++;
		prPoint.setBasePt(prPoint.value());
	}
	int ptCount = vertices.length();
	if (ptCount < 2) {
		ads_printf(_T("\nThere must be at least 2 points."));
		return(Acad::eInvalidInput);
	}

	i = 1;
	while(i < ptCount){
		ads_grdraw(asDblArray(vertices[i-1]), asDblArray(vertices[i]), -1, 0);
		i++;
	}
	return(Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxUtils::debugPause
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::debugPause(LPCTSTR msg)
{
	TCHAR str[256];

	if (msg)
		ads_getstring(0, msg, str);
	else
		ads_getstring(0, _T("\nPAUSE: Press <RETURN> to continue >>> "), str);
}

//----------------------------------------------------------------
// Function : rxUtils::debugCircle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::debugCircle(const AcGePoint3d cpt, const double radius)
{
	rxEntity::createCircle(cpt, radius);

	rxUtils::debugPause(_T(""));
}

//----------------------------------------------------------------
// Function : rxUtils::getFileName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getFileName(BOOL isForWrite, LPCTSTR prompt,
					   LPCTSTR def, LPCTSTR ext, CString& fname,
					   BOOL defIsDirectory, BOOL allowArbitraryExt)
{
	resbuf *rb;
	int flags;
	short result;

	flags = 2;
	if (isForWrite)
		flags += 1;
	if (allowArbitraryExt)
		flags += 4;
	if (defIsDirectory)
		flags += 16;

	rb = ads_newrb(RTSTR);
	result = ads_getfiled(prompt, def, ext, flags, rb);

	if (result != RTNORM) {
		ads_relrb(rb);
		return(Acad::eInvalidInput);
	}
	else {
		fname = rb->resval.rstring;
		ads_relrb(rb);
		return(Acad::eOk);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::getFileNameForRead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getFileNameForRead(LPCTSTR prompt, LPCTSTR def, LPCTSTR ext,
							  CString& fname, BOOL defIsDirectory, BOOL allowArbitraryExt)
{
	return(getFileName(FALSE, prompt, def, ext, fname, defIsDirectory, allowArbitraryExt));
}

//----------------------------------------------------------------
// Function : rxUtils::getFileNameForWrite
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getFileNameForWrite(LPCTSTR prompt, LPCTSTR def, LPCTSTR ext,
							   CString& fname, BOOL defIsDirectory, BOOL allowArbitraryExt)
{
	return(getFileName(TRUE, prompt, def, ext, fname, defIsDirectory, allowArbitraryExt));
}

//----------------------------------------------------------------
// Function : rxUtils::yesNoPrompt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxUtils::yesNoPrompt(LPCTSTR msg, BOOL& answer)
{
	rxCmdPromptKeyWord prmpt(msg, _T("Yes No"));
	if (prmpt.getKeyWord() == rxCmdPrompt::kOk) {
		if (!_tcsicmp(prmpt.value(), _T("Yes")))
			answer = TRUE;
		else
			answer = FALSE;
		return(rxCmdPrompt::kOk);
	}
	else
		return(rxCmdPrompt::kCancel);
}

//----------------------------------------------------------------
// Function : rxUtils::yesNoPromptDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxUtils::yesNoPromptDef(LPCTSTR msg, BOOL& answer, BOOL def)
{
	LPCTSTR defStr;

	if (def == TRUE)
		defStr = _T("Y");
	else
		defStr = _T("N");

	rxCmdPromptKeyWordDef prmpt(msg, _T("Yes No"), defStr);
	if (prmpt.getKeyWord() == rxCmdPrompt::kOk) {
		if (!_tcsicmp(prmpt.value(), _T("Yes")))
			answer = TRUE;
		else
			answer = FALSE;
		return(rxCmdPrompt::kOk);
	}
	else
		return(rxCmdPrompt::kCancel);
}

//----------------------------------------------------------------
// Function : rxUtils::getNewSymbolName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxUtils::getNewSymbolName(LPCTSTR msg, AcRxClass* symType, CString& symName)
{
	rxCmdPromptString prName(msg, FALSE);
	while (1) {
		if (prName.getString() == rxCmdPrompt::kCancel)
			return(rxCmdPrompt::kCancel);

		if (ads_snvalid(prName.value(), 0)!= RTNORM) {
			ads_printf(_T("\n\"%s\" is not a valid symbol name."), prName.value());
			continue;
		}

		if (rxUtils::symbolExists(symType, prName.value()) == TRUE)
			ads_printf(_T("\nSymbol \"%s\" already exists."), prName.value());
		else {
			symName = prName.value();
			return(rxCmdPrompt::kOk);
		}
	}
}

//----------------------------------------------------------------
// Function : rxUtils::getExistingSymbolName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxUtils::getExistingSymbolName(LPCTSTR msg, AcRxClass* symType, 
								 CString& symName, BOOL allowPipes)
{
	rxCmdPromptString prName(msg, FALSE);
	while (1) {
		if (prName.getString() == rxCmdPrompt::kCancel)
			return(rxCmdPrompt::kCancel);

		if (ads_snvalid(prName.value(), allowPipes) != RTNORM) {
			ads_printf(_T("\n\"%s\" is not a valid symbol name."), prName.value());
			continue;
		}

		if (rxUtils::symbolExists(symType, prName.value()) == FALSE)
			ads_printf(_T("\nSymbol \"%s\" does not exist."), prName.value());
		else {
			symName = prName.value();
			return(rxCmdPrompt::kOk);
		}
	}
}

//----------------------------------------------------------------
// Function : rxUtils::alertBox
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::alertBox(LPCTSTR msg)
{
	AfxMessageBox(msg, MB_OK | MB_ICONEXCLAMATION);
}

//----------------------------------------------------------------
// Function : rxUtils::stopAlertBox
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::stopAlertBox(LPCTSTR msg)
{
	AfxMessageBox(msg, MB_OK | MB_ICONSTOP);
}

//----------------------------------------------------------------
// Function : rxUtils::infoAlertBox
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::infoAlertBox(LPCTSTR msg)
{
	AfxMessageBox(msg, MB_OK | MB_ICONINFORMATION);
}

//----------------------------------------------------------------
// Function : rxUtils::stubAlert
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::stubAlert(LPCTSTR msg)
{
	CString str;
	str.Format(_T("Not Implemented Yet: %s"), msg);
	AfxMessageBox(str, MB_OK | MB_ICONINFORMATION);
}

//----------------------------------------------------------------
// Function : rxUtils::yesNoAlert
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
UINT
rxUtils::yesNoAlert(LPCTSTR msg, UINT defButton /*=no*/)
{
	UINT theDefault =(defButton == IDYES)? MB_DEFBUTTON1 : MB_DEFBUTTON2;
	return(AfxMessageBox(msg, MB_YESNO | MB_ICONQUESTION | theDefault));
}

//----------------------------------------------------------------
// Function : rxUtils::yesNoCancelAlert
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
UINT
rxUtils::yesNoCancelAlert(LPCTSTR msg, UINT defButton /*=cancel*/)
{
	UINT theDefault;

	if (defButton == IDYES)
		theDefault = MB_DEFBUTTON1;
	else if(defButton == IDNO)
		theDefault = MB_DEFBUTTON2;
	else
		theDefault = MB_DEFBUTTON3;

	return(AfxMessageBox(msg, MB_YESNOCANCEL | MB_ICONQUESTION | theDefault));
}

//----------------------------------------------------------------
// Function : rxUtils::fillListBox
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::fillListBox(const rxStrList& slist, CListBox& lb, int defIndex)
{
	BOOL addedOne = FALSE;

	lb.ResetContent();
	rxStrListIterator iter(slist);
	for(; !iter.done(); iter.next()) {
		addedOne = TRUE;
		lb.AddString(iter.item());
	}

	if ( addedOne )
		lb.SetCurSel(defIndex);
}

//----------------------------------------------------------------
// Function : rxUtils::fillListBox
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::fillListBox(const rxStrObjIdList& slist, CListBox& lb, int defIndex)
{
	lb.ResetContent();
	rxStrObjIdListIterator iter(slist);

	CString str;
	AcDbObjectId objId;
	for(; !iter.done(); iter.next()){
		iter.item(str, objId);
		lb.AddString(str);
	}

	int retCode = lb.SetCurSel(defIndex);
	ASSERT(retCode != LB_ERR);
}

//----------------------------------------------------------------
// Function : rxUtils::fillListBox
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::fillListBox(const rxStrObjIdList& slist, CComboBox& cb, int defIndex)
{
	cb.ResetContent();
	rxStrObjIdListIterator iter(slist);

	CString str;
	AcDbObjectId objId;
	for(; !iter.done(); iter.next()){
		iter.item(str, objId);
		cb.AddString(str);
	}

	int retCode = cb.SetCurSel(defIndex);
	ASSERT(retCode != CB_ERR);
}

//----------------------------------------------------------------
// Function : rxUtils::enableDlgItem
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::enableDlgItem(CWnd* parentWnd, UINT resId, BOOL enableIt)
{
	CWnd* dlgItem = parentWnd->GetDlgItem(resId);
	ASSERT(dlgItem != NULL);
	if (dlgItem)
		dlgItem->EnableWindow(enableIt);
}

//----------------------------------------------------------------
// Function : rxUtils::hideDlgItem
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::hideDlgItem(CWnd* parentWnd, UINT resId, BOOL hideIt)
{
	CWnd* dlgItem = parentWnd->GetDlgItem(resId);
	ASSERT(dlgItem != NULL);
	if (dlgItem) {
		if (hideIt)
			dlgItem->ShowWindow(SW_HIDE);
		else
			dlgItem->ShowWindow(SW_SHOW);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::getListViewCurrentSelection
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
int
rxUtils::getListViewCurrentSelection(CListCtrl& listCtrl)
{
	for (int i=0; i < listCtrl.GetItemCount(); i++) {
		if (listCtrl.GetItemState(i, LVIS_SELECTED))
			return(i);
	}
	return(LB_ERR);
}

//----------------------------------------------------------------
// Function : rxUtils::isWin95_NT40_shell
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::isWin95_NT40_shell()
{
	OSVERSIONINFO ver_info;
	ver_info.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&ver_info);
	if ((ver_info.dwPlatformId == VER_PLATFORM_WIN32_NT) &&
		(ver_info.dwMajorVersion < 4))
		return(FALSE);
	else
		return(TRUE);
}

//----------------------------------------------------------------
// Function : rxUtils::getFname
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::getFname(LPCTSTR title, LPCTSTR ext, LPCTSTR defFname, CString& fname)
{
	CFileDialog dbox(TRUE, ext, defFname);

	if (title != NULL)
		dbox.m_ofn.lpstrTitle = title;

	if (dbox.DoModal() == IDOK) {
		fname = dbox.GetPathName();
		return(TRUE);
	}
	else
		return(FALSE);
}

//----------------------------------------------------------------
// Function : rxUtils::openAcDbEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbEntity*
rxUtils::openAcDbEntity(ads_name ent, AcDb::OpenMode openMode)
{
	AcDbObjectId objId;
	Acad::ErrorStatus es;

	es = acdbGetObjectId(objId, ent);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(NULL);
	}
	else
		return(openAcDbEntity(objId, openMode));
}

//----------------------------------------------------------------
// Function : rxUtils::openAcDbEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbEntity*
rxUtils::openAcDbEntity(const AcDbObjectId& objId, AcDb::OpenMode openMode)
{
	AcDbEntity* obj;
	Acad::ErrorStatus es;

	es = acdbOpenAcDbEntity(obj, objId, openMode);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(NULL);
	}
	return(obj);
}

//----------------------------------------------------------------
// Function : rxUtils::openAcDbEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObject*
rxUtils::openAcDbObject(const AcDbObjectId& objId, AcDb::OpenMode openMode)
{
	AcDbObject* obj;
	Acad::ErrorStatus es;

	es = acdbOpenObject(obj, objId, openMode);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(NULL);
	}
	return(obj);
}

//----------------------------------------------------------------
// Function : rxUtils::objIdToEname
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::objIdToEname(const AcDbObjectId& objId, ads_name& ent)
{
	Acad::ErrorStatus es = acdbGetAdsName(ent, objId);
	ASSERT(es == Acad::eOk);
	if (es == Acad::eOk)
		rxUtils::errorMsg(es);

	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::enameToObjId
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::enameToObjId(ads_name ent, AcDbObjectId& objId)
{
	Acad::ErrorStatus es = acdbGetObjectId(objId, ent);
	ASSERT(es == Acad::eOk);
	if (es != Acad::eOk)
		rxUtils::errorMsg(es);
	
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::handleStrToObjId
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::handleStrToObjId(LPCTSTR handleStr, AcDbObjectId& objId, BOOL speak)
{
	ASSERT(handleStr != NULL);

	AcDbHandle objHandle(handleStr);
	Acad::ErrorStatus es;
	AcDbDatabase* pDb = acdbCurDwg();
	ASSERT(pDb != NULL);

	if (pDb == NULL)
		return(Acad::eInvalidInput);

	es = pDb->getAcDbObjectId(objId, Adesk::kFalse, objHandle);
	if (es != Acad::eOk) {
		if (speak) {
			rxUtils::errorMsg(es);
			ads_printf(_T("\nERROR: Could not translate handle to object Id."));
		}
		return(Acad::eInvalidInput);
	}
	else
		return(Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxUtils::objIdToHandleStr
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxUtils::objIdToHandleStr(const AcDbObjectId& objId, CString& str)
{
	AcDbObject* obj;
	Acad::ErrorStatus es;
	es = acdbOpenAcDbObject(obj, objId, AcDb::kForRead);
	if (es != Acad::eOk)
		str = ACDB_NULL_HANDLE;
	else {
		rxUtils::objToHandleStr(obj, str);
		obj->close();
	}
	return(str);
}

//----------------------------------------------------------------
// Function : rxUtils::cloneAndXformObjects
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::cloneAndXformObjects(const AcDbObjectId& entToClone,
								const AcDbObjectId& ownerBlockId,
								const AcGeMatrix3d& xformMat, BOOL debugSpeak)
{
	AcDbObjectIdArray objIdList;
	objIdList.append(entToClone);

	return(cloneAndXformObjects(objIdList, ownerBlockId, xformMat, debugSpeak));
}

//----------------------------------------------------------------
// Function : rxUtils::cloneAndXformObjects
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::cloneAndXformObjects(const AcDbObjectIdArray& entsToClone,
								const AcDbObjectId& ownerBlockId,
								const AcGeMatrix3d& xformMat, BOOL debugSpeak)
{
	AcDbIdMapping idMap;
	AcDbDatabase* db = acdbCurDwg();
	if (db == NULL)
		return(Acad::eInvalidInput);

	Acad::ErrorStatus es = db->deepCloneObjects(
				const_cast<AcDbObjectIdArray&>(entsToClone),
				const_cast<AcDbObjectId&>(ownerBlockId), idMap);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(es);
	}

	AcDbEntity* clonedEnt;
	AcDbIdPair idPair;
	AcDbIdMappingIter iter(idMap);
	for (iter.start(); !iter.done(); iter.next()) {
		if (!iter.getMap(idPair))
			return(Acad::eInvalidInput);

		if (idPair.isCloned()) {
			es = acdbOpenAcDbEntity(clonedEnt, idPair.value(), AcDb::kForWrite);
			if (es == Acad::eOk) {
				if (idPair.isPrimary()) {
					if (debugSpeak)
						ads_printf(_T("\nCloned And Transformed: %s"),
									rxUtils::objToClassStr(clonedEnt));
					clonedEnt->transformBy(xformMat);
				}
				else if (debugSpeak)
					ads_printf(_T("\nCloned: %s"),
								rxUtils::objToClassStr(clonedEnt));

				clonedEnt->close();
			}
			else
				rxUtils::errorMsg(es);
		}
	}
	return(Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxUtils::cloneObjects
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::cloneObjects(const AcDbObjectId& entToClone,
						const AcDbObjectId& ownerBlockId, BOOL debugSpeak)
{
	AcDbObjectIdArray objIdList;
	objIdList.append(entToClone);

	return(cloneObjects(objIdList, ownerBlockId, debugSpeak));
}

//----------------------------------------------------------------
// Function : rxUtils::cloneObjects
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::cloneObjects(const AcDbObjectIdArray& entsToClone,
						const AcDbObjectId& ownerBlockId, BOOL debugSpeak)
{
	AcDbIdMapping idMap;
	AcDbDatabase* db = acdbCurDwg();
	if (db == NULL)
		return(Acad::eInvalidInput);

	Acad::ErrorStatus es = db->deepCloneObjects(
				const_cast<AcDbObjectIdArray&>(entsToClone),
				const_cast<AcDbObjectId&>(ownerBlockId), idMap);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(es);
	}

	if (debugSpeak) {
		AcDbEntity* clonedEnt;
		AcDbIdPair idPair;
		AcDbIdMappingIter iter(idMap);
		for (iter.start(); !iter.done(); iter.next()) {
			if (!iter.getMap(idPair))
				return(Acad::eInvalidInput);

			if (idPair.isCloned()) {
				es = acdbOpenAcDbEntity(clonedEnt, idPair.value(), AcDb::kForWrite);
				if (es == Acad::eOk) {
					ads_printf(_T("\nCloned: %s"),
								rxUtils::objToClassStr(clonedEnt));
					clonedEnt->close();
				}
				else
					rxUtils::errorMsg(es);
			}
		}
	}
	return(Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxUtils::addTransientReactor
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addTransientReactor(const AcDbObjectId& objToAddTo, AcDbObjectReactor* objReactor)
{
	ASSERT(objReactor != NULL);

	AcDbObject* obj = openAcDbObject(objToAddTo, AcDb::kForWrite);
	if (obj != NULL) {
		obj->addReactor(objReactor);
		obj->close();
		return(Acad::eOk);
	}
	else
		return(Acad::eInvalidInput);
}

//----------------------------------------------------------------
// Function : rxUtils::transientReactorExists
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::transientReactorExists(AcDbObject* obj, AcDbObjectReactor* reactorPtr)
{
	void* pSomething;

	const AcDbVoidPtrArray* reactors = obj->reactors();
	if (reactors != NULL) {
		for (int i = 0; i<reactors->length(); i++) {
			pSomething = reactors->at(i);
			if (pSomething == static_cast<void*>(reactorPtr))
				return(TRUE);
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxUtils::plineHasWidth
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::plineHasWidth(const AcDb2dPolyline* pline)
{
	ASSERT(pline != NULL);

	AcDbObjectIterator* vertexIter = pline->vertexIterator();
	ASSERT(vertexIter != NULL);
	if (vertexIter == NULL)
		return(FALSE);

	AcDb2dVertex* vertex;
	for (; !vertexIter->done(); vertexIter->step()) {
		if (acdbOpenObject(vertex, vertexIter->objectId(), AcDb::kForRead) == Acad::eOk) {
			if (vertex->vertexType() != AcDb::k2dSplineCtlVertex) {
				if ((vertex->startWidth() != 0.0) || (vertex->endWidth() != 0.0)) {
					vertex->close();
					delete vertexIter;
					return(TRUE);		// bail out, we found what we needed
				}
			}
			vertex->close();
		}
	}
	delete vertexIter;
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxUtils::plineHasWidth
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::plineHasWidth(const AcDbPolyline* pline)
{
	double startWidth, endWidth;
	Acad::ErrorStatus es;

	for (unsigned int i=0; i<pline->numVerts(); i++) {
		es = pline->getWidthsAt(i, startWidth, endWidth);
		if (es == Acad::eOk) {
			if ((startWidth > 0.0) || (endWidth > 0.0)) {
				return(TRUE);
			}
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxUtils::plineHasWidth
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::plineHasWidth(const AcDbPolyline* pline, int startIndex, int numSegs)
{
	double startWidth, endWidth;
	Acad::ErrorStatus es;

	for (int i=startIndex; i<numSegs; i++) {
		es = pline->getWidthsAt(i, startWidth, endWidth);
		if (es == Acad::eOk) {
			if ((startWidth > 0.0) || (endWidth > 0.0)) {
				return(TRUE);
			}
		}
	}
	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxUtils::numSegments
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
int
rxUtils::numSegments(const AcDbPolyline* pline)
{
	ASSERT(pline != NULL);

	int numSegs;
	if (pline->isClosed())
		numSegs = pline->numVerts();
	else
		numSegs = pline->numVerts() - 1;

	if (numSegs < 0)
		numSegs = 0;

	return(numSegs);
}

//----------------------------------------------------------------
// Function : rxUtils::collectVertices
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::collectVertices(const AcDb2dPolyline* pline, AcGePoint3dArray& pts,
						   AcGeDoubleArray& bulges, BOOL asWcsPts)
{
	ASSERT(pline != NULL);
	ASSERT(pts.isEmpty() && bulges.isEmpty());

	AcDbObjectIterator* vertexIter = pline->vertexIterator();
	ASSERT(vertexIter != NULL);
	if (vertexIter == NULL)
		return;

	AcDb2dVertex* vertex;
	for (; !vertexIter->done(); vertexIter->step()) {
		if (acdbOpenObject(vertex, vertexIter->objectId(), AcDb::kForRead) == Acad::eOk) {
			if (vertex->vertexType() != AcDb::k2dSplineCtlVertex) {
				if (asWcsPts)
					pts.append(pline->vertexPosition(*vertex));		// returns WCS
				else
					pts.append(vertex->position());					// returns ECS
				bulges.append(vertex->bulge());
			}
			vertex->close();
		}
	}
	delete vertexIter;

	ASSERT(pts.isEmpty() == Adesk::kFalse);

	if (pline->isClosed()) {
		AcGePoint3d tmpPt = pts[0];		// get around Adesk dynamic array bug
		pts.append(tmpPt);
		bulges.append(0.0);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::collectVertices
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::collectVertices(const AcDb2dPolyline* pline, AcGePoint3dArray& pts,
						   AcDbIntArray& types, AcGeDoubleArray& bulges,
						   AcGeDoubleArray& startWidths, 
						   AcGeDoubleArray& endWidths, BOOL& hasWidth)
{
	ASSERT(pline != NULL);
	ASSERT(pts.isEmpty() && bulges.isEmpty());

	hasWidth = FALSE;

	AcDbObjectIterator* vertexIter = pline->vertexIterator();
	ASSERT(vertexIter != NULL);
	if (vertexIter == NULL)
		return;

	AcDb2dVertex* vertex;
	for (; !vertexIter->done(); vertexIter->step()) {
		if (acdbOpenObject(vertex, vertexIter->objectId(), AcDb::kForRead) == Acad::eOk) {
			if (vertex->vertexType() != AcDb::k2dSplineCtlVertex) {
				pts.append(pline->vertexPosition(*vertex));		// returns WCS
				bulges.append(vertex->bulge());
				startWidths.append(vertex->startWidth());
				endWidths.append(vertex->endWidth());

				if (vertex->startWidth() || vertex->endWidth())
					hasWidth = TRUE;
				types.append(vertex->vertexType());
			}
			vertex->close();
		}
	}
	delete vertexIter;

	ASSERT(pts.isEmpty() == Adesk::kFalse);

	if (pline->isClosed()) {
		AcGePoint3d tmpPt = pts[0];		// get around Adesk dynamic array bugs
		pts.append(tmpPt);

		bulges.append(0.0);

		int tmpType = types[0];
		types.append(tmpType);

		double tmpWidth = startWidths[0];
		startWidths.append(tmpWidth);

		tmpWidth = endWidths[0];
		endWidths.append(tmpWidth);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::collectVertices
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::collectVertices(const AcDb3dPolyline* pline, AcGePoint3dArray& pts)
{
	ASSERT(pline != NULL);
	ASSERT(pts.isEmpty());

	AcDbObjectIterator* vertexIter = pline->vertexIterator();
	ASSERT(vertexIter != NULL);
	if (vertexIter == NULL)
		return;

	AcDb3dPolylineVertex* vertex;
	for (; !vertexIter->done(); vertexIter->step()) {
		if (acdbOpenObject(vertex, vertexIter->objectId(), AcDb::kForRead) == Acad::eOk) {
			if (vertex->vertexType() != AcDb::k3dControlVertex)
				pts.append(vertex->position());
			vertex->close();
		}
	}
	delete vertexIter;

	ASSERT(pts.isEmpty() == Adesk::kFalse);

	if (pline->isClosed()) {
		AcGePoint3d tmpPt = pts[0];		// get around Adesk dynamic array bug
		pts.append(tmpPt);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::collectVertices
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::collectVertices(const AcDbPolyFaceMesh* pface, AcDbObjectIdArray& vfaces, AcGePoint3dArray& pts)
{
	AcDbObjectIterator*  vertexIter = pface->vertexIterator();
	if (vertexIter == NULL)
		return;

	AcDbFaceRecord* vface;
	AcDbPolyFaceMeshVertex* pfaceVertex;
	AcDbObject* obj;

	// walk through and seperate vfaces and vertices into two
	// seperate arrays
	Acad::ErrorStatus es;
	for (; !vertexIter->done(); vertexIter->step()) {
		es = acdbOpenObject(obj, vertexIter->objectId(), AcDb::kForRead);
	    if (es == Acad::eOk) {
			if ((vface = AcDbFaceRecord::cast(obj)) != NULL)
				vfaces.append(obj->objectId());
			else if ((pfaceVertex = AcDbPolyFaceMeshVertex::cast(obj)) != NULL)
				pts.append(pfaceVertex->position());
			else {
				ASSERT(0);
			}
			obj->close();
		}
		else
			rxUtils::errorMsg(es);
	}
	delete vertexIter;
}

//----------------------------------------------------------------
// Function : rxUtils::collectVertices
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::collectVertices(const AcDbPolygonMesh* pmesh, AcGePoint3dArray& pts,
						   int& mSize, int& nSize)
{
	AcDbObjectIterator*  vertexIter = pmesh->vertexIterator();
	if (vertexIter == NULL)
		return(FALSE);

	Acad::ErrorStatus es;
	AcDbPolygonMeshVertex* pVertex;
	AcGePoint3d tmpPt;

	if (pmesh->polyMeshType() == AcDb::kSimpleMesh) {
		mSize = pmesh->mSize();
		nSize = pmesh->nSize();
	}
	else {
		mSize = pmesh->mSurfaceDensity();
		nSize = pmesh->nSurfaceDensity();
	}

	int nCount = 0;
	int totalCount = 0;
	for (; !vertexIter->done(); vertexIter->step()) {
		es = acdbOpenObject(pVertex, vertexIter->objectId(), AcDb::kForRead);
	    if (es != Acad::eOk) {
			rxUtils::errorMsg(es);
			delete vertexIter;
			return(FALSE);
		}
		pts.append(pVertex->position());
		nCount++;
		totalCount++;
		if (nCount == nSize) {
			if (pmesh->isNClosed()) {
				tmpPt = pts[totalCount - nSize];		// work around adesk bug by making temp copy
				pts.append(tmpPt);
				totalCount++;
			}
			nCount = 0;
		}
	}
	delete vertexIter;

	if (pmesh->isNClosed())
		nSize++;
	if (pmesh->isMClosed()) {
		mSize++;
		for (int i=0; i<nSize; i++) {
			tmpPt = pts[i];		// work around adesk bug by making temp copy
			pts.append(tmpPt);	
		}
	}

	return(TRUE);
}

//----------------------------------------------------------------
// Function : rxUtils::isPaperSpace
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::isPaperSpace(AcDbDatabase* db, BOOL speakIfNotOk)
{
	if (db == NULL) {
		if ((db = acdbCurDwg()) == NULL)
			return(FALSE);
	}
	if (db->tilemode())
		return(FALSE);
	else {
			// have to check if current viewport is == 1
		int cvport;
		getSysVar(rxAcadVar::cvport, cvport);
		if (cvport == 1) {
			if (speakIfNotOk)
				rxUtils::alertBox(_T("This command is not allowed in Paper Space."));
			return(TRUE);
		}
		else
			return(FALSE);
	}
}

//----------------------------------------------------------------
// Function : rxUtils::transformToWcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::transformToWcs(AcDbEntity* ent)
{
	ASSERT(ent->isWriteEnabled());

	AcGeMatrix3d m;
	getUcsToWcsMatrix(m);
	Acad::ErrorStatus es = ent->transformBy(m);

	ASSERT(es == Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxUtils::transformUcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::transformToUcs(AcDbEntity* ent)
{
	ASSERT(ent->isWriteEnabled());

	AcGeMatrix3d m;
	getWcsToUcsMatrix(m);
	Acad::ErrorStatus es = ent->transformBy(m);

	ASSERT(es == Acad::eOk);
}

//----------------------------------------------------------------
// Function : rxUtils::getUcsXAxis
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGeVector3d
rxUtils::getUcsXAxis(AcDbDatabase* pDb)
{
	// get pointer to current database if there isn't one already
	if (pDb == NULL) {
		pDb = acdbCurDwg();
		if (pDb == NULL)
			return(AcGeVector3d::kXAxis);
	}
	return(pDb->ucsxdir());
}

//----------------------------------------------------------------
// Function : rxUtils::getUcsYAxis
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGeVector3d
rxUtils::getUcsYAxis(AcDbDatabase* pDb)
{
	// get pointer to current database if there isn't one already
	if (pDb == NULL) {
		pDb = acdbCurDwg();
		if (pDb == NULL)
			return(AcGeVector3d::kYAxis);
	}
	return(pDb->ucsydir());
}

//----------------------------------------------------------------
// Function : rxUtils::getUcsZAxis
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGeVector3d
rxUtils::getUcsZAxis(AcDbDatabase* pDb)
{
	// get pointer to current database if there isn't one already
	if (pDb == NULL) {
		pDb = acdbCurDwg();
		if (pDb == NULL)
			return(AcGeVector3d::kZAxis);
	}

	AcGeVector3d x = pDb->ucsxdir();
	AcGeVector3d y = pDb->ucsydir();
	return(x.crossProduct(y));
}

//----------------------------------------------------------------
// Function : rxUtils::getUcsPlane
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGePlane
rxUtils::getUcsPlane(AcDbDatabase* pDb)
{
	// get pointer to current database if there isn't one already
	if (pDb == NULL) {
		pDb = acdbCurDwg();
		if (pDb == NULL) {
			AcGePlane ucsPlane(AcGePoint3d::kOrigin, AcGeVector3d::kIdentity);
			return(ucsPlane);
		}
	}

	AcGePlane ucsPlane(pDb->ucsorg(), pDb->ucsxdir(), pDb->ucsydir());
	return(ucsPlane);
}

//----------------------------------------------------------------
// Function : rxUtils::getUcsToWcsMatrix
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getUcsToWcsMatrix(AcGeMatrix3d& m, AcDbDatabase* pDb)
{
	// get pointer to current database if there isn't one already
	if (pDb == NULL) {
		pDb = acdbCurDwg();
		if (pDb == NULL) {
			m = AcGeMatrix3d::kIdentity;
			return;
		}
	}

	AcGeVector3d x = pDb->ucsxdir();
	AcGeVector3d y = pDb->ucsydir();
	AcGeVector3d z = x.crossProduct(y);

	m.setCoordSystem(pDb->ucsorg(), x, y, z);
}

//----------------------------------------------------------------
// Function : rxUtils::getWcsToUcsMatrix
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getWcsToUcsMatrix(AcGeMatrix3d& m, AcDbDatabase* pDb)
{
	getUcsToWcsMatrix(m, pDb);
	m.invert();
}

//----------------------------------------------------------------
// Function : rxUtils::getUcsToWcsOriginMatrix
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getUcsToWcsOriginMatrix(AcGeMatrix3d& m,
								   const AcGePoint3d& wcsBasePt, AcDbDatabase* pDb)
{
	// get pointer to current database if there isn't one already
	if (pDb == NULL) {
		pDb = acdbCurDwg();
		if (pDb == NULL) {
			m = AcGeMatrix3d::kIdentity;
			return;
		}
	}

	AcGeVector3d x = pDb->ucsxdir();
	AcGeVector3d y = pDb->ucsydir();
	AcGeVector3d z = x.crossProduct(y);
	AcGePoint3d origin = pDb->ucsorg() + wcsBasePt.asVector();

	m.setToAlignCoordSys(origin, x, y, z,
			AcGePoint3d::kOrigin, AcGeVector3d::kXAxis,
			AcGeVector3d::kYAxis, AcGeVector3d::kZAxis);
}

//----------------------------------------------------------------
// Function : rxUtils::getEcsPlane
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getEcsPlane(const AcGeVector3d& entNormal, AcGePlane& ecsPlane)
{
	AcGeMatrix3d ecsMat;
	getEcsToWcsMatrix(AcGePoint3d::kOrigin, entNormal, ecsMat);

	AcGePoint3d origin;
	AcGeVector3d xAxis, yAxis, zAxis;
	ecsMat.getCoordSystem(origin, xAxis, yAxis, zAxis);
	ecsPlane.set(origin, xAxis, yAxis);
}

//----------------------------------------------------------------
// Function : rxUtils::getEcsPlane
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getEcsPlane(const AcGePoint3d& origin,
					   const AcGeVector3d& entNormal, AcGePlane& ecsPlane,
					   AcGeVector3d& ecsXAxis)
{
	AcGeMatrix3d ecsMat;
	getEcsToWcsMatrix(origin, entNormal, ecsMat);

	AcGePoint3d tmpOrigin;
	AcGeVector3d yAxis, zAxis;
	ecsMat.getCoordSystem(tmpOrigin, ecsXAxis, yAxis, zAxis);
	ecsPlane.set(tmpOrigin, ecsXAxis, yAxis);
}

//----------------------------------------------------------------
// Function : rxUtils::getEcsXAxis
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getEcsXAxis(const AcGeVector3d& ecsZAxis, AcGeVector3d& xAxis)
{
	AcGeMatrix3d arbMat;
	getEcsToWcsMatrix(AcGePoint3d::kOrigin, ecsZAxis, arbMat);

	AcGePoint3d origin;
	AcGeVector3d yAxis, zAxis;

	arbMat.getCoordSystem(origin, xAxis, yAxis, zAxis);	// return xAxis;
}

//----------------------------------------------------------------
// Function : rxUtils::getEcsToWcsMatrix
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::getEcsToWcsMatrix(const AcGePoint3d& origin,
						   const AcGeVector3d& zAxis, AcGeMatrix3d& mat)
{
	const double kArbBound = 0.015625;         //  1/64th

		// short circuit if in WCS already
	if (zAxis == AcGeVector3d::kZAxis) {
		mat.setToIdentity();
		return;
	}

	AcGeVector3d xAxis, yAxis;

	ASSERT(zAxis.isUnitLength());

    if ((fabs(zAxis.x) < kArbBound) && (fabs(zAxis.y) < kArbBound))
        xAxis = AcGeVector3d::kYAxis.crossProduct(zAxis);
    else
        xAxis = AcGeVector3d::kZAxis.crossProduct(zAxis);

	xAxis.normalize();
	yAxis = zAxis.crossProduct(xAxis);
	yAxis.normalize();

	mat.setCoordSystem(AcGePoint3d::kOrigin, xAxis, yAxis, zAxis);
}

//----------------------------------------------------------------
// Function : rxUtils::wcsToUcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGePoint3d
rxUtils::wcsToUcs(const AcGePoint3d& pt)
{
	AcGeMatrix3d m;

	getWcsToUcsMatrix(m);
	return(m * pt);
}

//----------------------------------------------------------------
// Function : rxUtils::wcsToUcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGeVector3d
rxUtils::wcsToUcs(const AcGeVector3d& vec)
{
	AcGeMatrix3d m;

	getWcsToUcsMatrix(m);

	AcGeVector3d newv = vec;
	newv.transformBy(m);

	return(newv);
}

//----------------------------------------------------------------
// Function : rxUtils::wcsToUcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::wcsToUcs(AcGePoint3dArray& ptArray)
{
	AcGeMatrix3d m;
	getWcsToUcsMatrix(m);

	int len = ptArray.length();
	for (int i=0; i<len; i++)
		ptArray[i] = m * ptArray[i];
}

//----------------------------------------------------------------
// Function : rxUtils::ucsToWcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGePoint3d
rxUtils::ucsToWcs(const AcGePoint3d& pt)
{
	AcGeMatrix3d m;

	getUcsToWcsMatrix(m);
	return(m * pt);
}

//----------------------------------------------------------------
// Function : rxUtils::ucsToWcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGeVector3d
rxUtils::ucsToWcs(const AcGeVector3d& vec)
{
	AcGeMatrix3d m;

	getUcsToWcsMatrix(m);

	AcGeVector3d newv = vec;
	newv.transformBy(m);

	return(newv);
}

//----------------------------------------------------------------
// Function : rxUtils::ucsToWcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::ucsToWcs(AcGePoint3dArray& ptArray)
{
	AcGeMatrix3d m;
	getUcsToWcsMatrix(m);

	int len = ptArray.length();
	for (int i=0; i<len; i++)
		ptArray[i] = m * ptArray[i];
}

//----------------------------------------------------------------
// Function : rxUtils::ecsToWcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGePoint3d
rxUtils::ecsToWcs(const AcGePoint3d& pt, const AcGeVector3d& entNormal)
{
	AcGeMatrix3d m;
	getEcsToWcsMatrix(AcGePoint3d::kOrigin, entNormal, m);

	return(m * pt);
}

//----------------------------------------------------------------
// Function : rxUtils::ecsToWcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGeVector3d
rxUtils::ecsToWcs(const AcGeVector3d& vec, const AcGeVector3d& entNormal)
{
	AcGeMatrix3d m;
	getEcsToWcsMatrix(AcGePoint3d::kOrigin, entNormal, m);

	return(m * vec);
}

//----------------------------------------------------------------
// Function : rxUtils::dcsToUcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGePoint3d
rxUtils::dcsToUcs(const AcGePoint2d& pt)
{
	resbuf fromRb, toRb;
	ads_point newPt;

	fromRb.restype = RTSHORT;
	fromRb.resval.rint = AcDb::kCurDisplayCS;

	toRb.restype = RTSHORT;
	toRb.resval.rint = AcDb::kUserCS;

	short result = ads_trans(asDblArray(pt), &fromRb, &toRb, FALSE, newPt);
	ASSERT(result == RTNORM);

	return(asPnt3d(newPt));
}

//----------------------------------------------------------------
// Function : rxUtils::ucsToDcs
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcGePoint2d
rxUtils::ucsToDcs(const AcGePoint3d& pt)
{
	resbuf fromRb, toRb;
	ads_point newPt;

	fromRb.restype = RTSHORT;
	fromRb.resval.rint = AcDb::kUserCS;

	toRb.restype = RTSHORT;
	toRb.resval.rint = AcDb::kCurDisplayCS;

	short result = ads_trans(asDblArray(pt), &fromRb, &toRb, FALSE, newPt);
	ASSERT(result == RTNORM);

	return(asPnt2d(newPt));
}

//----------------------------------------------------------------
// Function : rxUtils::getRegularDictionaryId
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectId
rxUtils::getRegularDictionaryId(LPCTSTR dictName, BOOL createIfNotFound, AcDbDatabase* db)
{
	AcDbObjectId dictId  = AcDbObjectId::kNull;

		// get the root dir for this database
	AcDbDictionary* rootDict = openRootDictionary(AcDb::kForRead, db);
	if (rootDict == NULL)
		return(dictId);

		// try to first open for read and see if it is already there
	AcDbDictionary*	dict;
	dict = openDictionaryForRead(dictName, rootDict);
	if (dict) {
		dictId = dict->objectId();
		dict->close();
	}
	else {	// the dictionary has not yet been created
		if (createIfNotFound) {
			if (rootDict->upgradeOpen() == Acad::eOk) {
				dict = openDictionaryForWrite(dictName, TRUE, rootDict);
				if (dict) {
					dictId = dict->objectId();
					dict->close();
				}
			}
		}
	}
	rootDict->close();	// don't need it anymore!
	return(dictId);
}

//----------------------------------------------------------------
// Function : rxUtils::openRootDictionary
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openRootDictionary(AcDb::OpenMode mode, AcDbDatabase* db)
{
	if (db == NULL)
		db = acdbCurDwg();

	AcDbDictionary* rootDict = NULL;
	if (db) {
		Acad::ErrorStatus es = db->getNamedObjectsDictionary(rootDict, mode);
		if (es != Acad::eOk)
			rxUtils::errorMsg(es);
	}
	return(rootDict);
}

//----------------------------------------------------------------
// Function : rxUtils::getRootDictionaryId
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectId
rxUtils::getRootDictionaryId(AcDbDatabase* db)
{
	if (db == NULL) {
		db = acdbCurDwg();
		if (db == NULL)
			return(AcDbObjectId::kNull);
	}

	return(db->namedObjectsDictionaryId());
}

//----------------------------------------------------------------
// Function : rxUtils::openDictionaryForRead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openDictionaryForRead(LPCTSTR dictName, AcDbDatabase* db)
{
	AcDbDictionary* dict = NULL;
	AcDbDictionary* rootDict = openRootDictionary(AcDb::kForRead, db);
	if (rootDict) {
		dict = openDictionaryForRead(dictName, rootDict);
		rootDict->close();
	}
	return(dict);
}

//----------------------------------------------------------------
// Function : rxUtils::openDictionaryForRead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openDictionaryForRead(LPCTSTR dictName, const AcDbObjectId& parentDictId)
{
	ASSERT(dictName != NULL);
	if (parentDictId == AcDbObjectId::kNull)
		return(NULL);

		// figure out what parent directory they want
	AcDbDictionary* parentDict;
	Acad::ErrorStatus es = acdbOpenObject(parentDict, parentDictId, AcDb::kForRead);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(NULL);
	}

	AcDbDictionary* dict = openDictionaryForRead(dictName, parentDict);
	parentDict->close();
	return(dict);
}

//----------------------------------------------------------------
// Function : rxUtils::openDictionaryForRead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openDictionaryForRead(LPCTSTR dictName, AcDbDictionary* parentDict)
{
	ASSERT(dictName != NULL);
	ASSERT(parentDict != NULL);

		// get the dictionary that we are looking for
	AcDbObject* obj;
	Acad::ErrorStatus es = parentDict->getAt(dictName, obj, AcDb::kForRead);

	if (es == Acad::eOk)
		return(AcDbDictionary::cast(obj));
	else
		return(NULL);
}

//----------------------------------------------------------------
// Function : rxUtils::openDictionaryForWrite
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openDictionaryForWrite(LPCTSTR dictName, BOOL createIfNotFound, AcDbDatabase* db)
{
	AcDbDictionary* dict = NULL;
	AcDbDictionary* rootDict = openRootDictionary(AcDb::kForWrite, db);
	if (rootDict) {
		dict = openDictionaryForWrite(dictName, createIfNotFound, rootDict);
		rootDict->close();
	}
	return(dict);
}

//----------------------------------------------------------------
// Function : rxUtils::openDictionaryForWrite
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openDictionaryForWrite(LPCTSTR dictName, BOOL createIfNotFound, const AcDbObjectId& parentDictId)
{
	ASSERT(dictName != NULL);
	if (parentDictId == AcDbObjectId::kNull)
		return(NULL);

		// figure out what parent directory they want
	AcDbDictionary* parentDict;
	Acad::ErrorStatus es = acdbOpenObject(parentDict, parentDictId, AcDb::kForWrite);
	if (es != Acad::eOk) {
		rxUtils::errorMsg(es);
		return(NULL);
	}

	AcDbDictionary* dict = openDictionaryForWrite(dictName, createIfNotFound, parentDict);
	parentDict->close();
	return(dict);
}

//----------------------------------------------------------------
// Function : rxUtils::openDictionaryForWrite
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openDictionaryForWrite(LPCTSTR dictName, BOOL createIfNotFound, AcDbDictionary* parentDict)
{
	ASSERT(dictName != NULL);
	ASSERT(parentDict != NULL);
	ASSERT(parentDict->isWriteEnabled());	// make sure parent is open for write

	AcDbDictionary* dict = NULL;
	AcDbObject* obj;
	Acad::ErrorStatus es;

		// get the dictionary that we are looking for
	es = parentDict->getAt(dictName, obj, AcDb::kForWrite);
	if (es == Acad::eOk) {
		dict = AcDbDictionary::cast(obj);
	}
	else if (es == Acad::eKeyNotFound) {
		if (createIfNotFound) {
			dict = new AcDbDictionary;
			AcDbObjectId dictId;
			es = parentDict->setAt(dictName, dict, dictId);
			if (es != Acad::eOk) {
				rxUtils::errorMsg(es);
				CString str;
				str.Format(_T("Could not create new dictionary \"%s\"."), dictName);
				rxUtils::stopAlertBox(str);
				delete dict;
				dict = NULL;
			}
		}
	}
	else {
		rxUtils::errorMsg(es);
	}

	return(dict);
}

//----------------------------------------------------------------
// Function : rxUtils::collectDictionaryEntryNames
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::collectDictionaryEntryNames(const AcDbObjectId& dictId, rxStrList& names)
{
	AcDbDictionary* dict;
	Acad::ErrorStatus es;
	es = acdbOpenObject(dict, dictId, AcDb::kForRead);
	if (es == Acad::eOk) {
		collectDictionaryEntryNames(dict, names);
		dict->close();
	}
}

//----------------------------------------------------------------
// Function : rxUtils::collectDictionaryEntryNames
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::collectDictionaryEntryNames(AcDbDictionary* dict, rxStrList& names)
{
	ASSERT(dict != NULL);

		// get an iterator over this dictionary
	AcDbDictionaryIterator* dictIter = dict->newIterator();
	ASSERT(dictIter != NULL);

		// walk dictionary and just collect all the names
		// of the entries
	for (; !dictIter->done(); dictIter->next())
		names.Insert(dictIter->name());

	delete dictIter;
	dict->close();
}

//----------------------------------------------------------------
// Function : rxUtils::lockUpDictEntryName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::lookUpDictEntryName(const AcDbObjectId& objId, CString& entryName)
{
	BOOL retCode = FALSE;
	AcDbObject* obj;

	Acad::ErrorStatus es = acdbOpenAcDbObject(obj, objId, AcDb::kForRead);
	if (es == Acad::eOk) {
		AcDbDictionary* dict;
		es = acdbOpenObject(dict, obj->ownerId(), AcDb::kForRead);
		if (es == Acad::eOk) {
			TCHAR* name = NULL;
			if (dict->nameAt(objId, name) == Acad::eOk) {
				entryName = name;
				retCode = TRUE;
				free(name);
			}
			dict->close();
		}
		obj->close();		
	}
	return(retCode);
}

//----------------------------------------------------------------
// Function : rxUtils::openExtDictForRead
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openExtDictForRead(const AcDbObject* obj)
{
	ASSERT(obj != NULL);

		// Get extension dicitonary object Id
	Acad::ErrorStatus es;
	AcDbObjectId extDictId = obj->extensionDictionary();
	if (extDictId == AcDbObjectId::kNull)
		return(NULL);

		// Open the dictionary
	AcDbDictionary* extDict;
	es = acdbOpenObject(extDict, extDictId, AcDb::kForRead);
	if (es != Acad::eOk) {
		ASSERT(0);
		return(NULL);
	}

	return(extDict);
}

//----------------------------------------------------------------
// Function : rxUtils::openExtDictForWrite
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbDictionary*
rxUtils::openExtDictForWrite(AcDbObject* obj, BOOL createIfNotFound)
{
	ASSERT(obj != NULL);
	ASSERT(obj->isWriteEnabled());

		// Get extension dicitonary object Id, if it doesn't
		// exist yet, make it if asked for
	Acad::ErrorStatus es;
	AcDbObjectId extDictId = obj->extensionDictionary();
	if (extDictId == AcDbObjectId::kNull) {
		if (createIfNotFound) {
			es = obj->createExtensionDictionary();
			ASSERT(es == Acad::eOk);
			if (es != Acad::eOk) {
				rxUtils::errorAlert(es);
				return(NULL);
			}
			if ((extDictId = obj->extensionDictionary()) == AcDbObjectId::kNull) {
				rxUtils::stopAlertBox(_T("ERROR: Could not create an extension dictionary."));
				return(NULL);
			}
		}
		else
			return(NULL);
	}
		// Open the dictionary
	AcDbDictionary* extDict;
	es = acdbOpenObject(extDict, extDictId, AcDb::kForWrite);
	if (es != Acad::eOk) {
		ASSERT(0);
		return(NULL);
	}

	return(extDict);
}

//----------------------------------------------------------------
// Function : rxUtils::symbolIdToName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::symbolIdToName(const AcDbObjectId& symbolId, CString& name)
{
		// shouldn't happen usually, but some debugging routines
		// want to print out this info
	if (symbolId == AcDbObjectId::kNull) {
		name = _T("AcDbObjectId::kNull");
		return(Acad::eNullObjectId);
	}
		// get symbol name from symbol table record
	AcDbSymbolTableRecord* tblRec;
	Acad::ErrorStatus es;
	es = acdbOpenObject(tblRec, symbolId, AcDb::kForRead);
	if (es == Acad::eOk) {
		TCHAR* locName;
		tblRec->getName(locName);
		name = locName;
		free(locName);
		tblRec->close();
	}
	else {
		rxUtils::errorMsg(es);
		es = Acad::eInvalidInput;
	}
	
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::mlineStyleidToName
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::mlineStyleIdToName(const AcDbObjectId& mlineStyleId, CString& name)
{
		// get symbol name from symbol table record
	AcDbMlineStyle* mlineStyle;
	Acad::ErrorStatus es;
	es = acdbOpenObject(mlineStyle, mlineStyleId, AcDb::kForRead);
	if (es == Acad::eOk) {
		name = mlineStyle->name();
		mlineStyle->close();
	}
	else {
		rxUtils::errorMsg(es);
		es = Acad::eInvalidInput;
	}

	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::nameToSymbolId
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name,
						  AcDbObjectId& recordId, AcDbDatabase* db)
{
	AcDbSymbolTable* symTbl;
	if ((symTbl = openSymbolTable(symTblClass, AcDb::kForRead, db)) == NULL)
		return(Acad::eInvalidInput);

	Acad::ErrorStatus es;
	es = symTbl->getAt(name, recordId);
	symTbl->close();
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::symbolExists
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxUtils::symbolExists(AcRxClass* symTblClass, LPCTSTR name, AcDbDatabase* db)
{
	AcDbSymbolTable* symTbl;
	if ((symTbl = openSymbolTable(symTblClass, AcDb::kForRead, db)) == NULL)
		return(FALSE);

	BOOL symExists = symTbl->has(name);
	symTbl->close();
	return(symExists);
}

//----------------------------------------------------------------
// Function : rxUtils::openSymbolTable
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbSymbolTable*
rxUtils::openSymbolTable(AcRxClass* symTblClass,
						   AcDb::OpenMode mode, AcDbDatabase* db)
{
		// if they didn't pass in a specific database, use the current one
	if (db == NULL) {
		db = acdbCurDwg();
		if (db == NULL)
			return(NULL);
	}

	AcDbSymbolTable* symTbl = NULL;
	Acad::ErrorStatus es;

	if (symTblClass == AcDbBlockTableRecord::desc()) {
		AcDbBlockTable* blkTbl;
		es = db->getBlockTable(blkTbl, mode);
		symTbl = blkTbl;
	}
	else if (symTblClass == AcDbDimStyleTableRecord::desc()) {
		AcDbDimStyleTable* dimTbl;
		es = db->getDimStyleTable(dimTbl, mode);
		symTbl = dimTbl;
	}
	else if (symTblClass == AcDbLayerTableRecord::desc()) {
		AcDbLayerTable* layerTbl;
		es = db->getLayerTable(layerTbl, mode);
		symTbl = layerTbl;
	}
	else if (symTblClass == AcDbLinetypeTableRecord::desc()) {
		AcDbLinetypeTable* ltypeTbl;
		es = db->getLinetypeTable(ltypeTbl, mode);
		symTbl = ltypeTbl;
	}
	else if (symTblClass == AcDbTextStyleTableRecord::desc()) {
		AcDbTextStyleTable* textTbl;
		es = db->getTextStyleTable(textTbl, mode);
		symTbl = textTbl;
	}
	else if (symTblClass == AcDbRegAppTableRecord::desc()) {
		AcDbRegAppTable* appTbl;
		es = db->getRegAppTable(appTbl, mode);
		symTbl = appTbl;
	}
	else if (symTblClass == AcDbUCSTableRecord::desc()) {
		AcDbUCSTable* ucsTbl;
		es = db->getUCSTable(ucsTbl, mode);
		symTbl = ucsTbl;
	}
	else if (symTblClass == AcDbViewTableRecord::desc()) {
		AcDbViewTable* viewTbl;
		es = db->getViewTable(viewTbl, mode);
		symTbl = viewTbl;
	}
	else if (symTblClass == AcDbViewportTableRecord::desc()) {
		AcDbViewportTable* vportTbl;
		es = db->getViewportTable(vportTbl, mode);
		symTbl = vportTbl;
	}
	else
		es = Acad::eInvalidInput;	// passed in a class type that is illegal

	ASSERT(es == Acad::eOk);	// should never fail!
	if (es != Acad::eOk) {
		rxUtils::errorAlert(es);
		return(NULL);
	}
	else
		return(symTbl);
}

//----------------------------------------------------------------
// Function : rxUtils::collectSymbolIds
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::collectSymbolIds(AcRxClass* symTblClass,
							AcDbObjectIdArray& objIds, AcDbDatabase* db)
{
	Acad::ErrorStatus retCode = Acad::eInvalidInput;

	AcDbSymbolTable* symTbl = openSymbolTable(symTblClass, AcDb::kForRead, db);
	if (symTbl != NULL) {
			// get an iterator over this symbol Table
		AcDbSymbolTableIterator* tblIter;
		if (symTbl->newIterator(tblIter) == Acad::eOk) {
				// walk table and just collect all the objIds
				// of the entries
			Acad::ErrorStatus es;
			AcDbObjectId tblRecId;
			for (; !tblIter->done(); tblIter->step()) {
				es = tblIter->getRecordId(tblRecId);
				if (es == Acad::eOk)
					objIds.append(tblRecId);
			}
			delete tblIter;
			retCode = Acad::eOk;
		}
		symTbl->close();
	}
	return(retCode);
}

//----------------------------------------------------------------
// Function : rxUtils::addNewSymbolAndClose
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addNewSymbolAndClose(AcDbSymbolTable* symTbl,
								AcDbSymbolTableRecord* newRecord)
{
	Acad::ErrorStatus es;

	es = symTbl->add(newRecord);
	if (es == Acad::eOk)
		newRecord->close();
	else
		delete newRecord;
	
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::openLayerTable
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbLayerTable*
rxUtils::openLayerTable(AcDb::OpenMode mode, AcDbDatabase* db)
{
	AcDbLayerTable* layerTbl;
	Acad::ErrorStatus es;
	if (db == NULL) {
		db = acdbCurDwg();
		if (db == NULL)
			return(NULL);
	}

	es = db->getLayerTable(layerTbl, mode);
	ASSERT(es == Acad::eOk);	// should never fail!
	if (es != Acad::eOk) {
		rxUtils::errorAlert(es);
		return(NULL);
	}
	else
		return(layerTbl);
}

//----------------------------------------------------------------
// Function : rxUtils::addNewLayer
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addNewLayer(LPCTSTR layerName, AcDbDatabase* db)
{
	AcDbObjectId layerId;

	// if layer already exists, then just return
	AcDbLayerTable* layTbl = openLayerTable(AcDb::kForRead, db);
	if (layTbl->has(layerName)) {
		rxSymTbl::getLayerTableRecord(layerId, layerName);
		acdbCurDwg()->setClayer(layerId);

		layTbl->close();
		return(Acad::eOk);
	}
		// upgrade to write
	Acad::ErrorStatus es = layTbl->upgradeOpen();
	if (es != Acad::eOk) {
		ASSERT(0);
		layTbl->close();
		return(es);
	}
		// make sure the name gets set ok
	AcDbLayerTableRecord* newRec = new AcDbLayerTableRecord;
	es = newRec->setName(layerName);
	if (es != Acad::eOk) {
		delete newRec;
		layTbl->close();
		return(Acad::eInvalidInput);
	}
		// look up value for default linetype CONTINUOUS,
		// AcDbLayerTableRecord doesn't set this automatically
	AcDbObjectId ltypeId;
	if (rxUtils::nameToSymbolId(AcDbLinetypeTableRecord::desc(),
					rxAcadString::continuous, ltypeId, db) == Acad::eOk) {
		newRec->setLinetypeObjectId(ltypeId);
	}

	es = layTbl->add(newRec);
	if (es != Acad::eOk)
		delete newRec;
	else
		newRec->close();

	layTbl->close();

	rxSymTbl::getLayerTableRecord(layerId, layerName);
	acdbCurDwg()->setClayer(layerId);

	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::openBlockTable
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbBlockTable*
rxUtils::openBlockTable(AcDb::OpenMode mode, AcDbDatabase* db)
{
	AcDbBlockTable* blkTbl;
	Acad::ErrorStatus es;
	if (db == NULL) {
		db = acdbCurDwg();
		if (db == NULL)
			return(NULL);
	}

	es = db->getBlockTable(blkTbl, mode);
	ASSERT(es == Acad::eOk);	// should never fail!
	if (es != Acad::eOk) {
		rxUtils::errorAlert(es);
		return(NULL);
	}
	else
		return(blkTbl);
}

//----------------------------------------------------------------
// Function : rxUtils::defineNewBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::defineNewBlock(LPCTSTR blkName, AcDbBlockTableRecord*& newBlkRec,
							AcDbObjectId& newBlkRecId, AcDbDatabase* db)
{
	AcDbBlockTable* blkTbl = openBlockTable(AcDb::kForWrite, db);
	if (blkTbl == NULL)
		return(Acad::eInvalidInput);

	Acad::ErrorStatus es;

		// if this block already exists, erase its contents first
	if (blkTbl->getAt(blkName, newBlkRec, AcDb::kForWrite) == Acad::eOk) {
		newBlkRecId = newBlkRec->objectId();
		AcDbBlockTableRecordIterator* iter;
		es = newBlkRec->newIterator(iter);
		if (es != Acad::eOk) {
			rxUtils::errorMsg(es);
			newBlkRec->close();
		}
		else {
			AcDbEntity* ent;
			for (; !iter->done(); iter->step()) {
				if (iter->getEntity(ent, AcDb::kForWrite) == Acad::eOk) {
					ent->erase();
					ent->close();
				}
			}
			delete iter;
		}
	}
	else {	// create a new block table record and add it to the block table
		newBlkRec = new AcDbBlockTableRecord;
		newBlkRec->setPathName(rxAcadString::nullStr);	// constructor doesn't do it properly

		es = newBlkRec->setName(blkName);
		if (es == Acad::eOk)
			es = blkTbl->add(newBlkRecId, newBlkRec);

		if (es != Acad::eOk) {
			rxUtils::errorMsg(es);
			delete newBlkRec;
		}
	}

	blkTbl->close();	// doesn't need to be open anymore
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::defineNewBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::defineNewBlock(LPCTSTR blkName, AcDbBlockTableRecord*& newBlkRec, AcDbDatabase* db)
{
	AcDbObjectId newBlkRecId;
	return(defineNewBlock(blkName, newBlkRec, newBlkRecId, db));
}

//----------------------------------------------------------------
// Function : rxUtils::defineNewBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::defineNewBlock(LPCTSTR blkName, AcDbObjectId& newBlkRecId, AcDbDatabase* db)
{
	AcDbBlockTableRecord* newBlkRec;
	Acad::ErrorStatus es = defineNewBlock(blkName, newBlkRec, newBlkRecId, db);
	if (es == Acad::eOk)
		newBlkRec->close();
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::defineNewAnonymousBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::defineNewAnonymousBlock(AcDbBlockTableRecord*& newBlkRec,
								   AcDbObjectId& newBlkRecId, AcDbDatabase* db)
{
	Acad::ErrorStatus es;

	AcDbBlockTable* blkTbl = openBlockTable(AcDb::kForWrite, db);
	if (blkTbl == NULL)
		return(Acad::eInvalidInput);

	newBlkRec = new AcDbBlockTableRecord;
	newBlkRec->setPathName(rxAcadString::nullStr);	// constructor doesn't do it properly

	es = newBlkRec->setName(_T("*U"));
	if (es == Acad::eOk)
		es = blkTbl->add(newBlkRecId, newBlkRec);

	if (es != Acad::eOk) {	// make sure everything went ok
		rxUtils::errorMsg(es);
		delete newBlkRec;
		newBlkRec = NULL;	// don't let caller get bad value
	}

	blkTbl->close();	// doesn't need to be open anymore
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::defineNewAnonymousBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::defineNewAnonymousBlock(AcDbBlockTableRecord*& newBlkRec, AcDbDatabase* db)
{
	AcDbObjectId newBlkRecId;
	return(defineNewAnonymousBlock(newBlkRec, newBlkRecId, db));
}

//----------------------------------------------------------------
// Function : rxUtils::defineNewAnonymousBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::defineNewAnonymousBlock(AcDbObjectId& newBlkRecId, AcDbDatabase* db)
{
	AcDbBlockTableRecord* newBlkRec;
	Acad::ErrorStatus es = defineNewAnonymousBlock(newBlkRec, newBlkRecId, db);
	if (es == Acad::eOk)
		newBlkRec->close();
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::openBlockDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::openBlockDef(LPCTSTR blkName, AcDbBlockTableRecord*& blkRec,
						AcDb::OpenMode mode, AcDbDatabase* db)
{
	ASSERT(blkName != NULL);

	Acad::ErrorStatus es;
	AcDbBlockTable* blkTbl;

	if ((blkTbl = openBlockTable(mode, db)) == NULL)
		return(Acad::eInvalidInput);

		// open named block
	es = blkTbl->getAt(blkName, blkRec, mode);
	if (es != Acad::eKeyNotFound)
		rxUtils::errorMsg(es);		// print error message if its an unexpected error

	blkTbl->close();	// doesn't need to be open anymore
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::openModelSpaceBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbBlockTableRecord*
rxUtils::openModelSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* db)
{
	AcDbBlockTableRecord* blkRec;

	if (openBlockDef(ACDB_MODEL_SPACE, blkRec, mode, db) != Acad::eOk)
		return(NULL);
	else
		return(blkRec);
}

//----------------------------------------------------------------
// Function : rxUtils::openPaperSpaceBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbBlockTableRecord*
rxUtils::openPaperSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* db)
{
	AcDbBlockTableRecord* blkRec;

	if (openBlockDef(ACDB_PAPER_SPACE, blkRec, mode, db) != Acad::eOk)
		return(NULL);
	else
		return(blkRec);
}

//----------------------------------------------------------------
// Function : rxUtils::openCurrentSpaceBlock
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbBlockTableRecord*
rxUtils::openCurrentSpaceBlock(AcDb::OpenMode mode)
{
	AcDbBlockTableRecord* blkRec;
	TCHAR* blkName;

	AcDbDatabase* db = acdbCurDwg();

	if (rxUtils::isPaperSpace(db))
		blkName = ACDB_PAPER_SPACE;
	else
		blkName = ACDB_MODEL_SPACE;

	if (openBlockDef(blkName, blkRec, mode, db) != Acad::eOk)
		return(NULL);
	else
		return(blkRec);
}

//----------------------------------------------------------------
// Function : rxUtils::addToModelSpace
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToModelSpace(AcDbEntity* newEnt, AcDbDatabase* db)
{
	AcDbObjectId objId;
	Acad::ErrorStatus es = addToModelSpace(objId, newEnt, db);

	return es;
}

//----------------------------------------------------------------
// Function : rxUtils::addToModelSpace
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToModelSpace(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db)
{
	ASSERT(newEnt != NULL);

	AcDbBlockTableRecord* blkRec = openModelSpaceBlock(AcDb::kForWrite, db);

	ASSERT(blkRec != NULL);

	if (blkRec == NULL)
		return(Acad::eInvalidInput);

		// append new entity to model space block
	Acad::ErrorStatus es = blkRec->appendAcDbEntity(objId, newEnt);
	if (es != Acad::eOk) {
		ads_printf(_T("\nERROR: Could not append entity to ModelSpace."));
		rxUtils::errorMsg(es);
	}

	blkRec->close();
	return(es);	
}

//----------------------------------------------------------------
// Function : rxUtils::addToPaperSpace
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToPaperSpace(AcDbEntity* newEnt, AcDbDatabase* db)
{
	AcDbObjectId objId;
	Acad::ErrorStatus es = addToPaperSpace(objId, newEnt, db);

	return es;
}

//----------------------------------------------------------------
// Function : rxUtils::addToPaperSpace
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToPaperSpace(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db)
{
	ASSERT(newEnt != NULL);

	AcDbBlockTableRecord* blkRec = openPaperSpaceBlock(AcDb::kForWrite, db);

	ASSERT(blkRec != NULL);

	if (blkRec == NULL)
		return(Acad::eInvalidInput);

		// append new entity to paper space block
	Acad::ErrorStatus es = blkRec->appendAcDbEntity(objId, newEnt);
	if (es != Acad::eOk) {
		ads_printf(_T("\nERROR: Could not append entity to PaperSpace."));
		rxUtils::errorMsg(es);
	}

	blkRec->close();
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::addToModelSpaceAndClose
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToModelSpaceAndClose(AcDbEntity* newEnt, AcDbDatabase* db)
{
	AcDbObjectId objId;
	Acad::ErrorStatus es = addToModelSpaceAndClose(objId, newEnt, db);

	return es;
}

//----------------------------------------------------------------
// Function : rxUtils::addToModelSpaceAndClose
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToModelSpaceAndClose(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db)
{
	Acad::ErrorStatus es;

	es = addToModelSpace(objId, newEnt, db);
	if (es == Acad::eOk)
		newEnt->close();
	else
		delete newEnt;

	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::addToPaperSpaceAndClose
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToPaperSpaceAndClose(AcDbEntity* newEnt, AcDbDatabase* db)
{
	AcDbObjectId objId;
	Acad::ErrorStatus es = addToPaperSpaceAndClose(objId, newEnt, db);

	return es;
}

//----------------------------------------------------------------
// Function : rxUtils::addToPaperSpaceAndClose
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToPaperSpaceAndClose(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db)
{
	Acad::ErrorStatus es;

	es = addToPaperSpace(objId, newEnt, db);
	if (es == Acad::eOk)
		newEnt->close();
	else
		delete newEnt;

	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::addToCurrentSpace
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToCurrentSpace(AcDbEntity* newEnt)
{
	ASSERT(newEnt != NULL);

	AcDbBlockTableRecord* blkRec = openCurrentSpaceBlock(AcDb::kForWrite);

	ASSERT(blkRec != NULL);

	if (blkRec == NULL)
		return(Acad::eInvalidInput);

		// append new entity to current space block
	Acad::ErrorStatus es = blkRec->appendAcDbEntity(newEnt);
	if (es != Acad::eOk) {
		ads_printf(_T("\nERROR: Could not add new entity to current space."));
		rxUtils::errorMsg(es);
	}

	blkRec->close();
	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::addToCurrentSpaceAndClose
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::addToCurrentSpaceAndClose(AcDbEntity* newEnt)
{
	Acad::ErrorStatus es;

	es = addToCurrentSpace(newEnt);
	if (es == Acad::eOk)
		newEnt->close();
	else
		delete newEnt;

	return(es);
}

//----------------------------------------------------------------
// Function : rxUtils::getLayerIdFromString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getLayerIdFromString(const TCHAR* str, AcDbObjectId& objId)
{
	Acad::ErrorStatus es;
 
    // Get the table of currently loaded layers
    //
    AcDbLayerTable *pLayerTable;
    es = acdbCurDwg()->getLayerTable(pLayerTable, AcDb::kForRead);
    if (es != Acad::eOk)
        return es;
 
    // Get the id of the layer with the name that 'str'
    // contains.
    //
    es = pLayerTable->getAt(str, objId, Adesk::kTrue);
 
    es = pLayerTable->close();
 
    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::getLinetypeIdFromString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getLinetypeIdFromString(const TCHAR* str, AcDbObjectId& objId)
{
	Acad::ErrorStatus es;
 
    // Get the table of currently loaded linetypes
    //
    AcDbLinetypeTable *pLinetypeTable;
    es = acdbCurDwg()->getLinetypeTable(pLinetypeTable, AcDb::kForRead);
    if (es != Acad::eOk)
        return es;
 
    // Get the id of the linetype with the name that
    // 'str' contains.
    //
    es = pLinetypeTable->getAt(str, objId, Adesk::kTrue);
 
    es = pLinetypeTable->close();
 
    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::getTextStyleIdFromString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getTextStyleIdFromString(const TCHAR* str, AcDbObjectId& objId)
{
	Acad::ErrorStatus es;
 
    // Get the table of currently loaded textstyles
    //
    AcDbTextStyleTable *pTextStyleTable;
    es = acdbCurDwg()->getTextStyleTable(pTextStyleTable, AcDb::kForRead);
    if (es != Acad::eOk)
        return es;
 
    // Get the id of the textstyles with the name that
    // 'str' contains.
    //
    es = pTextStyleTable->getAt(str, objId, Adesk::kTrue);
 
    es = pTextStyleTable->close();
 
    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::getTextStyle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::getTextStyle(AcGiTextStyle& newStyle, const AcDbObjectId styleId)
{
    AcDbTextStyleTableRecord *oldStyle;
    Acad::ErrorStatus es;
	
	es = acdbOpenAcDbObject((AcDbObject *&)oldStyle, styleId, AcDb::kForRead);
    if (es == Acad::eOk) {
        TCHAR *tmpStr = (TCHAR*)acdbAlloc(80 * sizeof(TCHAR));	//-- by iknow... 2006.5.10 --//
        if ((es = oldStyle->fileName(tmpStr)) != Acad::eOk) {
			if (tmpStr != NULL)
				acdbFree(tmpStr);
            oldStyle->close();
            return es;
        }
        newStyle.setFileName(tmpStr);
        if (tmpStr != NULL)
			acdbFree(tmpStr);

		tmpStr = (TCHAR*)acdbAlloc(80 * sizeof(TCHAR));	//-- by iknow... 2006.5.10 --//
        if ((es = oldStyle->bigFontFileName(tmpStr)) != Acad::eOk) {
            if (tmpStr != NULL)
				acdbFree(tmpStr);
			oldStyle->close();
            return es;
        }
        newStyle.setBigFontFileName(tmpStr);
		if (tmpStr != NULL)
			acdbFree(tmpStr);

        newStyle.setTextSize(oldStyle->textSize());
        newStyle.setXScale(oldStyle->xScale());
        newStyle.setObliquingAngle(oldStyle->obliquingAngle());

        oldStyle->close();
        newStyle.loadStyleRec();
    }

    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::scanPline
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus 
rxUtils::scanPline(AcDb2dPolyline* pline, AcGePoint3dArray& points, AcGeDoubleArray& bulges)
{
	Acad::ErrorStatus es = Acad::eOk;

    AcDb2dVertex* vert   = NULL;
    AcDbObjectId vId;

    AcDbObjectIterator *vIter;
    vIter = pline->vertexIterator();

    for (; !vIter->done(); vIter->step()) {
		vId = vIter->objectId();

		Acad::ErrorStatus stat = pline->openVertex(vert, vId, AcDb::kForRead);
		if (stat != Acad::eOk)
			ads_printf(_T("%s"), acadErrorStatusText(stat));	//-- by iknow... 2006.5.2 --//

		points.append(vert->position());
		bulges.append(vert->bulge());
    }

    delete vIter;
    
    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::scanPline
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus
rxUtils::scanPline(AcDb3dPolyline* pline, AcGePoint3dArray& points)
{
	Acad::ErrorStatus es = Acad::eOk;

    AcDb3dPolylineVertex* vert = NULL;
    AcDbObjectId vId;

    AcDbObjectIterator *vIter;
    vIter = pline->vertexIterator();

    for (; !vIter->done(); vIter->step()) {
		vId = vIter->objectId();

		Acad::ErrorStatus stat = pline->openVertex(vert, vId, AcDb::kForRead);
		if (stat != Acad::eOk)
			ads_printf(_T("%s"), acadErrorStatusText(stat));	//-- by iknow... 2006.5.2 --//

		points.append(vert->position());
    }

    delete vIter;
    
    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::makeArc
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Acad::ErrorStatus 
rxUtils::makeArc(const AcGePoint3d pt1, const AcGePoint3d pt2, double bulge,
				 const AcGeVector3d entNorm, AcGeCircArc3d& arc)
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
    AcGePoint3d startPnt((arc2d.startPoint())[X], (arc2d.startPoint())[Y], pt1[Z]);
    AcGePoint3d endPnt((arc2d.endPoint())[X], (arc2d.endPoint())[Y], pt1[Z]);

    // If the arc is CW, flip the normal.
    AcGeVector3d norm;

    if (arc2d.startAng() > arc2d.endAng()) 
		norm.set(0, 0, -1);
    else 
		norm.set(0, 0, 1);
    
    double incAng = fabs(arc2d.endAng() - arc2d.startAng());

    // Transform all the data to WCS.
	rxUtils::ecsToWcs(asDblArray(center), asDblArray(center), asDblArray(entNorm),
		Adesk::kFalse);
	rxUtils::ecsToWcs(asDblArray(startPnt), asDblArray(startPnt), asDblArray(entNorm),
		Adesk::kFalse);
	rxUtils::ecsToWcs(asDblArray(endPnt), asDblArray(endPnt), asDblArray(entNorm),
		Adesk::kFalse);
	rxUtils::ecsToWcs(asDblArray(norm), asDblArray(norm), asDblArray(entNorm),
		Adesk::kTrue);

    arc.set(center, norm, norm.perpVector(), (startPnt - center).length(), 0, incAng);

    return es;
}

//----------------------------------------------------------------
// Function : rxUtils::drag
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxUtils::drag(ads_name ssGrp, int nCursor, int nMode, 
			  const AcGePoint3d basePt, AcGePoint3d& nextPt)
{
	int rc;

	nextPt = basePt;

	__rxBasePt[X] = basePt.x; __rxBasePt[Y] = basePt.y; __rxBasePt[Z] = basePt.z;

	ads_initget(0,NULL);
	rxIdentInit(__rxMatrix);

	switch(nMode) {
	case rxDefs::kDragMove:
		rc = ads_draggen(ssGrp, _T("\n>> Next point : "), nCursor, rxDragMove, __rxNextPt);
		break;
	case rxDefs::kDragScale:
		rc = ads_draggen(ssGrp, _T("\n>> Next point : "), nCursor, rxDragScale, __rxNextPt);		
		break;
	case rxDefs::kDragRotateX:
		rc = ads_draggen(ssGrp, _T("\n>> Next point : "), nCursor, rxDragRotateX, __rxNextPt);
		break;
	case rxDefs::kDragRotateY:
		rc = ads_draggen(ssGrp, _T("\n>> Next point : "), nCursor, rxDragRotateY, __rxNextPt);
		break;
	case rxDefs::kDragRotateZ:
		rc = ads_draggen(ssGrp, _T("\n>> Next point : "), nCursor, rxDragRotateZ, __rxNextPt);
		break;
	}
	
	if (rc == RTNORM) {
		ads_xformss(ssGrp, __rxMatrix);
		rxDragMatXPt(__rxMatrix, __rxBasePt, __rxBasePt);
		rxDragMatIdent(__rxMatrix);

		nextPt = asPnt3d(__rxNextPt);
	}
	
	return;
}

/*----------------------------------------------------------------------------*/
int rxDragMove(ads_point pt,ads_matrix mat)
{
   ads_point tp;

   rxIdentInit(__rxMatrix);

   rxDragSubVec(pt, __rxBasePt, tp);
   rxDragMatXVec(mat, tp, tp);
   mat[X][T] = tp[X]; 
   mat[Y][T] = tp[Y]; 
   mat[Z][T] = tp[Z];
   memcpy(__rxMatrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int rxDragScale(ads_point pt,ads_matrix mat)
{
   ads_real dist;
   ads_point tp;

   dist = rxDragDist(pt, __rxBasePt);
   if(dist < 0.0001) 
	   dist=0.0001;
   rxDragMatScale(dist, dist, dist, mat);
   rxDragMatXVec(mat, __rxBasePt, tp);
   rxDragSubVec(__rxBasePt, tp, tp);
   mat[X][T] = tp[X];
   mat[Y][T] = tp[Y];
   mat[Z][T] = tp[Z];
   memcpy(__rxMatrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int rxDragRotateX(ads_point pt,ads_matrix mat)
{
   int axis = X;
   ads_point tp;
   ads_real ang;

   rxDragSubVec(pt, __rxBasePt, tp);
   ang = ads_angle(__rxBasePt, pt);
   rxDragMatRot(ang, axis, mat);
   rxDragMatXVec(mat, __rxBasePt, tp);
   rxDragSubVec(__rxBasePt, tp, tp);
   mat[X][T] = tp[X];
   mat[Y][T] = tp[Y];
   mat[Z][T] = tp[Z];
   memcpy(__rxMatrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int rxDragRotateY(ads_point pt,ads_matrix mat)
{
   int axis = Y;
   ads_point tp;
   ads_real ang;

   rxDragSubVec(pt, __rxBasePt, tp);
   ang = ads_angle(__rxBasePt, pt);
   rxDragMatRot(ang, axis, mat);
   rxDragMatXVec(mat, __rxBasePt, tp);
   rxDragSubVec(__rxBasePt, tp, tp);
   mat[X][T] = tp[X];
   mat[Y][T] = tp[Y];
   mat[Z][T] = tp[Z];
   memcpy(__rxMatrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
int rxDragRotateZ(ads_point pt,ads_matrix mat)
{
   int axis = Z;
   ads_point tp;
   ads_real ang;

   rxDragSubVec(pt, __rxBasePt, tp);
   ang = ads_angle(__rxBasePt, pt);
   rxDragMatRot(ang, axis, mat);
   rxDragMatXVec(mat, __rxBasePt, tp);
   rxDragSubVec(__rxBasePt, tp, tp);
   mat[X][T] = tp[X];
   mat[Y][T] = tp[Y];
   mat[Z][T] = tp[Z];
   memcpy(__rxMatrix, mat, sizeof(ads_matrix));
   
   return RTNORM;
}

/*----------------------------------------------------------------------------*/
void rxIdentInit(ads_matrix id)
{
	int i,j;

	for(i=0;i<=3;i++)
		for(j=0;j<=3;j++)
			id[i][j] = 0.0;
	for(i=0;i<=3;i++)
		id[i][i]=1.0;
}

/*----------------------------------------------------------------------------*/
void rxDragMatIdent(ads_matrix matrix)
{
    ads_matrix ads_identmat;
    memcpy(matrix, ads_identmat, sizeof(ads_matrix));
}

/*----------------------------------------------------------------------------*/
void rxDragSubVec(ads_point pt1,ads_point pt2,ads_point dp)
{
    dp[X] = pt1[X] - pt2[X];
    dp[Y] = pt1[Y] - pt2[Y];
    dp[Z] = pt1[Z] - pt2[Z];
}

/*----------------------------------------------------------------------------*/
ads_real rxDragFabsv(ads_point pt)
{
    return sqrt(pt[X]*pt[X] + pt[Y]*pt[Y] + pt[Z]*pt[Z]);
}

/*----------------------------------------------------------------------------*/
ads_real rxDragDist(ads_point p1, ads_point p2)
{
    ads_point pd;

    rxDragSubVec(p1, p2, pd);
   
	return rxDragFabsv(pd);
}

/*----------------------------------------------------------------------------*/
void rxDragMatIxlate(ads_point vec, ads_matrix result)
{
    rxDragMatIdent(result);
    
	result[X][T] = - vec[X];
    result[Y][T] = - vec[Y];
    result[Z][T] = - vec[Z];
}

/*----------------------------------------------------------------------------*/
void rxDragMatRot(ads_real angle, int axis, ads_matrix m)
{
    int axp1, axp2;

    axp1 = (axis + 1) % 3;
    axp2 = (axis + 2) % 3;
    rxDragMatIdent(m);
    m[axp1][axp1] = m[axp2][axp2] = cos(angle);
    m[axp1][axp2] = -(m[axp2][axp1] = sin(angle));
}

/*----------------------------------------------------------------------------*/
void rxDragMatScale(ads_real xscale, ads_real yscale, ads_real zscale, ads_matrix m)
{
    rxDragMatIdent(m);
    
	m[X][X] = xscale;
    m[Y][Y] = yscale;
    m[Z][Z] = zscale;
}

/*----------------------------------------------------------------------------*/
void rxDragMatXPt(ads_matrix mat, ads_point pin, ads_point pout)
{
    int i;
    ads_point temp;

    for (i = X; i <= Z; i++)
        temp[i] = mat[i][X] * pin[X] + mat[i][Y] * pin[Y] + mat[i][Z] * pin[Z] + mat[i][T];
    memcpy(pout, temp, sizeof(ads_point));
}

/*----------------------------------------------------------------------------*/
void rxDragMatXVec(ads_matrix mat, ads_point pin, ads_point pout)
{
    int i;
    ads_point temp;

    for (i = X; i <= Z; i++)
        temp[i] = mat[i][X] * pin[X] + mat[i][Y] * pin[Y] + mat[i][Z] * pin[Z]; 
    memcpy(pout, temp, sizeof(ads_point));
}

/*----------------------------------------------------------------------------*/
void rxDragMatXMat(ads_matrix mata, ads_matrix matb, ads_matrix matout)
{
    ads_matrix t;
    int i, j, k;
    ads_real sum;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            sum = 0.0;
            for (k=0; k<4; k++)
                sum += mata[i][k] * matb[k][j];
            t[i][j] = sum;
        }
    memcpy(matout, t, sizeof(ads_matrix));
}

//----------------------------------------------------------------
// Function : rxUtils::getColorByLayer
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
Adesk::UInt16
rxUtils::getColorByLayer(const CString strLayer)
{
	if (!rxSymTbl::isLayerTable((LPCTSTR)strLayer)) {
		ads_printf(_T("\n>> 레이어가 존재하지 않습니다."));
		return -1;
	}

	AcDbLayerTableRecord* pRecord;
	rxSymTbl::getLayerTableRecord(pRecord, (LPCTSTR)strLayer);
	AcCmColor color = pRecord->color();
	pRecord->close();

	return color.colorIndex();
}

LPCTSTR
rxUtils::lineWeightTypeToStr(AcDb::LineWeight type, CString& str)
{
	if (type == AcDb::kLnWt000)
		str = _T("0.00 mm");
	else if (type == AcDb::kLnWt005)
		str = _T("0.05 mm");
	else if (type == AcDb::kLnWt009)
		str = _T("0.09 mm");
	else if (type == AcDb::kLnWt013)
		str = _T("0.13 mm");
	else if (type == AcDb::kLnWt015)
		str = _T("0.15 mm");
	else if (type == AcDb::kLnWt018)
		str = _T("0.18 mm");
	else if (type == AcDb::kLnWt020)
		str = _T("0.20 mm");
	else if (type == AcDb::kLnWt025)
		str = _T("0.25 mm");
	else if (type == AcDb::kLnWt030)
		str = _T("0.30 mm");
	else if (type == AcDb::kLnWt035)
		str = _T("0.35 mm");
	else if (type == AcDb::kLnWt040)
		str = _T("0.40 mm");
	else if (type == AcDb::kLnWt050)
		str = _T("0.50 mm");
	else if (type == AcDb::kLnWt053)
		str = _T("0.53 mm");
	else if (type == AcDb::kLnWt060)
		str = _T("0.60 mm");
	else if (type == AcDb::kLnWt070)
		str = _T("0.70 mm");
	else if (type == AcDb::kLnWt080)
		str = _T("0.80 mm");
	else if (type == AcDb::kLnWt090)
		str = _T("0.90 mm");
	else if (type == AcDb::kLnWt100)
		str = _T("1.00 mm");
	else if (type == AcDb::kLnWt106)
		str = _T("1.06 mm");
	else if (type == AcDb::kLnWt120)
		str = _T("1.20 mm");
	else if (type == AcDb::kLnWt140)
		str = _T("1.40 mm");
	else if (type == AcDb::kLnWt158)
		str = _T("1.58 mm");
	else if (type == AcDb::kLnWt200)
		str = _T("2.00 mm");
	else if (type == AcDb::kLnWt211)
		str = _T("2.11 mm");
	else if (type == AcDb::kLnWtByLayer)
		str = _T("ByLayer");
	else if (type == AcDb::kLnWtByBlock)
		str = _T("ByBlock");
	else if (type == AcDb::kLnWtByLwDefault)
		str = _T("ByLwDefault");
	else {
		ASSERT(0);
		str = _T("*Unknown*");
	}

	return str;
}