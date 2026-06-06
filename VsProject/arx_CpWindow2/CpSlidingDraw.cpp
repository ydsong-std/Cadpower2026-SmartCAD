// KcSweDraw.cpp
//

#include "stdafx.h"			//-- by iknow... 2004.01.28 --//
#include "CpSlidingDlg.h"
#include "CpSlidingDraw.h"


const int CENTER_EXTEND = 200;

extern "C" 
void WindowSlidingElevDraw(void)
{
	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction()) return;

	CpSlidingDlg dlg;
	if (dlg.DoModal() == IDOK) {
		CpSlidingData dat;

		dat.SetType(dlg.GetType());
		dat.SetIsOpenMark(dlg.GetIsOpenMark());
		dat.SetIsFrameSpace(dlg.GetIsFrameSpace());
		dat.SetFrameSpace(dlg.GetFrameSpace());
		dat.SetFrameSize(dlg.GetFrameSize());
		dat.SetWinSize(dlg.GetWinSize());
		dat.SetWinNum(dlg.GetWinNum());
		dat.SetIsOpenWidth(dlg.GetIsOpenWidth());
		dat.SetOpenWidth(dlg.GetOpenWidth());
		dat.SetIsOpenHeight(dlg.GetIsOpenHeight());
		dat.SetOpenHeight(dlg.GetOpenHeight());	
		dat.SetXpos(dlg.GetXpos());
		dat.SetYpos(dlg.GetYpos());
		dat.SetLayer(dlg.GetLayer());
		dat.SetFrameColor(dlg.GetFrameColor());
		dat.SetWinColor(dlg.GetWinColor());
		dat.SetMarkColor(dlg.GetMarkColor());
		dat.SetCenterColor(dlg.GetCenterColor());
		
		dat.Draw();

	}
}

// 실제로 슬라이딩 창 입면을 그린다.
void CpSlidingData::Draw()
{
	AcGePoint3d bpt,tbpt;	

//-- by iknow... 2004.02.09 --// 사용자 요구사항으로 osnap, ortho 등을 일괄 초기화 처리에서 제외.
	struct resbuf cecolor, celtype, clayer;
	CpOsMode::GetPtr()->initialize();
	CpOsMode::GetPtr()->addMask(CpOsMode::kEnd|CpOsMode::kMid|CpOsMode::kInt|CpOsMode::kPerp);
	xacSetVarInt(_T("CMDECHO"), 0);  
	ads_command(RTSTR,_T("undo"),RTSTR,_T("group"),RTNONE);  
	ads_getvar(_T("CECOLOR"), &cecolor);  
	ads_getvar(_T("CELTYPE"), &celtype);  
	ads_getvar(_T("CLAYER"), &clayer);  

	if(xacGetPoint(_T("\n>> 기준점을 입력하세요:"),bpt)!=RTNORM) return;  	
	xacDelta(bpt,0.0,m_nXpos,m_nYpos,tbpt);
	switch(GetType()) {
	// A 유형 그리기
	case 0:
		TypeADraw(tbpt);
		break;
	// B 유형 그리기
	case 1:
		TypeBDraw(tbpt);
		break;
	}

	ads_setvar(_T("CECOLOR"), &cecolor);  
	ads_setvar(_T("CELTYPE"), &celtype);  
	ads_setvar(_T("CLAYER"), &clayer);  
	ads_command(RTSTR,_T("undo"),RTSTR,_T("end"),RTNONE);  
	xacSetVarInt(_T("CMDECHO"), 1);  
	CpOsMode::GetPtr()->restore();
//

//	if(xacGetPoint("\n>> 기준점을 입력하세요:",bpt)!=RTNORM) return;	
//	xacDelta(bpt,0.0,m_nXpos,m_nYpos,tbpt);
//	xacInit();
//	switch(GetType()) {
//	// A 유형 그리기
//	case 0:
//		TypeADraw(tbpt);
//		break;
//	// B 유형 그리기
//	case 1:
//		TypeBDraw(tbpt);
//		break;
//	}
//	xacReset();
}

void CpSlidingData::TypeADraw(const AcGePoint3d bpt)
{
	CpCweFramePoint fpt;
	FrameDraw(fpt, bpt);
	WindowTypeADraw(fpt, bpt);
}

void CpSlidingData::TypeBDraw(const AcGePoint3d bpt)
{
	CpCweFramePoint fpt;
	FrameDraw(fpt, bpt);
	WindowTypeBDraw(fpt, bpt);
}

