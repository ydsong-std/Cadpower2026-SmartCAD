#include "stdafx.h"


/*	- blocked by iknow
//#include "dimsetdlg.h"
//#include "dimcolorsetdlg.h"
#include "extdxflib.h"
#include "cp8layer.h"
#include "DimMainDlg.h"
*/


_TCHAR* BLOCKNAME[4] = { _T("Z_NONE"), _T("Z_DOT"), _T("Z_TICK"), _T("Z_ARROW")};	
extern CDimMainDlg _DimMainDlg;


int LineEntMake(ads_point p1, ads_point p2)
{
	CString LAYER;
	struct resbuf *ent;
	ads_point p210;

//	LAYER = _getLayerName("C21");
	TCHAR strbuf[50];	
	Check_Layer(_T("C21"), strbuf);	
	LAYER = strbuf;


	p210[X] = p210[Y] = 0.0; p210[Z] = 1.0;
	ent = ads_buildlist(RTDXF0, _T("LINE"), 8, LAYER.GetBuffer(LAYER.GetLength()),	
		10, p1, 11, p2, 
		62, 0 /*_DimColorSetDlg.GetBlockColor()*/, 210, p210, 0); // by iknow. 블럭색동일화.
	if (ent == NULL) {
		ads_fail(_T(" Unable to create list\n"));	
		return RTERROR;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_fail(_T(" Unable to create entity.\n"));	
		return RTERROR;
	}
	return RTNORM;
}

int UpdateDimBlock(int N, _TCHAR *blockname)
{
	struct resbuf *block, *ls, *sbuf;
	ads_name subname;
	int count=0, circlecount=0;
	ads_point p1, p2;
	//double DIMASZ = _DimSetDlg.m_dot_length;

//-- by iknow... 2005.12.13 --// 블록 크기에 따라 블록 연장선이 튀어나오는 문제가 발생. 수정함.
	double blockheight = 3;
	double blockwidth = _DimMainDlg.m_dBlockWidth*3;
	//double blockheight = 1;
	//double blockwidth = _DimMainDlg.m_dBlockWidth;
//

	block = ads_tblsearch(_T("BLOCK"), blockname, 0);	
	if (!block) return RTERROR;
	ls = dxf(block, -2); //get sub entity name
	ads_name_set(ls->resval.rlname, subname);
	do {
		sbuf = ads_entget(subname);
		ls = dxf(sbuf, 62); //color
		if (ls) ls->resval.rint = 0 /*_DimColorSetDlg.GetBlockColor()*/; // by iknow. 블럭색 치수선과 동일화.
		ls = dxf(sbuf, 0);
		count++;
		//처음 두 라인은 십자선!!!
		if (_tcsicmp(ls->resval.rstring, _T("LINE")) == 0 && count < 3) {	
			if (count==1) {
				p1[X] = -blockheight; p1[Y] =  0.0; p1[Z] = 0.0;
				p2[X] =  blockheight; p2[Y] =  0.0; p2[Z] = 0.0;
			} 
			if (count == 2) {
				p1[X] =  0.0; p1[Y] = -blockheight; p1[Z] = 0.0;
				p2[X] =  0.0; p2[Y] =  blockheight; p2[Z] = 0.0;
			}
			ls = dxf(sbuf, 10); //시작점
			ads_point_set(p1, ls->resval.rpoint);
			ls = dxf(sbuf, 11); //끝점
			ads_point_set(p2, ls->resval.rpoint);
			ads_entmod(sbuf);
			continue;
		}
			
		switch (N) {
		case 1 : // dot
			if (_tcsicmp(ls->resval.rstring, _T("CIRCLE")) == 0) {	
				circlecount++;
				ls = dxf(sbuf, 40); //radius
				if (circlecount == 1)
					ls->resval.rreal = blockwidth/2;
				else if (circlecount == 2)
					ls->resval.rreal = blockwidth/4;
				ads_entmod(sbuf);
			}
			break;
		case 2 : //tick 
			if (_tcsicmp(ls->resval.rstring, _T("LINE")) == 0) {	
				if (count < 3) continue;
				p1[X] = -blockwidth/2; p1[Y] = -blockwidth/2; p1[Z] = 0.0;
				p2[X] =  blockwidth/2; p2[Y] =  blockwidth/2; p2[Z] = 0.0;
				ls = dxf(sbuf, 10); //시작점
				ads_point_set(p1, ls->resval.rpoint);
				ls = dxf(sbuf, 11); //끝점
				ads_point_set(p2, ls->resval.rpoint);
				ads_entmod(sbuf);
			}
			break;
		case 3 : //arrow
			if (_tcsicmp(ls->resval.rstring, _T("LINE")) == 0) {	
				if (count < 3) continue;
				p1[X] = -blockheight*2; p1[Y] = -blockwidth/2; p1[Z] = 0.0;
				p2[X] = -blockheight*2; p2[Y] =  blockwidth/2; p2[Z] = 0.0;
				switch (count) {
				case 3 :
					ls = dxf(sbuf, 11); //끝점
					ads_point_set(p1, ls->resval.rpoint);
					ads_entmod(sbuf);
					break;
				case 4 :
					ls = dxf(sbuf, 11); //끝점
					ads_point_set(p2, ls->resval.rpoint);
					ads_entmod(sbuf);
					break;
				case 5 :
					ls = dxf(sbuf, 10); //시작점
					ads_point_set(p1, ls->resval.rpoint);
					ls = dxf(sbuf, 11); //끝점
					ads_point_set(p2, ls->resval.rpoint);
					ads_entmod(sbuf);
				}
			}
		}
	} while (ads_entnext(subname, subname) == RTNORM);
	ads_relrb(block);
	return RTNORM;
}

