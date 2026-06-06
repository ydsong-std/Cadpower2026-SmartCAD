// PileFootList.cpp: implementation of the CPileFootList class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdarx.h"
#include "resource.h"
#include "PileFootList.h"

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

CPileFootList::CPileFootList()
{

}

CPileFootList::~CPileFootList()
{

}

bool CPileFootList::CalcRatio(double width, double height)
{
	return ( width/(m_nCol+0.5) < 0.65*height/m_nRow );
}

void CPileFootList::Draw(ads_point fp, ads_point lp)
{
	DrawFrame(fp, lp);

	TCHAR section[16] = _T("PILE-FOOT LIST"); 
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

void CPileFootList::DrawFrame(ads_point fp, ads_point lp)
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
	for(int i=0; i<m_nRow; i++) {
		rawPt[Y] = fp[Y] - i*height;
		DrawIndex(rawPt, height, lp[X] - fp[X]);
	}
	
}

void CPileFootList::DrawIndex(ads_point pt, ads_real height, ads_real width)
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
	//DrawText(cenPt, "Name", 0.5*height/12.0, 9);
	DrawText(cenPt, _T("부재"), 0.5*height/12.0, 9); 
	PostToDb(pLine5, 5);
	pLine5->close();

	cenPt[Y] = pt[Y] - 0.43*height;
	//DrawText(cenPt, "Type", 0.5*height/12.0, 9);
	DrawText(cenPt, _T("종류"), 0.5*height/12.0, 9); 

	int i = 0;
	//char index[4][15] = {"Pile Length", "Pile Size", "Pile Number", ""};
	TCHAR index[4][15] = {_T("파일 길이"), _T("파일 크기"), _T("파일 개수"), _T("")};
	while(_tcscmp(index[i],_T(""))!=0) {// index를 아래에서 위로 쓰고 있음.
		cenPt[Y] = pt[Y] - height + (2*i + 1)*height/36.0;
		DrawText(cenPt, index[i], 0.5*height/15.0, 9);
		i++;
	}

	rawPt1[Y] = rawPt2[Y] = pt[Y] - height + i*height/18.0;
	ArrayLine(rawPt1, 1, width, i, height/18.0);
}

void CPileFootList::DrawSection(ads_point fp, ads_point lp, int cnt)
{
	// 각 cell의 중심점 잡기
	ads_point cenPt;
	ads_real height = (fp[Y] - lp[Y])/m_nRow;
	ads_real width = (lp[X] - fp[X])/(m_nCol+0.5);
	div_t res = div(cnt, m_nCol);
	cenPt[X] = fp[X] + (res.rem+1)*width; // index부분의 비율이 0.5라서 가능한 식.
	cenPt[Y] = fp[Y] - height*res.quot - 0.45*height;
	cenPt[Z] = fp[Z];

	// 부재 부호 쓰기
	ads_point txtPt;
	txtPt[X] = cenPt[X];
	txtPt[Y] = cenPt[Y] + 0.45*height - height/24.0;
	txtPt[Z] = cenPt[Z];
	DrawText(txtPt, m_Item[0], 0.5*height/12.0);
	
	txtPt[Y] = cenPt[Y] - (1.0 - 0.45)*height + 5.0*height/36.0;
	DrawText(txtPt, m_Item[1], 0.5*height/18.0);
	txtPt[Y] = cenPt[Y] - (1.0 - 0.45)*height + 3.0*height/36.0;
	DrawText(txtPt, m_Item[2], 0.5*height/18.0);
	txtPt[Y] = cenPt[Y] - (1.0 - 0.45)*height + height/36.0;
	DrawText(txtPt, m_Item[3], 0.5*height/18.0);
	
	ads_real scale = (fp[Y] - lp[Y])/100000.0;
/*
	int nType = atoi(m_Item[1]);
	int i;
	CString dwgfile[3][12] = {  {"PF300_1.DWG", "PF300_2.DWG", "PF300_3.DWG", "PF300_4.DWG", "PF300_5.DWG", "PF300_6.DWG", "PF300_7.DWG", "PF300_8.DWG", "PF300_9.DWG", "PF300_10.DWG", "PF300_11.DWG", "PF300_12.DWG"},
								{"PF350_1.DWG", "PF350_2.DWG", "PF350_3.DWG", "PF350_4.DWG", "PF350_5.DWG", "PF350_6.DWG", "PF350_7.DWG", "PF350_8.DWG", "PF350_9.DWG", "PF350_10.DWG", "PF350_11.DWG", "PF350_12.DWG"},
								{"PF400_1.DWG", "PF400_2.DWG", "PF400_3.DWG", "PF400_4.DWG", "PF400_5.DWG", "PF400_6.DWG", "PF400_7.DWG", "PF400_8.DWG", "PF400_9.DWG", "PF400_10.DWG", "PF400_11.DWG", "PF400_12.DWG"}
								};
	if(m_Item[2] == "300") i=0;
	else if(m_Item[2] == "350") i=1;
	else if(m_Item[2] == "400") i=2;
	else return;

	ffile += "struct\\" + dwgfile[i][nType-1];
*/
	TCHAR dwgfile[_MAX_PATH];   
	_stprintf(dwgfile, _T("%s\\PF%s_%s.DWG"), m_strDwgPath, m_Item[2], m_Item[1]);  

	ads_command(RTSTR,_T("INSERT"), RTSTR,dwgfile, RTPOINT,cenPt, RTREAL,scale,  
                RTSTR,_T(""), RTSTR,_T(""), RTNONE);  
}
