// CpDbAgg.cpp: implementation of the CpDbAgg class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "gevec3d.h"

#include "CpDbObject.h"

#include "CpObjPtrList.h"
#include "CpDbAgg.h"

#include "CpMetaData.h"
//#include "CpProjectDlg.h"
//extern struct metadata input;
//extern CpMetaData input;

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
/*
CString CpDbAgg::m_donutLayerName = "0";
double CpDbAgg::m_donutInside = 10.0;
double CpDbAgg::m_donutOutside = 12.0;
double CpDbAgg::m_donutTxtHeight = 5;
*/
int CpDbAgg::m_nElimByOne = 0;
int CpDbAgg::m_nElimByTwo = 0;
int CpDbAgg::m_nElimByFive = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpDbAgg::CpDbAgg()
{

}

CpDbAgg::~CpDbAgg()
{

}

//////////////////////////////////////////////////////////////////////////////
//[LADO]
bool CpDbAgg::SetVarReal(const TCHAR *sym, ads_real real)	
{
	struct resbuf rbb;

	rbb.restype=RTREAL;
	rbb.resval.rreal=real;
	if (acedSetVar(sym, &rbb) != RTNORM) return false;
	return true;
}

bool CpDbAgg::GetVarReal(const TCHAR *sym, ads_real &real)	
{
	struct resbuf rbb;

	if (acedGetVar(sym, &rbb) != RTNORM) return false;
	real = rbb.resval.rreal;
	return true;
}

bool CpDbAgg::SetVarInt(const TCHAR *sym, int n)	
{
	struct resbuf rbb;

	rbb.restype=RTSHORT;
	rbb.resval.rint=n;
	if (acedSetVar(sym, &rbb) != RTNORM) return false;
	return true;
}

bool CpDbAgg::GetVarInt(const TCHAR *sym, int &n)	
{
	struct resbuf rbb;

	if (acedGetVar(sym, &rbb) != RTNORM) return false;
	n = rbb.resval.rint;
	return true;
}

bool CpDbAgg::SetVarString(const TCHAR *sym, const TCHAR *str)	
{
	struct resbuf *pRb = acutNewRb(RTSTR);

	_tcscpy(pRb->resval.rstring, str);	
	if (acedSetVar(sym, pRb) != RTNORM) return false;
	return true;
}

bool CpDbAgg::GetVarString(const TCHAR *sym, TCHAR *str)	
{
	struct resbuf rbb;

	if (acedGetVar(sym, &rbb) != RTNORM) return false;
	_tcscpy(str, rbb.resval.rstring);	
	return true;
}

bool CpDbAgg::InitFinal(const TCHAR *filename)	
{
	CString finalfile = filename;
//	if (finalfile.Find("\\") == -1) finalfile = GetAppPath("EATC.irx") + finalfile;
	if (finalfile.Find(_T("\\")) == -1) finalfile = GetAppPath(_T("CpCompareTools.irx")) + finalfile;	
	if (finalfile.Find(_T(".")) == -1) finalfile += _T(".log");	
	_tremove(finalfile);

	CString buf;
	bool result = true;

	POSITION pos = input.m_strTargetList.GetHeadPosition();
	while (pos) {
		buf = input.m_strTargetList.GetNext(pos);
	//	_splitpath(buf, Drive, Path, Filename, Ext);
		if (!::WritePrivateProfileSection(GetFileName(buf), _T(" "), finalfile))	
			result = false;
	}
	if (!::WritePrivateProfileSection(_T("TOTAL"), _T(" "), finalfile)) result = false;	

	return result;
}

bool CpDbAgg::InitLog(const TCHAR *filename)	
{
	// Reset Estimate Variable...
	m_nElimByOne = 0;
	m_nElimByTwo = 0;
	m_nElimByFive = 0;

	_tremove(LogName(filename));

	if (!::WritePrivateProfileSection(_T("GENERAL"), _T(" "), LogName(filename))) return false;	
//	if (!::WritePrivateProfileSection("PAPERSPACE", " ", LogName(filename))) return false;
	if (!::WritePrivateProfileSection(_T("MODELSPACE"), _T(" "), LogName(filename))) return false;	
	if (!::WritePrivateProfileSection(_T("TOTAL"), _T(" "), LogName(filename))) return false; // 안하는게 더 보기 좋다.	

	acutPrintf(_T("\n>> 비교 결과.. (로그 파일로도 확인 가능함.)"));	

	return true;
}

