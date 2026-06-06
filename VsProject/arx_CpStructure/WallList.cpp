// WallList.cpp: implementation of the CWallList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "WallList.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "profilefunc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CWallList::CWallList()
{

}

CWallList::~CWallList()
{

}

bool CWallList::CalcRatio(double width, double height)
{
	return ( width < 30.0*height/(m_nCount+12.) );
}

void CWallList::WatchType(CString temp)
{
	if (temp.IsEmpty()) return;

	int i;
	for (i=0; i<m_Type.GetSize(); i++) 
		if (temp == m_Type[i] || temp<_T("A") || temp>_T("D")) break; 
	if (i==m_Type.GetSize()) 
		m_Type.Add(temp); 
}

void CWallList::Draw(ads_point fp, ads_point lp)
{
	TCHAR section[16] = _T("WALL LIST"); 
	int count; 
	_LoadPro(section, _T("COUNT"), count, 0, m_strINIFile);  
	DrawFrame(count, fp, lp);

	TCHAR title[30]; 
	//CString data;
	TCHAR data[256]; 

	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i); 
		_LoadPro(section, title, data, _T(""), m_strINIFile);
		//if (!data.IsEmpty()) {
		if (_tcslen(data)>0) { 
			Parse(data);
			DrawRecord(fp, lp, i);
		}
	}

	DrawSection(fp, lp);
}

void CWallList::DrawFrame(int count, ads_point fp, ads_point lp)
{
	// OutLine 그리기
	DrawBox(fp, lp, 5);

	sell_h = (fp[Y] - lp[Y])/(count + 12.0); // sell unit 높이
	sell_w = (lp[X] - fp[X])/22.0; // sell unit 폭
		
	// 가로선 긋기
	ads_point pt = {fp[X], fp[Y] - 11.0*sell_h, fp[Z]};
	ArrayLine(pt, 1, lp[X] - fp[X], count+1, sell_h);

	// 그림 index 선 긋기
	pt[Y] = fp[Y] - 2.0*sell_h;
	ads_point pt1 = {pt[X] + lp[X] - fp[X], pt[Y], pt[Z]};
	AcDbLine *pIndexline = new AcDbLine(asPnt3d(pt), asPnt3d(pt1));
	PostToDb(pIndexline, 5);
	pIndexline->close();

	// 세로선 긋고 index까지 넣기
	AcGePoint3d colPt[2], txtPt;
	AcDbLine *pColline[10];
	//char index[11][8] = {"Name", "typ", "thk", "V_BAR1", "V_BAR2", "V_BAR3", "V_BAR4", "V_BAR5", "H_BAR1", "H_BAR2", "H_BAR3"};
	TCHAR index[11][8] = {_T("부재"), _T("종류"), _T("두께"), _T("V_BAR1"), _T("V_BAR2"), _T("V_BAR3"), _T("V_BAR4"), _T("V_BAR5"), _T("H_BAR1"), _T("H_BAR2"), _T("H_BAR3")}; 

	txtPt.y = fp[Y] - 11.5*sell_h;
	txtPt.x = fp[X] + 2.0*sell_w;
	DrawText(txtPt, index[0], 0.3*sell_h, 2);

	colPt[0].y = fp[Y] - 11.0*sell_h;
	colPt[1].y = lp[Y];
	colPt[0].x = colPt[1].x = fp[X] + 4.0*sell_w;
	pColline[0] = new AcDbLine(colPt[0], colPt[1]);
	PostToDb(pColline[0], 5);
//	pColline[0]->close();

	for (int i=1; i<10; i++) {
		if (i<3) {
			pColline[i] = OffsetLine(pColline[i-1], 1, 0, sell_w);
			txtPt.x = pColline[i]->startPoint().x - 0.5*sell_w;
		}
		else {
			pColline[i] = OffsetLine(pColline[i-1], 1, 0, 2.0*sell_w);
			txtPt.x = pColline[i]->startPoint().x - sell_w;
		}
		PostToDb(pColline[i], 5);
		DrawText(txtPt, index[i], 0.3*sell_h, 2);
		pColline[i-1]->close();

		if (i==9) {
			txtPt.x = pColline[i]->startPoint().x + sell_w;
			DrawText(txtPt, index[i+1], 0.3*sell_h, 2);
			pColline[i]->close();
		}
	}
}

void CWallList::DrawRecord(ads_point fp, ads_point lp, int cnt)
{
	AcGePoint3d txtPt;
	txtPt.x = fp[X];
	txtPt.y = fp[Y] - (12.5 + cnt)*sell_h;
	
	for (int i=0; i<11; i++) {
		if(i==0) txtPt.x += 2.0*sell_w;
		else if(i==1) txtPt.x += 2.5*sell_w;
		else if(i==2) txtPt.x += sell_w;
		else if(i==3) txtPt.x += 1.5*sell_w;
		else txtPt.x += 2.0*sell_w;

		DrawText(txtPt, m_Item[i], 0.4*sell_h);
	}
}

void CWallList::DrawSection(ads_point fp, ads_point lp)
{
	m_Type.FreeExtra();

	int nType = m_Type.GetSize();
	AcGePoint3d colPt[2],txtPt;
	ads_point ip;
	ads_real scale = (fp[Y] - lp[Y])/10000.0;
	TCHAR buf[20]; 
	colPt[0].y = fp[Y] - 11.0*sell_h;
	colPt[1].y = fp[Y];
	colPt[0].x = colPt[1].x = fp[X];
	txtPt.y = fp[Y] - sell_h;
	ip[Y] = fp[Y] - 6.5*sell_h;
	ip[Z] = 0.0;

	for (int i=1; i<nType; i++) {
		colPt[0].x = colPt[1].x = colPt[1].x + 22.0*sell_w/nType;
		AcDbLine *pCenline = new AcDbLine(colPt[1], colPt[0]);
		PostToDb(pCenline, 5);
		pCenline->close();

		txtPt.x = ip[X] = colPt[0].x - 11.0*sell_w/nType;
		_tcscpy(buf, InsertSection(ip, scale)); 
		if (_tcscmp(buf, _T("FAULT"))==0) break; 
		DrawText(txtPt, buf, 0.5*sell_h, 9);

		if (i==nType-1) {
			txtPt.x = ip[X] = colPt[0].x + 11.0*sell_w/nType;
			_tcscpy(buf, InsertSection(ip, scale)); 
			if(_tcscmp(buf, _T("FAULT"))==0) break; 
			DrawText(txtPt, buf, 0.5*sell_h, 9);
		}
	}
}

CString CWallList::InsertSection(ads_point ip, ads_real scale)
{
	CString path = m_strDwgPath + _T("\\"); 

	int nType = m_Type.GetSize();
	int i;
	for(i=0; i<nType; i++) if(m_Type[i] == _T("A")) {m_Type[i] = _T(""); break;} 
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("WALL_A.DWG"), 
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류A");}//"TYPE-A";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("B")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("WALL_B.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류B");}//"TYPE-B";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("C")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("WALL_C.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류C");}//"TYPE-C";}  
	for(i=0; i<nType; i++) if(m_Type[i] == _T("D")) {m_Type[i] = _T(""); break;}  
	if(i<nType) {ads_command(RTSTR,_T("INSERT"),RTSTR, path + _T("WALL_D.DWG"),  
		RTPOINT,ip,RTREAL,scale,RTSTR,_T(""),RTSTR,_T(""),RTNONE); return _T("종류D");}//"TYPE-D";}  
	return _T("FAULT");  
}
