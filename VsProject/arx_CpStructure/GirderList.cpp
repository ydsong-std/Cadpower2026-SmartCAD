// GirderList.cpp: implementation of the CGirderList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "GirderList.h"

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

CGirderList::CGirderList()
{

}

CGirderList::~CGirderList()
{

}

bool CGirderList::CalcRatio(double width, double height)
{
	return ( width/(m_nCol+0.5) < 1.2*height/m_nRow );
}

void CGirderList::Draw(ads_point fp, ads_point lp)
{
	DrawFrame(fp, lp);
	SetDimstyle(fp, lp);

	TCHAR section[16] = _T("GIRDER LIST");  
	int count;
	_LoadPro(section, _T("COUNT"), count, 0, m_strINIFile);  

	TCHAR title[30];  
	//CString data;
	TCHAR data[256];  

	for (int i=0; i<count; i++) {
		_stprintf(title, _T("DATA%d"), i);  
		_LoadPro(section, title, data, _T(""), m_strINIFile);
		//if (!data.IsEmpty()) {
		if (_tcslen(data)>0) {  
			Parse(data);
			DrawSection(fp, lp, i);
		}
	}
}

void CGirderList::DrawFrame(ads_point fp, ads_point lp)
{
	//DrawBox(m_fp, m_lp);
	ads_real height = (fp[Y] - lp[Y])/m_nRow;
	ads_real width = (lp[X] - fp[X])/(m_nCol+0.5);
	ArrayLine(fp, 1, lp[X] - fp[X], m_nRow+1, height);
	AcGePoint3d pt;
	pt.x = fp[X]; pt.y = lp[Y];
	AcDbLine *pLine1 = new AcDbLine(asPnt3d(fp), pt);
	AcDbLine *pLine2 = OffsetLine(pLine1, 1, 0, width/2.0);
	if(pLine2==NULL) return;
	PostToDb(pLine1, 5);
	PostToDb(pLine2, 5);
	pLine1->close();
	pLine2->close();

	ads_point fp2;
	fp2[X] = fp[X] + width/2.0;
	fp2[Y] = fp[Y];
	ArrayLine(fp2, 0, fp[Y] - lp[Y], m_nCol+1, width);
	
	ads_point rawPt;
	rawPt[X] = fp[X];
	rawPt[Z] = fp[Z];
	for (int i=0; i<m_nRow; i++) {
		rawPt[Y] = fp[Y] - i*height;
		DrawIndex(rawPt, height, lp[X] - fp[X]);
	}
	
}

void CGirderList::DrawIndex(ads_point pt, ads_real height, ads_real width)
{
	
	// 글자 넣을 칸 나누기
	ads_point rawPt1, rawPt2, cenPt;
	rawPt1[Y] = rawPt2[Y] = pt[Y] - height/12.0;
	rawPt1[X] = pt[X];
	rawPt2[X] = pt[X] + width;
	rawPt1[Z] = rawPt2[Z] = pt[Z];
	AcGePoint3d point5 = asPnt3d(rawPt1);
	AcGePoint3d point6 = asPnt3d(rawPt2);
	AcDbLine *pLine5 = new AcDbLine(point5, point6);
	cenPt[X] = pt[X] + 0.25*width/(m_nCol+0.5);
	cenPt[Y] = pt[Y] - height/24.0;
	cenPt[Z] = pt[Z];
	//DrawText(cenPt, "Name", 0.5*height/12.0, 9);
	DrawText(cenPt, _T("부재"), 0.5*height/12.0, 9);  
	PostToDb(pLine5, 5);
	pLine5->close();

	cenPt[Y] = pt[Y] - 0.43*height;
	//DrawText(cenPt, "Type", 0.5*height/12.0, 9);
	DrawText(cenPt, _T("종류"), 0.5*height/12.0, 9);  

	int i = 0;
	//char index[5][16] = {"Support Bar", "Stirrup", "Lower Bar", "Upper Bar", ""};
	TCHAR index[5][16] = {_T("보조근"), _T("늑근"), _T("하부근"), _T("상부근"), _T("")};  
	while (_tcscmp(index[i],_T(""))!=0) {   
		cenPt[Y] = pt[Y] - height + (2*i + 1)*height/36.0;
		DrawText(cenPt, index[i], 0.5*height/15.0, 9);
		i++;
	}

	rawPt1[Y] = rawPt2[Y] = pt[Y] - height + i*height/18.0;
	ArrayLine(rawPt1, 1, width, i, height/18.0);
}