bool CpDbAgg::Write2Log(const TCHAR *filename, UINT nErrorCode, int nNum/*, const char *ent*/)	
{
	// ErrorCode Check...
	if (nErrorCode <= 1000 || nErrorCode >= 1300) { 
		acedAlert(_T("ErrorCode is out of scope!!"));	
		return false; 
	}
	
//	CString finalfile = "C:\\My Documents\\test.log";
	CString finalfile = input.m_strFinalLog;
//	if (finalfile.Find("\\") == -1) finalfile = GetAppPath("EATC.irx") + finalfile;
	if (finalfile.Find(_T("\\")) == -1) finalfile = GetAppPath(_T("CpCompareTools.irx")) + finalfile;	
	if (finalfile.Find(_T(".")) == -1) finalfile += _T(".log");	

	WriteDetail(LogName(filename), nErrorCode, nNum);
	WriteTotal(LogName(filename), nErrorCode);
//	Write2Final(finalfile, nErrorCode, filename, nNum); // for CP

	// Estimate...
	switch (nErrorCode) {
	case IDS_COMMON_UNCOMPLETE:
	case IDS_MODEL_NOENT:
	case IDS_PAPER_NOENT:
	case IDS_PAPER_NOVIEWPORT:
		m_nElimByOne++; break;
	case IDS_MODEL_NODIM:
	case IDS_MODEL_FEWDIM:
	case IDS_MODEL_DIMPROPERTY:
	case IDS_MODEL_NOMATCHENT:
	case IDS_PAPER_NOMATCHENT:
		m_nElimByTwo++; break;
	case IDS_MODEL_UNNEC:
	case IDS_PAPER_UNNEC:
	case IDS_MODEL_PROPERTY:
	case IDS_PAPER_PROPERTY:
	case IDS_MODEL_DUPLICATE:
	case IDS_PAPER_DUPLICATE:
	case IDS_MODEL_CONNECT:
	case IDS_PAPER_CONNECT:
	case IDS_MODEL_LINETYPE:
	case IDS_PAPER_LINETYPE:
	case IDS_COMMON_LAYERLTYPE:
		m_nElimByFive++; break;
	}

	return true;
}

bool CpDbAgg::WriteDetail(const TCHAR *filename, UINT nErrorCode, int nNum)	
{
	CString section, key, value;

	if (nErrorCode >= 1300) { acedAlert(_T("ErrorCode is out of scope!!")); return false; }	
	else if (nErrorCode >= 1200) section.Format(_T("MODELSPACE"));	
	else if (nErrorCode >= 1100) section.Format(_T("PAPERSPACE"));	
	else if (nErrorCode >= 1000) section.Format(_T("GENERAL"));	
	else { acedAlert(_T("ErrorCode is out of scope!!")); return false; }	

//	if (nNum!=0) key.Format("ERROR%d:<#%d>", (int)nErrorCode, nNum);
//	else key.Format("ERROR%d", (int)nErrorCode);
	if (nNum!=0) key.Format(_T("%d:<#%d>"), (int)nErrorCode, nNum);	
	else key.Format(_T("%d"), (int)nErrorCode); // for CP	

	value.Format(nErrorCode);
//	if (nNum!=0) value.Format("<# %d> %s", nNum, value);

	::WritePrivateProfileString(section, key, value, filename);
	acutPrintf(_T("\n%s=%s"), key, value); // for CP	

	return true;
}

bool CpDbAgg::WriteTotal(const TCHAR *filename, UINT nErrorCode)	
{
	CString key, value, temp;
	temp.Format(nErrorCode);
	key.Format(_T("%d-%s"), (int)nErrorCode, temp);	

	int count = (int)::GetPrivateProfileInt(_T("TOTAL"), key, 0, filename);	
	value.Format(_T("%d"), count+1);	

	::WritePrivateProfileString(_T("TOTAL"), key, value, filename);	

	return true;
}

