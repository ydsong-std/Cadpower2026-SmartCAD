// CpDbCompare.h: interface for the CpDbCompare class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBCOMPARE_H__56B3B6BF_4A1F_421F_8FB6_724C2AA96AD3__INCLUDED_)
#define AFX_CPDBCOMPARE_H__56B3B6BF_4A1F_421F_8FB6_724C2AA96AD3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CpObjList.h"	//-- by iknow... 2004.08.19 --//

class CpDbCompare  
{
// lado
public:
//	int CheckFurther(CpObjPtrList *pPtrList, AcDbEntity *pOpenedSourceEnt);
	int CountCheckBit(UINT bit); // Èå... ÀÌ°É µýµ¥´Ù ³ö¾ß µÉÅÙµ¥..

	bool IsSmallEnough(const AcDbEntity *pEntity);
	bool IsLTypeCorrect(const TCHAR *pLtype, AcDbObjectId tempId);	
	bool IsLayerFrozen() { return m_bIsLayerFrozen; }
	int CheckDimQuantity(CpObjList *pTargetList, CpObjList *pSourceList);
	int CheckDimVar(const AcDbDatabase *pDatabase);
	int CheckLayerTable(AcDbDatabase *pTarDB, AcDbDatabase *pSrcDB);
	int CheckViewport(CpObjList *pTargetList);
	int CheckOutline(CpObjList *pTargetList);
	int CheckLineOL(AcDbEntity *pEnt);
	int CheckPLineOL(AcDbEntity *pEnt);
	int CheckGeneral(CpObjList *pTargetList);
	int ReadInPaperSpace(CpObjList *pSourceList);
	int CheckPaperSpace(CpObjList *pTargetList, CpObjList *pSourceList);
	int CheckModelVsPaper(CpObjList *pModelList, CpObjList *pPaperList);
	int CheckUnits(const AcDbDatabase *pDatabase);
	int CheckTilemode(const AcDbDatabase *pDatabase);
	int CheckSavetime();

// mania
public:
	int Run(CpObjPtrList *pPtrList, AcDbEntity *pEnt);
	virtual int RunCompare(CpObjPtrList *pPtrList, AcDbEntity *pEnt);
	virtual void End();
	virtual void Init();

// common
	CpDbCompare(const TCHAR *filename = NULL) ;	
	virtual ~CpDbCompare();

private:
	CString m_strFileName;

	// paper space ÀÏ¹Ý ¿£ÅÍÆ¼ °ü·Ã...
	CString m_sGnrLayer;
	Adesk::UInt16 m_nGnrColor;
	CString m_sGnrLType;

	// paper space Viewport °ü·Ã...
	int m_nVPCount;
	CString m_sVPLayer;
	Adesk::UInt16 m_nVPColor;
	CString m_sVPLType;
	double m_dVPScale;
	bool m_bIsLayerFrozen;

};

#endif // !defined(AFX_CPDBCOMPARE_H__56B3B6BF_4A1F_421F_8FB6_724C2AA96AD3__INCLUDED_)