void CpSlidingData::FrameDraw(CpCweFramePoint& fpt, AcGePoint3d bpt)
{
	AcGePoint3d tpt;
	AcGePoint3d opt1, opt2, opt3;
	AcGePoint3d ipt1, ipt2, ipt3;
	AcGePoint3d cpt1, cpt2;

	xacSetEntProp(GetLayer(), GetFrameColor());

	// 외부 프레임 1
	xacPolar(bpt, 0, GetOpenWidth(), opt1);
	xacCreateLine(bpt, opt1, TRUE);
	// 내부 프레임 1
	xacPolar(bpt, 0, GetFrameSize(), tpt);
	xacPolar(tpt, XDTR(90), GetFrameSize(), tpt);
	xacPolar(tpt, 0, GetOpenWidth() - (GetFrameSize() * 2), ipt1);
	xacCreateLine(tpt, ipt1, TRUE);
	
	// 외부 프레임 2
	xacPolar(opt1, XDTR(90), GetOpenHeight(), opt2);
	xacCreateLine(opt1, opt2, TRUE);
	// 내부 프레임 2
	xacPolar(ipt1, XDTR(90), GetOpenHeight() - (GetFrameSize() * 2), ipt2);
	xacCreateLine(ipt1, ipt2, TRUE);

	// 외부 프레임 3
	xacPolar(opt2, XDTR(180), GetOpenWidth(), opt3);
	xacCreateLine(opt2, opt3, TRUE);
	// 내부 프레임 3
	xacPolar(ipt2, XDTR(180), GetOpenWidth() - (GetFrameSize() * 2), ipt3);
	xacCreateLine(ipt2, ipt3, TRUE);

	// 외부 프레임 4
	xacCreateLine(opt3, bpt, TRUE);
	// 내부 프레임 4
	xacCreateLine(ipt3, tpt, TRUE);

	// 프레임 간격이 지정된 경우 중심선을 그려준다.
	if (GetIsFrameSpace()) {
		xacSetEntProp(GetLayer(), GetCenterColor());

		xacPolar(bpt, XDTR(-90), GetFrameSpace(), cpt1);
		xacPolar(cpt1, XDTR(180), CENTER_EXTEND + GetFrameSpace(), cpt1);
		xacPolar(opt1, XDTR(-90), GetFrameSpace(), cpt2);
		xacPolar(cpt2, 0, CENTER_EXTEND + GetFrameSpace(), cpt2);
		xacCreateLine(cpt1, cpt2, TRUE);

		xacPolar(opt1, 0, GetFrameSpace(), cpt1);
		xacPolar(cpt1, XDTR(-90), CENTER_EXTEND + GetFrameSpace(), cpt1);
		xacPolar(opt2, 0, GetFrameSpace(), cpt2);
		xacPolar(cpt2, XDTR(90), CENTER_EXTEND + GetFrameSpace(), cpt2);
		xacCreateLine(cpt1, cpt2, TRUE);

		xacPolar(opt2, XDTR(90), GetFrameSpace(), cpt1);
		xacPolar(cpt1, 0, CENTER_EXTEND + GetFrameSpace(), cpt1);
		xacPolar(opt3, XDTR(90), GetFrameSpace(), cpt2);
		xacPolar(cpt2, XDTR(180), CENTER_EXTEND + GetFrameSpace(), cpt2);
		xacCreateLine(cpt1, cpt2, TRUE);

		xacPolar(opt3, XDTR(180), GetFrameSpace(), cpt1);
		xacPolar(cpt1, XDTR(90), CENTER_EXTEND + GetFrameSpace(), cpt1);
		xacPolar(bpt, XDTR(180), GetFrameSpace(), cpt2);
		xacPolar(cpt2, XDTR(-90), CENTER_EXTEND + GetFrameSpace(), cpt2);
		xacCreateLine(cpt1, cpt2, TRUE);

	}

	fpt.m_opt1 = bpt;
	fpt.m_opt2 = opt1;
	fpt.m_opt3 = opt2;
	fpt.m_opt4 = opt3;

	fpt.m_ipt1 = tpt;
	fpt.m_ipt2 = ipt1;
	fpt.m_ipt3 = ipt2;
	fpt.m_ipt4 = ipt3;
}

