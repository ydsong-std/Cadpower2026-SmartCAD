#include "stdafx.h"	//-- by iknow... 2004.01.28 --//
#include <math.h>
#include "xac.h"
#include "imgdef.h"		// AcDbRasterImageDef and reactors, 	
#include "imgent.h"		// AcDbRasterImage
#include "imgvars.h"	// AcDbRasterVariables


#define ROUND(a)    ((a>0)? floor(a+0.5): ceil(a-0.5))

//-- by iknow... 2006.5.25 --//
#define ROUNDN(a,n) (ROUND(a*pow((double)10,n))/pow((double)10,n))
//#define ROUNDN(a,n) (ROUND(a*pow(10,n))/pow(10,n))


typedef struct{
	Resbuf	blipmode;
	Resbuf	cmdecho;	
	Resbuf	cecolor;
	Resbuf	celtype;
	Resbuf	clayer;
	Resbuf	cmddia;
	Resbuf  filedia;
	Resbuf	orthomode;
	Resbuf	osmode;
	Resbuf  snapmode;
}SYSVAR_DATA;

CString	__xacLayer=_T("0");
int		__xacColor=BYLAYER;
CString __xacLtype=_T("Bylayer");
CString __xacTextStyle=_T("STANDARD");

int sa_u2w(ads_point p1, ads_point p2);
int sa_w2u(ads_point p1, ads_point p2);
void __getEntProp(BOOL mode,int& colorIndex,CString& lineType,CString& layer);

SYSVAR_DATA __xacSysVar;
typedef struct resbuf resb;

void xacBackupSysVar()
{
	acdbCurDwg()->disableUndoRecording(Adesk::kTrue);
	ads_getvar(_T("BLIPMODE"),  &__xacSysVar.blipmode);
	ads_getvar(_T("CMDECHO"),	&__xacSysVar.cmdecho);
//	ads_getvar("CECOLOR",   &__xacSysVar.cecolor);
//	ads_getvar("CELTYPE",   &__xacSysVar.celtype);
//	ads_getvar("CLAYER",	&__xacSysVar.clayer);
//	ads_getvar("CMDDIA",	&__xacSysVar.cmddia);
//	ads_getvar("FILEDIA",	&__xacSysVar.filedia);
	ads_getvar(_T("ORTHOMODE"), &__xacSysVar.orthomode);
	ads_getvar(_T("OSMODE"),	&__xacSysVar.osmode);
//	ads_getvar("SNAPMODE",  &__xacSysVar.snapmode);

	xacSetVarInt(_T("BLIPMODE"),0);
	xacSetVarInt(_T("CMDECHO"), 0);
//	xacSetVarInt("CMDDIA",  0);
//	xacSetVarInt("FILEDIA", 0);
	acdbCurDwg()->disableUndoRecording(Adesk::kFalse);
}


void xacRestoreSysVar()
{
	acdbCurDwg()->disableUndoRecording(Adesk::kTrue);
	ads_setvar(_T("BLIPMODE"),  &__xacSysVar.blipmode);
	ads_setvar(_T("CMDECHO"),	&__xacSysVar.cmdecho);
//	ads_setvar("CECOLOR",   &__xacSysVar.cecolor);
//	ads_setvar("CELTYPE",   &__xacSysVar.celtype);
//	ads_setvar("CLAYER",	&__xacSysVar.clayer);
//	ads_setvar("CMDDIA",	&__xacSysVar.cmddia);
//	ads_setvar("FILEDIA",	&__xacSysVar.filedia);
	ads_setvar(_T("ORTHOMODE"), &__xacSysVar.orthomode);
	ads_setvar(_T("OSMODE"),	&__xacSysVar.osmode);
//	ads_setvar("SNAPMODE",  &__xacSysVar.snapmode);
	acdbCurDwg()->disableUndoRecording(Adesk::kFalse);
}

void xacInit()
{
	xacSetVarInt(_T("CMDECHO"), 0);
	xacUndoBegin();

	ads_getvar(_T("BLIPMODE"),  &__xacSysVar.blipmode);
	ads_getvar(_T("CMDECHO"),	&__xacSysVar.cmdecho);
	ads_getvar(_T("CECOLOR"),   &__xacSysVar.cecolor);
	ads_getvar(_T("CELTYPE"),   &__xacSysVar.celtype);
	ads_getvar(_T("CLAYER"),	&__xacSysVar.clayer);
	ads_getvar(_T("CMDDIA"),	&__xacSysVar.cmddia);
	ads_getvar(_T("FILEDIA"),	&__xacSysVar.filedia);
	ads_getvar(_T("ORTHOMODE"), &__xacSysVar.orthomode);
	ads_getvar(_T("OSMODE"),	&__xacSysVar.osmode);

	xacSetVarInt(_T("BLIPMODE"),0);
	xacSetVarInt(_T("CMDECHO"), 0);
	xacSetVarInt(_T("OSMODE"), 0);
	xacSetVarInt(_T("ORTHOMODE"), 0);

}

void xacReset()
{
	ads_setvar(_T("BLIPMODE"),  &__xacSysVar.blipmode);
	ads_setvar(_T("CMDECHO"),	&__xacSysVar.cmdecho);
	ads_setvar(_T("CECOLOR"),   &__xacSysVar.cecolor);
	ads_setvar(_T("CELTYPE"),   &__xacSysVar.celtype);
	ads_setvar(_T("CLAYER"),	&__xacSysVar.clayer);
	ads_setvar(_T("CMDDIA"),	&__xacSysVar.cmddia);
	ads_setvar(_T("FILEDIA"),	&__xacSysVar.filedia);
	ads_setvar(_T("ORTHOMODE"), &__xacSysVar.orthomode);
	ads_setvar(_T("OSMODE"),	&__xacSysVar.osmode);

	xacUndoEnd();
}

int xacGetVarInt(const TCHAR* sym)
{
	Resbuf rb;
	ads_getvar(sym, &rb);

	return rb.resval.rint;	
}

double xacGetVarDouble(const TCHAR* sym)
{
	Resbuf rb;
	ads_getvar(sym, &rb);

	return rb.resval.rreal;	
}

void xacSetVarInt(const TCHAR* sym,int val)
{
	Resbuf rb;
	
	rb.restype=RTSHORT;
	rb.resval.rint=(short)val;
	ads_setvar(sym, &rb);
}


CString	xacGetVarStr(const TCHAR* sym)
{
	CString strVer;
	Resbuf rb;

	ads_getvar(sym, &rb);
	
	strVer = rb.resval.rstring;	// x64...
	return strVer;	
}

void xacSetVarStr(const TCHAR* sym,const TCHAR* val)
{
	CString strVer;
	Resbuf rb;

	rb.restype=RTSTR;
	rb.resval.rstring=(TCHAR*)val;
	ads_setvar(sym,&rb);
}


void xacUndoBegin(void)
{
	ads_command(RTSTR,_T("undo"),RTSTR,_T("G"),RTNONE);
}
void xacUndoEnd(void)
{
	ads_command(RTSTR,_T("undo"),RTSTR,_T("E"),RTNONE);
}

void xacUndoOne(void)
{
	ads_command(RTSTR,_T("UNDO"),RTSHORT,1,RTNONE);
}


void xacSetEntProp(CString layerName,int color,CString ltypeName)
{
	__xacLayer=layerName;
	__xacColor=color;
	__xacLtype=ltypeName;
}




void xacSetLayer(CString layerName)
{
	__xacLayer=layerName;
}

void xacSetColor(int color)
{
	__xacColor=color;
}

void xacSetLinetype(CString ltypeName)
{
	__xacLtype=ltypeName;
}

void xacSetTextStyle(CString textStyle)
{
	__xacTextStyle=textStyle;
}


