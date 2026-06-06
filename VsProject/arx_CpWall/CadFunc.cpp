#include "stdafx.h"
#include "DBMAIN.H"
#include "CadFunc.h"
#include "dbsymtb.h"
#include "gelnsg3d.h"

Acad::ErrorStatus getLayerIdFromString(const TCHAR* pStr, AcDbObjectId& id) 
{
    //  Get a pointer to the drawing's layer table
    //
    AcDbLayerTable* pLayerTable;
    Acad::ErrorStatus err = acdbCurDwg()->getLayerTable(pLayerTable,
        AcDb::kForRead);
    if (err != Acad::eOk)
        return err;

    // Get the id of the layer with the name in 'pStr' (even if it's
    // erased) and place it in 'id'.  
    //
    err = pLayerTable->getAt(pStr, id, Adesk::kTrue);

    pLayerTable->close();

    return err;
}

BOOL ptOnLine(AcGePoint3d pt, AcGePoint3d spt, AcGePoint3d ept)
{
	AcGeLineSeg3d line(spt, ept);
	AcGeTol tol;

	return line.isOn(pt);
}