// ColumnList.cpp: implementation of the CColumnList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "ColumnList.h"
#include <math.h>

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

CColumnList::CColumnList()
{

}

CColumnList::~CColumnList()
{

}

bool CColumnList::CalcRatio(double width, double height)
{
	return ( width/(m_nCol+0.5) < 0.7*height/m_nRow );
}

void CColumnList::Draw(ads_point fp, ads_point lp)
{
	DrawFrame(fp, lp);
	SetDimstyle(fp, lp);

	TCHAR section[16] = _T("COLUMN LIST");
	int count;
	_LoadPro(section, _T("COUNT"), count, 0, m_strINIFile); 
 
	TCHAR title[30]; 
	//CString data; // CString 썼다가 엄청나게 고생했다.. --;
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

void CColumnList::DrawFrame(ads_point fp, ads_point lp)
{
	//DrawBox(m_fp, m_lp);
	ads_real height = (fp[Y] - lp[Y])/m_nRow;
	ads_real width = (lp[X] - fp[X])/(m_nCol+0.5);
	ArrayLine(fp, 1, lp[X] - fp[X], m_nRow+1, height);
	AcGePoint3d pt;
	pt.x = fp[X]; pt.y = lp[Y];
	AcDbLine *pLine1 = new AcDbLine(asPnt3d(fp), pt);
	AcDbLine *pLine2 = OffsetLine(pLine1, 1, 0, width/2.0);
	if (pLine2==NULL) return;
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

void CColumnList::DrawIndex(ads_point pt, ads_real height, ads_real width)
{
	// 글자 넣을 칸 나누기
	ads_point rawPt1, rawPt2, cenPt;
	rawPt1[Y] = rawPt2[Y] = pt[Y] - height/10.0;
	rawPt1[X] = pt[X];
	rawPt2[X] = pt[X] + width;
	rawPt1[Z] = rawPt2[Z] = pt[Z];
	AcGePoint3d point5 = asPnt3d(rawPt1);
	AcGePoint3d point6 = asPnt3d(rawPt2);
	AcDbLine *pLine5 = new AcDbLine(point5, point6);
	cenPt[X] = pt[X] + 0.25*width/(m_nCol+0.5);
	cenPt[Y] = pt[Y] - height/20.0;
	cenPt[Z] = pt[Z];
	//DrawText(cenPt, "Name", 0.5*height/10.0, 9);
	DrawText(cenPt, _T("부재"), 0.5*height/10.0, 9);  
	PostToDb(pLine5, 5);
	pLine5->close();

	cenPt[Y] = pt[Y] - 0.45*height;
	//DrawText(cenPt, "Type", 0.5*height/10.0, 9);
	DrawText(cenPt, _T("종류"), 0.5*height/10.0, 9);  

	int i = 0;
	//char index[4][8] = {"S-Hoop", "Hoop", "Main", ""};
	TCHAR index[4][8] = {_T("부대근"), _T("대근"), _T("주근"), _T("")};  
	while (_tcscmp(index[i],_T(""))!=0) {  
		cenPt[Y] = pt[Y] - height + (2*i + 1)*height/30.0;
		DrawText(cenPt, index[i], 0.5*height/15.0, 9);
		i++;
	}

	rawPt1[Y] = rawPt2[Y] = pt[Y] - height + i*height/15.0;
	ArrayLine(rawPt1, 1, width, i, height/15.0);
}

void CColumnList::DrawSection(ads_point fp, ads_point lp, int cnt)
{
	// 각 cell의 중심점 잡기
	ads_point cenPt;
	ads_real height = (fp[Y] - lp[Y])/m_nRow;
	ads_real width = (lp[X] - fp[X])/(m_nCol+0.5);
	div_t res = div(cnt, m_nCol);
	cenPt[X] = fp[X] + (res.rem+1)*width; // index부분의 비율이 0.5라서 가능한 식.
	cenPt[Y] = fp[Y] - height*res.quot - 0.45*height;
	cenPt[Z] = fp[Z];

	// 부호와 각 항목 자료 쓰기
	ads_point txtPt;
	TCHAR buf[30];   
	txtPt[X] = cenPt[X];
	txtPt[Y] = fp[Y] - height*res.quot - height/20.0;
	txtPt[Z] = fp[Z];
	DrawText(txtPt, m_Item[0], 0.5*height/10.0, 2);
	txtPt[Y] = fp[Y] - height*(res.quot + 1) + 5.0*height/30.0;
	_stprintf(buf, _T("%s-%s"), m_Item[5], m_Item[4]);  
	DrawText(txtPt, buf, 0.5*height/15.0);
	txtPt[Y] = fp[Y] - height*(res.quot + 1) + 3.0*height/30.0;
	DrawText(txtPt, m_Item[7], 0.5*height/15.0);
	txtPt[Y] = fp[Y] - height*(res.quot + 1) + height/30.0;
	DrawText(txtPt, m_Item[8], 0.5*height/15.0);

	if (_tcsicmp(m_Item[1], _T("B"))==0) box_drawing(cenPt, height, width);  
	else if (_tcsicmp(m_Item[1], _T("C"))==0) circle_drawing(cenPt, height, width);  
	else if (_tcsicmp(m_Item[1], _T("S"))==0) onlyS_drawing(cenPt, height, width);  
	else if (_tcsicmp(m_Item[1], _T("P"))==0) return;  
	else if (_tcsicmp(m_Item[1], _T("U"))==0) return;  
	else return;

}

void CColumnList::box_drawing(ads_point cenPt, ads_real height, ads_real width)
{
	ads_point pt1, pt2, pt3, pt4;
	double dbl_sho=0.7*height*_ttoi(m_Item[2])/1500; 
    double dbl_lon=0.7*height*_ttoi(m_Item[3])/1500; 
    //int_mno=atoi(mno_str);

	int int_mty = _ttoi(m_Item[6]); 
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

	//column 외형 그리기
	pt1[X] = pt2[X] = cenPt[X] - dbl_sho/2;
	pt1[Y] = pt4[Y] = cenPt[Y] + dbl_lon/2;
	pt3[X] = pt4[X] = cenPt[X] + dbl_sho/2;
	pt3[Y] = pt2[Y] = cenPt[Y] - dbl_lon/2;
	pt1[Z] = pt2[Z] = pt3[Z] = pt4[Z] = cenPt[Z];
	AcGePoint3d point1 = asPnt3d(pt1);
	AcGePoint3d point2 = asPnt3d(pt2);
	AcGePoint3d point3 = asPnt3d(pt3);
	AcGePoint3d point4 = asPnt3d(pt4);
	AcDbLine *pLine1 = new AcDbLine(point1, point2);
	AcDbLine *pLine2 = new AcDbLine(point2, point3);
	AcDbLine *pLine3 = new AcDbLine(point3, point4);
	AcDbLine *pLine4 = new AcDbLine(point4, point1);
	PostToDb(pLine1, 4);
	PostToDb(pLine2, 4);
	PostToDb(pLine3, 4);
	PostToDb(pLine4, 4);
	pLine1->close();
	pLine2->close();
	pLine3->close();
	pLine4->close();

	ads_point pt5, pt6;
	double rad = 90.0 * PI/180.0;
	pt5[X] = (pt4[X] - pt1[X])/2.0;
	pt5[Y] = pt1[Y] + height/10.0;
	pt5[Z] = pt1[Z];
	pt6[X] = pt1[X] - height/10.0;
	pt6[Y] = (pt1[Y] - pt2[Y])/2.0;
	pt6[Z] = pt1[Z];

	AcDbObjectId recordId;
	GetDimStyleId(recordId);

	TCHAR buf[30]; 
	_tcscpy(buf, m_Item[2]); 
	AcDbRotatedDimension *pDim1
		= new AcDbRotatedDimension(0.0, point1, point4, asPnt3d(pt5), buf, recordId);
	_tcscpy(buf, m_Item[3]); 
	AcDbRotatedDimension *pDim2
		= new AcDbRotatedDimension(rad, point1, point2, asPnt3d(pt6), buf, recordId);
	PostToDb(pDim1, 3);
	PostToDb(pDim2, 3);
	pDim1->close();
	pDim2->close();

	// 주근 그리기
	ads_point pt7, pt8, pt9, pt0;
	pt7[X] = pt8[X] = pt1[X] + 50.0*0.7*height/1500; // cover width plus radius of beam
	pt7[Y] = pt0[Y] = pt1[Y] - 50.0*0.7*height/1500;
	pt9[X] = pt0[X] = pt3[X] - 50.0*0.7*height/1500;
	pt9[Y] = pt8[Y] = pt3[Y] + 50.0*0.7*height/1500;
	pt7[Z] = pt8[Z] = pt9[Z] = pt0[Z] = pt1[Z];
	AcGePoint3d center1 = asPnt3d(pt7);
	AcGePoint3d center2 = asPnt3d(pt8);
	AcGePoint3d center3 = asPnt3d(pt9);
	AcGePoint3d center4 = asPnt3d(pt0);
	AcGeVector3d normal(0.0, 0.0, 1.0);
	AcDbCircle *pCircle1 = new AcDbCircle(center1, normal, 10.0*0.7*height/1500);
	AcDbCircle *pCircle2 = new AcDbCircle(center2, normal, 10.0*0.7*height/1500);
	AcDbCircle *pCircle3 = new AcDbCircle(center3, normal, 10.0*0.7*height/1500);
	AcDbCircle *pCircle4 = new AcDbCircle(center4, normal, 10.0*0.7*height/1500);
	PostToDb(pCircle1);
	PostToDb(pCircle2);
	PostToDb(pCircle3);
	PostToDb(pCircle4);
	pCircle1->close();
	pCircle2->close();
	pCircle3->close();
	pCircle4->close();
	
	// 대근 그리기 
	AcGePoint3d hPt1(center1.x-10.0*0.7*height/1500, center1.y, center1.z);
	AcGePoint3d hPt2(center2.x, center2.y-10.0*0.7*height/1500, center2.z);
	AcGePoint3d hPt3(center3.x+10.0*0.7*height/1500, center3.y, center3.z);
	AcGePoint3d hPt4(center4.x, center4.y+10.0*0.7*height/1500, center4.z);
	AcGePoint3d hPt11(hPt1.x, center2.y, hPt1.z);
	AcGePoint3d hPt22(center3.x, hPt2.y, hPt1.z);
	AcGePoint3d hPt33(hPt3.x, center4.y, hPt1.z);
	AcGePoint3d hPt44(center1.x, hPt4.y, hPt1.z);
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

	if (num[0]==2 && num[1]==2) return;
	// mty_str 값이 2222가 아닐 경우 - 상당히 머리아프다. 	
	AcGePoint3d addCenter[4][10], hoopPt1, hoopPt2;
	for(i=0; i<num[0]-2; i++) {
		addCenter[0][i].x = center1.x + (i+1)*(center4.x - center1.x)/(num[0]-1);
		addCenter[2][i].x = center3.x - (i+1)*(center4.x - center1.x)/(num[0]-1);
		//if (i+1>(num[0]-1)/2) hoopPt1.x = addCenter[0][i].x + 10.0*0.7*height/1500.;
		//else hoopPt1.x = addCenter[0][i].x - 10.0*0.7*height/1500.;
		//hoopPt2.x = hoopPt1.x;
		addCenter[0][i].y = center1.y;
		addCenter[2][i].y = center3.y;
		addCenter[0][i].z = center1.z;
		addCenter[2][i].z = center3.z;
		//AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
		//PostToDb(pHoop);
		//pHoop->close();
	}
	//int old = i;
	if (num[1]>2) {
		for(i=0; i<num[1]-2; i++) {
			addCenter[1][i].x = center4.x;
			addCenter[3][i].x = center2.x;
			addCenter[1][i].y = center4.y - (i+1)*(center4.y - center3.y)/(num[1]-1);
			addCenter[3][i].y = center2.y + (i+1)*(center4.y - center3.y)/(num[1]-1);
			//if (i+1>(num[1]-1)/2) hoopPt1.y = addCenter[1][i].y - 10.0*0.7*height/1500.;
			//else hoopPt1.y = addCenter[1][i].y + 10.0*0.7*height/1500.;
			//hoopPt2.y = hoopPt1.y;
			addCenter[1][i].z = center4.z;
			addCenter[1][i].z = center2.z;
			//AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
			//PostToDb(pHoop);
			//pHoop->close();
		}
	}

	for(i=0; i<2; i++) {
		for(int j=0; j<num[i]-2; j++) {
			AcDbCircle *pCir1 = new AcDbCircle(addCenter[i][j], 
									normal, 10.0*0.7*height/1500);
			AcDbCircle *pCir2 = new AcDbCircle(addCenter[i+2][j], 
									normal, 10.0*0.7*height/1500);
			PostToDb(pCir1);
			PostToDb(pCir2);
			pCir1->close();
			pCir2->close();
			// i=1일 때의 addCenter값이 없어도 이 for구문이 오류가 안나더군.
		}
	}
	
	// 부대근 그리기 - 어려우니까 나중에... ads_polar를 사용하자.
	if (_tcsicmp(m_Item[9], _T("A"))==0) { 
		for(i=0; i<num[0]-2; i++) {
			if (i+1>(num[0]-1)/2) hoopPt1.x = addCenter[0][i].x + 10.0*0.7*height/1500.;
			else hoopPt1.x = addCenter[0][i].x - 10.0*0.7*height/1500.;
			hoopPt2.x = hoopPt1.x;
			hoopPt1.y = center1.y;
			hoopPt2.y = center3.y;
			hoopPt1.z = center1.z;
			hoopPt2.z = center3.z;
			AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
			PostToDb(pHoop, 2);
			pHoop->close();
		}
		//int old = i;
		if (num[1]>2) {
			for (i=0; i<num[1]-2; i++) {
				hoopPt1.x = center4.x;
				hoopPt2.x = center2.x;
				if (i+1>(num[1]-1)/2) hoopPt1.y = addCenter[1][i].y - 10.0*0.7*height/1500.;
				else hoopPt1.y = addCenter[1][i].y + 10.0*0.7*height/1500.;
				hoopPt2.y = hoopPt1.y;
				hoopPt1.z = center4.z;
				hoopPt2.z = center2.z;
				AcDbLine *pHoop = new AcDbLine(hoopPt1, hoopPt2);
				PostToDb(pHoop, 2);
				pHoop->close();
			}
		}
	}
	else if (_tcsicmp(m_Item[9], _T("B"))==0 && num[1]>2) { 
		//ads_polar
		ads_real angle;
		ads_point BHoopPt1,BHoopPt2,BHoopPt3,BHoopPt4;
		double tan = ((center4.x - center1.x)*(num[1]-1))/((num[0]-1)*(center4.y - center3.y));
		for (int i=0; i<4; i++) {
			div_t nanu = div(i,2);
			angle = (nanu.quot)*PI + atan(tan);
			BHoopPt1[X] = addCenter[i][num[nanu.rem]-3].x;
			BHoopPt1[Y] = addCenter[i][num[nanu.rem]-3].y;
			BHoopPt1[Z] = addCenter[i][num[nanu.rem]-3].z;
			if (i==3) {
				BHoopPt2[X] = addCenter[0][0].x;
				BHoopPt2[Y] = addCenter[0][0].y;
				BHoopPt2[Z] = addCenter[0][0].z;
			}
			else {
				BHoopPt2[X] = addCenter[i+1][0].x;
				BHoopPt2[Y] = addCenter[i+1][0].y;
				BHoopPt2[Z] = addCenter[i+1][0].z;
			}
			ads_polar(BHoopPt1, angle, 10.0*0.7*height/1500.,BHoopPt3);
			ads_polar(BHoopPt2, angle, 10.0*0.7*height/1500.,BHoopPt4);
			AcDbLine *pBHLine = new AcDbLine(asPnt3d(BHoopPt3), asPnt3d(BHoopPt4));
			PostToDb(pBHLine, 2);
			pBHLine->close();
			tan *= -1;
		}
	}

	// 철골 그리기 
	if (_tcsicmp(m_Item[10], _T("H"))==0) { 
		int int_hhe = _ttoi(m_Item[11]); 
		int int_hwi = _ttoi(m_Item[12]); 
		int int_ht1 = _ttoi(m_Item[13]); 
		int int_ht2 = _ttoi(m_Item[14]); 
		ads_point steelPt1, steelPt2, steelPt3, steelPt4;
		steelPt1[X] = steelPt3[X] = cenPt[X] - 0.5*int_hwi*0.7*height/1500;
		steelPt2[X] = steelPt4[X] = cenPt[X] + 0.5*int_hwi*0.7*height/1500;
		steelPt1[Y] = steelPt2[Y] = cenPt[Y] + 0.5*int_ht1*0.7*height/1500;
		steelPt3[Y] = steelPt4[Y] = cenPt[Y] - 0.5*int_ht1*0.7*height/1500;
		steelPt1[Z] = cenPt[Z];
		steelPt2[Z] = cenPt[Z];
		//AcDbLine *pHLine1 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		AcDbTrace *pHLine1 = new AcDbTrace(asPnt3d(steelPt1), asPnt3d(steelPt3),
											asPnt3d(steelPt2), asPnt3d(steelPt4));
		PostToDb(pHLine1);
		pHLine1->close();
		steelPt2[X] = steelPt1[X];
		steelPt3[X] = steelPt4[X] = steelPt1[X] + int_ht2*0.7*height/1500;
		steelPt1[Y] = steelPt3[Y] = cenPt[Y] + 0.5*int_hhe*0.7*height/1500;
		steelPt2[Y] = steelPt4[Y] = cenPt[Y] - 0.5*int_hhe*0.7*height/1500;
		//AcDbLine *pHLine2 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		AcDbTrace *pHLine2 = new AcDbTrace(asPnt3d(steelPt1), asPnt3d(steelPt3),
											asPnt3d(steelPt2), asPnt3d(steelPt4));
		PostToDb(pHLine2);
		pHLine2->close();
		steelPt2[X] = steelPt1[X] = steelPt1[X] + int_hwi*0.7*height/1500;
		steelPt3[X] = steelPt4[X] = steelPt1[X] - int_ht2*0.7*height/1500;
		//AcDbLine *pHLine3 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		AcDbTrace *pHLine3 = new AcDbTrace(asPnt3d(steelPt1), asPnt3d(steelPt3),
											asPnt3d(steelPt2), asPnt3d(steelPt4));
		PostToDb(pHLine3);
		pHLine3->close();

		ads_point dataPt;
		//char buf[30];
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - 0.3*height;
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s*%s*%s"), m_Item[11], m_Item[12], m_Item[13], m_Item[14]); 
		DrawText(dataPt, buf, 0.5*height/15.0);
	}

	if (_tcsicmp(m_Item[10], _T("B"))==0) { 
		AcGePoint3d steelPt[4];
		int int_hhe = _ttoi(m_Item[11]); 
		int int_hwi = _ttoi(m_Item[12]); 
		int int_ht1 = _ttoi(m_Item[13]); 
		//int int_ht2 = atoi(item[20]);
		steelPt[0].x = steelPt[1].x = cenPt[X] - 0.5*int_hwi*0.7*height/1500;
		steelPt[2].x = steelPt[3].x = cenPt[X] + 0.5*int_hwi*0.7*height/1500;
		steelPt[0].y = steelPt[3].y = cenPt[Y] + 0.5*int_hhe*0.7*height/1500;
		steelPt[2].y = steelPt[1].y = cenPt[Y] - 0.5*int_hhe*0.7*height/1500;

		AcDbLine *pSLine[4];
		for (i=0; i<4; i++) {
			if (i==3) pSLine[i] = new AcDbLine(steelPt[i], steelPt[0]);
			else pSLine[i] = new AcDbLine(steelPt[i], steelPt[i+1]);
			PostToDb(pSLine[i]);
			pSLine[i]->close();
		}
		steelPt[0].x = steelPt[1].x = steelPt[0].x + int_ht1*0.7*height/1500.;
		//steelPt[1].x = steelPt[1].x + int_ht1*0.7*height/1800.;
		steelPt[2].x = steelPt[2].x - int_ht1*0.7*height/1800.;
		steelPt[3].x = steelPt[3].x - int_ht1*0.7*height/1800.;
		steelPt[0].y = steelPt[0].y - int_ht1*0.7*height/1800.;
		steelPt[3].y = steelPt[3].y - int_ht1*0.7*height/1800.;
		steelPt[2].y = steelPt[2].y + int_ht1*0.7*height/1800.;
		steelPt[1].y = steelPt[1].y + int_ht1*0.7*height/1800.;

		for (i=0; i<4; i++) {
			if (i==3) pSLine[i] = new AcDbLine(steelPt[i], steelPt[0]);
			else pSLine[i] = new AcDbLine(steelPt[i], steelPt[i+1]);
			PostToDb(pSLine[i]);
			pSLine[i]->close();
		}

		ads_point dataPt;
		//char buf[30];
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - 0.3*height; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s*%s"), m_Item[11], m_Item[12], m_Item[13]);  
		DrawText(dataPt, buf, 0.5*height/15.0);
	}

	if (_tcsicmp(m_Item[10], _T("C"))==0) {  
		int int_hhe = _ttoi(m_Item[11]);  
		//int int_hwi = atoi(m_Item[12]);
		int int_ht1 = _ttoi(m_Item[13]);  
		AcDbCircle *pSCircle1
			= new AcDbCircle(asPnt3d(cenPt), normal, 0.5*int_hhe*0.7*height/1500.);
		PostToDb(pSCircle1);
		pSCircle1->close();
		AcDbCircle *pSCircle2
			= new AcDbCircle(asPnt3d(cenPt), normal, (0.5*int_hhe - int_ht1)*0.7*height/1500.);
		PostToDb(pSCircle2);
		pSCircle2->close();

		ads_point dataPt;
		//char buf[30];
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - 0.3*height; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s"), m_Item[11], m_Item[13]); 
		DrawText(dataPt, buf, 0.5*height/15.0);
	}
	
}