void xacCreateLayer(CString layerName,int colorIndex,CString ltypeName)
{
    AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForWrite);
	
	AcDbObjectId layerId;
	if(pLayerTable->has((LPCTSTR)layerName)==Adesk::kTrue){
		pLayerTable->close();
		return;
	}
	

    AcDbLayerTableRecord *pLayerTableRecord = new AcDbLayerTableRecord;
    pLayerTableRecord->setName((LPCTSTR)layerName);

	AcCmColor cmColor;
	cmColor.setColorIndex(colorIndex);
	pLayerTableRecord->setColor(cmColor);

    AcDbLinetypeTable *pLinetypeTbl;
    acdbCurDwg()->getLinetypeTable(pLinetypeTbl,AcDb::kForRead);

    AcDbObjectId ltypeObjId;
    pLinetypeTbl->getAt(ltypeName, ltypeObjId);
	pLinetypeTbl->close();

    pLayerTableRecord->setLinetypeObjectId(ltypeObjId);

    pLayerTable->add(pLayerTableRecord);	
    pLayerTable->close();
    pLayerTableRecord->close();

}

AcGeVector3d xacNormalVector()
{
	AcGeVector3d x = acdbCurDwg()->ucsxdir();
    AcGeVector3d y = acdbCurDwg()->ucsydir();
    AcGeVector3d normalVec = x.crossProduct(y);

	return normalVec;
}

AcDbObjectId xacCreatePoint(AcGePoint3d& pt,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;

	AcDbPoint *pPoint = new AcDbPoint(pt);
	
	__getEntProp(mode,colorIndex,lineType,layer);

	pPoint->setLayer((LPCTSTR)layer);
	pPoint->setColorIndex(colorIndex);
	pPoint->setLinetype(lineType);

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId ptId;

	pBlockTableRecord->appendAcDbEntity(ptId, pPoint);
    pBlockTableRecord->close();
    pPoint->close();

    return ptId;
}

AcDbObjectId xacCreateLine(AcGePoint3d& startPt,AcGePoint3d& endPt,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;

	AcDbLine *pLine = new AcDbLine(startPt, endPt);
	
	__getEntProp(mode,colorIndex,lineType,layer);

	pLine->setLayer((LPCTSTR)layer);
	pLine->setColorIndex(colorIndex);
	pLine->setLinetype(lineType);

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId lineId;

	pBlockTableRecord->appendAcDbEntity(lineId, pLine);
    pBlockTableRecord->close();
    pLine->close();

    return lineId;
}


AcDbObjectId xacCreateCircle(AcGePoint3d& center,double radius,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;

    AcGeVector3d normal(0.0, 0.0, 1.0);
    AcDbCircle *pCirc = new AcDbCircle(center, normal, radius);

	__getEntProp(mode,colorIndex,lineType,layer);
	pCirc->setLayer((LPCTSTR)layer);
	pCirc->setColorIndex(colorIndex);
	pCirc->setLinetype(lineType);

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId circleId;

    pBlockTableRecord->appendAcDbEntity(circleId, pCirc);

    pBlockTableRecord->close();
    pCirc->close();

    return circleId;
}

AcDbObjectId xacCreateArc(AcGePoint3d& pt1,AcGePoint3d& pt2,AcGePoint3d& pt3,BOOL mode)
{
	double sang,eang;
	AcGeCircArc3d arc(pt1,pt2,pt3);
	AcDbObjectId objId;

	sang=xacAngle(arc.center(),pt1);
	eang=xacAngle(arc.center(),pt3);
	//objId=xacCreateArc(arc.center(),arc.radius(),arc.startAng(),arc.endAng(),mode);
	
	if(xacCheckSide(pt1,pt3,pt2)==XAC_RIGHT_SIDE){		
		objId=xacCreateArc(arc.center(),arc.radius(),sang,eang,mode);
	}
	else {		
		objId=xacCreateArc(arc.center(),arc.radius(),eang,sang,mode);
	}

	return objId;
}

AcDbObjectId xacCreateArc(AcGePoint3d& center,double radius,double startAngle,double endAngle,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;

    AcDbArc *pArc = new AcDbArc(center, radius,startAngle,endAngle);

	__getEntProp(mode,colorIndex,lineType,layer);

	pArc->setLayer((LPCTSTR)layer);
	pArc->setColorIndex(colorIndex);
	pArc->setLinetype(lineType);

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId arcId;

    pBlockTableRecord->appendAcDbEntity(arcId, pArc);

    pBlockTableRecord->close();
    pArc->close();

    return arcId;
}

AcDbObjectId xacCreateEllipse(AcGeEllipArc3d els,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;

	double ratio;

	ratio=els.minorRadius()/els.majorRadius();
	AcDbEllipse *pEllipse = new AcDbEllipse(els.center(), els.normal(), els.majorAxis(),ratio);
	
	__getEntProp(mode,colorIndex,lineType,layer);

	pEllipse->setLayer((LPCTSTR)layer);
	pEllipse->setColorIndex(colorIndex);
	pEllipse->setLinetype(lineType);

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId ellipseId;

    pBlockTableRecord->appendAcDbEntity(ellipseId, pEllipse);

    pBlockTableRecord->close();
    pEllipse->close();

    return ellipseId;

}

AcDbObjectId xacCreateEllipse(AcGePoint3d center,double rx,double ry,double ang,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;

	AcGeVector3d normal=xacNormalVector();
	AcGePoint3d pt;
	AcGeVector3d mAxis;

	xacPolar(center,ang,rx,pt);
	mAxis=pt-center;

	AcDbEllipse *pEllipse = new AcDbEllipse(center, normal, mAxis,ry/rx);
	
	__getEntProp(mode,colorIndex,lineType,layer);

	pEllipse->setLayer((LPCTSTR)layer);
	pEllipse->setColorIndex(colorIndex);
	pEllipse->setLinetype(lineType);

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId ellipseId;

    pBlockTableRecord->appendAcDbEntity(ellipseId, pEllipse);

    pBlockTableRecord->close();
    pEllipse->close();

    return ellipseId;
}

/*
hmode
    AcDb::kTextLeft
	AcDb::kTextCenter
	AcDb::kTextRight
	AcDb::kTextAlign
	AcDb::kTextMid
	AcDb::kTextFit

vmode:
    AcDb::kTextBase
	AcDb::kTextBottom
	AcDb::kTextVertMid
	AcDb::kTextTop
*/
AcDbObjectId xacCreateText(AcGePoint3d& ipt,const TCHAR* text,double height,double ang,BOOL mode,AcDb::TextHorzMode hmode,AcDb::TextVertMode vmode)
{
	int colorIndex;
	CString layer,lineType;

    AcDbText *pText = new AcDbText(ipt, text);

	__getEntProp(mode,colorIndex,lineType,layer);

	pText->setLayer((LPCTSTR)layer);
	pText->setColorIndex(colorIndex);
	pText->setLinetype(lineType);
	pText->setHeight(height);
	pText->setRotation(ang);
	pText->setHorizontalMode(hmode);
	pText->setVerticalMode(vmode);
	pText->setAlignmentPoint(ipt);
	
	AcDbObjectId sId;
	if(xacGetTextStyleId((LPCTSTR)__xacTextStyle,sId)){
		pText->setTextStyle(sId);
	}

    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);

    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();

    AcDbObjectId arcId;

    pBlockTableRecord->appendAcDbEntity(arcId, pText);

    pBlockTableRecord->close();
    pText->close();

    return arcId;
}

BOOL xacGetTextStyleId(const TCHAR *styleName, AcDbObjectId &styleId)
{
    AcDbTextStyleTable *pStyleTable;
    Acad::ErrorStatus es = acdbCurDwg()->getTextStyleTable(pStyleTable, AcDb::kForRead);
    if (es == Acad::eOk) {
        es = pStyleTable->getAt(styleName, styleId, Adesk::kFalse);
        pStyleTable->close();
		return TRUE;
    }
    return FALSE;
}
AcDbObjectId xacCreatePolyline(AcGeVoidPointerArray& vertexArray,BOOL mode,BOOL closed)
{
	int colorIndex;
	CString layer,lineType;
	
	
    AcDb2dPolyline *pNewPline = new AcDb2dPolyline();
	pNewPline->setPolyType(AcDb::k2dSimplePoly);
	
	if(closed) pNewPline->makeClosed();
	else	   pNewPline->makeOpen();

	for(int i=0;i<vertexArray.length();i++){
		AcDb2dVertex* pVertex=(AcDb2dVertex*)vertexArray.at(i);
		pNewPline->appendVertex(pVertex);
	}
	

	__getEntProp(mode,colorIndex,lineType,layer);

	pNewPline->setLayer((LPCTSTR)layer);
	pNewPline->setColorIndex(colorIndex);
	pNewPline->setLinetype(lineType);

	// Get a pointer to a BlockTable Object
    //
    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
 
    // Get a pointer to the MODEL_SPACE BlockTableRecord

    //
    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();
 
    // Append the pline object to the database and
    // obtain its ObjId
    //
    AcDbObjectId plineObjId;
    pBlockTableRecord->appendAcDbEntity(plineObjId,pNewPline);
    pBlockTableRecord->close();
 
    pNewPline->close();

	return plineObjId;
}