bool CpDbAgg::Write2Final(const TCHAR *finalfile, UINT nErrorCode, const TCHAR *elmfile, int nNum)	
{
//	_splitpath(elmfile, Drive, Path, Filename, Ext);

	CString key, value, temp;
	temp.Format(nErrorCode);
	key.Format(_T("%d-%s"), (int)nErrorCode, temp);	

	int count = (int)::GetPrivateProfileInt(GetFileName(elmfile), key, 0, finalfile);
	value.Format(_T("%d"), count+1);	

	::WritePrivateProfileString(GetFileName(elmfile), key, value, finalfile);

	if (nNum != 0) {
		TCHAR temp[128];	
		key.Format(_T("%d"), (int)nErrorCode);	
		::GetPrivateProfileString(GetFileName(elmfile), key, _T(""), temp, 128, finalfile);	

		if (_tcscmp(temp, _T("")) == 0) value.Format(_T("#%d"), nNum);	
		else value.Format(_T("%s, #%d"), temp, nNum);	
		::WritePrivateProfileString(GetFileName(elmfile), key, value, finalfile);
	}

	return true;
}

bool CpDbAgg::Estimate(const TCHAR *elmfile)	
{
	CString finalfile = input.m_strFinalLog;
//	if (finalfile.Find("\\") == -1) finalfile = GetAppPath("EATC.irx") + finalfile;
	if (finalfile.Find(_T("\\")) == -1) finalfile = GetAppPath(_T("CpCompareTools.irx")) + finalfile;	
	if (finalfile.Find(_T(".")) == -1) finalfile += _T(".log");	

//	_splitpath(elmfile, Drive, Path, Filename, Ext);

	CString value;
	int count = (int)::GetPrivateProfileInt(_T("TOTAL"), _T("검사도면 수"), 0, finalfile);	
	value.Format(_T("%d"), count+1);	
	::WritePrivateProfileString(_T("TOTAL"), _T("검사도면 수"), value, finalfile);	

	bool bElim = false;
	switch (input.m_nElimLevel) {
	case 1:
		if (m_nElimByFive >= 5) bElim = true;
	case 2:
		if (m_nElimByTwo >= 2) bElim = true;
	case 3:
		if (m_nElimByOne >= 1) bElim = true;
	}


//	if (m_nElimByOne >= 1 || m_nElimByTwo >= 2 || m_nElimByFive >= 5) {
	if (bElim) {
		::WritePrivateProfileString(GetFileName(elmfile), _T("*"), _T("실격으로 판단됨=*"), finalfile);	

		count = (int)::GetPrivateProfileInt(_T("TOTAL"), _T("실격도면 수"), 0, finalfile);	
		value.Format(_T("%d"), count+1);	
		::WritePrivateProfileString(_T("TOTAL"), _T("실격도면 수"), value, finalfile);	
	}

	return true;
}

CString CpDbAgg::MarkName(const TCHAR *filename)	
{
	CString fname(filename);
	fname.Insert(fname.Find(_T(".")), input.m_strMarkFile);	
	return fname;
}

CString CpDbAgg::LogName(const TCHAR *filename)	
{
	CString fname(filename);
	fname.Delete(fname.Find(_T(".")), 4);	
	fname += input.m_strLogFile + _T(".log");	
	return fname;
}

// 두 엔터티의 Extent 사각형의 넓이의 차이를 구한다 - return값은 기본이 양수
double CpDbAgg::CompareExtArea(const AcDbEntity *pTarEnt, const AcDbEntity *pSrcEnt)
{
	AcDbExtents TarExt, SrcExt;
	double TarArea, SrcArea;

	if (pTarEnt->getGeomExtents(TarExt) != Acad::eOk ||
		pSrcEnt->getGeomExtents(SrcExt) != Acad::eOk) return -1;

	TarArea = (TarExt.maxPoint().x - TarExt.minPoint().x) *
				(TarExt.maxPoint().y - TarExt.minPoint().y);
	SrcArea = (SrcExt.maxPoint().x - SrcExt.minPoint().x) *
				(SrcExt.maxPoint().y - SrcExt.minPoint().y);

	if (SrcArea >= TarArea) return SrcArea - TarArea;
	else return TarArea - SrcArea;
}