void CGirderList::DrawSection(ads_point fp, ads_point lp, int cnt)
{
	// 각 cell의 중심점 잡기
	ads_point cenPt;
	ads_real height = (fp[Y] - lp[Y])/m_nRow;
	ads_real width = (lp[X] - fp[X])/(m_nCol+0.5);
	div_t res = div(cnt, m_nCol);
	cenPt[X] = fp[X] + (res.rem+1)*width; // index부분의 비율이 0.5라서 가능한 식.
	cenPt[Y] = fp[Y] - height*res.quot - 0.43*height;
	cenPt[Z] = fp[Z];

	// 부재 부호 쓰기
	ads_point txtPt;
	txtPt[X] = cenPt[X];
	txtPt[Y] = cenPt[Y] + 0.43*height - height/24.0;
	txtPt[Z] = cenPt[Z];
	DrawText(txtPt, m_Item[0], 0.5*height/12.0, 2);

	if (m_Item[1] == _T("1")) DrawUnit(cenPt, height, width, 5);  
	else if (m_Item[1] == _T("2")) {  
		ads_point cenPt1, cenPt2;
		cenPt1[X] = cenPt[X] - width/5.;
		cenPt2[X] = cenPt[X] + width/5.;
		cenPt1[Y] = cenPt2[Y] = cenPt[Y];
		cenPt1[Z] = cenPt2[Z] = cenPt[Z];
		DrawUnit(cenPt1, height, width, 6);
		DrawUnit(cenPt2, height, width, 5);
	}
	else if (m_Item[1] == _T("3")) {   
		ads_point cenPt1, cenPt2;
		cenPt1[X] = cenPt[X] - width/3.5;
		cenPt2[X] = cenPt[X] + width/3.5;
		cenPt1[Y] = cenPt2[Y] = cenPt[Y];
		cenPt1[Z] = cenPt2[Z] = cenPt[Z];
		DrawUnit(cenPt1, height, width, 6);
		DrawUnit(cenPt, height, width, 5);
		DrawUnit(cenPt2, height, width, 7);
	}
	else return;
}