void CColumnList::circle_drawing(ads_point cenPt, ads_real height, ads_real width)
{
	ads_point pt1, pt2, pt3, pt4;
	double dbl_sho=_tstof(m_Item[2]);

    pt1[X] = pt2[X] = cenPt[X] - 0.7*height*dbl_sho/3000.;
	pt1[Y] = pt4[Y] = cenPt[Y] + 0.7*height*dbl_sho/3000.;
	pt3[X] = pt4[X] = cenPt[X] + 0.7*height*dbl_sho/3000.;
	pt3[Y] = pt2[Y] = cenPt[Y] - 0.7*height*dbl_sho/3000.;
	pt1[Z] = pt2[Z] = pt3[Z] = pt4[Z] = cenPt[Z];
	AcGeVector3d normal(0.0, 0.0, 1.0);
	AcDbCircle *pCircle1
		= new AcDbCircle(asPnt3d(cenPt), normal, 0.5*dbl_sho*0.7*height/1500.);
	AcDbCircle *pCircle2
		= new AcDbCircle(asPnt3d(cenPt), normal, (0.5*dbl_sho-20.)*0.7*height/1500.);
	PostToDb(pCircle1, 4);
	PostToDb(pCircle2, 2);
	pCircle1->close();
	pCircle2->close();

	ads_point pt5, pt6;
	double rad = 90.0 * PI/180.0;
	pt5[X] = (pt4[X] - pt1[X])/2.0;
	pt5[Y] = pt1[Y] + height/10.0;
	pt5[Z] = pt1[Z];
	pt6[X] = pt1[X] - height/10.0;
	pt6[Y] = (pt1[Y] - pt2[Y])/2.0;
	pt6[Z] = pt1[Z];

	AcDbObjectId recordId;
	GetDimStyleId(recordId);

	TCHAR buf[30]; 
	_tcscpy(buf, m_Item[2]); 
	AcDbRotatedDimension *pDim1
		= new AcDbRotatedDimension(0.0, asPnt3d(pt1), asPnt3d(pt4), asPnt3d(pt5), buf, recordId);
	PostToDb(pDim1, 3);
	pDim1->close();
	
	int int_mno = _ttoi(m_Item[5]); 
	ads_point mainPt[30];
	AcDbCircle *pCircle[30];
	for (int i=0; i<int_mno; i++) {
		ads_real angle = i*2.0*PI/int_mno;
		ads_polar(cenPt, angle, (0.5*dbl_sho - 30.0)*0.7*height/1500., mainPt[i]);
		pCircle[i] = new AcDbCircle(asPnt3d(mainPt[i]), normal, 10.0*0.7*height/1500.);
		PostToDb(pCircle[i]);
		pCircle[i]->close();
	}
}