CString CpDbAgg::GetAppPath(CString moduleName)
{
	HMODULE hModule;
	if (moduleName.IsEmpty()) 
		hModule = ::GetModuleHandle(NULL); // handle of current module
	else hModule = ::GetModuleHandle(moduleName); // handle of current module
	ASSERT(hModule != 0);

	CString strExeFileName;
	VERIFY(::GetModuleFileName(hModule, strExeFileName.GetBuffer(_MAX_PATH), 
	  _MAX_PATH));
	strExeFileName.ReleaseBuffer();

	TCHAR Drive[_MAX_DRIVE];	
	TCHAR Path[_MAX_PATH];	
	TCHAR Filename[_MAX_FNAME];	
	TCHAR Ext[_MAX_EXT];	
	_tsplitpath(strExeFileName, Drive, Path, Filename, Ext);	

	return CString(Drive)+CString(Path); // has trailing backslash
}

CString CpDbAgg::GetFileName(const TCHAR *FilePath)	
{
	TCHAR Drive[_MAX_DRIVE];	
	TCHAR Path[_MAX_PATH];	
	TCHAR Filename[_MAX_FNAME];	
	TCHAR Ext[_MAX_EXT];	
	_tsplitpath(FilePath, Drive, Path, Filename, Ext);	

	return CString(Filename);
}
/*
bool CpDbAgg::ReadDonutVar()
{
	m_donutLayerName = input.m_strDLayer;
	m_donutInside = input.m_dDIntRad;
	m_donutOutside = input.m_dDExtRad;
	m_donutTxtHeight = input.m_dDTextSize;
*/
/*
	CString section, key, filename;
	filename = GetAppPath("EATC.irx") + "EATC_Var.info";
//	filename.Format("EATC_Var.info");
	section.Format("DONUT");
	char buf[30];
	::GetPrivateProfileString(section, "layer", "0", buf, 30, filename);
	m_donutLayerName.Format(buf);
	m_donutInside = (double)::GetPrivateProfileInt(section, "inside", 0, filename);
	m_donutOutside = (double)::GetPrivateProfileInt(section, "outside", 0, filename);
	m_donutTxtHeight = (double)::GetPrivateProfileInt(section, "text", 0, filename);
*/
/*	return true;
}*/

bool CpDbAgg::DrawDonut(CpDbObject &obj, int nNum, bool isModel)
{
//	ReadDonutVar(); // 처음에 한번만 초기화시키기로 한다.

	AcDbEntity *pEnt;
	AcDbExtents Ext;
	if (Acad::eOk != acdbOpenAcDbEntity(pEnt, obj.GetObjectId(), AcDb::kForRead))
		return false;
	if (Acad::eOk != pEnt->getGeomExtents(Ext))
		return false;

	AcGePoint3d insPt;
	AcGePoint3dArray gripPt;
	AcDbIntArray temp1, temp2;
	while (!gripPt.isEmpty()) gripPt.removeFirst();
	if (pEnt->getGripPoints(gripPt, temp1, temp2) != Acad::eOk) return false;

	if (pEnt->isKindOf(AcDbLine::desc()) != Acad::eOk) {
		insPt.x = (Ext.maxPoint().x + Ext.minPoint().x)/2.0;
		insPt.y = (Ext.maxPoint().y + Ext.minPoint().y)/2.0;
		insPt.z = Ext.maxPoint().z;
	}
	else if (pEnt->isKindOf(AcDbArc::desc()) != Acad::eOk) {
		insPt = gripPt[1]; // 두번째 grip point 위에 도넛을 그림
	}
	else if (pEnt->isKindOf(AcDbCircle::desc()) != Acad::eOk) {
		insPt = gripPt[1]; // 두번째 grip point 위에 도넛을 그림
	}
	else if (pEnt->isKindOf(AcDbEllipse::desc()) != Acad::eOk) {
		insPt = gripPt[2]; // 세번째 grip point 위에 도넛을 그림
	}
	else if (pEnt->isKindOf(AcDbPolyline::desc()) != Acad::eOk) {
		insPt = gripPt[1]; // 두번째 grip point 위에 도넛을 그림
	}
	else if (pEnt->isKindOf(AcDb2dPolyline::desc()) != Acad::eOk) {
		insPt = gripPt[1]; // 두번째 grip point 위에 도넛을 그림
	}
	else if (pEnt->isKindOf(AcDb3dPolyline::desc()) != Acad::eOk) {
		insPt = gripPt[1]; // 두번째 grip point 위에 도넛을 그림
	}
	else if (pEnt->isKindOf(AcDbDimension::desc()) != Acad::eOk) {
		insPt = AcDbDimension::cast(pEnt)->textPosition(); // text 위치에 도넛을 그림
	}
	//else if (pEnt->isKindOf(AcDbText::desc()) != Acad::eOk ||
	//		pEnt->isKindOf(AcDbMText::desc()) != Acad::eOk) {
	//}
	else {
		insPt.x = (Ext.maxPoint().x + Ext.minPoint().x)/2.0;
		insPt.y = (Ext.maxPoint().y + Ext.minPoint().y)/2.0;
		insPt.z = Ext.maxPoint().z;
	}
	pEnt->close();

	DrawDonut(insPt, nNum, isModel);

	return true;
}