AcDbObjectId xacCreatePolyline(AcGePoint3dArray& ptArr,BOOL mode,BOOL closed)
{
	int colorIndex;
	CString layer,lineType;
		
	AcDbPolyline *pNewPline=new AcDbPolyline();

	if(closed) pNewPline->setClosed(Adesk::kTrue);
	else	   pNewPline->setClosed(Adesk::kFalse);

	for(int i=0;i<ptArr.length();i++){
		AcGePoint2d pt(ptArr.at(i).x,ptArr.at(i).y);
		pNewPline->addVertexAt(i,pt);
	}

	/*
    AcDb2dPolyline *pNewPline = new AcDb2dPolyline(AcDb::k2dSimplePoly, ptArr, 0.0, closed);
*/
	__getEntProp(mode,colorIndex,lineType,layer);

	pNewPline->setLayer((LPCTSTR)layer);
	pNewPline->setColorIndex(colorIndex);
	pNewPline->setLinetype(lineType);

    // Get a pointer to a BlockTable Object
    //
    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
 
    // Get a pointer to the MODEL_SPACE BlockTableRecord

    //
    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();
 
    // Append the pline object to the database and
    // obtain its ObjId
    //
    AcDbObjectId plineObjId;
    pBlockTableRecord->appendAcDbEntity(plineObjId,pNewPline);
    pBlockTableRecord->close();
 
    pNewPline->close();

	return plineObjId;
}

AcDbObjectId xacCreatePolyline(AcGePoint3dArray& ptArr,AcGeDoubleArray* da,BOOL mode,BOOL closed)
{
	int colorIndex;
	CString layer,lineType;

	
	if(closed){
		if(ptArr[0]!=ptArr[ptArr.length()-1]){
			ptArr.append(ptArr[0]);
			da->append(0.0);
		}
	}
    AcDb2dPolyline *pNewPline = new AcDb2dPolyline(AcDb::k2dSimplePoly, ptArr, 0.0, closed,0,0,da);

	__getEntProp(mode,colorIndex,lineType,layer);

	pNewPline->setLayer((LPCTSTR)layer);
	pNewPline->setColorIndex(colorIndex);
	pNewPline->setLinetype(lineType);

    // Get a pointer to a BlockTable Object
    //
    AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable, AcDb::kForRead);
 
    // Get a pointer to the MODEL_SPACE BlockTableRecord

    //
    AcDbBlockTableRecord *pBlockTableRecord;
    pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord,AcDb::kForWrite);
    pBlockTable->close();
 
    // Append the pline object to the database and
    // obtain its ObjId
    //
    AcDbObjectId plineObjId;
    pBlockTableRecord->appendAcDbEntity(plineObjId,pNewPline);
    pBlockTableRecord->close();
 
    pNewPline->close();

	return plineObjId;
}

int	xacGetEntityColor(AcDbEntity* pEnt)
{	
	if(pEnt==NULL) return -1;

	int col=pEnt->colorIndex();
	if(col==256){
		CString strLayer;

		strLayer = pEnt->layer();	// x64...
		col=xacGetLayerColorIndex(strLayer);
	}
	return col;
}


COLORREF xacGetLayerColor(CString& strLayer)
{
	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord *pLayerTableRecord;
	AcDbObjectId layerObjId;
    COLORREF crColor;
	
	acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
	
	pLayerTable->getAt((LPCTSTR)strLayer, pLayerTableRecord,AcDb::kForRead,Adesk::kFalse);

	AcCmColor col=pLayerTableRecord->color();
	crColor=(COLORREF)acedGetRGB((int)col.colorIndex());	

	pLayerTableRecord->close();
	pLayerTable->close();	
	
    return crColor;
}

int xacGetLayerColorIndex(CString& strLayer)
{
	AcDbLayerTable *pLayerTable;
	AcDbLayerTableRecord *pLayerTableRecord;
	AcDbObjectId layerObjId;   
	
	acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
	
	pLayerTable->getAt((LPCTSTR)strLayer, pLayerTableRecord,AcDb::kForRead,Adesk::kFalse);

	AcCmColor col=pLayerTableRecord->color();
	
	pLayerTableRecord->close();
	pLayerTable->close();	
	
    return col.colorIndex();
}

int	xacGetEntityColor(AcDbObjectId eId)
{
	AcDbEntity* pEnt;
	if(acdbOpenObject(pEnt, eId, AcDb::kForRead)!= Acad::eOk) return -1;
	if(pEnt==NULL) return -1;

	int col=pEnt->colorIndex();
	if(col==256){
		CString strLayer;

		strLayer = pEnt->layer();	// x64...
		col=xacGetLayerColorIndex(strLayer);
	}
	pEnt->close();

	return col;
}


BOOL xacSelectEntList(const TCHAR* msg,AcDbObjectIdArray& eidArr)
{
	ads_name ename;
	ads_name  ss;
	long  i = 0L;

	ads_printf(msg);	
	if(ads_ssget(NULL, NULL, NULL, NULL, ss) != RTNORM) return FALSE;

	while(ads_ssname(ss, i, ename) == RTNORM){
		AcDbObjectId  objId;
		if(acdbGetObjectId (objId, ename)!=Acad::eOk){
			ads_ssfree(ss);
			return FALSE;    
		}
		
		eidArr.append(objId);
		
  		i++;
	}
	ads_ssfree(ss);
	return TRUE;
}


AcDbEntity* xacSelectEntity(const TCHAR* message,AcGePoint3d& pt)
{
    ads_name en;
    ads_point pTo;
	AcDbObjectId eId;
	    
	if(ads_entsel(message, en, pTo)!=RTNORM) return NULL;
    if(acdbGetObjectId(eId, en)!= Acad::eOk)  return NULL;
            
    AcDbEntity* entObj=NULL;
    if(acdbOpenObject(entObj, eId, AcDb::kForRead)!= Acad::eOk)  return NULL;

//	ads_point pTo;

	sa_u2w(pTo, pTo);
    pt[X] = pTo[X];
    pt[Y] = pTo[Y];
    pt[Z] = pTo[Z];
    
    return entObj;
}

AcDbEntity* xacSelectEntity(const TCHAR* message)
{
    ads_name en;
    ads_point tpt;
	AcDbObjectId eId;
	    
	if(ads_entsel(message, en, tpt)!=RTNORM) return NULL;
    if(acdbGetObjectId(eId, en)!= Acad::eOk)  return NULL;
            
    AcDbEntity* entObj=NULL;
    if(acdbOpenObject(entObj, eId, AcDb::kForRead)!= Acad::eOk)  return NULL;

	return entObj;
}

BOOL xacSelectEntity(const TCHAR* message,AcDbObjectId& eId,AcGePoint3d& pt)
{
    ads_name en;
    ads_point pTo;	
	    
	if(ads_entsel(message, en, pTo)!=RTNORM) return FALSE;
    if(acdbGetObjectId(eId, en)!= Acad::eOk)  return FALSE;            
    
//	ads_point pTo;

	sa_u2w(pTo, pTo);
    pt[X] = pTo[X];
    pt[Y] = pTo[Y];
    pt[Z] = pTo[Z];
    
    return TRUE;
}

BOOL xacSelectEntity(const TCHAR* message,AcDbObjectId& eId,AcGePoint3d& pt,short& ret)
{
    ads_name en;
    ads_point pTo;	
	short rt;

	rt = ads_entsel(message, en, pTo);
	ret = rt;

	if(rt!=RTNORM) return FALSE;
    if(acdbGetObjectId(eId, en)!= Acad::eOk)  return FALSE;            
    
//	ads_point pTo;

	sa_u2w(pTo, pTo);
    pt[X] = pTo[X];
    pt[Y] = pTo[Y];
    pt[Z] = pTo[Z];
    
    return TRUE;
}