void CGirderList::DrawUnit(ads_point cenPt, ads_real height, ads_real width, int nSec)
{
	int int_mty = _ttoi(m_Item[nSec]);   
	int num[4];
	div_t res;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=3; i>=0; i--) 
	{
		res = div(int_mty,10);
		int_mty = res.quot;
		num[i] = res.rem;
	}
	if (num[0]<2) return;

	// 부호와 각 항목 자료 쓰기
	ads_point txtPt;
	TCHAR buf[30];  
	txtPt[X] = cenPt[X];
	txtPt[Z] = cenPt[Z];
	txtPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 9.0*height/36.0;
	if (m_Item[1] == _T("1")) _tcscpy(buf, _T("ALL"));   
	else if (m_Item[1] == _T("2") && nSec == 5) _tcscpy(buf, _T("CEN"));  
	else if (m_Item[1] == _T("2") && nSec == 6) _tcscpy(buf, _T("END"));  
	else if (m_Item[1] == _T("3") && nSec == 5) _tcscpy(buf, _T("CEN"));  
	else if (m_Item[1] == _T("3") && nSec == 6) _tcscpy(buf, _T("INT"));  
	else if (m_Item[1] == _T("3") && nSec == 7) _tcscpy(buf, _T("EXT"));  

	DrawText(txtPt, buf, 0.5*height/18.0);
	txtPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 7.0*height/36.0;
	_stprintf(buf, _T("%d-%s"), num[0]+num[1], m_Item[4]);  
	DrawText(txtPt, buf, 0.5*height/18.0);
	txtPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 5.0*height/36.0;
	_stprintf(buf, _T("%d-%s"), num[2]+num[3], m_Item[4]);   
	DrawText(txtPt, buf, 0.5*height/18.0);
	txtPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 3.0*height/36.0;
	_stprintf(buf, _T("%s@%s"), m_Item[8], m_Item[nSec+4]);   
	DrawText(txtPt, buf, 0.5*height/18.0);
	txtPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + height/36.0;
	_stprintf(buf, _T("%s-%s"), m_Item[nSec+8], m_Item[12]);   
	DrawText(txtPt, buf, 0.5*height/18.0);

	//Girder 외형 그리기
	AcGePoint3d point[20];
	double dbl_sho=0.7*height*_ttoi(m_Item[2])/1800;   
    double dbl_lon=0.7*height*_ttoi(m_Item[3])/1800;   
	point[0].x = point[2].x = cenPt[X] - dbl_sho/2 - 100.0*0.7*height/1800;
	point[0].y = point[1].y = cenPt[Y] + dbl_lon/2;
	point[1].x = point[7].x = cenPt[X] + dbl_sho/2 + 100.0*0.7*height/1800;
	point[2].y = point[3].y = point[6].y = point[7].y = cenPt[Y] + dbl_lon/2 - 120.0*0.7*height/1800;
	point[3].x = point[4].x = cenPt[X] - dbl_sho/2;
	point[5].x = point[6].x = cenPt[X] + dbl_sho/2;
	point[4].y = point[5].y = cenPt[Y] - dbl_lon/2;
	//AcGePoint3d는 z좌표 설정을 하지 않아도 오류가 뜨지 않는다. 0이 초기값으로 잡히는 듯...
	//ads_point는 Z좌표 설정을 하지 않으면 build시 warning이 뜨고, 이상한 결과가 나오기도 한다. 
	AcDbLine *pLine1 = new AcDbLine(point[0], point[1]);
	PostToDb(pLine1, 4);
	pLine1->close();

	AcDbLine *pLine2[10]; 
	for (i=2; i<7; i++) {
		pLine2[i] = new AcDbLine(point[i], point[i+1]);
		PostToDb(pLine2[i], 4);
		pLine2[i]->close();
	}
/*
	AcDbLine *pLine2 = new AcDbLine(point2, point3);
	AcDbLine *pLine3 = new AcDbLine(point3, point4);
	AcDbLine *pLine4 = new AcDbLine(point4, point1);
	
	PostToDb(pLine2);
	PostToDb(pLine3);
	PostToDb(pLine4);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();
*/
	// 치수선 그리기
	if (m_Item[1] == _T("1") || nSec == 6) {   
			
		//ads_point pt5, pt6;
		double rad = 90.0 * PI/180.0;
		point[8].x = (point[6].x - point[3].x)/2.0;
		point[8].y = point[0].y + height/12.0;
		point[8].z = point[0].z;
		point[9].x = point[3].x - height/10.0;
		point[9].y = (point[0].y - point[4].y)/2.0;
		point[9].z = point[0].z;
		point[10].x = point[3].x;
		point[10].y = point[11].y = point[0].y;
		point[10].z = point[11].z = point[0].z;
		point[11].x = point[6].x;

		AcDbObjectId recordId;
		GetDimStyleId(recordId);

		_tcscpy(buf, m_Item[2]); // 역시 CString 문제... 위의 다른건 되든데...   
		AcDbRotatedDimension *pDim1
			= new AcDbRotatedDimension(0.0, point[10], point[11], point[8], buf, recordId);
		_tcscpy(buf, m_Item[3]);  
		AcDbRotatedDimension *pDim2
			= new AcDbRotatedDimension(rad, point[0], point[4], point[9], buf, recordId);
		PostToDb(pDim1, 3);
		PostToDb(pDim2, 3);
		pDim1->close();
		pDim2->close();
	}
	
	// 주근 그리기
	//ads_point pt7, pt8, pt9, pt0;
	AcGePoint3d center[30];
	center[0].x = center[1].x = point[3].x + 30.0*0.7*height/1800;// cover width plus radius of beam
	center[0].y = center[3].y = point[0].y - 30.0*0.7*height/1800;
	center[2].x = center[3].x = point[6].x - 30.0*0.7*height/1800;
	center[2].y = center[1].y = point[5].y + 30.0*0.7*height/1800;