bool CpDbAgg::DrawDonut(const AcGePoint3d &pt, int nNum, bool isModel)
{
	CString msg;
	if (nNum == 0) msg.Empty();
	else msg.Format(_T("#%d"), nNum);	

	CString donutLayerName = input.m_strDLayer;
	double donutInside = input.m_dDIntRad;
	double donutOutside = input.m_dDExtRad;
	double donutTxtHeight = input.m_dDTextSize;
	Mk_DonutMsg(pt, 
				donutLayerName, 
				donutInside, 
				donutOutside, 
				donutTxtHeight, 
				0, 
				msg, 
				isModel);

	return true;
}

bool CpDbAgg::ExistLayer(const TCHAR *layer_name)	
{
	AcDbLayerTable* pTable;
//  AcDbLayerTableRecord*  pRecord;
	AcDbDatabase* pDb = curDoc()->database();
	acDocManager->lockDocument(curDoc(), AcAp::kWrite);
	bool result = false;

	if (pDb->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) {
		acDocManager->unlockDocument(curDoc());
		return false;
	}

	if (pTable->has(layer_name)) result = true;

	pTable->close();
	acDocManager->unlockDocument(curDoc());
	return result;
}

bool CpDbAgg::MakeLayer(const TCHAR *layer_name)	
{
	AcDbLayerTable* pTable;
	AcDbDatabase* pDb = curDoc()->database();
	acDocManager->lockDocument(curDoc(), AcAp::kWrite);
	bool result = false;
	
	AcDbLayerTableRecord* pRecord = new AcDbLayerTableRecord;
	if (pRecord->setName(layer_name) != Acad::eOk) {
		pRecord->close();
		acDocManager->unlockDocument(curDoc());
		return false;
	}

	if (pDb->getLayerTable(pTable, AcDb::kForWrite) != Acad::eOk) {
		pRecord->close();
		acDocManager->unlockDocument(curDoc());
		return false;
	}

	if (pTable->add(pRecord) != Acad::eOk) result = true;

	pRecord->close();
	pTable->close();
	acDocManager->unlockDocument(curDoc());
	return true;
}

AcDbObjectId CpDbAgg::GetLayerId(const TCHAR * layer_name)	
{
	AcDbLayerTable *pTable;
	AcDbObjectId layerId;
	if (curDoc()->database()->getLayerTable(pTable, AcDb::kForRead) != Acad::eOk) 
		return AcDbObjectId::kNull;
	if (pTable->getAt(layer_name, layerId) != Acad::eOk) { 
		pTable->close(); 
		return AcDbObjectId::kNull; 
	}
	pTable->close();
	return layerId;
}