BOOL xacSelectEntity(const TCHAR* message,AcDbObjectId& eId)
{
    ads_name en;
    ads_point tpt;	
	    
	if(ads_entsel(message, en, tpt)!=RTNORM) return FALSE;
    if(acdbGetObjectId(eId, en)!= Acad::eOk)  return FALSE;      
   
	return TRUE;
}



int	xacGetEntityType(AcDbEntity* pEnt)
{	
	if(pEnt==NULL) return -1;

	if (pEnt->isKindOf(AcDbPoint::desc()))			return XAC_POINT;
	if (pEnt->isKindOf(AcDbLine::desc()))			return XAC_LINE;
	if (pEnt->isKindOf(AcDbCircle::desc()))			return XAC_CIRCLE;
	if (pEnt->isKindOf(AcDbArc::desc()))			return XAC_ARC;
	if (pEnt->isKindOf(AcDbPolyline::desc()))		return XAC_POLYLINE;
	if (pEnt->isKindOf(AcDb2dPolyline::desc()))		return XAC_2DPOLYLINE;
	if (pEnt->isKindOf(AcDb3dPolyline::desc()))		return XAC_3DPOLYLINE;
	if (pEnt->isKindOf(AcDbSpline::desc()))			return XAC_SPLINE;
	if (pEnt->isKindOf(AcDbHatch::desc()))			return XAC_HATCH;
	if (pEnt->isKindOf(AcDbText::desc()))			return XAC_TEXT;
	if (pEnt->isKindOf(AcDbDimension::desc()))		return XAC_DIMENSION;
	if (pEnt->isKindOf(AcDbBlockReference::desc()))	return XAC_BLOCK;
	if (pEnt->isKindOf(AcDbRasterImage::desc()))	return XAC_IMAGE;
	if (pEnt->isKindOf(AcDbSolid::desc()))	        return XAC_SOLID;	// 2007.3.13 hana
	if (pEnt->isKindOf(AcDbMText::desc()))	        return XAC_MTEXT;	// 2007.3.13 hana

	return XAC_UNKNOWN;
}

int	xacGetEntityType(AcDbObjectId eid)
{
	AcDbEntity* entObj=NULL;
	int type;

    if(acdbOpenObject(entObj, eid, AcDb::kForRead)!= Acad::eOk)  return XAC_UNKNOWN;

	type=xacGetEntityType(entObj);
	entObj->close();
	return type;
}	

void xacPrintf(const TCHAR* str, BOOL bReturn)
{
//-- by iknow... 2006.6.9 --// 간단하게...
	ads_printf(_T("%s%s"), str, bReturn?_T("\n"):_T(" "));
	//TCHAR* szTemp;	
	//szTemp=(TCHAR*)malloc(_tcslen(str)+5);	
	//_tcscpy(szTemp,str);
	//if(bReturn)	_tcscat(szTemp,_T("\n"));	
	//ads_printf(szTemp);
//
}


int xacGetCorner(AcGePoint3d& pF, TCHAR* pMessage, AcGePoint3d& pT)
{
    int rc;
    ads_point pFrom = {pF.x, pF.y, pF.z},pTo;

    if ((rc = sa_w2u(pFrom, pFrom)) == RTNORM
        && (rc = ads_getcorner(pFrom, pMessage, pTo)) == RTNORM) 
    {
        rc = sa_u2w(pTo, pTo);
        pT.x = pTo[X];
        pT.y = pTo[Y];
        pT.z = pTo[Z];
    }
    return rc;
}

int xacGetPoint(AcGePoint3d& pF, TCHAR* pMessage, AcGePoint3d& pT)
{
    int rc;
    ads_point pFrom = {pF.x, pF.y, pF.z},pTo;

    if ((rc = sa_w2u(pFrom, pFrom)) == RTNORM
        && (rc = ads_getpoint(pFrom, pMessage, pTo)) == RTNORM) 
    {
        rc = sa_u2w(pTo, pTo);
        pT.x = pTo[X];
        pT.y = pTo[Y];
        pT.z = pTo[Z];
    }
    return rc;
}

AcGePoint3d xacGePoint3d(ads_point pt)
{
	AcGePoint3d rpt;

	sa_u2w(pt, pt);
    rpt.x = pt[0];
    rpt.y = pt[1];
    rpt.z = pt[2];

	return rpt;
}

int xacGetPoint(AcGePoint3d& pF, TCHAR* pMessage, TCHAR* initStr,AcGePoint3d& pT,TCHAR* kwd)
{
    int rc,rc1,rc2;
    ads_point pFrom = {pF.x, pF.y, pF.z},pTo;

	ads_initget(0,initStr);
    if ((rc1 = sa_w2u(pFrom, pFrom)) == RTNORM
        && (rc2 = ads_getpoint(pFrom, pMessage, pTo)) == RTNORM) 
    {
        rc = sa_u2w(pTo, pTo);
        pT.x = pTo[X];
        pT.y = pTo[Y];
        pT.z = pTo[Z];
    }
	else{
		if(rc2==RTKWORD){	
#ifdef _ACR23
			const size_t kBufSize = 512;
			CString strKeyWord;
			acedGetInput(strKeyWord.GetBuffer(kBufSize), kBufSize);
			acutNewString(strKeyWord, kwd);
            strKeyWord.ReleaseBuffer();
#else
			ads_getinput(kwd);			
#endif
		}
	}
    return rc2;
}
int xacGetPoint(TCHAR* pMessage, AcGePoint3d& pT)
{
    int rc;
    ads_point pTo;

    if ((rc = ads_getpoint(NULL, pMessage, pTo)) == RTNORM) {
        rc = sa_u2w(pTo, pTo);
        pT[X] = pTo[X];
        pT[Y] = pTo[Y];
        pT[Z] = pTo[Z];
    }
    return rc;
}

int sa_u2w(ads_point p1, ads_point p2)
{
    struct resbuf wcs,ucs;

    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;

    return ads_trans(p1, &ucs, &wcs, 0, p2);
}

int sa_w2u(ads_point p1, ads_point p2)
{
    struct resbuf wcs,ucs;

    wcs.restype     = RTSHORT;
    wcs.resval.rint = 0;
    ucs.restype     = RTSHORT;
    ucs.resval.rint = 1;

    return ads_trans(p1, &wcs, &ucs, 0, p2);
}

void __getEntProp(BOOL mode,int& colorIndex,CString& lineType,CString& layer)
{
	if(mode==TRUE){
		colorIndex=__xacColor;
		lineType=__xacLtype;
		layer=__xacLayer;
	}
	else{
		AcCmColor cmColor;

		cmColor=acdbCurDwg()->cecolor();
		colorIndex=cmColor.colorIndex();

		layer=xacGetLayerFromId(acdbCurDwg()->clayer());

	}
}

//엔터티 id
CString xacGetLayerName(AcDbObjectId& eId)
{
	AcDbEntity* pEntity=NULL;
	CString layer;
	
	if(acdbOpenObject(pEntity, eId, AcDb::kForRead)== Acad::eOk){		
		layer = pEntity->layer();	// x64...
		pEntity->close();
	}
	return layer;
}

//레이어테이블레코드 id
CString xacGetLayerFromId(AcDbObjectId& eId)
{
	CString layer=_T("");
	TCHAR* szTemp;
	AcDbLayerTableRecord* pRecord=NULL;

    if(acdbOpenObject(pRecord, eId, AcDb::kForRead)== Acad::eOk){
		pRecord->getName(szTemp);
		layer = szTemp;	// x64...
		pRecord->close();
	}
	
	return layer;
}

CString xacGetLtypeFromId(AcDbObjectId& eId)
{
	CString ltype=_T("");
	TCHAR* szTemp;
	AcDbLinetypeTableRecord* pRecord=NULL;

    if(acdbOpenObject(pRecord, eId, AcDb::kForRead)== Acad::eOk){
		pRecord->getName(szTemp);
		ltype = szTemp;	// x64...
		pRecord->close();
	}
	
	return ltype;
}

void xacPolar(const AcGePoint3d& pt,double angle,double dist,AcGePoint3d& rpt)
{
	ads_polar(asDblArray(pt),angle,dist,asDblArray(rpt));
}

