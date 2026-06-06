// CpDbMatch.h: interface for the CpDbMatch class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPDBMATCH_H__41D64F77_360B_4294_8CF9_6E1C5AE67300__INCLUDED_)
#define AFX_CPDBMATCH_H__41D64F77_360B_4294_8CF9_6E1C5AE67300__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpDbMatch  
{
public:
//	virtual void ResetOrder() {};
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchLinetype(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	virtual bool MatchColor(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	virtual bool MatchLayer(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	
	virtual int RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt);
	virtual void End();
	virtual void Init();
	int Run(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt);

	CpDbMatch();
	virtual ~CpDbMatch();

//protected:
//	CString m_strFileName;
};

class CpDbMatchLine : public CpDbMatch 
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	CpDbMatchLine();
	virtual ~CpDbMatchLine();
};

class CpDbMatchCircle : public CpDbMatch 
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	CpDbMatchCircle();
	virtual ~CpDbMatchCircle();
};

class CpDbMatchArc : public CpDbMatch 
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	CpDbMatchArc();
	virtual ~CpDbMatchArc();
};

class CpDbMatchEllipse : public CpDbMatch  
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	CpDbMatchEllipse();
	virtual ~CpDbMatchEllipse();

};

class CpDbMatch2dPolyline : public CpDbMatch  
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	bool CheckVertexs(AcDb2dPolyline *pPline1, AcDb2dPolyline *pPline2);
	bool IsContainVertex(AcDb2dPolyline *pPline, AcDbVertex *v);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	CpDbMatch2dPolyline();
	virtual ~CpDbMatch2dPolyline();

};

class CpDbMatch3dPolyline : public CpDbMatch  
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	bool CheckVertexs(AcDb3dPolyline *pPline1, AcDb3dPolyline *pPline2);
	bool IsContainVertex(AcDb3dPolyline *pPline, AcDbVertex *v);

	CpDbMatch3dPolyline();
	virtual ~CpDbMatch3dPolyline();

};

class CpDbMatchPolyline : public CpDbMatch  
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	bool IsContainVertex(AcDbPolyline *pPline, const AcGePoint3d &sourcePt);
	bool CheckVertexs(AcDbPolyline *pPline1, AcDbPolyline *pPline2);
	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	CpDbMatchPolyline();
	virtual ~CpDbMatchPolyline();

};

class CpDbMatchDimension : public CpDbMatch 
{
public:
	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	virtual int RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt);

	CpDbMatchDimension();
	virtual ~CpDbMatchDimension();

private:
	bool m_bIsUnnec;
	static const double m_dDimTol;
};

class CpDbMatchLeader : public CpDbMatch
{
public:
//	virtual int CheckFurther(AcDbEntity *pOpenedSourceEnt, CpObjPtrList *pPtrList);

	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	virtual int RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt);

	CpDbMatchLeader();
	virtual ~CpDbMatchLeader();
};
/*
class CpDbMatchViewport : public CpDbMatch
{
public:
	virtual void ResetOrder() { m_nTarOrder = 0; }

	virtual bool MatchFrozenLayer(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	virtual bool MatchScale(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
//	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);
	virtual int RunMatch(AcDbEntity *pSrcEnt, AcDbEntity *pTarEnt);

	CpDbMatchViewport();
	CpDbMatchViewport(UINT flag);
	virtual ~CpDbMatchViewport();
	
	static int m_nTarOrder;

private:
	UINT m_nFlag;
};

class CpDbMatchText : public CpDbMatch 
{
public:
	static void AddTextString(const char *str) { m_strSourceText += str; }
	virtual bool MatchProperty(AcDbEntity *pSourceEnt, AcDbEntity *pTargetEnt);

	CpDbMatchText();
	virtual ~CpDbMatchText();
private:
	static CString m_strSourceText;
};
*/

#endif // !defined(AFX_CPDBMATCH_H__41D64F77_360B_4294_8CF9_6E1C5AE67300__INCLUDED_)