//[END LADO]
///////////////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////////////////
//[MANIA]

bool CpDbAgg::IsSameExt(AcDbEntity *pEnt1, AcDbEntity *pEnt2)
{
	AcDbExtents ext1, ext2;
	if( pEnt1->getGeomExtents(ext1) != Acad::eOk || 
		pEnt2->getGeomExtents(ext2) != Acad::eOk)
	{
	//	acutPrintf("\n[ERROR] getGeomExtents");
		return false;
	}
	
	if( ext1.minPoint() == ext2.minPoint() &&
		ext1.maxPoint() == ext2.maxPoint() )
	{
		return true;
	}
	return false;
}


////////////////////////////////////////////////////////////////////////////
// mania
Acad::ErrorStatus CpDbAgg::postToDb(AcDbDatabase* pDb, AcDbEntity* ent, AcDbObjectId& objId, bool isModel)
{
	Acad::ErrorStatus      es;
    AcDbBlockTable*        pBlockTable;
    AcDbBlockTableRecord*  pSpaceRecord;

	acDocManager->lockDocument(curDoc(), AcAp::kWrite);
	
    if ((es = pDb->getSymbolTable(pBlockTable, AcDb::kForRead))
           != Acad::eOk) {
        return es;
    }

	if ((es = pBlockTable->getAt(isModel ? ACDB_MODEL_SPACE : ACDB_PAPER_SPACE, 
								 pSpaceRecord,
								 AcDb::kForWrite)) != Acad::eOk) {
		acDocManager->unlockDocument(curDoc());
		return es;
	}

    if ((es = pBlockTable->close()) != Acad::eOk) {
		acDocManager->unlockDocument(curDoc());
        return es;
    }

    if ((es = pSpaceRecord->appendAcDbEntity(objId, ent)) != Acad::eOk) {
		acDocManager->unlockDocument(curDoc());
        return es;
    }

    if ((es = pSpaceRecord->close()) != Acad::eOk) {
		acDocManager->unlockDocument(curDoc());
        return es;
    }

	es =  ent->close();
	//acDocManager->unlockDocument(curDoc());
	//acedPostCommandPrompt();
	return es;
}

Acad::ErrorStatus CpDbAgg::postToDb(AcDbEntity* ent, AcDbObjectId& objId, bool isModel)
{

    Acad::ErrorStatus      es;
	AcDbDatabase* pDb = acDocManager->curDocument()->database();
	AcDbDatabase* pWkDb = acdbHostApplicationServices()->workingDatabase();
	assert(pWkDb == pDb);
	AcDbDatabase* pCurDb = curDoc()->database();
	assert(pCurDb == pDb);

	es = postToDb(pDb, ent, objId, isModel);

	return es;
}


Acad::ErrorStatus CpDbAgg::postToDb(AcDbEntity* ent, bool isModel)
//
//  Append specified entity to current space of current drawing.
//
{
    AcDbObjectId objId;

    return postToDb(ent, objId, isModel);
}

void CpDbAgg::Mk_DonutMsg(const AcGePoint3d &pt, 
						  const CString &layer, 
						  double inSize, 
						  double outSize, 
						  double height, 
						  double rotation, 
						  const CString &msg, 
						  bool isModel)
{
	Mk_Donut(pt, layer, inSize, outSize, isModel);
//	Mk_Text(pt, height, rotation, NULL, msg);
	if (!msg.IsEmpty()) 
		Mk_Text(pt+AcGeVector3d(outSize, 0, 0), 
				height, 
				rotation, 
				NULL, 
				msg, 
				layer, 
				isModel);
}