void xacPolar(const AcGePoint3d& spt,const AcGePoint3d& ept,double dist,AcGePoint3d& rpt)
{
	double ang;

	ang=xacAngle(spt,ept);
	xacPolar(spt,ang,dist,rpt);
}


double xacAngle(const AcGePoint3d& pt1,const AcGePoint3d& pt2)
{	
	return ads_angle(asDblArray(pt1),asDblArray(pt2));
}

int xacInters(const AcGePoint3d& sp1,const AcGePoint3d& ep1, const AcGePoint3d& sp2,
			  const AcGePoint3d& ep2,int mode,AcGePoint3d& rp)
{
	return ads_inters(asDblArray(sp1), asDblArray(ep1),asDblArray(sp2), asDblArray(ep2),mode,asDblArray(rp));
}

double xacDistance(const AcGePoint3d& pt1,const AcGePoint3d& pt2)
{	
	return ads_distance(asDblArray(pt1),asDblArray(pt2));
}
//────────────────────────────────────────────
//	xacDelta
//────────────────────────────────────────────
//	임의의 점(bpt)에서 주어진 각(ang)으로 주어진 변위(dx,dy)만큼 떨어진 점(rpt)을 
//  계산한다. 
//  dx>0 : ang 방향으로 dx 만큼 이동
//  dx<0 : ang+180 방향으로 dx 만큼 이동
//  dy>0 : ang+90 방향으로 dy만큼 이동
//  dy<0 : ang-90 방향으로 dy만큼 이동
//────────────────────────────────────────────
void xacDelta(AcGePoint3d& bpt,double ang,double dx,double dy,AcGePoint3d& rpt)
{
    double xang,yang;
    
    rpt=bpt;
    if(dx<0) xang=ang+XDTR(180.0);
    else xang=ang;

    if(dy>0) yang=ang+XDTR(90.0);
    else     yang=ang-XDTR(90.0);

    if(fabs(dx)>0.000001) xacPolar(rpt,xang,fabs(dx),rpt);
    if(fabs(dy)>0.000001) xacPolar(rpt,yang,fabs(dy),rpt);    
}

void xacDelta(AcGePoint3d& bpt,double hang,double vang,double hdist,double vdist,AcGePoint3d& rpt)
{
	AcGePoint3d tpt;

	xacPolar(bpt,hang,hdist,tpt);
	xacPolar(tpt,vang,vdist,rpt);
}

void xacMidPoint(const AcGePoint3d& sp,const AcGePoint3d& ep,AcGePoint3d& mp)
{
	AcGeVector3d offs;

	offs=ep-sp;
	mp=sp+0.5*offs;
}

void xacMidPoint(AcDbObjectId eId,AcGePoint3d& mp)
{
	AcDbCurve* pCurve;
	double eparam,sparam,param;
	
	acdbOpenObject(pCurve, eId,AcDb::kForRead);
	pCurve->getStartParam(sparam);
	pCurve->getEndParam(eparam);
	param=(eparam-sparam)/2.0;

	pCurve->getPointAtParam(param,mp);
	pCurve->close();
}
//────────────────────────────────────────────
//	xacPerPoint
//────────────────────────────────────────────
//	한점(pt)에서 라인(sp-ep)에 수직인 점(rp)을 구한다.(연장선)
//────────────────────────────────────────────
void xacPerPoint(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt, AcGePoint3d& rp)
{
	double ang;
	AcGePoint3d tpt;
    
	if(xacOneLine(sp,ep,pt)){
		rp=pt; 
		return;
	}
	ang=xacAngle(sp,ep);
    xacPolar(pt,ang+XDTR(90.0),100.0,tpt);
	xacInters(sp,ep,pt,tpt,0,rp);
}

BOOL xacInLine(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt)
{
	double dis,dis1,dis2;

	//if(xacOneLine(sp,ep,pt)){
		dis=sp.distanceTo(ep);
		dis1=sp.distanceTo(pt);
		dis2=ep.distanceTo(pt);
		if(fabs((dis-(dis1+dis2)))<0.000001) return TRUE;
	//}
	return FALSE;
}


BOOL xacOneLine(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt)
{
	AcGeVector3d v1,v2;

	v1=ep-sp;
	v2=pt-sp;

	return v1.isParallelTo(v2);
}

int xacCheckSide(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& pt)
{
	double value,tol;
	tol=1.0e-4;
	
	value = (spt.y - ept.y)*(pt.x - spt.x) + (ept.x - spt.x)*(pt.y - spt.y);
	if( value > tol )	   return XAC_LEFT_SIDE;		
	else if( value < tol ) return XAC_RIGHT_SIDE;
	else		           return XAC_ON_SIDE;

}

double xacGetBulge(AcGePoint3d& pt1,AcGePoint3d& pt2,AcGePoint3d& pt3)
{
	double bul,ang;

	AcGeCircArc3d arc(pt1,pt2,pt3);

	if(xacCheckSide(pt1,pt3,pt2)==XAC_LEFT_SIDE) 
		ang=arc.startAng()-arc.endAng();	
	else 
		ang=arc.endAng()-arc.startAng();
	
	bul=tan(ang/4);

	return bul;
}
//
//COLORREF xacGetLayerColor(CString& strLayer)
//{
//	AcDbLayerTable *pLayerTable;
//	AcDbLayerTableRecord *pLayerTableRecord;
//	AcDbObjectId layerObjId;
//    COLORREF crColor;
//	
//	acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForRead);
//	
//	pLayerTable->getAt((LPCTSTR)strLayer, pLayerTableRecord,AcDb::kForRead,Adesk::kFalse);
//
//	AcCmColor col=pLayerTableRecord->color();
//	crColor=(COLORREF)acedGetRGB((int)col.colorIndex());	
//
//	pLayerTableRecord->close();
//	pLayerTable->close();	
//	
//    return crColor;
//}


AcDbObjectId xacOffsetEntity(AcDbObjectId eId,double offset,AcGePoint3d& pt)
{
	ads_name en,last;
	AcDbObjectId newId;
	AcGePoint3d tpt;
	AcDbCurve* pCurve;
	double eparam,sparam,param;

	acdbOpenObject(pCurve, eId,AcDb::kForRead);
	pCurve->getStartParam(sparam);
	pCurve->getEndParam(eparam);
	param=(eparam-sparam)/2.0;

	pCurve->getPointAtParam(param,tpt);
	pCurve->close();

	acdbGetAdsName(en,eId);
	
	ads_command(RTSTR,_T("OFFSET"),RTREAL,offset,RTLB,RTENAME,en,RTPOINT,asDblArray(tpt),RTLE,
		        RTPOINT,asDblArray(pt),RTSTR,_T(""),RTNONE);		
	
	ads_entlast(last);
	acdbGetObjectId(newId, last);

	return newId;
}


void xacChangeColor(AcDbObjectId entId, int newColor)
{
    AcDbEntity *pEntity;
    acdbOpenObject(pEntity, entId,AcDb::kForWrite);

    pEntity->setColorIndex(newColor);
    pEntity->close();
}

void xacEraseEntity(AcDbObjectId entId)
{
	AcDbEntity *pEntity=NULL;

	acdbOpenObject(pEntity, entId,AcDb::kForWrite);
	pEntity->erase();
	pEntity->close();
}

void xacChangeLayer(AcDbObjectId entId, CString newLayer)
{
    AcDbEntity *pEntity;
    acdbOpenObject(pEntity, entId,AcDb::kForWrite);

    pEntity->setLayer((LPCTSTR)newLayer);
    pEntity->close();
}

void xacChangeLinetype(AcDbObjectId entId, CString newLtype)
{
    AcDbEntity *pEntity;
    acdbOpenObject(pEntity, entId,AcDb::kForWrite);

    pEntity->setLinetype((LPCTSTR)newLtype);
    pEntity->close();
}


void xacChangeEntProp(AcDbObjectId entId, CString newLayer,int newColor,CString newLtype)
{
	AcDbEntity *pEntity;
    acdbOpenObject(pEntity, entId,AcDb::kForWrite);

    pEntity->setLayer((LPCTSTR)newLayer);
	pEntity->setColorIndex(newColor);
	pEntity->setLinetype((LPCTSTR)newLtype);
    pEntity->close();
}