void CpSlidingData::WindowTypeADraw(CpCweFramePoint& fpt, const AcGePoint3d bpt)
{
	BOOL bFirst, bEnd, bFlag;
	int i;
	double nTotalWidth, nTotalHeight, nUnitHeight, nUnitDist;
	AcGePoint3d tpt, fpt1, fpt2, mpt1, mpt2, ept1, ept2;
	AcGePoint3d wpt1, wpt2, wpt3, wpt4;

	xacSetEntProp(GetLayer(), GetWinColor());

	nTotalWidth = GetOpenWidth() - (GetFrameSize() * 2);
	nTotalHeight = GetOpenHeight() - (GetFrameSize() * 2);
	nUnitHeight = nTotalHeight - (GetWinSize() * 2);

	// 창의 갯수가 짝수인 경우
	if ((GetWinNum() % 2) == 0) {
		nUnitDist = (nTotalWidth - (GetWinSize() * 2) - (GetWinSize() * (GetWinNum() + ((GetWinNum() / 2) - 2)))) / GetWinNum();
		
		xacPolar(fpt.m_ipt1, 0, GetWinSize(), tpt);
		xacPolar(tpt, XDTR(90), GetWinSize(), wpt1);
		for(i = 0;i < GetWinNum();i++) {	
			bFirst = FALSE;
			bEnd = FALSE;

			xacPolar(wpt1, 0, nUnitDist, wpt2);
			xacPolar(wpt2, XDTR(90), nUnitHeight, wpt3);
			xacPolar(wpt3, XDTR(180), nUnitDist, wpt4);

			if ((i % 4) == 0) {
				xacPolar(wpt2, XDTR(-90), GetWinSize(), fpt1);
				xacPolar(wpt3, XDTR(90), GetWinSize(), fpt2);
				bFirst = TRUE;
			}

			if ((i % 4) == 3) {
				xacPolar(wpt1, XDTR(-90), GetWinSize(), ept1);
				xacPolar(wpt4, XDTR(90), GetWinSize(), ept2);
				bEnd = TRUE;
			}

			if (GetIsOpenMark()) {
				// 홀수번째 창
				if ((i % 2) == 0) {
					if (i < (GetWinNum() - 1))
						OpenMarkDraw(wpt2, wpt3, nUnitDist, XAC_RIGHT_SIDE);
					else
						OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
				}
				// 짝수번째 창
				else
					OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
			}

			xacSetEntProp(GetLayer(), GetWinColor());

			xacCreateLine(wpt1, wpt2, TRUE);
			if (bFirst)
				xacCreateLine(fpt1, fpt2, TRUE);
			else
				xacCreateLine(wpt2, wpt3, TRUE);
			xacCreateLine(wpt3, wpt4, TRUE);
			if (bEnd)
				xacCreateLine(ept1, ept2, TRUE);
			else
				xacCreateLine(wpt4, wpt1, TRUE);		

			if ((i % 2) == 0)
				xacPolar(wpt2, 0, GetWinSize(), wpt1);
			else {
				xacPolar(wpt2, 0, GetWinSize() * 2, wpt1);
				if (i != (GetWinNum() - 1)) {
					xacPolar(wpt2, 0, GetWinSize(), mpt1);
					xacPolar(mpt1, XDTR(-90), GetWinSize(), mpt1);
					xacPolar(mpt1, XDTR(90), nTotalHeight, mpt2);
					xacCreateLine(mpt1, mpt2, TRUE);
				}
			}
		}
	}
	// 창의 갯수가 홀수인 경우
	else {				
		nUnitDist = (nTotalWidth - (GetWinSize() * 2) - (GetWinSize() * (GetWinNum() - 1))) / GetWinNum();
				
		xacPolar(fpt.m_ipt1, 0, GetWinSize(), tpt);
		xacPolar(tpt, XDTR(90), GetWinSize(), wpt1);
		for(i = 0;i < GetWinNum();i++) {
			bFirst = FALSE;
			bEnd = FALSE;
			bFlag = FALSE;

			xacPolar(wpt1, 0, nUnitDist, wpt2);
			xacPolar(wpt2, XDTR(90), nUnitHeight, wpt3);
			xacPolar(wpt3, XDTR(180), nUnitDist, wpt4);

			if (i == 0) {				
				xacPolar(wpt2, XDTR(-90), GetWinSize(), fpt1);				
				xacPolar(wpt3, XDTR(90), GetWinSize(), fpt2);
				bFirst = TRUE;
			}
			else if (i == (GetWinNum() - 1)) {				
				xacPolar(wpt1, XDTR(-90), GetWinSize(), ept1);				
				xacPolar(wpt4, XDTR(90), GetWinSize(), ept2);
				bEnd = TRUE;
			}

			if (!bFirst && !bEnd) {
				if (GetWinNum() > 3 && (i % 2) == 0) {
					xacPolar(wpt1, XDTR(-90), GetWinSize(), fpt1);
					xacPolar(wpt4, XDTR(90), GetWinSize(), fpt2);
					xacPolar(wpt2, XDTR(-90), GetWinSize(), ept1);
					xacPolar(wpt3, XDTR(90), GetWinSize(), ept2);
					bFlag = TRUE;
				}
			}

			if (GetIsOpenMark()) {
				// 홀수번째 창
				if ((i % 2) == 0) {
					if (i < (GetWinNum() - 1))
						OpenMarkDraw(wpt2, wpt3, nUnitDist, XAC_RIGHT_SIDE);
					else
						OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
				}
				// 짝수번째 창
				else
					OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
			}

			xacSetEntProp(GetLayer(), GetWinColor());

			xacCreateLine(wpt1, wpt2, TRUE);
			if (bFirst || bFlag)
				xacCreateLine(fpt1, fpt2, TRUE);
			else
				xacCreateLine(wpt2, wpt3, TRUE);
			xacCreateLine(wpt3, wpt4, TRUE);
			if (bEnd || bFlag)
				xacCreateLine(ept1, ept2, TRUE);
			else
				xacCreateLine(wpt4, wpt1, TRUE);		

			xacPolar(wpt2, 0, GetWinSize(), wpt1);
		}
	}
}

