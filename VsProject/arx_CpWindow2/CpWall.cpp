#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpWall.h"
#include <math.h>

CpWall::CpWall()
{
	m_bDetail=FALSE;
	m_WallLength=0.0;
}

CpWall::~CpWall()
{
}

BOOL CpWall::GetWallInfo(AcGePoint3d pt)
{
	AcGePoint3d tpt,tpt1,tpt2,tpt3,tpt4,rpt,spt,ept;	
	AcDbObjectIdArray idArr1,idArr2;
	double ang;	

	xacPolar(pt, XDTR(90.0),MAX_WALL_WIDTH,tpt1);
	xacPolar(pt,XDTR(270.0),MAX_WALL_WIDTH,tpt2);
	xacPolar(pt,  XDTR(0.0),MAX_WALL_WIDTH,tpt3);
	xacPolar(pt,XDTR(180.0),MAX_WALL_WIDTH,tpt4);

	SelLineList(_T("F"),tpt1,tpt2,idArr1); 
	SelLineList(_T("F"),tpt3,tpt4,idArr2); 

	for(int i=0;i<idArr2.length();i++){
		idArr1.append(idArr2.at(i));
	}

	if(idArr1.length()<2) return FALSE;
	m_wallArr=idArr1;

	if(!GetNearWall(m_wallArr,pt,rpt,ang)) return FALSE;
	
	m_WallAng=ang;
	
	xacPolar(pt, ang+XDTR(90),MAX_WALL_WIDTH,tpt1);
	xacPolar(pt, ang-XDTR(90),MAX_WALL_WIDTH,tpt2);	
	SortLines(m_wallArr,tpt1,tpt2);

	if(m_bDetail){		
		if(!CalBasePt(rpt)) return FALSE;		
		GetMidData(rpt,spt,ept);
		if(m_WallAng<XDTR(180)) m_WallAng+=XDTR(180);	
	}
	else{
		if(m_WallAng<XDTR(180)) m_WallAng+=XDTR(180);	
		GetBaseMidData(rpt,spt,ept);
	}	
	
	xacResetPointArray(m_OpenPt);

	xacPolar(spt,m_WallAng,          m_Size/2.0,tpt); m_OpenPt.append(tpt);
	xacPolar(ept,m_WallAng,          m_Size/2.0,tpt); m_OpenPt.append(tpt);
	xacPolar(spt,m_WallAng+XDTR(180),m_Size/2.0,tpt); m_OpenPt.append(tpt);
	xacPolar(ept,m_WallAng+XDTR(180),m_Size/2.0,tpt); m_OpenPt.append(tpt);

	return TRUE;
}

void CpWall::Translate(double dAng,double dist)
{
	AcGePoint3d tpt;

	for(int i=0;i<m_OpenPt.length();i++){
		xacPolar(m_OpenPt[i],dAng,dist,tpt);
		m_OpenPt[i]=tpt;
	}
}

BOOL CpWall::SelLineList(TCHAR* szOption,AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& idArr) 
{
	ads_name eset,ename;
	Adesk::Int32 sslen;
	AcDbObjectId oid;
	struct resbuf *pList;    

    pList = ads_buildlist(RTPOINT,asDblArray(pt1),RTPOINT,asDblArray(pt2),0);
    

	if(ads_ssget(_T("F"), pList, NULL, NULL, eset)!=RTNORM){ 
		ads_relrb(pList);
		return FALSE;	
	}
	if (ads_sslength(eset, &sslen) != RTNORM) return FALSE;

	for (long in=0; in<sslen; in++){
		if (ads_ssname(eset, in, ename) != RTNORM) continue;
		if(acdbGetObjectId(oid, ename)==Acad::eOk){
			CString strLayer=xacGetLayerName(oid);
			if(xacGetEntityType(oid)==XAC_LINE){
				if(m_bCenter){
					if(strLayer.CompareNoCase(m_strCenLayer)!=0){
						idArr.append(oid);
					}
				}
				else
					idArr.append(oid);
			}
		}
	}

	ads_ssfree(eset);
	ads_ssfree(ename);
	ads_relrb(pList);

	return TRUE;
}