AcDbObjectId xacInsertBlock(const TCHAR* bname,AcGePoint3d& ipt,double xs,double ys,double rang,BOOL explode,BOOL mode)
{
	int colorIndex;
	CString layer,lineType;
	AcDbObjectId newId;
	ads_name last;
	
	__getEntProp(mode,colorIndex,lineType,layer);

	ads_command(RTSTR,_T("INSERT"),RTSTR,bname,RTPOINT,asDblArray(ipt),
	            RTREAL,xs,RTREAL,ys,RTREAL,XRTD(rang),RTNONE);

	ads_entlast(last);
	acdbGetObjectId(newId, last);	
	
	if(mode){		
		xacChangeEntProp(newId,layer,colorIndex);
	}

	if(explode){
		ads_command(RTSTR,_T("EXPLODE"),RTENAME,last,RTNONE);
	}
	return newId;
}



void xacXrefBlock(const TCHAR* bname,AcGePoint3d& ipt,double xs,double ys,double rang)
{
	ads_command(RTSTR,_T("-XREF"),RTSTR,_T(""),RTSTR,bname,RTPOINT,asDblArray(ipt),
	            RTREAL,xs,RTREAL,ys,RTREAL,XRTD(rang),RTNONE);
}

AcDbObjectId xacHatch(const TCHAR* hStyle,AcDbObjectId eId,double scale,double ang,BOOL mode)
{
	AcGePoint3d pt;
	AcDbCurve* pCurve;
	ads_name en,last;
	AcDbObjectId newId;
	int colorIndex;
	CString layer,lineType;

	__getEntProp(mode,colorIndex,lineType,layer);

	acdbOpenObject(pCurve, eId,AcDb::kForRead);
	pCurve->getPointAtDist(0,pt);
	pCurve->close();

	acdbGetAdsName(en,eId);

	ads_command(RTSTR,_T("-BHATCH"),RTSTR,_T("P"),RTSTR,hStyle,RTREAL,scale,RTREAL,ang,
			RTSTR,_T("S"),RTLB,RTENAME,en,RTPOINT,asDblArray(pt),RTLE,RTSTR,_T(""),RTSTR,_T(""),RTNONE);

	ads_entlast(last);
	acdbGetObjectId(newId, last);

	if(mode){
		xacChangeEntProp(newId,layer,colorIndex);
	}

	return newId;
}

AcDbObjectId xacHatch(const TCHAR* hStyle,AcDbObjectIdArray idArr,double scale,double ang,BOOL mode)
{
	AcGePoint3d pt;	
	ads_name en,last;
	AcDbObjectId newId;
	int colorIndex;
	CString layer,lineType;

	__getEntProp(mode,colorIndex,lineType,layer);


	ads_command(RTSTR,_T("-BHATCH"),RTSTR,_T("P"),RTSTR,hStyle,RTREAL,scale,RTREAL,ang,RTSTR,_T("S"),RTNONE);
	
	for(int i=0;i<idArr.length();i++){
		AcDbCurve* pCurve=NULL;
		acdbOpenObject(pCurve, idArr[i],AcDb::kForRead);
		if(pCurve==NULL) return NULL;

		pCurve->getPointAtDist(0,pt);
		pCurve->close();

		acdbGetAdsName(en,idArr[i]);

		ads_command(RTLB,RTENAME,en,RTPOINT,asDblArray(pt),RTLE,RTNONE);
	}

	ads_command(RTSTR,_T(""),RTSTR,_T(""),RTNONE);

	ads_entlast(last);
	acdbGetObjectId(newId, last);

	if(mode){
		xacChangeEntProp(newId,layer,colorIndex);
	}

	return newId;
}

AcDbObjectId xacHatch(const TCHAR* hStyle,AcGePoint3d ipt,double scale,double ang,BOOL mode)
{
	ads_name last;
	AcDbObjectId newId;
	int colorIndex;
	CString layer,lineType;

	__getEntProp(mode,colorIndex,lineType,layer);	

	ads_command(RTSTR,_T("-BHATCH"),RTSTR,_T("P"),RTSTR,hStyle,RTREAL,scale,RTREAL,ang,
			RTPOINT,asDblArray(ipt),RTSTR,_T(""),RTSTR,_T(""),RTNONE);

	ads_entlast(last);
	acdbGetObjectId(newId, last);

	if(mode){
		xacChangeEntProp(newId,layer,colorIndex);
	}

	return newId;
}

AcDbObjectId xacSolidHatch(AcGePoint3d ipt,BOOL mode)
{
	ads_name last;
	AcDbObjectId newId;
	int colorIndex;
	CString layer,lineType;

	__getEntProp(mode,colorIndex,lineType,layer);	

	ads_command(RTSTR,_T("-BHATCH"),RTSTR,_T("P"),RTSTR,_T("SOLID"),RTPOINT,asDblArray(ipt),RTSTR,_T(""),RTSTR,_T(""),RTNONE);

	ads_entlast(last);
	acdbGetObjectId(newId, last);

	if(mode){
		xacChangeEntProp(newId,layer,colorIndex);
	}

	return newId;
}

AcDbObjectId xacSolidHatch(AcGePoint3dArray pa,BOOL mode)
{
	AcDbObjectId newId;
	ads_name last;	
	int colorIndex;
	CString layer,lineType;

	__getEntProp(mode,colorIndex,lineType,layer);

	ads_command(RTSTR,_T("HATCH"),RTSTR,_T("SOLID"),RTSTR,_T(""),RTSTR,_T("N"));
	for(int i=0;i<pa.length();i++){
		ads_command(RTPOINT,asDblArray(pa[i]));
	}
	ads_command(RTSTR,_T("C"),RTSTR,_T(""),RTNONE);		        

	ads_entlast(last);
	acdbGetObjectId(newId, last);
	
	if(mode){
		xacChangeEntProp(newId,layer,colorIndex);
	}
	return newId;
}

AcDbObjectId xacSolidHatch(const TCHAR* hStyle,AcDbObjectId eId,BOOL mode)
{
	AcGePoint3d pt;
	AcDbCurve* pCurve;
	ads_name en,last;
	AcDbObjectId newId;
	int colorIndex;
	CString layer,lineType;

	__getEntProp(mode,colorIndex,lineType,layer);

	acdbOpenObject(pCurve, eId,AcDb::kForRead);
	pCurve->getPointAtDist(0,pt);
	pCurve->close();

	acdbGetAdsName(en,eId);

	ads_command(RTSTR,_T("HATCH"),RTSTR,_T("SOLID"),RTLB,RTENAME,en,RTPOINT,asDblArray(pt),RTLE,RTSTR,_T(""),RTNONE);

	ads_entlast(last);
	acdbGetObjectId(newId, last);

	if(mode){
		xacChangeEntProp(newId,layer,colorIndex);
	}

	return newId;
}