void CpSlidingData::WindowTypeBDraw(CpCweFramePoint& fpt, const AcGePoint3d bpt)
{
	BOOL bFirst, bEnd, bFlag;
	int i;
	double nTotalWidth, nTotalHeight, nUnitHeight, nUnitDist;
	AcGePoint3d tpt, fpt1, fpt2, mpt1, mpt2, ept1, ept2;
	AcGePoint3d wpt1, wpt2, wpt3, wpt4;

	xacSetEntProp(GetLayer(), GetWinColor());

	nTotalWidth = GetOpenWidth() - (GetFrameSize() * 2);
	nTotalHeight = GetOpenHeight() - (GetFrameSize() * 2);
	nUnitHeight = nTotalHeight - (GetWinSize() * 2);

	// 창의 갯수가 짝수인 경우
	if ((GetWinNum() % 2) == 0) {
		nUnitDist = (nTotalWidth - (GetWinSize() * 2) - (GetWinSize() * (GetWinNum() + ((GetWinNum() / 2) - 2)))) / GetWinNum();
		
		xacPolar(fpt.m_ipt1, 0, GetWinSize(), tpt);
		xacPolar(tpt, XDTR(90), GetWinSize(), wpt1);
		for(i = 0;i < GetWinNum();i++) {	
			bFirst = FALSE;
			bEnd = FALSE;

			xacPolar(wpt1, 0, nUnitDist, wpt2);
			xacPolar(wpt2, XDTR(90), nUnitHeight, wpt3);
			xacPolar(wpt3, XDTR(180), nUnitDist, wpt4);
			
			if ((i % 4) == 1) {
				xacPolar(wpt1, XDTR(-90), GetWinSize(), fpt1);
				xacPolar(wpt4, XDTR(90), GetWinSize(), fpt2);
				bFirst = TRUE;
			}
			
			if ((i % 4) == 2) {				
				xacPolar(wpt2, XDTR(-90), GetWinSize(), ept1);
				xacPolar(wpt3, XDTR(90), GetWinSize(), ept2);
				bEnd = TRUE;
			}

			if (GetIsOpenMark()) {
				// 홀수번째 창
				if ((i % 2) == 0) {
					if (i < (GetWinNum() - 1))
						OpenMarkDraw(wpt2, wpt3, nUnitDist, XAC_RIGHT_SIDE);
					else
						OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
				}
				// 짝수번째 창
				else
					OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
			}

			xacSetEntProp(GetLayer(), GetWinColor());

			xacCreateLine(wpt1, wpt2, TRUE);
			if (bEnd)
				xacCreateLine(ept1, ept2, TRUE);
			else
				xacCreateLine(wpt2, wpt3, TRUE);
			xacCreateLine(wpt3, wpt4, TRUE);
			if (bFirst)
				xacCreateLine(fpt1, fpt2, TRUE);
			else
				xacCreateLine(wpt4, wpt1, TRUE);		

			if ((i % 2) == 0)
				xacPolar(wpt2, 0, GetWinSize(), wpt1);
			else {
				xacPolar(wpt2, 0, GetWinSize() * 2, wpt1);
				if (i != (GetWinNum() - 1)) {
					xacPolar(wpt2, 0, GetWinSize(), mpt1);
					xacPolar(mpt1, XDTR(-90), GetWinSize(), mpt1);
					xacPolar(mpt1, XDTR(90), nTotalHeight, mpt2);
					xacCreateLine(mpt1, mpt2, TRUE);
				}
			}
		}
	}
	// 창의 갯수가 홀수인 경우
	else {
		nUnitDist = (nTotalWidth - (GetWinSize() * 2) - (GetWinSize() * (GetWinNum() - 1))) / GetWinNum();
				
		xacPolar(fpt.m_ipt1, 0, GetWinSize(), tpt);
		xacPolar(tpt, XDTR(90), GetWinSize(), wpt1);
		for(i = 0;i < GetWinNum();i++) {
			bFlag = FALSE;

			xacPolar(wpt1, 0, nUnitDist, wpt2);
			xacPolar(wpt2, XDTR(90), nUnitHeight, wpt3);
			xacPolar(wpt3, XDTR(180), nUnitDist, wpt4);

			if ((i % 2) == 1) {
				xacPolar(wpt1, XDTR(-90), GetWinSize(), fpt1);
				xacPolar(wpt4, XDTR(90), GetWinSize(), fpt2);
				xacPolar(wpt2, XDTR(-90), GetWinSize(), ept1);
				xacPolar(wpt3, XDTR(90), GetWinSize(), ept2);
				bFlag = TRUE;
			}

			if (GetIsOpenMark()) {
				// 홀수번째 창
				if ((i % 2) == 0) {
					if (i < (GetWinNum() - 1))
						OpenMarkDraw(wpt2, wpt3, nUnitDist, XAC_RIGHT_SIDE);
					else
						OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
				}
				// 짝수번째 창
				else
					OpenMarkDraw(wpt1, wpt4, nUnitDist, XAC_LEFT_SIDE);
			}

			xacSetEntProp(GetLayer(), GetWinColor());
			
			xacCreateLine(wpt1, wpt2, TRUE);
			if (bFlag)
				xacCreateLine(ept1, ept2, TRUE);
			else
				xacCreateLine(wpt2, wpt3, TRUE);
			xacCreateLine(wpt3, wpt4, TRUE);
			if (bFlag)
				xacCreateLine(fpt1, fpt2, TRUE);
			else
				xacCreateLine(wpt4, wpt1, TRUE);		

			xacPolar(wpt2, 0, GetWinSize(), wpt1);
		}
	}
}