BOOL CpWall::GetNearWall(AcDbObjectIdArray& idArr,AcGePoint3d& pt,AcGePoint3d& rpt,double& ang)
{
	double dis,minDis=MAX_WALL_WIDTH+100.0;
	double mLen=10000000,len;

	AcGePoint3d trpt;
	AcDbObjectId mid;
	BOOL ret=FALSE;
	
	for(int i=0;i<idArr.length();i++){
		AcDbLine* pLine;		
		acdbOpenObject(pLine, idArr[i],AcDb::kForRead);
		xacPerPoint(pLine->startPoint(),pLine->endPoint(),pt,trpt);
		len=xacDistance(pLine->startPoint(),pLine->endPoint());

		if(len<mLen) mLen=len;
		dis=xacDistance(pt,trpt);	

		if(dis<minDis){
			minDis=dis;
			rpt=trpt;
			ret=TRUE;
			ang=xacAngle(pLine->startPoint(),pLine->endPoint());
		}

		pLine->close();
	}
	m_WallLength=len;
	return ret;
}

void CpWall::SortLines(AcDbObjectIdArray& idArr,AcGePoint3d& spt,AcGePoint3d& ept)
{
	int i,j,max;
    AcDbLine* pLine1,*pLine2;
	AcGePoint3d rpt1,rpt2,tpt;
	double dis1,dis2;	

	max=idArr.length();
	if(max>1){
		for(i=0;i<max-1;i++){
			for(j=max-1;j>i;--j){
				acdbOpenObject(pLine1, idArr[j],AcDb::kForRead);
				acdbOpenObject(pLine2, idArr[j-1],AcDb::kForRead);				

				xacInters(spt,ept,pLine1->startPoint(),pLine1->endPoint(),0,rpt1);
				xacInters(spt,ept,pLine2->startPoint(),pLine2->endPoint(),0,rpt2);

				dis1=spt.distanceTo(rpt1);
				dis2=spt.distanceTo(rpt2);
				if(dis2>dis1){
					idArr.swap(j,j-1);					
				}
				pLine2->close();
				pLine1->close();
			}
		}
	}
}

void CpWall::GetBaseMidData(AcGePoint3d& pt,AcGePoint3d& spt,AcGePoint3d& ept)
{
	AcGePoint3d tspt,tept,tmpt;
	AcGePoint3dArray rpa;	

	xacPolar(pt,m_WallAng+XDTR(90.0),MAX_WALL_WIDTH,tspt);
	xacPolar(pt,m_WallAng-XDTR(90.0),MAX_WALL_WIDTH,tept);

	IntPoints(tspt,tept,rpa);
	if(pt.distanceTo(rpa[0])<pt.distanceTo(rpa.last())){ 
		spt=rpa[0];
		ept=rpa.last();
	}
	else{ 
		spt=rpa.last();
		ept=rpa[0];
	}
}

void CpWall::GetMidData(AcGePoint3d& pt,AcGePoint3d& spt,AcGePoint3d& ept)
{
	AcGePoint3d tspt,tept,tmpt;
	AcGePoint3dArray rpa;
	
	m_WallAng=xacAngle(m_BasePt,pt);

	xacPolar(m_BasePt,m_WallAng+XDTR(90.0),MAX_WALL_WIDTH,tspt);
	xacPolar(m_BasePt,m_WallAng-XDTR(90.0),MAX_WALL_WIDTH,tept);

	xacPolar(tspt,    m_WallAng,m_nOffset+m_Size/2.0,tspt);
	xacPolar(tept,    m_WallAng,m_nOffset+m_Size/2.0,tept);
	xacPolar(m_BasePt,m_WallAng,m_nOffset+m_Size/2.0,tmpt);

	IntPoints(tspt,tept,rpa);
	if(pt.distanceTo(rpa[0])<pt.distanceTo(rpa.last())){ 
		spt=rpa[0];
		ept=rpa.last();
	}
	else{ 
		spt=rpa.last();
		ept=rpa[0];
	}
}

