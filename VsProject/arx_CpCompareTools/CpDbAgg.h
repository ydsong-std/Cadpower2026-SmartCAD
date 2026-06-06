// CpDbAgg.h: interface for the CpDbAgg class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBAGG_H__6D6DE650_5992_40DB_A8AA_4109215F156A__INCLUDED_)
#define AFX_CPDBAGG_H__6D6DE650_5992_40DB_A8AA_4109215F156A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpDbAgg  
{
public:
	// lado
	static CString GetAppPath(CString moduleName = _T(""));	
	static CString GetFileName(const TCHAR *FilePath);	
//	static bool ReadDonutVar();
	static AcDbObjectId GetLayerId(const TCHAR *layer_name);	
	static bool MakeLayer(const TCHAR *layer_name);	
	static bool ExistLayer(const TCHAR *layer_name);	
	static bool DrawDonut(CpDbObject &obj, int nNum = 0, bool isModel = true);
//	static bool DrawDonut(CpDbObject &obj, UINT nErrorCode, int nNum = 0);
	static bool DrawDonut(const AcGePoint3d &pt, int nNum = 0, bool isModel = true);
	static double CompareExtArea(const AcDbEntity *pTarEnt, const AcDbEntity *pSrcEnt);

	static CString LogName(const TCHAR *filename);	
	static CString MarkName(const TCHAR *filename);	
	static bool InitLog(const TCHAR *filename);	
	static bool InitFinal(const TCHAR *filename);	
//	static bool Write2Log(const char *filename, const char *str);
	static bool Write2Log(const TCHAR *filename, UINT nErrorCode, int nNum = 0);	
	static bool WriteDetail(const TCHAR *filename, UINT nErrorCode, int nNum = 0);	
	static bool WriteTotal(const TCHAR *filename, UINT nErrorCode);	
	static bool Write2Final(const TCHAR *finalfile, UINT nErrorCode, const TCHAR *elmfile, int nNum = 0);	
	static bool Estimate(const TCHAR *elmfile);	
	static bool GetVarString(const TCHAR *sym, TCHAR *str);	
	static bool SetVarString(const TCHAR *sym, const TCHAR *str);	
	static bool GetVarInt(const TCHAR *sym, int &n);	
	static bool SetVarInt(const TCHAR *sym, int n);	
	static bool GetVarReal(const TCHAR *sym, ads_real& real);	
	static bool SetVarReal(const TCHAR *sym, ads_real real);	

	// mania
//	static bool Recognition_LineOnLines(AcDbLine *pLine, const CpObjPtrList &objPtrList, double toler);
//	static bool Recognition_PolylineOnLines(AcDbPolyline *pPline, const CpObjPtrList &objPtrList, double toler);
//	static bool Recognition_CircleOnArcs(AcDbCircle *pCircle, const CpObjPtrList &objPtrList, double toler);

	static bool enameToObjectIdArray(const ads_name &ss, long &lLeng, AcDbObjectIdArray &arrId);
	static bool MinMax(const AcDbEntity *pEnt, AcGePoint3d &retMin, AcGePoint3d &retMax);
	static void Mk_Circle(double radius, AcGePoint3d &pt);
	static void Mk_Text(const AcGePoint3d &pt, double height, double rotation, AcDbObjectId style, const CString &txt, const TCHAR *layer = NULL, bool isModel = true);	
	static void Mk_Donut(const AcGePoint3d &pt, const CString &layer, double inSize, double outSize, bool isModel = true);
	static void Mk_DonutMsg(const AcGePoint3d &pt, const CString &layer, double inSize, double outSize, double height, double rotation, const CString &msg, bool isModel = true);
//	static void MkCmd_Donut(double inSize, double outSize, AcGePoint3d &pt);
	static bool IsSameExt(AcDbEntity *pEnt1, AcDbEntity *pEnt2);
	static Acad::ErrorStatus postToDb(AcDbDatabase* pDb, AcDbEntity* ent, AcDbObjectId& objId, bool isModel = true);
	static Acad::ErrorStatus postToDb(AcDbEntity* ent, AcDbObjectId& objId, bool isModel = true);
	static Acad::ErrorStatus postToDb(AcDbEntity* ent, bool isModel = true);

private:
//	static CString m_donutLayerName;
//	static double m_donutInside;
//	static double m_donutOutside;
//	static double m_donutTxtHeight;

	// Estimate Variable...
	static int m_nElimByOne;
	static int m_nElimByTwo;
	static int m_nElimByFive;

	// common
	CpDbAgg();
	virtual ~CpDbAgg();
};

#endif // !defined(AFX_CPDBAGG_H__6D6DE650_5992_40DB_A8AA_4109215F156A__INCLUDED_)