void CpSlidingData::OpenMarkDraw1(AcGePoint3d cpt,double ang)							 
{
	AcGePoint3dArray pa;
	AcGePoint3d pt1,pt2,pt3;

	xacPolar(cpt,ang,80,pt1);
	xacDelta(pt1,ang,75,-75,pt2);
	xacDelta(pt1,ang,75,75,pt3);
	
	pa.append(pt1);
	pa.append(pt2);
	pa.append(pt3);

	xacSetEntProp(GetLayer(), GetMarkColor());	
	xacCreatePolyline(pa,TRUE,TRUE);
}


void CpSlidingData::OpenMarkDraw(const AcGePoint3d wpt1, const AcGePoint3d wpt2,
							 const double nUnitDist, const int nSide)
{
	double nDist, nOffset;
	AcGePoint3d tpt, mpt1, mpt2, mpt3;
	AcGePoint3dArray ptArr;
	double scale=50;	

	nDist = wpt1.distanceTo(wpt2);
	nOffset = nUnitDist / 6.45;

	switch(nSide) {
	case XAC_RIGHT_SIDE:
		xacPolar(wpt1, XDTR(90), nDist / 2.0, tpt);
		xacPolar(tpt, XDTR(180), nOffset, mpt1);
		xacPolar(mpt1, XDTR(180), 1.5 * scale, tpt);
		xacPolar(tpt, XDTR(90), 1.5 * scale, mpt2);
		xacPolar(tpt, XDTR(-90), 1.5 * scale, mpt3);
		break;
	case XAC_LEFT_SIDE:
		xacPolar(wpt1, XDTR(90), nDist / 2.0, tpt);
		xacPolar(tpt, 0, nOffset, mpt1);
		xacPolar(mpt1, 0, 1.5 * scale, tpt);
		xacPolar(tpt, XDTR(90), 1.5 * scale, mpt2);
		xacPolar(tpt, XDTR(-90), 1.5 * scale, mpt3);
		break;
	}

	ptArr.append(mpt1);
	ptArr.append(mpt2);
	ptArr.append(mpt3);

	xacSetEntProp(GetLayer(), GetMarkColor());
	xacCreatePolyline(ptArr, TRUE, TRUE);
	
	for(int i=0;i<ptArr.length();i++)
		ptArr.removeAt(i);
}