int CreateDimBlock(int N, _TCHAR *blockname)
{
	TCHAR LAYER[50];	
	struct resbuf *ent;
	ads_point p0, p1, p2, p3, p4, p5, p6;

//	double length, tickwidth, tickheight, dotradius, arrowwidth, arrowheight;
//	sprintf(LAYER, "%s", _getLayerName("C21"));
	Check_Layer(_T("C21"), LAYER);	

//-- by iknow... 2005.12.13 --// 블록 크기에 따라 블록 연장선이 튀어나오는 문제가 발생. 수정함.
	double blockheight = 3;
	double blockwidth = _DimMainDlg.m_dBlockWidth*3;
	//double blockheight = 1;
	//double blockwidth = _DimMainDlg.m_dBlockWidth;
//
	p0[X] = p0[Y] = p0[Z] = 0.0;
	ent = ads_buildlist(RTDXF0, _T("BLOCK"), 2, blockname, 8, LAYER, 10, p0, 70, 0, RTNONE);	
	if (ent == NULL) {
		ads_fail(_T(" Unable to create block list.\n"));	
		return RTERROR;
	}
	if (ads_entmake(ent) != RTNORM) {
		ads_fail(_T(" Unable to create block entity.\n"));	
		return RTERROR;
	}
	// 공통 십자선 그리기...
	p1[X] = -blockheight; p1[Y] =  0.0; p1[Z] = 0.0;
	p2[X] =  blockheight; p2[Y] =  0.0; p2[Z] = 0.0;
	p3[X] =  0.0; p3[Y] = -blockheight; p3[Z] = 0.0;
	p4[X] =  0.0; p4[Y] =  blockheight; p4[Z] = 0.0;
	if (LineEntMake(p1, p2) != RTNORM) return RTERROR;
	if (LineEntMake(p3, p4) != RTNORM) return RTERROR;
	switch (N) {
	case 1 : //dot
		ent = ads_buildlist(RTDXF0, _T("CIRCLE"), 8, LAYER, 10, p0, 40, blockwidth/2,	
			62, 0 /*_DimColorSetDlg.GetBlockColor()*/, RTNONE); // by iknow. 블럭색 치수선과 동일화.
		if (ent) ads_entmake(ent);
		ent = ads_buildlist(RTDXF0, _T("CIRCLE"), 8, LAYER, 10, p0, 40, blockwidth/4,	
			62, 0 /*_DimColorSetDlg.GetBlockColor()*/, RTNONE); // by iknow. 블럭색 치수선과 동일화.
		if (ent) ads_entmake(ent);
		break;
	case 2 : //tick
		p5[X] = -blockwidth/2; p5[Y] = -blockwidth/2; p5[Z] = 0.0;
		p6[X] =  blockwidth/2; p6[Y] =  blockwidth/2; p6[Z] = 0.0;
		if (LineEntMake(p5, p6) != RTNORM) return RTERROR;
		break;
	case 3 : //arrow
		p5[X] = -blockheight*2; p5[Y] = -blockwidth/2; p5[Z] = 0.0;
		p6[X] = -blockheight*2; p6[Y] =  blockwidth/2; p6[Z] = 0.0;
		if (LineEntMake(p0, p5) != RTNORM) return RTERROR;
		if (LineEntMake(p0, p6) != RTNORM) return RTERROR;
		if (LineEntMake(p5, p6) != RTNORM) return RTERROR;
	}
	ent = ads_buildlist(RTDXF0, _T("ENDBLK"), RTNONE);	
	if (!ent || ads_entmake(ent) != RTKWORD) {
			ads_fail(_T(" Unable to close block entities.\n"));	
			return RTERROR;
	}
	return RTNORM;
}

//Dimension에 쓰이는 블럭들을 생성한다.
int MakeDimBlock()
{
	struct resbuf *ent;
	int state;

	for (int i=0; i<4; i++) {
		ent = ads_tblsearch(_T("BLOCK"), BLOCKNAME[i], 0);	
		if (ent) {
			ads_relrb(ent);
			state = UpdateDimBlock(i, BLOCKNAME[i]);
		} else state = CreateDimBlock(i, BLOCKNAME[i]);
		if (state != RTNORM) return RTERROR;
	}
	return RTNORM;
}

// added by iknow
int MakeDimBlock(int index, bool reDefine) // 블록별, 재정의 조건별.
{
	struct resbuf *ent;
	int state;

	ent = ads_tblsearch(_T("BLOCK"), BLOCKNAME[index], 0);	
	if (ent)
	{
		ads_relrb(ent);
		if (reDefine)
			state = UpdateDimBlock(index, BLOCKNAME[index]);
	}
	else
		state = CreateDimBlock(index, BLOCKNAME[index]);

	return state;
}