void CpDbAgg::Mk_Donut(const AcGePoint3d &pt, 
					   const CString &layer, 
					   double inSize, 
					   double outSize,
					   bool isModel)
{
//	Mk_Circle(inSize, pt);
	bool ret = true;
	if (!ExistLayer(layer)) ret = MakeLayer(layer);

	double w = (outSize - inSize);
	double os = inSize + w/2;
	AcDbPolyline *pline = new AcDbPolyline(4);

	if (ret) pline->setLayer(layer);

	AcGePoint2d	 p2d;
	p2d.set(pt.x -os, pt.y);
	pline->addVertexAt(0, p2d, 1, w, w);
	p2d.set(pt.x +os, pt.y);
	pline->addVertexAt(1, p2d, 1, w, w);
	p2d.set(pt.x +os, pt.y);
	pline->addVertexAt(2, p2d, 1, w, w);
	p2d.set(pt.x -os, pt.y);
	pline->addVertexAt(3, p2d, 1, w, w);

	postToDb((AcDbEntity *) pline, isModel);
}

void CpDbAgg::Mk_Text(const AcGePoint3d &pt, 
					  double height, 
					  double rotation, 
					  AcDbObjectId style, 
					  const CString &txt, 
					  const TCHAR *layer,	
					  bool isModel)
{
	bool ret = true;
	if (!layer) ret = false;
	else if (!ExistLayer(layer)) ret = MakeLayer(layer);

	AcDbText *pText = new AcDbText(pt+AcGeVector3d(0.3*height, 0.3*height, 0), txt, style, height, rotation);
	if (ret) pText->setLayer(layer);

	postToDb((AcDbEntity *) pText, isModel);
}

void CpDbAgg::Mk_Circle(double radius, AcGePoint3d &pt)
{
	AcDbCircle *pCircle = new AcDbCircle(pt, AcGeVector3d(0,0,1), radius);
	postToDb((AcDbEntity *) pCircle);
}

bool CpDbAgg::MinMax(const AcDbEntity *pEnt, AcGePoint3d &retMin, AcGePoint3d &retMax)
{
	AcDbExtents ext1;
	if( pEnt->getGeomExtents(ext1) != Acad::eOk )
	{
	//	acutPrintf("\n[ERROR] getGeomExtents");
		return false;
	}
	retMin = ext1.minPoint();
	retMax = ext1.maxPoint();
	return true;
}

bool CpDbAgg::enameToObjectIdArray(const ads_name &ss, long &lLeng, AcDbObjectIdArray &arrId)
{
	// init data
	Adesk::Int32 lLengTemp = 0;
	if(!arrId.isEmpty()) 
		arrId.removeSubArray(0, arrId.length());

    AcDbObjectId objId;
    ads_name ent;

	if(acedSSLength(ss, &lLengTemp) != RTNORM){
	//	acutPrintf("\n[ERROR] ename에 Entity가 없습니다.");
		return false;
	}

    for (long i=0L; i<lLengTemp; i++)
	{
        if(acedSSName(ss, i, ent) == RTNORM)
		{
			if (acdbGetObjectId(objId, ent)== Acad::eOk)
				arrId.append(objId);
		}
    }

	lLeng = lLengTemp;
	return true;
}
//[END MANIA]
///////////////////////////////////////////////////////////////////////////
/*
bool CpDbAgg::Recognition_LineOnLines(AcDbLine *pLine, const CpObjPtrList &objPtrList, double Onler)
{
	if(objPtrList.IsEmpty()) return false;
	POSITION pos = objPtrList.GetHeadPosition();
	if(!pos) return false;
//	AcDbLine	*pTarLine;
	CpDbObject	*pObj;
	AcGePoint3d tmpPt[100];
	AcDbEntity	*pEnt;

	while(pos)
	{
		//pObj = (CpDbObject *) objPtrList.GetNext(pos);
		pObj = objPtrList.GetNext(pos);
		if(acdbOpenAcDbEntity(pEnt, pObj->GetObjectId(), AcDb::kForRead) != Acad::eOk)
			return false;
		if(!pEnt->isKindOf(AcDbLine::desc()))
			return false;
		pEnt->close();
	}
	return true;
}

bool CpDbAgg::Recognition_PolylineOnLines(AcDbPolyline *pPline, const CpObjPtrList &objPtrList, double Onler)
{
	return true;
}

bool CpDbAgg::Recognition_CircleOnArcs(AcDbCircle *pCircle, const CpObjPtrList &objPtrList, double Onler)
{
	return true;
}
*/