//────────────────────────────────────────────
//  xacGetInPoint
//────────────────────────────────────────────
//  폐다각형의 임의의 내부점을 리턴한다.
//────────────────────────────────────────────
BOOL xacGetInPoint(AcGePoint3dArray& pa,AcGePoint3d& ipt)
{
	AcGePoint3d mpt1,mpt2;
	int count;
	
	count=pa.length();
	if(count<3) return FALSE;

	for(int i=1;i<count+1;i++){
		xacMidPoint(pa[(i-1)%count],pa[(i+1)%count],mpt1);
		xacMidPoint(pa[i%count],mpt1,mpt2);
		if(xacIsInner(pa,mpt2)){
			ipt=mpt2;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL xacIsExistLayer(CString layerName)
{
    AcDbLayerTable *pLayerTable;
    acdbCurDwg()->getLayerTable(pLayerTable,AcDb::kForWrite);
	
	if(pLayerTable->has((LPCTSTR)layerName)==Adesk::kTrue){
		pLayerTable->close();
		return TRUE;
	}

	pLayerTable->close();
	return FALSE;
}

BOOL xacIsExistLineType(CString szName)
{
    AcDbLinetypeTable *pTable;
    acdbCurDwg()->getLinetypeTable(pTable,AcDb::kForWrite);
	
	if(pTable->has((LPCTSTR)szName)==Adesk::kTrue){
		pTable->close();
		return TRUE;
	}

	pTable->close();
	return FALSE;
}

void xacZoomExtent()
{
	ads_command(RTSTR,_T("ZOOM"),RTSTR,_T("E"),RTNONE);
}

void xacZoomAll()
{
	ads_command(RTSTR,_T("ZOOM"),RTSTR,_T("A"),RTNONE);
}

void xacZoomPrevious()
{
	ads_command(RTSTR,_T("ZOOM"),RTSTR,_T("P"),RTNONE);
}

void xacZoomWindow(AcGePoint3d pt1,AcGePoint3d pt2)
{
	ads_command(RTSTR,_T("ZOOM"),RTSTR,_T("W"),RTPOINT,asDblArray(pt1),RTPOINT,asDblArray(pt2),RTNONE);
}


void xacStrFtos(double value,int ndigit,CString& str)
{
   int mok,dec,i;
   TCHAR temp[50],tstr[50];
   double rval;

   mok=(int)value;
   _stprintf(temp,_T("%d"),mok);
   dec=(int)_tcslen(temp);

   rval=ROUNDN(value,ndigit);

   _stprintf(temp,_T("%f"),rval);
   
   temp[dec+ndigit+1]=_T('\0');

   if(rval>=0) _stprintf(tstr,_T("%s"),temp);
   else{
      tstr[0]=_T('-');
      for(i=0;i<(int)_tcslen(temp);i++) tstr[i+1]=temp[i+1];
      tstr[i+1]=_T('\0');
   }
   if(ndigit==0) tstr[_tcslen(tstr)-1]=_T('\0');
   str=tstr;
}


//────────────────────────────────────────────
//	xacStrFtos
//────────────────────────────────────────────
//	실수값을 문자열로 변환한다.(끝에 _T('0')은 모두 제거)
//  value  : 실수값
//  str    : 결과값
//────────────────────────────────────────────

void xacStrFtos(double value,CString& str)
{
	CString temp;
	temp.Format(_T("%f"),value);
	xacStrDelZero(temp);
	str=temp;
}

//────────────────────────────────────────────
//	xacStrFtos
//────────────────────────────────────────────
//	실수값을 문자열로 변환한다.(끝에 _T('0')은 모두 제거)
//  value  : 실수값
//────────────────────────────────────────────
CString xacStrFtos(double value)
{
	CString temp;
	temp.Format(_T("%f"),value);
	xacStrDelZero(temp);
	return temp;
}

//────────────────────────────────────────────
//	xmcStrDelZero
//────────────────────────────────────────────
//	문자열의 끝에 붙어있는 _T('0')을 제거한다.
//────────────────────────────────────────────
void xacStrDelZero(CString& str)
{
    int i;
	TCHAR temp[30];
	
	_stprintf(temp,_T("%s"),str);
    i=_tcslen(temp)-1;

    while(temp[i]==_T('0'))  i--;

    if(temp[i]==_T('.')) temp[i+2]=_T('\0');
    else             temp[i+1]=_T('\0');

	str=temp;
}

AcGePoint3d xacGetArcCenter(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3)
{
	AcGeCircArc3d arc(pt1,pt2,pt3);
	return arc.center();
}

void xacArcMidPoint(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,AcGePoint3d& rpt)
{
	AcGeCircArc3d arc(pt1,pt2,pt3);

	rpt=xacCurveMidPoint(arc);
}


AcGePoint3d xacCurveMidPoint(AcGeCurve3d& crv)
{
	AcGePoint3d sp; // start point
	AcGePoint3d ep; // end point
	
	crv.hasStartPoint(sp);
	crv.hasEndPoint(ep);

	return crv.evalPoint((crv.paramOf(ep)-crv.paramOf(sp))/2.0);
}

void xacCurveMidPoint(AcGeCurve3d& crv,AcGePoint3d& rpt)
{
	rpt=xacCurveMidPoint(crv);
}

//0.0: start, 1.0:end
AcGePoint3d xacCurveOnPoint(AcGeCurve3d& crv,double param)
{
	AcGePoint3d sp; // start point
	AcGePoint3d ep; // end point
	
	crv.hasStartPoint(sp);
	crv.hasEndPoint(ep);

	return crv.evalPoint((crv.paramOf(ep)-crv.paramOf(sp))*param);
}


double xacCurveLength(AcGeCurve3d& crv)
{
	AcGePoint3d sp; // start point
	AcGePoint3d ep; // end point

	if( crv.hasStartPoint(sp) && crv.hasEndPoint(ep) )
		return crv.length(crv.paramOf(sp), crv.paramOf(ep));
	else
		return -1.0;  // or somethign to indicate no length.
}

double xacCurveLength(AcDbCurve* pCurv)
{
	AcGePoint3d ept;
	double len;

	pCurv->getEndPoint(ept);
	pCurv->getDistAtPoint(ept, len);

	return len;
}


void xacDrawArrow(AcGePoint3d pt,double dang,double size,double iang,BOOL mode)
{
	AcGePoint3d pt1,pt2;

	xacPolar(pt,dang+iang/2.0,size/cos(iang/2.0),pt1);
	xacPolar(pt,dang-iang/2.0,size/cos(iang/2.0),pt2);
	xacCreateSolid(pt,pt1,pt2,mode);
}

AcDbObjectId xacCreateSolid(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,BOOL mode)
{
	resb *newent;
	int colorIndex;
	CString layer,lineType;	
	ads_name last;
	AcDbObjectId newId;
	
	__getEntProp(mode,colorIndex,lineType,layer);
	
	newent=ads_buildlist(RTDXF0,_T("SOLID"),
                         8,(LPCTSTR)layer,
						62,colorIndex,
                        10,asDblArray(pt1),
                        11,asDblArray(pt2),
                        12,asDblArray(pt3),
                        13,asDblArray(pt3),
                        RTNONE);
	ads_entmake(newent);
	ads_entlast(last);
	acdbGetObjectId(newId, last);

	return newId;
}

COLORREF xacGetAcadRGB(CString strLayer,int color)
{
	if(color==256) return xacGetLayerColor(strLayer);

	return (COLORREF)acedGetRGB(color);
	
}

BOOL xacHasBlock(const TCHAR* name)
{
	BOOL ret=FALSE;
	AcDbBlockTable *pBlockTable;
    acdbCurDwg()->getBlockTable(pBlockTable,AcDb::kForRead);
	
	if(pBlockTable->has(name)==Adesk::kTrue) ret=TRUE;	
    pBlockTable->close();

	return ret;
}

void xacGrLine(AcGePoint3d pt1,AcGePoint3d pt2,int color)
{
	ads_grdraw(asDblArray(pt1),asDblArray(pt2),color,0);
}

void xacGrPolyline(AcGePoint3dArray pa,int color,BOOL bClosed)
{
	for(int i=0;i<pa.length()-1;i++){
		xacGrLine(pa[i],pa[i+1],color);
	}
	if(bClosed){
		xacGrLine(pa[0],pa[pa.length()-1],color);
	}
}

Resbuf *xacAssoc(Resbuf *rchain,short code)
{
    while ((rchain != NULL) && (rchain->restype != code))
        rchain = rchain->rbnext;
    return rchain;
}

BOOL xacGetTextBox(AcDbObjectId eId,AcGePoint3dArray& pa)
{
	ads_name tname; 
	Resbuf *textent, *tent; 
	ads_point origin, lowleft, upright, p1, p2, p3, p4; 
	double rotatn; 
	ads_real srot, crot; 
	//char rotatstr[15]; 
	
	acdbGetAdsName(tname,eId);
	textent = ads_entget(tname); 
	if (textent == NULL) return FALSE; 
		
	tent = xacAssoc(textent, 10); 

	origin[X] = tent->resval.rpoint[X]; //ECS coordinates 
	origin[Y] = tent->resval.rpoint[Y]; 

	tent = xacAssoc(textent, 50); 
	rotatn = tent->resval.rreal; 
	
	srot = sin(rotatn); 
	crot = cos(rotatn); 

	if (ads_textbox(textent, lowleft, upright) != RTNORM) { 		
		ads_relrb(textent); 
		return FALSE; 
	} 
	ads_relrb(textent); 
	
	p1[0] = origin[0] + (lowleft[0]*crot - lowleft[1]*srot); 
	p1[1] = origin[1] + (lowleft[0]*srot + lowleft[1]*crot); 
	p1[2] = 0.0;	
	pa.append(xacGePoint3d(p1));

	p2[0] = origin[0] + (upright[0]*crot - lowleft[1]*srot); 
	p2[1] = origin[1] + (upright[0]*srot + lowleft[1]*crot); 
	p2[2] = 0.0;
	pa.append(xacGePoint3d(p2));

	p3[0] = origin[0] + (upright[0]*crot - upright[1]*srot); 
	p3[1] = origin[1] + (upright[0]*srot + upright[1]*crot); 
	p3[2] = 0.0;
	pa.append(xacGePoint3d(p3));

	p4[0] = origin[0] + (lowleft[0]*crot - upright[1]*srot); 
	p4[1] = origin[1] + (lowleft[0]*srot + upright[1]*crot); 
	p4[2] = 0.0;
	pa.append(xacGePoint3d(p4));
	
	return TRUE;
}

double xacModAngle(double ang)
{
   short num;
   double ang1;

   num=(short)(ang/(2*XPI));
   ang1=ang-num*2*XPI;

   return ang1;
}


// 1: in, 0:on, -1:out
int xacIsInner(AcGePoint3dArray& pa,AcGePoint3d pt)
{
	int vn;
	double t,cy;
	int crossings = 0;
	int i;

	for(i=0;i<pa.length();i++){
		if(xacInLine(pa[i],pa[(i+1)%pa.length()],pt)) return 0;		
	}

	vn=pa.length();

    for (i = 0; i < vn; i++)
	{
        if ((pa[i].x < pt.x && pt.x < pa[(i+1)%vn].x) || (pa[i].x > pt.x && pt.x > pa[(i+1)%vn].x))
        {
            t = (pt.x - pa[(i+1)%vn].x) / (pa[i].x - pa[(i+1)%vn].x);
            cy = t*pa[i].y + (1-t)*pa[(i+1)%vn].y;
            if (pt.y == cy) return 0;
            else if (pt.y > cy) crossings++;
        }
        if (pa[i].x == pt.x && pa[i].y <= pt.y) {
            if (pa[i].y == pt.y) return 0;
            if (pa[(i+1)%vn].x == pt.x)
            {
                if ((pa[i].y <= pt.y && pt.y <= pa[(i+1)%vn].y) || (pa[i].y >= pt.y && pt.y >= pa[(i+1)%vn].y))
                    return 0;
            } else if (pa[(i+1)%vn].x > pt.x) crossings++;
            if (pa[i-1].x > pt.x) crossings++;
        }
    }
    if (crossings%2 >0) //crossings is odd
        return 1;
    else return -1;	
}



void xacCalBox(AcGePoint3d cpt,double dx,double dy,AcGePoint3dArray& pa)
{
	AcGePoint3d rpt;
	
	xacDelta(cpt,XDTR(180.0),dx/2.0, dy/2.0,rpt); pa.append(rpt);
	xacDelta(cpt,XDTR(0.0),  dx/2.0,-dy/2.0,rpt); pa.append(rpt);
	xacDelta(cpt,XDTR(0.0),  dx/2.0, dy/2.0,rpt); pa.append(rpt);
	xacDelta(cpt,XDTR(180.0),dx/2.0,-dy/2.0,rpt); pa.append(rpt);
}

double xacGetVirScale()
{
	double ltscale;

	ltscale=xacGetVarDouble(_T("LTSCALE"));
	return ltscale;
}

CString	xacGetVersion()
{
	CString strVer;
	Resbuf rb;

	ads_getvar(_T("ACADVER"), &rb);
	
	strVer = rb.resval.rstring;		// x64...
	return strVer;	
}

void xacDecreaseBox(AcGePoint3dArray& pa,double nDist)
{
	AcGePoint3d pt1,pt2,pt3,pt4;
	
	xacDelta(pa[0],0.0,nDist,nDist,pt1);
	xacDelta(pa[1],XDTR(180),nDist,-nDist,pt2);
	xacDelta(pa[2],XDTR(180),nDist,nDist,pt3);
	xacDelta(pa[3],0.0,nDist,-nDist,pt4);
	
	pa[0]=pt1;
	pa[1]=pt2;
	pa[2]=pt3;
	pa[3]=pt4;
}

void xacIncreaseBox(AcGePoint3dArray& pa,double nDist)
{
	AcGePoint3d pt1,pt2,pt3,pt4;

	xacDelta(pa[0],XDTR(180),nDist,nDist,pt1);
	xacDelta(pa[1],0.0,nDist,-nDist,pt2);
	xacDelta(pa[2],0.0,nDist,nDist,pt3);
	xacDelta(pa[3],XDTR(180),nDist,-nDist,pt4);

	pa[0]=pt1;
	pa[1]=pt2;
	pa[2]=pt3;
	pa[3]=pt4;
}

void xacGetBoxData(AcGePoint3d bpt,double ang,double width,double height,AcGePoint3dArray& pa)
{	
	AcGePoint3d tpt1,tpt2,tpt3;
	
	if(pa.length()>0){
		for(int i=0;i<pa.length();i++) pa.removeAt(i);
		pa.setLogicalLength(0);
		pa.setPhysicalLength(0);
	}
	
	xacDelta(bpt,ang,width,0.0,tpt1);
	xacDelta(bpt,ang,width,height,tpt2);
	xacDelta(bpt,ang,0.0,height,tpt3);

	pa.append(bpt);
	pa.append(tpt1);
	pa.append(tpt2);
	pa.append(tpt3);		
}

void xacResetPointArray(AcGePoint3dArray& pa)
{
	if(pa.length()>0){
		for(int i=0;i<pa.length();i++) pa.removeAt(i);
		pa.setLogicalLength(0);
		pa.setPhysicalLength(0);
	}
}

void xacLoadLineType(const TCHAR* ltype)
{
	if(!xacIsExistLineType(ltype)){
		//ads_command(RTSTR,"-linetype",RTSTR,"load",RTSTR,ltype,RTSTR,"acad.lin",RTSTR,"",RTNONE);
		// begin-lado
		TCHAR file[64];
		CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile"));
		if (varLineTypeFile.Type()) _tcscpy(file, varLineTypeFile);
		else _tcscpy(file, _T("acad"));
		_tcscat(file, _T(".lin"));

		ads_command(RTSTR,_T("-linetype"),RTSTR,_T("load"),RTSTR,ltype,RTSTR,file,RTSTR,_T(""),RTNONE);
		// end-lado
	}
}

void xacSetEntityVisibility(AcDbEntity* pEnt,BOOL bVisible)
{
	if(bVisible) pEnt->setVisibility(AcDb::kVisible);
	else		 pEnt->setVisibility(AcDb::kInvisible);
}

void xacSetEntityVisibility(AcDbObjectId eId,BOOL bVisible)
{
	AcDbEntity* pEnt;
	if(acdbOpenObject(pEnt, eId, AcDb::kForWrite)!= Acad::eOk) return;
	if(pEnt==NULL) return;
	
	xacSetEntityVisibility(pEnt,bVisible);
	pEnt->close();
}

void xacSetEntityVisibility(AcDbObjectIdArray idArr,BOOL bVisible)
{	
	for(int i=0;i<idArr.length();i++){
		AcDbEntity *pEnt=NULL;
		acdbOpenObject(pEnt, idArr[i],AcDb::kForWrite);
		if(pEnt!=NULL){
			xacSetEntityVisibility(pEnt,bVisible);
			pEnt->close();
		}
	}
}

int  xacIndexOfKeyWord(const TCHAR* keyWord, const TCHAR* initList)	
{
	const TCHAR* spaceAfterKW = NULL;	
	const TCHAR* tmpPtr       = NULL;	
	const TCHAR* kwPosition   = NULL;	
	int i = 0;

	// Set the tmpPtr to the character after the first underscore. This
	// will be the start of the non-translated strings. 
	// acedGetInput() returns English!
	//
	// Bypass the const'ness of initList.
	tmpPtr = _tcsstr(initList, *&(initList));	
	kwPosition = _tcsstr(tmpPtr, keyWord);	

	while(spaceAfterKW < kwPosition) {
		spaceAfterKW = _tcsstr(tmpPtr, _T(" "));	
		if (spaceAfterKW == NULL || spaceAfterKW > kwPosition) 
			break;
		tmpPtr = spaceAfterKW + 1;
		i++;
	}
	return i;
}
