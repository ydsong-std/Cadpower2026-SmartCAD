#pragma once

#define EOK(eval)	{ Acad::ErrorStatus es; if ( (es =(eval)) != Acad::eOk ) { throw acadErrorStatusText(es); } }
#define HOK(eval)	{ HRESULT hr; if ( FAILED(hr =(eval)) ) { throw _com_error(hr).ErrorMessage(); } }

#define EOKN(eval, ifNot)	{ Acad::ErrorStatus es; if ( (es =(eval)) != Acad::eOk ) {	ifNot; } }
#define ROKN(eval, ifNot)	{ if ( eval!=RTNORM ) { ifNot; } }
#define HOKN(eval, ifNot)	{ HRESULT hr; if ( FAILED(hr =(eval)) ) {	ifNot; } }

#define RXOK(what)			{ Acad::ErrorStatus es; if ( (es =(what)) != Acad::eOk ) return es; }
#define RXOK2(what, does)	{ Acad::ErrorStatus es; if ( (es =(what)) != Acad::eOk ) {	does; return es; }	}
#define RXNULL(what)		if ( (what) == NULL )	return Acad::eNullObjectPointer;
#define RXCLOSE(what)	if ( what != NULL && what->objectId () != AcDbObjectId::kNull ) { what->close () ; }\
						else if ( what != NULL ) { delete what ; what =NULL ; }

#define acLockDocument() acDocManager->lockDocument(acDocManager->curDocument())
#define acUnlockDocument() acDocManager->unlockDocument(acDocManager->curDocument())


//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2009.1.16 --// 오스냅 및 직교 복원..
class cputVarRecover	
{
public:
	cputVarRecover();
	~cputVarRecover();
private:
	int osmode, ortho;
	CString strLayer;
};
	

double	cpgxDistance(const AcGePoint3d& pt1, const AcGePoint3d& pt2);
double	cpgxAngle(const AcGePoint3d& pt1, const AcGePoint3d& pt2);

void		cpgxPolar(const AcGePoint3d& pt, double angle, double dist, AcGePoint3d& rpt);
void		cpgxPolar(const AcGePoint3d& pt1, const AcGePoint3d& pt2, double dist, AcGePoint3d& rpt); // pt1, pt2 각도
void		cpgxPolar(const AcGePoint3dArray& rArray, double angle, double dist, AcGePoint3dArray& rResArray);
AcGePoint3d	cpgxPolar(const AcGePoint3d& pt, double angle, double dist);

int		cpgxInters(const AcGePoint3d& sp1,const AcGePoint3d& ep1, 
				   const AcGePoint3d& sp2, const AcGePoint3d& ep2, int mode, AcGePoint3d& rp);
BOOL	cpgxTextBox(AcDbObjectId eId, AcGePoint3dArray& pa);

void		cpgxMidPoint(const AcGePoint3d& sp, const AcGePoint3d& ep, AcGePoint3d& mp);
AcGePoint3d	cpgxMidPoint(const AcGePoint3d& sp, const AcGePoint3d& ep);

void	cpgxPerpPoint(const AcGePoint3d& sp, const AcGePoint3d& ep, const AcGePoint3d& pt, AcGePoint3d& rp);
double	cpgxPerpDist(const AcGePoint3d& sp, const AcGePoint3d& ep, const AcGePoint3d& pt);

//	임의의 점(bpt)에서 주어진 각(ang)으로 주어진 변위(dx,dy)만큼 떨어진 점(rpt)을 계산한다. 
AcGePoint3d cpgxDelta(const AcGePoint3d& bpt, const AcGePoint3d& tpt, double dx, double dy);
AcGePoint3d	cpgxDelta(const AcGePoint3d& bpt, double dAng, double dx, double dy);
AcGePoint3d	cpgxDelta(const AcGePoint3d& bpt, double hang, double vang, double hdist, double vdist);

void	cpgxGrDraw(const AcGePoint3d& sp, const AcGePoint3d& ep, int nClr, int nHi = 0);
void	cpgxGrDraw(const AcGePoint3dArray& pa, int color, BOOL bClosed, int nClr, int nHi = 0);

//////////////////////////////////////////////////////////////////////////

