// FootingList.cpp: implementation of the CFootingList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "FootingList.h"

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

CFootingList::CFootingList()
{

}

CFootingList::~CFootingList()
{

}

bool CFootingList::CalcRatio(double width, double height)
{
	return ( width < 30.0*height/(m_nCount+15.) );
}

void CFootingList::Draw(ads_point fp, ads_point lp)
{
//	SetDimstyle(fp, lp);

	TCHAR section[16] = _T("FOOTING LIST");	 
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
}

void CFootingList::DrawFrame(int count, ads_point fp, ads_point lp)
{
	// OutLine 그리기
	ads_point pt1,pt2,pt3,pt4;
	pt1[X] = fp[X]; pt1[Y] = fp[Y]; pt1[Z] = fp[Z]; // pt1=fp로 해서 error 발생
	pt3[X] = lp[X]; pt3[Y] = lp[Y]; pt3[Z] = lp[Z];
	pt2[X] = fp[X]; pt2[Y] = lp[Y]; pt2[Z] = fp[Z];
	pt4[X] = lp[X];	pt4[Y] = fp[Y]; pt4[Z] = lp[Z];
	AcGePoint3d point1 = asPnt3d(pt1);
	AcGePoint3d point2 = asPnt3d(pt2);
	AcGePoint3d point3 = asPnt3d(pt3);
	AcGePoint3d point4 = asPnt3d(pt4);
	AcDbLine *pLine1 = new AcDbLine(point1, point2);
	AcDbLine *pLine2 = new AcDbLine(point2, point3);
	AcDbLine *pLine3 = new AcDbLine(point3, point4);
	AcDbLine *pLine4 = new AcDbLine(point4, point1);
	PostToDb(pLine1, 5);
	PostToDb(pLine2, 5);
	PostToDb(pLine3, 5);
	PostToDb(pLine4, 5);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();

	sell_h = (point1.y - point3.y)/(count + 15.0); // sell unit 높이
	sell_w = (point3.x - point1.x)/16.0; // sell unit 폭
	
	// 가로선 긋기
	AcGePoint3d rawPt[2], colPt[2];
	rawPt[0].x = point1.x;
	rawPt[1].x = point3.x;
	rawPt[0].y = rawPt[1].y = point2.y;
	AcDbLine *pRawline[100], *pColline[10];

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for(i=0; i<count; i++) {
		rawPt[0].y = rawPt[1].y = rawPt[1].y + sell_h;
		pRawline[i] = new AcDbLine(rawPt[0], rawPt[1]);
		PostToDb(pRawline[i], 5);
		pRawline[i]->close();
	}

	rawPt[0].y = rawPt[1].y = rawPt[1].y + 1.5*sell_h;
	AcDbLine *pIndexline1 = new AcDbLine(rawPt[0], rawPt[1]);
	PostToDb(pIndexline1, 5);
	pIndexline1->close();

	// 세로선 긋고 index까지 넣기
	AcGePoint3d txtPt;
	//char index[10][8] = {"Name", "typ", "Lx", "Ly", "D", "Bar1", "Bar2", "Bar3", "Bar4", "Bar5"};
	TCHAR index[10][8] = {_T("부재"), _T("종류"), _T("Lx"), _T("Ly"), _T("D"), _T("배근1"), _T("배근2"), _T("배근3"), _T("배근4"), _T("배근5")};  

	txtPt.y = rawPt[1].y - 0.75*sell_h;
	txtPt.x = point1.x + 1.5*sell_w;
	DrawText(txtPt, index[0], 0.4*sell_h, 2);

	colPt[0].y = point1.y - 13.5*sell_h;
	colPt[1].y = point3.y;
	colPt[0].x = colPt[1].x = point1.x + 3.0*sell_w;

	pColline[0] = new AcDbLine(colPt[0], colPt[1]);
	PostToDb(pColline[0], 5);
	pColline[0]->close();

	for(i=1; i<9; i++) {
		if(i<5) {
			colPt[0].x = colPt[1].x = colPt[1].x + sell_w;
			txtPt.x = colPt[0].x - 0.5*sell_w;
		}
		else {
			colPt[0].x = colPt[1].x = colPt[1].x + 1.8*sell_w;
			txtPt.x = colPt[0].x - 0.9*sell_w;
		}

		pColline[i] = new AcDbLine(colPt[0], colPt[1]);
		PostToDb(pColline[i], 5);
		pColline[i]->close();

		DrawText(txtPt, index[i], 0.4*sell_h, 2);
		if(i==8) {
			txtPt.x = colPt[0].x + 0.9*sell_w;
			DrawText(txtPt, index[i+1], 0.4*sell_h, 2);
		}
	}

	// 그림 index 선 긋기
	rawPt[0].y = rawPt[1].y = point1.y - 1.5*sell_h;
	AcDbLine *pIndexline2 = new AcDbLine(rawPt[0], rawPt[1]);
	PostToDb(pIndexline2, 5);
	pIndexline2->close();

	// 그림 가운데 선 긋기
	colPt[1].y = point1.y;
	colPt[0].x = colPt[1].x = point1.x + 8.0*sell_w;
	AcDbLine *pCenline = new AcDbLine(colPt[1], colPt[0]);
	PostToDb(pCenline, 5);
	pCenline->close();

	// 그림 index 그리기
	txtPt.y = point1.y - 0.75*sell_h;
	txtPt.x = point1.x + 4.0*sell_w;
	//DrawText(txtPt, "I-FOOT", 0.6*sell_h, 9);
	DrawText(txtPt, _T("I-기초"), 0.6*sell_h, 9); 
	txtPt.x += 8.0*sell_w;
	//DrawText(txtPt, "L_FOOT", 0.6*sell_h, 9);
	DrawText(txtPt, _T("L-기초"), 0.6*sell_h, 9); 
	
	// 단면 도면 삽입
	ads_point ip;
	ads_real scale = (point1.y - point3.y)/10000.0;
	ip[X] = txtPt.x;
	ip[Y] = point1.y - 7.5*sell_h;
	ip[Z] = 0.0;

	TCHAR dwgfile[_MAX_PATH];  
	_stprintf(dwgfile, _T("%s\\L_FOOT.DWG"), m_strDwgPath);  

	ads_command(RTSTR,_T("INSERT"), RTSTR,dwgfile, RTPOINT,ip, RTREAL,scale,  
                RTSTR,_T(""), RTSTR,_T(""), RTNONE);  

	_stprintf(dwgfile, _T("%s\\I_FOOT.DWG"), m_strDwgPath);  
	ip[X] = txtPt.x - 8.0*sell_w;
	ads_command(RTSTR,_T("INSERT"), RTSTR,dwgfile, RTPOINT,ip, RTREAL,scale,  
                RTSTR,_T(""), RTSTR,_T(""), RTNONE);  
}

void CFootingList::DrawRecord(ads_point fp, ads_point lp, int cnt)
{
	//char buf[30];
	AcGePoint3d txtPt;
	txtPt.x = fp[X];
	txtPt.y = fp[Y] - (15.5 + cnt)*sell_h;
	
	for(int i=0; i<10; i++) {
		if(i==0) txtPt.x += 1.5*sell_w;
		else if(i==1) txtPt.x += 2.0*sell_w;
		else if(i<5) txtPt.x += sell_w;
		else if(i==5) txtPt.x += 1.4*sell_w;
		else txtPt.x += 1.8*sell_w;

		DrawText(txtPt, m_Item[i], 0.4*sell_h);
	}
}