BOOL CpWall::CalBasePt(AcGePoint3d& pt)
{
	AcGePoint3d rpt;	
	double ang;

	ang=xacAngle(m_BaseSpt,m_BaseEpt);
	if(fabs(fabs(sin(m_WallAng))-fabs(ang))<0.00001){
		ads_printf(_T("\n기준선이 적합하지 않습니다!"));
		return FALSE;
	}

	xacPerPoint(m_BaseSpt,m_BaseEpt,pt,rpt);
	m_BasePt=rpt;	
	return TRUE;
}

void CpWall::IntPoints(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3dArray& pa)
{	
	AcGePoint3d rpt;

	for(int i=0;i<m_wallArr.length();i++){
		AcDbLine* pLine;		
		acdbOpenObject(pLine, m_wallArr[i],AcDb::kForRead);
		xacInters(spt,ept,pLine->startPoint(),pLine->endPoint(),0,rpt);
		pa.append(rpt);		
		pLine->close();
	}
}

void CpWall::SetBaseLineInfo(AcGePoint3d spt,AcGePoint3d ept)
{
	m_bDetail=TRUE;

	m_BaseSpt=spt;
	m_BaseEpt=ept;
}

BOOL CpWall::OpenWall()
{
	typedef bool (*CallFunc) (ads_point, ads_real, struct WallOpenTrim*);
	
	TCHAR buf[_MAX_PATH]; 
	GetModulePath(buf);
	_tcscat(buf, _T("Cp90Wall.irx")); // 해당 arx파일과 같은 폴더 내에서 찾는다.  

	struct WallOpenTrim WOT;
	WOT.opensize = m_Size;
	WOT.method = 2;
	WOT.autowid = 0.0;
	WOT.sill = 0;
	WOT.trimtype = m_nWallType+1;
	WOT.trimwidth = m_nCapDist;

	
	AcGePoint3d bpt=m_OpenPt[0];
	double ang=xacAngle(m_OpenPt[0],m_OpenPt[2]);

	//WallOpenTrimEx(bpt, ads_angle(bpt, dpt), &WOT);

	HINSTANCE hDll;
	hDll = ::LoadLibrary(buf);
	if (!hDll) {
		AfxMessageBox(_T("Cp90Wall.irx 파일을 열지 못했습니다"), MB_ICONSTOP);
		return FALSE;
	}

	CallFunc lpCallFunc=NULL;
	lpCallFunc = (CallFunc)GetProcAddress(hDll, "WallOpenTrimEx");
	if (!lpCallFunc) {
		::FreeLibrary(hDll);
		AfxMessageBox(_T("Cp90Wall.irx 파일이 손상 되었습니다"), MB_ICONSTOP);
		return FALSE;
	}

	bool ret = lpCallFunc(asDblArray(bpt), ang, &WOT);

	::FreeLibrary(hDll);

	return (BOOL)ret;
}

//-- by iknow... 2004.12.13 --//	refactoring...
//#ifdef ACAD2000
//	extern HINSTANCE _hdllInstance ;
//#else
//	extern "C" HINSTANCE _hdllInstance;
#ifdef _ACR14
	extern "C" HINSTANCE _hdllInstance;
#else
	extern HINSTANCE _hdllInstance ;
#endif

BOOL CpWall::GetModulePath(TCHAR * strPath)  
{
	TCHAR strFileName[_MAX_PATH];  
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return FALSE;
	// DLL에서 INSTANCE Handle과 MODULE Handle은 동일하다.

	TCHAR Drive[_MAX_DRIVE];  
	TCHAR Path[_MAX_PATH]; 
	TCHAR Filename[_MAX_FNAME]; 
	TCHAR Ext[_MAX_EXT]; 
	_tsplitpath(strFileName, Drive, Path, Filename, Ext); 

	_tcscpy(strPath, Drive); 
	_tcscat(strPath, Path); 
	return TRUE;
}