int cpcxUndoBegin();
int cpcxUndoEnd();
int cpcxUndo(int nStep = 1);

//////////////////////////////////////////////////////////////////////////

void cpdxErase(AcDbObjectId idObject);				//-- by iknow... 2008.8.6 --//
void cpdxErase(const AcDbObjectIdArray& idArray);	//-- by iknow... 2008.8.6 --//

//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2007.1.18 --//
BOOL cpexSSGet(LPCTSTR lpszPrompt, AcDbObjectIdArray& rIdArray);

//
//// 박스..
//void	xacGetBoxData(AcGePoint3d bpt,double ang,double width,double height,AcGePoint3dArray& pa);
//void	xacCalBox(AcGePoint3d cpt,double dx,double dy,AcGePoint3dArray& pa);
//
//// 위치 판별..
//void			xacPerPoint(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt, AcGePoint3d& rp);
//BOOL			xacInLine(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt);
//	BOOL			xacOneLine(const AcGePoint3d& sp,const AcGePoint3d& ep,const AcGePoint3d& pt);
//int				xacCheckSide(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& pt);
//BOOL			xacGetInPoint(AcGePoint3dArray& pa,AcGePoint3d& ipt);
//int				xacIsInner(AcGePoint3dArray& pa,AcGePoint3d pt);
//
//// curve...
//void	cpgxMidPoint(AcDbObjectId idCurve, AcGePoint3d& mp);
//double			xacCurveLength(AcDbCurve* pCurv);
//
//AcGePoint3d		xacCurveMidPoint(AcGeCurve3d& crv);
//void			xacCurveMidPoint(AcGeCurve3d& crv,AcGePoint3d& rpt);
//AcGePoint3d		xacCurveOnPoint(AcGeCurve3d& crv, double param);
//double			xacCurveLength(AcGeCurve3d& crv);
//
//// arc...
//AcGePoint3d		xacGetArcCenter(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3);
//void			xacArcMidPoint(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,AcGePoint3d& rpt);
//double			xacGetBulge(AcGePoint3d& pt1,AcGePoint3d& pt2,AcGePoint3d& pt3);
//

//-- by iknow... 2009.1.19 --// 심볼 테이블 레코드 목록 구하기..
// 사용법 : cpdxSymbolTableRecordName<AcDbDimStyleTable>(strArray);
template<class T_OBJECT>
inline bool cpdxSymbolTableRecordName(CStringArray& rArray, AcDbDatabase* pDb = acdbCurDwg())
{
	AcDbSymbolTablePointer<T_OBJECT> tbl(pDb, AcDb::kForRead);
	AcDbSymbolTable *pTbl = tbl.object();	  

	AcDbSymbolTableIterator *pIter = NULL;
	if (pTbl==NULL ||pTbl->newIterator(pIter)!=Acad::eOk)	return FALSE;

	const TCHAR *strItem = NULL;
	AcDbSymbolTableRecord *pRec = NULL;
	for(pIter->start();!pIter->done();pIter->step())
	{
		if (pIter->getRecord(pRec, AcDb::kForRead)==Acad::eOk)
		{					
			if (pRec->getName(strItem)==Acad::eOk)
				rArray.Add(strItem);
			pRec->close();
		}
	}
	delete pIter;
	return TRUE; 
}

//-- by iknow... 2009.1.19 --// Upgrade 마지막 생성 객체 구하기
// 사용법 : cpdxEntLast uzcheck;  ~~~acedCommand(.....);  uzcheck.Get(objId);
class cpdxEntLast
{
public:
	inline cpdxEntLast()
	{
		_nRet = acdbEntLast(_ename);
	};

	inline int Get(ads_name& result)
	{
		ads_name ename;
		int nRet = acdbEntLast(ename);		   		

		if (nRet==RTNORM && !ads_name_nil(ename) && !ads_name_equal(_ename, ename))
		{
			ads_name_set(ename, result);
			return RTNORM;
		}
		else
			return RTERROR;

	};
	inline int Get(AcDbObjectId& rIdObject)
	{  
		ads_name ename;
		int nRet = Get(ename);
		acdbGetObjectId(rIdObject, ename);
		return nRet;
	};
private:
	int _nRet;
	ads_name _ename;
};