void CColumnList::onlyS_drawing(ads_point cenPt, ads_real height, ads_real width)
{
	AcGeVector3d normal(0.0, 0.0, 1.0);
	if (_tcsicmp(m_Item[10], _T("H"))==0) { 
		int int_hhe = _ttoi(m_Item[11]); 
		int int_hwi = _ttoi(m_Item[12]); 
		int int_ht1 = _ttoi(m_Item[13]); 
		int int_ht2 = _ttoi(m_Item[14]); 
		ads_point steelPt1, steelPt2, steelPt3, steelPt4;
		steelPt1[X] = steelPt3[X] = cenPt[X] - 0.5*int_hwi*0.7*height/1500;
		steelPt2[X] = steelPt4[X] = cenPt[X] + 0.5*int_hwi*0.7*height/1500;
		steelPt1[Y] = steelPt2[Y] = cenPt[Y] + 0.5*int_ht1*0.7*height/1500;
		steelPt3[Y] = steelPt4[Y] = cenPt[Y] - 0.5*int_ht1*0.7*height/1500;
		steelPt1[Z] = cenPt[Z];
		steelPt2[Z] = cenPt[Z];
		//AcDbLine *pHLine1 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		AcDbTrace *pHLine1 = new AcDbTrace(asPnt3d(steelPt1), asPnt3d(steelPt3),
											asPnt3d(steelPt2), asPnt3d(steelPt4));
		PostToDb(pHLine1);
		pHLine1->close();
		steelPt2[X] = steelPt1[X];
		steelPt3[X] = steelPt4[X] = steelPt1[X] + int_ht2*0.7*height/1500;
		steelPt1[Y] = steelPt3[Y] = cenPt[Y] + 0.5*int_hwi*0.7*height/1500;
		steelPt2[Y] = steelPt4[Y] = cenPt[Y] - 0.5*int_hwi*0.7*height/1500;
		//AcDbLine *pHLine2 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		AcDbTrace *pHLine2 = new AcDbTrace(asPnt3d(steelPt1), asPnt3d(steelPt3),
											asPnt3d(steelPt2), asPnt3d(steelPt4));
		PostToDb(pHLine2);
		pHLine2->close();
		steelPt2[X] = steelPt1[X] = steelPt1[X] + int_hwi*0.7*height/1500;
		steelPt3[X] = steelPt4[X] = steelPt1[X] - int_ht2*0.7*height/1500;
		//AcDbLine *pHLine3 = new AcDbLine(asPnt3d(steelPt1), asPnt3d(steelPt2));
		AcDbTrace *pHLine3 = new AcDbTrace(asPnt3d(steelPt1), asPnt3d(steelPt3),
											asPnt3d(steelPt2), asPnt3d(steelPt4));
		PostToDb(pHLine3);
		pHLine3->close();

		ads_point dataPt;
		TCHAR buf[30]; 
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - 0.3*height;
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s*%s*%s"), m_Item[11], m_Item[12], m_Item[13], m_Item[14]); 
		DrawText(dataPt, buf, 0.6*height/15.0);
	}

	if (_tcsicmp(m_Item[10], _T("B"))==0) { 
		AcGePoint3d steelPt[4];
		int int_hhe = _ttoi(m_Item[11]); 
		int int_hwi = _ttoi(m_Item[12]); 
		int int_ht1 = _ttoi(m_Item[13]); 
		//int int_ht2 = atoi(item[20]);
		steelPt[0].x = steelPt[1].x = cenPt[X] - 0.5*int_hwi*0.7*height/1500;
		steelPt[2].x = steelPt[3].x = cenPt[X] + 0.5*int_hwi*0.7*height/1500;
		steelPt[0].y = steelPt[3].y = cenPt[Y] + 0.5*int_hhe*0.7*height/1500;
		steelPt[2].y = steelPt[1].y = cenPt[Y] - 0.5*int_hhe*0.7*height/1500;
		AcDbLine *pSLine[4];

		int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
		for (i=0; i<4; i++) 
		{
			if (i==3) pSLine[i] = new AcDbLine(steelPt[i], steelPt[0]);
			else pSLine[i] = new AcDbLine(steelPt[i], steelPt[i+1]);
			PostToDb(pSLine[i]);
			pSLine[i]->close();
		}
		steelPt[0].x = steelPt[1].x = steelPt[0].x + int_ht1*0.7*height/1500.;
		//steelPt[1].x = steelPt[1].x + int_ht1*0.7*height/1800.;
		steelPt[2].x = steelPt[2].x - int_ht1*0.7*height/1800.;
		steelPt[3].x = steelPt[3].x - int_ht1*0.7*height/1800.;
		steelPt[0].y = steelPt[0].y - int_ht1*0.7*height/1800.;
		steelPt[3].y = steelPt[3].y - int_ht1*0.7*height/1800.;
		steelPt[2].y = steelPt[2].y + int_ht1*0.7*height/1800.;
		steelPt[1].y = steelPt[1].y + int_ht1*0.7*height/1800.;
		for (i=0; i<4; i++) {
			if (i==3) pSLine[i] = new AcDbLine(steelPt[i], steelPt[0]);
			else pSLine[i] = new AcDbLine(steelPt[i], steelPt[i+1]);
			PostToDb(pSLine[i]);
			pSLine[i]->close();
		}

		ads_point dataPt;
		TCHAR buf[30]; 
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - 0.3*height; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s*%s"), m_Item[11], m_Item[12], m_Item[13]); 
		DrawText(dataPt, buf, 0.5*height/15.0);
	}

	if (_tcsicmp(m_Item[10], _T("C"))==0) { 
		int int_hhe = _ttoi(m_Item[11]); 
		int int_hwi = _ttoi(m_Item[12]); 
		int int_ht1 = _ttoi(m_Item[13]); 
		AcDbCircle *pSCircle1 = new AcDbCircle(asPnt3d(cenPt), normal, 0.5*int_hhe*0.7*height/1500.);
		PostToDb(pSCircle1);
		pSCircle1->close();
		AcDbCircle *pSCircle2 = new AcDbCircle(asPnt3d(cenPt), normal, (0.5*int_hhe - int_ht1)*0.7*height/1500.);
		PostToDb(pSCircle2);
		pSCircle2->close();

		ads_point dataPt;
		TCHAR buf[30]; 
		dataPt[X] = cenPt[X];
		dataPt[Y] = cenPt[Y] - 0.3*height; 
		dataPt[Z] = cenPt[Z];
		_stprintf(buf, _T("%s*%s"), m_Item[11], m_Item[13]); 
		DrawText(dataPt, buf, 0.5*height/15.0);
	}
}
