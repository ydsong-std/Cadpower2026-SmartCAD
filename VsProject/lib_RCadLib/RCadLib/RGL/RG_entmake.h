#ifndef __RG_ENTMAKE_H__
#define __RG_ENTMAKE_H__

//----------------------------------------------------------------
//---- 현재의 (paper space/model space)를 open한다.
//----------------------------------------------------------------
AcDbBlockTableRecord*	rg_OpenCurSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* pTargetDB = NULL);
//----------------------------------------------------------------
//---- pEnt를 현재의 (paper space/model space)에 Add한다.
//----------------------------------------------------------------
AcDbObjectId			rg_AppendCurSpace(AcDbEntity* pEnt, AcDbDatabase* pTargetDB = NULL);
//----------------------------------------------------------------
//--- 지정하는 외부Dwg 화일을 block으로 Add한다.
//----------------------------------------------------------------
AcDbObjectId			rg_AppendBlockTable(LPCTSTR lpsDwgFile, LPCTSTR lpsBlkName, AcDbDatabase* pTargetDB = NULL);

//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////

//----------------------------------------------------------------
// 라인을 생성한다.
//----------------------------------------------------------------
AcDbEntity*				rg_CreateLine(AcGePoint3d startPt, AcGePoint3d endPt, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0);
//----------------------------------------------------------------
// 원호를 생성한다.
//----------------------------------------------------------------
AcDbEntity*				rg_CreateArc(AcGePoint3d cenPt, double radius, double rstAngle, double redAngle, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0);
//----------------------------------------------------------------
// 원을 생성한다.
//----------------------------------------------------------------
AcDbEntity*				rg_CreateCircle(AcGePoint3d cenPt, double radius, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0);
//----------------------------------------------------------------
// 문자열을 생성한다.
//----------------------------------------------------------------
AcDbEntity*				rg_CreateText(LPCTSTR lpText, AcGePoint3d pt, double Height, 
							int adjust=5, double angle=0.0, LPCTSTR lpStyle=_T("Standard"), double wFactor=1.0,
							CString sLayer=_T(""), int iColor=-1);
//----------------------------------------------------------------
// 점을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakePoint(AcGePoint3d p0, CString sLayer=_T(""), int iColor=-1, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 라인을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakeLine(AcGePoint3d startPt, AcGePoint3d endPt, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 원호를 작성한다. (중심점, 반지름, 시작각, 끝각)
//----------------------------------------------------------------
AcDbObjectId			rg_MakeArc(AcGePoint3d cenPt, double radius, double rstAngle, double redAngle, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 원호를 작성한다. (중심점, 시작점, 끝점)
//----------------------------------------------------------------
AcDbObjectId			rg_MakeArc(AcGePoint3d cenPt, AcGePoint3d startPt, AcGePoint3d endPt,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 세점을 지나는 원호를 작성한다. (시계 반대방향)
//----------------------------------------------------------------
AcDbObjectId			rg_MakeArc3p(AcGePoint3d p1, AcGePoint3d p2, AcGePoint3d p3, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 원을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakeCircle(AcGePoint3d cenPt, double radius,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// Bulge가 있는 Polyline을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakePLine(AcGePoint3dArray& apt, RgDoubleArray& bulge, BOOL bClose, double rWidth=0.0,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// Bulge가 없는 Polyline을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakePLine(AcGePoint3dArray& apt, BOOL bClose=false, double rWidth=0.0,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 폭이 있는 Polyline을 작성한다. (Bulge가 있는)
//----------------------------------------------------------------
AcDbObjectId			rg_MakePLineW(AcGePoint3dArray& apt, RgDoubleArray& bulge, 
							BOOL bClose=false, double startW=-1, double endW=-1,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 폭이 없는 Polyline을 작성한다. (Bulge가 없는)
//----------------------------------------------------------------
AcDbObjectId			rg_MakePLineW(AcGePoint3dArray& apt, BOOL bClose, double startW, double endW,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 3d Polyline을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_Make3dPLine(AcGePoint3dArray& apt, BOOL bClose=false, 
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// Polyline을 이용하여 타원을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakeDonut(AcGePoint3d p0, double rDia,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectId			rg_MakeSolid(AcGePoint3d pt0, AcGePoint3d pt1, AcGePoint3d pt2, AcGePoint3d pt3,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectId			rg_MakeSolid(AcGePoint3dArray& apt,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbObjectIdArray		rg_MakeSolidCircle(AcGePoint3d pcen, double radius,
							CString sLayer=_T(""), int iColor=-1, CString sLType=_T(""), double dLTScale=0.0, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 문자열을 작성한다.
//----------------------------------------------------------------
AcDbObjectId			rg_MakeText(LPCTSTR lpText, AcGePoint3d pt, double Height, 
							int adjust=5, double angle=0.0, LPCTSTR lpStyle=_T("Standard"), double wFactor=1.0,
							CString sLayer=_T(""), int iColor=-1, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 블럭을 작성한다. 
//----------------------------------------------------------------
AcDbObjectId			rg_MakeBlock(LPCTSTR lpsDwgFile, LPCTSTR lpsBlkName, AcGePoint3d p0,
							double rAngle=0.0, double rScaleX=1.0, double rScaleY=1.0,
							CString sLayer=_T(""), int iColor=-1, AcDbDatabase* pTargetDB=NULL);
//----------------------------------------------------------------
// 블럭을 작성한다. 
//----------------------------------------------------------------
AcDbObjectId			rg_MakeBlock(AcDbObjectId blockId, AcGePoint3d p0, double rAngle=0.0, 
							double rScaleX=1.0, double rScaleY=1.0,
							CString sLayer=_T(""), int iColor=-1, AcDbDatabase* pTargetDB=NULL);


#endif