/*	pt7[X] = pt8[X] = pt1[X] + 50.0*0.7*height/1500; 
	pt7[Y] = pt0[Y] = pt1[Y] - 50.0*0.7*height/1500;
	pt9[X] = pt0[X] = pt3[X] - 50.0*0.7*height/1500;
	pt9[Y] = pt8[Y] = pt3[Y] + 50.0*0.7*height/1500;
	pt7[Z] = pt8[Z] = pt9[Z] = pt0[Z] = pt1[Z];
	AcGePoint3d center1 = asPnt3d(pt7);
	AcGePoint3d center2 = asPnt3d(pt8);
	AcGePoint3d center3 = asPnt3d(pt9);
	AcGePoint3d center4 = asPnt3d(pt0);
*/	AcGeVector3d normal(0.0, 0.0, 1.0);
	AcDbCircle *pCircle[30];
	for (i=0; i<4; i++) {
		pCircle[i] = new AcDbCircle(center[i], normal, 10.0*0.7*height/1800);
		PostToDb(pCircle[i]);
		pCircle[i]->close();
	}
		
	// 늑근 그리기 
	AcGePoint3d hPt1(center[0].x-10.0*0.7*height/1800, center[0].y, center[0].z);
	AcGePoint3d hPt2(center[1].x, center[1].y-10.0*0.7*height/1800, center[1].z);
	AcGePoint3d hPt3(center[2].x+10.0*0.7*height/1800, center[2].y, center[2].z);
	AcGePoint3d hPt4(center[3].x, center[3].y+10.0*0.7*height/1800, center[3].z);
	AcGePoint3d hPt11(hPt1.x, center[1].y, hPt1.z);
	AcGePoint3d hPt22(center[2].x, hPt2.y, hPt1.z);
	AcGePoint3d hPt33(hPt3.x, center[3].y, hPt1.z);
	AcGePoint3d hPt44(center[0].x, hPt4.y, hPt1.z);
	AcDbLine *pLine5 = new AcDbLine(hPt1, hPt11);
	AcDbLine *pLine6 = new AcDbLine(hPt2, hPt22);
	AcDbLine *pLine7 = new AcDbLine(hPt3, hPt33);
	AcDbLine *pLine8 = new AcDbLine(hPt4, hPt44);
	PostToDb(pLine5, 2);
	PostToDb(pLine6, 2);
	PostToDb(pLine7, 2);
	PostToDb(pLine8, 2);
	pLine5->close();
	pLine6->close();
	pLine7->close();
	pLine8->close();

	if (m_Item[nSec] == _T("2002")) return;  
	// m_Item[nSec] 값이 2002가 아닐 경우 - 상당히 머리아프다. 	
	//AcGePoint3d addCenter[4][10], hoopPt1, hoopPt2;
	if (num[0]>2) {
		for(i=4; i<num[0]+2; i++) {
			center[i].x = center[0].x + (i-3)*(center[3].x - center[0].x)/(num[0]-1);
			//if (i+1>(num[0]-1)/2) hoopPt1.x = addCenter[0][i].x + 10.0*0.7*height/1500.;
			//else hoopPt1.x = addCenter[0][i].x - 10.0*0.7*height/1500.;
			//hoopPt2.x = hoopPt1.x;
			center[i].y = center[0].y;
			center[i].z = center[0].z;
			//AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
			//PostToDb(pHoop);
			//pHoop->close();
			pCircle[i] = new AcDbCircle(center[i], normal, 10.0*0.7*height/1800);
			PostToDb(pCircle[i]);
			pCircle[i]->close();
		}
	}
	int old = i;
	if (num[1]>1) 
		for(i=old; i<old+num[1]; i++) {
			center[i].x = center[0].x + (i-old)*(center[3].x - center[0].x)/(num[1]-1);
			center[i].y = center[0].y - 50.0*0.7*height/1800;
			center[i].z = center[0].z;
			//if (i+1>(num[1]-1)/2) hoopPt1.y = addCenter[1][i].y - 10.0*0.7*height/1500.;
			//else hoopPt1.y = addCenter[1][i].y + 10.0*0.7*height/1500.;
			//hoopPt2.y = hoopPt1.y;
			//AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
			//PostToDb(pHoop);
			//pHoop->close();
			pCircle[i] = new AcDbCircle(center[i], normal, 10.0*0.7*height/1800);
			PostToDb(pCircle[i]);
			pCircle[i]->close();
		}

	old = i;
	if (num[2]>1)
		for(i=old; i<old+num[2]; i++) {
			center[i].x = center[0].x + (i-old)*(center[3].x - center[0].x)/(num[2]-1);
			center[i].y = center[1].y + 50.0*0.7*height/1800;
			center[i].z = center[0].z;
			//if (i+1>(num[1]-1)/2) hoopPt1.y = addCenter[1][i].y - 10.0*0.7*height/1500.;
			//else hoopPt1.y = addCenter[1][i].y + 10.0*0.7*height/1500.;
			//hoopPt2.y = hoopPt1.y;
			//AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
			//PostToDb(pHoop);
			//pHoop->close();
			pCircle[i] = new AcDbCircle(center[i], normal, 10.0*0.7*height/1800);
			PostToDb(pCircle[i]);
			pCircle[i]->close();
		}

	old = i;
	if (num[3]>2) {
		for(i=old; i<old+num[3]-2; i++) {
			center[i].x = center[0].x + (i-old+1)*(center[3].x - center[0].x)/(num[3]-1);
			//if (i+1>(num[0]-1)/2) hoopPt1.x = addCenter[0][i].x + 10.0*0.7*height/1500.;
			//else hoopPt1.x = addCenter[0][i].x - 10.0*0.7*height/1500.;
			//hoopPt2.x = hoopPt1.x;
			center[i].y = center[1].y;
			center[i].z = center[0].z;
			//AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
			//PostToDb(pHoop);
			//pHoop->close();
			pCircle[i] = new AcDbCircle(center[i], normal, 10.0*0.7*height/1800);
			PostToDb(pCircle[i]);
			pCircle[i]->close();
		}
	}
	//보조근 그리기(X표 넣기)
	if (m_Item[nSec+8]>_T("0")) {  
		txtPt[X] = center[0].x;
		txtPt[Y] = center[0].y - (center[0].y - center[1].y)/2;
		txtPt[Z] = center[0].z;
		DrawText(txtPt, _T("X"), 20.0*0.7*height/1800);  
		txtPt[X] = center[2].x;
		DrawText(txtPt, _T("X"), 20.0*0.7*height/1800);  
	}

	// 철골 그리기 
	if (m_Item[16] == _T("H")) {  
		int int_hhe = _ttoi(m_Item[17]);  
		int int_hwi = _ttoi(m_Item[18]);  
		int int_ht1 = _ttoi(m_Item[19]);  
		int int_ht2 = _ttoi(m_Item[20]);  
		ads_point steelPt1, steelPt2;
		steelPt1[Y] = cenPt[Y] - 0.5*int_hhe*0.7*height/1800.;
		steelPt2[Y] = cenPt[Y] + 0.5*int_hhe*0.7*height/1800.;
		steelPt1[X] = cenPt[X];
		steelPt2[X] = cenPt[X];
		steelPt1[Z] = cenPt[Z];
		steelPt2[Z] = cenPt[Z];
		DrawTrace(steelPt1, steelPt2, int_ht2*0.7*height/1800.);
		//AcDbLine *pHLine1 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		//PostToDb(pHLine1);
		//pHLine1->close();
		steelPt2[Y] = steelPt1[Y];
		steelPt1[X] = cenPt[X] + 0.5*int_hwi*0.7*height/1800.;
		steelPt2[X] = cenPt[X] - 0.5*int_hwi*0.7*height/1800.;
		DrawTrace(steelPt1, steelPt2, int_ht1*0.7*height/1800.);
		//AcDbLine *pHLine2 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		//PostToDb(pHLine2);
		//pHLine2->close();
		steelPt2[Y] = steelPt1[Y] = steelPt1[Y] + int_hhe*0.7*height/1800;
		DrawTrace(steelPt1, steelPt2, int_ht1*0.7*height/1800.);
		//AcDbLine *pHLine3 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		//PostToDb(pHLine3);
		//pHLine3->close();

		ads_point dataPt;
		TCHAR buf[30];   
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 11.0*height/36.0; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s*%s*%s"), m_Item[17], m_Item[18], m_Item[19], m_Item[20]);   
		DrawText(dataPt, buf, 0.5*height/18.0);
	}
	
	if (m_Item[16] == _T("B")) {  
		AcGePoint3d steelPt[4];
		int int_hhe = _ttoi(m_Item[17]);  
		int int_hwi = _ttoi(m_Item[18]);  
		int int_ht1 = _ttoi(m_Item[19]);  
		//int int_ht2 = atoi(m_Item[20]);
		steelPt[0].x = steelPt[1].x = cenPt[X] - 0.5*int_hwi*0.7*height/1800;
		steelPt[2].x = steelPt[3].x = cenPt[X] + 0.5*int_hwi*0.7*height/1800;
		steelPt[0].y = steelPt[3].y = cenPt[Y] + 0.5*int_hhe*0.7*height/1800;
		steelPt[2].y = steelPt[1].y = cenPt[Y] - 0.5*int_hhe*0.7*height/1800;
		AcDbLine *pSLine[4];
		for(i=0; i<4; i++) {
			if(i==3) pSLine[i] = new AcDbLine(steelPt[i], steelPt[0]);
			else pSLine[i] = new AcDbLine(steelPt[i], steelPt[i+1]);
			PostToDb(pSLine[i]);
			pSLine[i]->close();
		}
		steelPt[0].x = steelPt[1].x = steelPt[0].x + int_ht1*0.7*height/1800.;
		//steelPt[1].x = steelPt[1].x + int_ht1*0.7*height/1800.;
		steelPt[2].x = steelPt[2].x - int_ht1*0.7*height/1800.;
		steelPt[3].x = steelPt[3].x - int_ht1*0.7*height/1800.;
		steelPt[0].y = steelPt[0].y - int_ht1*0.7*height/1800.;
		steelPt[3].y = steelPt[3].y - int_ht1*0.7*height/1800.;
		steelPt[2].y = steelPt[2].y + int_ht1*0.7*height/1800.;
		steelPt[1].y = steelPt[1].y + int_ht1*0.7*height/1800.;
		for(i=0; i<4; i++) {
			if(i==3) pSLine[i] = new AcDbLine(steelPt[i], steelPt[0]);
			else pSLine[i] = new AcDbLine(steelPt[i], steelPt[i+1]);
			PostToDb(pSLine[i]);
			pSLine[i]->close();
		}

		ads_point dataPt;
		TCHAR buf[30];  
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 11.0*height/36.0; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s*%s"), m_Item[17], m_Item[18], m_Item[19]);  
		DrawText(dataPt, buf, 0.5*height/18.0);
	}

	if (m_Item[16] == _T("C")) {  
		int int_hhe = _ttoi(m_Item[17]);  
		int int_hwi = _ttoi(m_Item[18]);  
		int int_ht1 = _ttoi(m_Item[19]);  
		AcDbCircle *pSCircle1 = new AcDbCircle(asPnt3d(cenPt), normal, 0.5*int_hhe*0.7*height/1800.);
		PostToDb(pSCircle1);
		pSCircle1->close();
		AcDbCircle *pSCircle2 = new AcDbCircle(asPnt3d(cenPt), normal, (0.5*int_hhe - int_ht1)*0.7*height/1800.);
		PostToDb(pSCircle2);
		pSCircle2->close();

		ads_point dataPt;
		TCHAR buf[30];  
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - (1.0 - 0.43)*height + 11.0*height/36.0; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s"), m_Item[17], m_Item[19]);  
		DrawText(dataPt, buf, 0.5*height/18.0);
	}
}
