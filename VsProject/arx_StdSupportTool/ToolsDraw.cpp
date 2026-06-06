#include "stdafx.h"
#include "ToolsDraw.h"

ToolsDraw::ToolsDraw()
{
	m_pCLD = NULL;
	m_pSD = NULL;
}

void ToolsDraw::DrawCloudeMain()
{
	int osnap;
	AcGePoint3d pt1, pt2;
	
	rg_VarGetShort(_T("OSMODE"), osnap);
	rg_VarSetShort(_T("OSMODE"), 33);

	if(m_pCLD->m_iType == 0) //사각형
	{
		if(-1 != rg_getPoint(pt1, _T("\n >> 좌하단점을 입력하세요 :")))
			return;
		if(-1 != rg_getPointBox(pt2, _T("\n >> 우상단점을 입력하세요 :"), pt1))
			return;
	
		DrawRectangCloude(pt1, pt2);
	}
	else
	{
		if(-1 != rg_getPoint(pt1, _T("\n >> 중심점을 입력하세요 :")))
			return;
		if(-1 != rg_getPointTo(pt2, _T("\n >> 원의 반지름을 입력하세요 :"), pt1))
			return;
		
		DrawCircleCloude(pt1, pt2);
	}

	rg_VarSetShort(_T("OSMODE"), osnap);
}

void ToolsDraw::DrawRectangCloude(AcGePoint3d pt1, AcGePoint3d pt2)
{
	int in=0;
	AcGePoint3d pt;
	AcGePoint3dArray ptr, apt;
	RgDoubleArray bulgeArr;
	double arcwidth = m_pCLD->m_ArcDir/10.;

	if(!rg_twoPointToBox(pt1, pt2, ptr))
		return;

	rg_initptArray(ptr, true);
	
	pt = ptr[0];
	apt.append(pt);
	for(in=0; in<ptr.length()-1; in++)
	{
		int midcnt;
		double len, middist, enddist, angle;
		len= rg_distance(ptr[in], ptr[in+1]);
		angle = rg_angle(ptr[in], ptr[in+1]);
		middist = m_pCLD->m_ArcDir; 
		midcnt = (int)(len/middist);

		enddist = (midcnt == 0) ? len : (len-(middist*(midcnt-1)))/2.;
		
		for(int i=0; i<=midcnt; i++)
		{
			double dist = (i==0 || i==midcnt) ? enddist : middist;
			
			pt = rg_polar(pt, angle, dist);
			apt.append(pt);
			bulgeArr.Append(0.5);
		}
	}

	rg_MakePLineW(apt, bulgeArr, false, -1, arcwidth, m_pCLD->m_Layer, m_pCLD->m_Color);
	
	if(m_pCLD->m_bChkNum)
		DrawCloudeNumber();

	if(m_pCLD->m_bHold)
		DrawCloudeHold();
}

void ToolsDraw::DrawCircleCloude(AcGePoint3d pt1, AcGePoint3d pt2)
{
	AcGePoint3d pt;
	AcGePoint3dArray apt;
	RgDoubleArray bulgeArr;
	double arcwidth = m_pCLD->m_ArcDir/10.;

	int in=0, midcnt;
	double rad, alen, ang, indexang;
	rad = rg_distance(pt1, pt2);
	alen = m_pCLD->m_ArcDir;
	ang = acos((pow(rad, 2)+pow(rad, 2)-pow(alen, 2))/(2*rad*rad)); //제2 코사인 법칙
	midcnt = (int)(DTR(360)/ang);
	
	if(midcnt < 2){
		AfxMessageBox(_T("입력한 호의 지름으로 그릴 수 없습니다."));
		return;
	}

	pt = rg_polar(pt1, M_PI/2., rad);
	apt.append(pt);

	indexang = ang;
	while(indexang < 2*M_PI)
	{
		pt = rg_polar(pt1, M_PI/2.+indexang, rad);
		apt.append(pt);
		bulgeArr.Append(0.5);
		indexang += ang;
	}
	pt = rg_polar(pt1, M_PI/2., rad);
	apt.append(pt);
	bulgeArr.Append(0.5);

	rg_MakePLineW(apt, bulgeArr, false, -1, arcwidth, m_pCLD->m_Layer, m_pCLD->m_Color);
	
	if(m_pCLD->m_bChkNum)
		DrawCloudeNumber();

	if(m_pCLD->m_bHold)
		DrawCloudeHold();
	
}

void ToolsDraw::DrawCloudeNumber()
{
	AcGePoint3d pt1, pt2, p1, p2, p3;
	AcGePoint3dArray apt;

	int track = 1;
	int grcode = 0;
	bool cancel = true;
	int *type;
	resbuf* result;
	
	if(-1 != rg_getPoint(pt1, _T("\n >> 개정 차수 기준점을 입력하세요 :")))
			return;

	type = new int(1);
	result = acutNewRb(RTPOINT);
	acutPrintf(_T("\n >> 개정차수 종료점을 입력하세요 : "));
	
	while(3!=grcode)
	{
		if(acedGrRead(track,type,result)==RTNORM)
		{
			grcode=*type;
			if(grcode==5)
			{
				if(ads_redraw(NULL,1)==RTNORM)
				{
					rg_Ap2Agp(result->resval.rpoint, pt2);
										
					p1 = rg_polar(pt1, DTR(90), rg_distance(pt1, pt2));
					p2 = rg_polar(pt1, DTR(210), rg_distance(pt1, pt2));
					p3 = rg_polar(pt1, DTR(330), rg_distance(pt1, pt2));

					rg_line(p1, p2, -1, 0);
					rg_line(p2, p3, -1, 0);
					rg_line(p3, p1, -1, 0);
				}
			}
		}
		else
		{
			cancel = false;
			break;
		}
	}
		
	rg_Ap2Agp(result->resval.rpoint, pt2);
	p1 = rg_polar(pt1, DTR(90), rg_distance(pt1, pt2));
	p2 = rg_polar(pt1, DTR(210), rg_distance(pt1, pt2));
	p3 = rg_polar(pt1, DTR(330), rg_distance(pt1, pt2));
	apt.append(p1); apt.append(p2); apt.append(p3);
	rg_MakePLine(apt, true, 0, m_pCLD->m_Layer, m_pCLD->m_Color);
	
	rg_MakeText(m_pCLD->m_Num, pt1, rg_distance(pt1, pt2)*0.5, 5, 0.0, 
		m_pCLD->m_TextStyle, 1.0, m_pCLD->m_Layer, m_pCLD->m_Color);  

	acutRelRb(result);
	free(type);

	acedRedraw(NULL,2);
}
	
void ToolsDraw::DrawCloudeHold()
{
	AcGePoint3dArray apt;
	AcGePoint3d pt1, pt2, pt3, pt;
	int adjust = 4, in = 0, index = 0;
	double angle;

	if(-1 != rg_getPoint(pt1,_T("\n >> HOLD 인출선 첫점을 선택하세요 : ")))
		return;

	if(-1 != rg_getPointTo(pt2, _T("\n >> 인출선 꺾인점을 선택하세요 : "), pt1))
		return;
	
	double scale = acdbCurDwg()->ltscale();
	rg_MakeSolidCircle(pt1, m_pCLD->m_HoldTextSize*scale/5., m_pCLD->m_Layer, m_pCLD->m_Color);

	rg_MakeLine(pt1, pt2, m_pCLD->m_Layer, m_pCLD->m_Color);

	if(-1 != rg_getPointTo(pt3, _T("\n >> 인출선 끝점을 선택하세요 : "), pt2))
		return;

	rg_MakeLine(pt2, pt3, m_pCLD->m_Layer, m_pCLD->m_Color);
	
	angle = rg_angle(pt2, pt3);
	if( M_PI/2. < angle && angle <M_PI+M_PI/2.)
	{
		angle += M_PI;
		adjust = 6;
	}

	pt = rg_polar(pt3, rg_angle(pt2, pt3), m_pCLD->m_HoldTextSize*scale/2.);
	rg_MakeText(_T("HOLD"), pt, m_pCLD->m_HoldTextSize*scale, adjust, 
		angle, m_pCLD->m_TextStyle, 1.0, m_pCLD->m_Layer, m_pCLD->m_Color);
}

void ToolsDraw::ChangeSpToPMain()
{
	CString str;
	double DistGap=500, DetVal=1;
	int in1=0, in2=0;
	AcGePoint3d ap;
	
	//정밀값과 변환간격 입력
	if(m_pSD){
		DetVal = m_pSD->m_DetVal;
		DistGap = m_pSD->m_DistGap;
	}

	str.Format(_T("\n>> 정밀값[0.1 ~ 10.0] < %.1f > :"), DetVal);
	if(!rg_getReal(DetVal, str, DetVal))
		return;	

	str.Format(_T("\n>> 변환간격 < %.1f > :"), DistGap);
	if(!rg_getReal(DistGap, str, DistGap))
		return;

	if(m_pSD){
		m_pSD->m_DetVal = DetVal;
		m_pSD->m_DistGap = DistGap;
	}
	
	//spline 객체를 가져옴
	AcDbObjectIdArray entarr;
	rg_getEntList(entarr, SPL_TYPE);

	//spline의 fitPoint 또는 입력한 변환간격 기준으로 polyline를 그린다.
	for(in1=0; in1<entarr.length(); in1++)
	{
		BOOL bret = FALSE;

		AcGePoint3dArray ptr;
		AcDbSpline* pSpline = (AcDbSpline*)rg_OpenEntity(entarr[in1], true, false);
			
		int fitCnt = pSpline->numFitPoints();
		if(fitCnt > 2)
		{
			for(in2=0; in2<fitCnt; in2++)
			{
				pSpline->getFitPointAt(in2, ap);
				ptr.append(ap);
			}

			bret = ChangeSpToP(pSpline, ptr, DetVal); //fitPoint가 있을때
		}
		else{
			bret = ChangeSpToP(pSpline, DistGap, DetVal); //fitPoint가 없을때 (trim으로 잘라내면 fitPoint가 사라진다.)
		}

		if(bret==TRUE){
			pSpline->close();
			rg_EntDelete(entarr[in1]);
		}
	}
}

//하나의 Spline에 대해서 fitpoint를 기준으로 해서 polyline으로 변환한다.
BOOL ToolsDraw::ChangeSpToP(AcDbSpline* pSpline, AcGePoint3dArray& ptr, double DetVal)
{
	int in1 = 0, in2 = 0;
	AcGePoint3d ap;
	AcGePoint3dArray retPtr, apt;
	RgDoubleArray bulgeArr;
	double Sdist=0.0, Edist;
	
	//첫번째 포인트는 무조건 추가
	retPtr.append(ptr[0]);
	
	for(in1=0; in1<ptr.length()-1; in1++)
	{
		if(Acad::eOk != pSpline->getDistAtPoint(ptr[in1], Sdist)){
			acutPrintf(_T("\nPolyLine으로 변환 실패!"));
			return FALSE;
		}
		if(Acad::eOk != pSpline->getDistAtPoint(ptr[in1+1], Edist)){
			acutPrintf(_T("\nPolyLine으로 변환 실패!"));
			return FALSE;
		}

		//Spline에서 구간 Sdist부터 Edist까지 재귀적으로 호출하여 ptr과 bulgearr를 가져온다.
		if(!reflexiveSpToP(pSpline, Sdist, Edist, DetVal, retPtr, bulgeArr))
		{
			acutPrintf(_T("\nPolyLine으로 변환 실패!"));
			return FALSE;
		}
	}
	
	//중복된 점을 삭제한다.
	rg_setNormalPtArray(retPtr, apt);
	//변환된 Polyline을 그린다.

	rg_MakePLine(apt, bulgeArr, false);

	return TRUE;
}

//하나의 Spline에 대해서 변환간격을 기준으로 해서 polyline으로 변환한다.
BOOL ToolsDraw::ChangeSpToP(AcDbSpline* pSpline, double DistGap, double DetVal)
{
	double Sdist=0.0, Edist=0.0, limitdist=0.0;
	AcGePoint3dArray retPtr, apt;
	RgDoubleArray bulgeArr;
	AcGePoint3d sp, ep;

	Edist = DistGap;

	pSpline->getStartPoint(sp); //Spline의 첫점
	pSpline->getEndPoint(ep);  //Spline의 끝점
	
	//첫번째 점은 무조건 추가
	retPtr.append(sp);

	//Spline읠 총길이를 가져옴
	if(Acad::eOk != pSpline->getDistAtPoint(ep, limitdist))
	{
		acutPrintf(_T("\nPolyLine으로 변환 실패!"));
		return FALSE;
	}

	// 변환간격 기준으로 Spline을 재귀적으로 호출하여 ptr과 bulgearr를 가져온다.
	while(Edist < limitdist)
	{	
		if(!reflexiveSpToP(pSpline, Sdist, Edist, DetVal, retPtr, bulgeArr))
		{
			acutPrintf(_T("\nPolyLine으로 변환 실패!"));
			return FALSE;
		}
		Edist += DistGap;
		Sdist += DistGap;
	}
	
	// 마지막 구간에 대해 재귀적으로 호출하여 ptr과 bulgearr을 가져온다.
	if(!reflexiveSpToP(pSpline, Sdist, limitdist, DetVal, retPtr, bulgeArr))
	{
		acutPrintf(_T("\nPolyLine으로 변환 실패!"));
		return FALSE;
	}

	//중복된 점을 삭제한다.
	rg_setNormalPtArray(retPtr, apt);
	//변환된 Polyline을 그린다.
	rg_MakePLine(apt, bulgeArr, false);

	return TRUE;
}


//
//           . sm                10등분 높이 : sll과 pll의 길이, srr과 prr의 길이
//      . sl      ' sr            4등분 높이 : sl과 pl의 길이, sr과 pr의 길이
// sll.'              ' .srr      2등분 높이 : sm과 pm의 길이
//  .'                    ' .
//  +-+---+-----+-----+---+-+
// ps pll pl    pm    pr prr pe
//
// * 조건*
//
//1.구간 ps부터 pe까지 양쪽 끝으로 10등분, 4등분
//2.양쪽에 등분한 높이의 차이가 DetVal보다 작으면 Arc로 간주, 모든 높이가 DetVal보다 작으면 직선으로 간주
//3.10등분, 4등분한 높이가 2등분한 높이보다 크면 반등분 하여 재계산
//4.2등분한 높이가 반지름보다 작으면 반등분 하여 재계산 
//5.조건에 만족하지 않으면 반등분 하여 재계산
//6.Arc에서 Arc가 180도가 넘으면 반등분 하여 재계산
//
BOOL ToolsDraw::reflexiveSpToP(AcDbSpline* pSpline,
							   double mindist, double maxdist, double DetVal,
							   AcGePoint3dArray& ptr,
							   RgDoubleArray& bulgeArr)
{
	AcGePoint3d ps, pe, pm, pl, pr, pll, prr, sm, sl, sr, sll, srr, parc;
	double minH=0.0, mH=0.0, lH=0.0, rH=0.0, llH=0.0, rrH=0.0, distH1=0.0, distH2=0.0, bulge=0.0;
	double lldist=0.0, ldist=0.0, mdist=0.0, rdist=0.0, rrdist=0.0;
	
	DetVal = DetVal == 0.0 ? 1.0 : DetVal;
	
	//구간 점을 가져온다.
	if(Acad::eOk != pSpline->getPointAtDist(mindist, ps))
		return FALSE;
	
	if(Acad::eOk != pSpline->getPointAtDist(maxdist, pe))
		return FALSE;

	//직선상의 등분점을 계산한다.
	pm = rg_dividePoint(ps, pe, 2);
	pl = rg_dividePoint(ps, pe, 4);
	pr = rg_dividePoint(pe, ps, 4);
	pll = rg_dividePoint(ps, pe, 10);
	prr = rg_dividePoint(pe, ps, 10);

	//Spline의 등분구간을 계산한다.
	lldist = mindist + (maxdist-mindist)/10.;
	ldist = mindist + (maxdist-mindist)/4.;
	mdist = mindist + (maxdist-mindist)/2.;
	rdist = maxdist - (maxdist-mindist)/4.;
	rrdist = maxdist - (maxdist-mindist)/10.;
	
	//Spline의 등분점을 계산한다.
	if(Acad::eOk != pSpline->getPointAtDist(ldist, sl))
		return FALSE;
	if(Acad::eOk != pSpline->getPointAtDist(mdist, sm))
		return FALSE;
	if(Acad::eOk != pSpline->getPointAtDist(rdist, sr))
		return FALSE;
	if(Acad::eOk != pSpline->getPointAtDist(lldist, sll))
		return FALSE;
	if(Acad::eOk != pSpline->getPointAtDist(rrdist, srr))
		return FALSE;

	//각 등분 높이를 계산하고 등분별 높이 차이를 계산한다.
	lH = rg_distance(pl, sl);
	mH = rg_distance(pm, sm);
	rH = rg_distance(pr, sr);
	llH = rg_distance(pll, sll);
	rrH = rg_distance(prr, srr);
	minH = lH > rH ? rH : lH;
	distH1 = fabs(lH)-fabs(rH);
	distH2 = fabs(llH)-fabs(rrH);

	//조건에 만족하면 Arc 또는 line으로 만든다.
	if((-1*DetVal < distH1 && distH1 < DetVal) && (-1*DetVal < distH2 && distH2 < DetVal) &&
		(mH > minH) && (rg_distance(ps, pe)/2. > mH))
	{
		AcGePoint3d parc;
		rg_getArcCenter(ps, pe, sm, parc); //호의 중심점을 구한다.
		
		if(llH < DetVal && lH < DetVal && rH < DetVal && rrH < DetVal){ //직선 조건
			ptr.append(pe);
			bulgeArr.Append(0);
		}
		else                                                       //Arc 조건 
		{	 
			double MAng = rg_angle(parc, sm);
			double SAng = rg_angle(parc, ps);
			double EAng = rg_angle(parc, pe);
			
			if(rg_angle(parc, ps) > rg_angle(parc, pe)){ //반시계방향
				if(M_PI <= rg_Angle(EAng, SAng)){ // Arc가 180도를 넘으면 반등분 하여 재계산
					if(!reflexiveSpToP(pSpline, mindist, mdist, DetVal, ptr, bulgeArr))
						return FALSE;
					if(!reflexiveSpToP(pSpline, mdist, maxdist, DetVal, ptr, bulgeArr))
						return FALSE;
				}else{                          // Arc로 간주
					ptr.append(pe);
					bulge = (-1)*rg_getBulge(pe, ps, parc);
					bulgeArr.Append(bulge);
				}
				
			}else{                                   //시계방향
				if(M_PI <= rg_Angle(SAng, EAng)){	// Arc가 180도를 넘으면 반등분 하여 재계산
					if(!reflexiveSpToP(pSpline, mindist, mdist, DetVal, ptr, bulgeArr))
						return FALSE;
					if(!reflexiveSpToP(pSpline, mdist, maxdist, DetVal, ptr, bulgeArr))
						return FALSE;
				}else{                          // Arc로 간주
					ptr.append(pe);
					bulge = rg_getBulge(ps, pe, parc);	
					bulgeArr.Append(bulge);
				}
			}
		}
		
		return TRUE;
	}

	//조건을 만족하지 않으면 반등분 하여 재계산
	if(!reflexiveSpToP(pSpline, mindist, mdist, DetVal, ptr, bulgeArr))
		return FALSE;
	if(!reflexiveSpToP(pSpline, mdist, maxdist, DetVal, ptr, bulgeArr))
		return FALSE;

	return TRUE;
}

void ToolsDraw::MultiDistance()
{
	RgStringArray cmdArr;
	AcDbObjectIdArray EntIDArr;
	AcGePoint3d pt1, pt2, px;
	double ltScale = 0;
	double totdistance = 0, distance=0 , angle = 0;
	int ret = 0, stat=0;
	CString str;
	
	rg_VarGetReal(_T("LTSCALE"), ltScale);
	
	ads_printf(_T("\n>> Multi Distance ..."));	
	
	cmdArr.RemoveAll();
	cmdArr.Append(_T("H"));
	cmdArr.Append(_T("h"));
	cmdArr.Append(_T("F"));
	cmdArr.Append(_T("f"));
	
	EntIDArr.removeAll();

	MulDistData MD;
	MD.Load();

	while(1)
	{	
		if(ret==0)
		{
			ret = rg_getPoint(pt1, _T("\n>> 문자크기(H)/소수점자리수(F)/<시작점> : "), &cmdArr);			
			if(ret == -3) 
				return;
			else if(0 <= ret && ret <= 1){
				MD.Load();
				str.Format(_T("\n>> 문자크기 <%s> :"), rg_strFtos(MD.m_txtHeight));
				rg_getReal(MD.m_txtHeight, str, MD.m_txtHeight);
				MD.Save();
				ret = 0;
			}else if(2 <= ret && ret <= 3){
				MD.Load();
				str.Format(_T("\n>> 소수점 자리수 <%d> :"), MD.m_digit);
				rg_getInt(MD.m_digit, str, MD.m_digit);
				MD.Save();
				ret = 0;
			}
		}

		if(ret == -1)
		{	
			if(distance <= 0)
				ret = rg_getPointTo(pt2, _T("\n <다음점> : "), pt1);
			else{
				str.Format(_T("\n>> distance = %s <다음점> :"), rg_strFtos(distance, MD.m_digit));
				ret = rg_getPointTo(pt2, str, pt1);
			}

			if(ret == -1)
			{
				distance = rg_distance(pt1, pt2);
				angle = rg_angle(pt1, pt2);	
				px = rg_dividePoint(pt1, pt2);
				if(0 < angle && angle <= DTR(90)){
					px = rg_polar(px, angle+DTR(90), MD.m_txtHeight * ltScale);
				}else if(DTR(90) < angle && angle <= DTR(180)){
					px = rg_polar(px, angle+DTR(270), MD.m_txtHeight * ltScale);
					angle += DTR(180);
				}else if(DTR(180) < angle && angle <= DTR(270)){
					px = rg_polar(px, angle+DTR(270), MD.m_txtHeight * ltScale);
					angle += DTR(180);
				}else{
					px = rg_polar(px, angle+DTR(90), MD.m_txtHeight * ltScale);
				}
				
				AcDbObjectId EntID = rg_MakeText(rg_strFtos(distance, MD.m_digit), px, MD.m_txtHeight * ltScale, 5, angle);  
				if(EntID.isValid()){
					EntIDArr.append(EntID);
					totdistance += distance;
				}

			}
			else
			{
				if(totdistance > 0){
					str.Format(_T("\n>> 총 거리 = %s"), rg_strFtos(totdistance,MD.m_digit));
					ads_printf(str.GetBuffer(str.GetLength()-1));
				}

				rg_EntDelete(EntIDArr);
				return;
			}
			pt1 = pt2;
		}
	}
}


void ToolsDraw::DrawUnitPlanDraw()
{
	if(acedGetAcadDwgView()) acedGetAcadDwgView()->SetFocus(); 

	RgStringArray AreaList;

	FILE *fp;
	CString sPath = acpxDataLocation(8) + _T("\\unit_tmp.dat");
	
    if ((fp = _tfopen(sPath, _T("r"))) == NULL){
		ads_printf(_T("\n<*ERROR*> 'UNIT_TMP.DAT' 파일을 열 수  없습니다."));
		return;
    }

	CString str;
	char sbuffer[1024] = {0};
	while(TRUE){
		fgets(sbuffer, 1024, fp);
		if(feof(fp)) break;

		*(sbuffer+strlen(sbuffer)-1) = '\0';

#ifdef _UNICODE
		str = CA2T(sbuffer);
#else
		str = sbuffer;
#endif	
	
		RgStringArray strList;
		rg_strsplit(str, strList, _T('\t'), false);
		if(strList.Length() != 3) continue;
		
		AreaList.Append(str);
	}

    fclose(fp);

	if(AreaList.Length() <= 0){
		ads_printf(_T("\n<*ERROR*> 실명 리스트가 존재하지 않습니다."));
		return;
	}

	/////////////////////////////////////////////////////////////
	double area;
	if(m_pUD->m_Type){
		area = ToolsMan::Get_Area();
		if(area <= 0)
			return;
	}

	int osnap;
	AcGePoint3d pt;
	AcGePoint3dArray apt;
	
	int track = 1;
	int grcode = 0;
	bool bTrue = true;
	int *type;
	resbuf* result;
	
	rg_VarGetShort(_T("OSMODE"), osnap);
	rg_VarSetShort(_T("OSMODE"), 33);

	type = new int(1);
	result = acutNewRb(RTPOINT);
	acutPrintf(_T("\n >> 기준점을 입력하세요 : "));
	
	while(3!=grcode){
		if(acedGrRead(track,type,result)==RTNORM){
			grcode=*type;
			if(grcode==5){
				if(ads_redraw(NULL,1)==RTNORM)
				{
					rg_Ap2Agp(result->resval.rpoint, pt);
					
					if(m_pUD->m_Type == FALSE)
						DrawTempAreaSchedule(pt, AreaList);
					else
						DrawTempRoomName(pt);
				}
			}
		}
		else
		{
			bTrue = false;
			break;
		}
	}
		
	if(bTrue){
		if(m_pUD->m_Type == FALSE)
			DrawAreaSchedule(pt, AreaList);
		else
			DrawRoomName(pt, area);

	}
	acutRelRb(result);
	free(type);

	acedRedraw(NULL,2);

	rg_VarSetShort(_T("OSMODE"), osnap);
}

void ToolsDraw::DrawTempAreaSchedule(AcGePoint3d pt, RgStringArray& AreaList)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3;
	double sHeight = m_pUD->m_SSizeH*acdbCurDwg()->ltscale();
	double sWidth = m_pUD->m_SSizeW*acdbCurDwg()->ltscale();

	p1 = pt;
	for(in=0; in<=AreaList.Length(); in++){
		p2 = rg_polar(p1, 0, sWidth*3);
		rg_line(p1, p2, -1, 0);
		rg_lineOffset(p1, p2, sHeight*(-1), p1, p2); 
	}	
	rg_line(p1, p2, -1, 0);
	
	p2 = pt;
	p3 = p1;
	rg_line(p2, p3, -1, 0);
	rg_lineOffset(p2, p3, sWidth, p2, p3); 
	rg_line(p2, p3, -1, 0);
	rg_lineOffset(p2, p3, sWidth, p2, p3); 
	rg_line(p2, p3, -1, 0);
	rg_lineOffset(p2, p3, sWidth, p2, p3); 
	rg_line(p2, p3, -1, 0);
}

void ToolsDraw::DrawAreaSchedule(AcGePoint3d pt, RgStringArray& AreaList)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3, pt1, pt2, pt3;
	double sHeight = m_pUD->m_SSizeH*acdbCurDwg()->ltscale();
	double sWidth = m_pUD->m_SSizeW*acdbCurDwg()->ltscale();
	double tSize = m_pUD->m_TSize*acdbCurDwg()->ltscale();

	p1 = pt;
	for(in=0; in<=AreaList.Length(); in++)
	{	
		p2 = rg_polar(p1, 0, sWidth*3);

		rg_MakeLine(p1, p2, m_pUD->m_SLayer, -1);

		pt1 = rg_polar(p1, 0, sWidth*0.5);
		pt2 = rg_polar(p1, 0, sWidth*1.5);
		pt3 = rg_polar(p1, 0, sWidth*2.5);
		pt1 = rg_polar(pt1, DTR(270), sHeight*0.5);
		pt2 = rg_polar(pt2, DTR(270), sHeight*0.5);
		pt3 = rg_polar(pt3, DTR(270), sHeight*0.5);

		if(in==0)
		{
			rg_MakeText(_T("실명"), pt1, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);  
			rg_MakeText(_T("면적(㎡)"), pt2, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);  
			rg_MakeText(_T("면적(평)"), pt3, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);  
		}else
		{
			RgStringArray strList;
			rg_strsplit(AreaList[in-1], strList, _T('\t'), false);
			if(strList.Length() == 3){
				rg_MakeText(strList[0], pt1, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);  
				rg_MakeText(strList[1], pt2, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);  
				rg_MakeText(strList[2], pt3, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);  
			}
		}

		rg_lineOffset(p1, p2, sHeight*(-1), p1, p2); 
	}	
	
	rg_MakeLine(p1, p2, m_pUD->m_SLayer, -1);

	p2 = pt;
	p3 = p1;
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
	rg_lineOffset(p2, p3, sWidth, p2, p3); 
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
	rg_lineOffset(p2, p3, sWidth, p2, p3); 
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
	rg_lineOffset(p2, p3, sWidth, p2, p3); 
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
}

void ToolsDraw::DrawTempRoomName(AcGePoint3d pt)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3;
	double sHeight = m_pUD->m_SSizeH*acdbCurDwg()->ltscale();
	double sWidth = m_pUD->m_SSizeW*acdbCurDwg()->ltscale();

	p1 = pt;
	p2 = rg_polar(p1, 0, sWidth*2);
	rg_line(p1, p2, -1, 0);
	rg_lineOffset(p1, p2, sHeight*(-1), p1, p2); 
	rg_line(p1, p2, -1, 0);
	rg_lineOffset(p1, p2, sHeight*(-1), p1, p2); 
	rg_line(p1, p2, -1, 0);
	
	p2 = pt;
	p3 = p1;
	rg_line(p2, p3, -1, 0);
	rg_lineOffset(p2, p3, sWidth*2, p2, p3); 
	rg_line(p2, p3, -1, 0);
	
	p2 = rg_polar(p1, 0, sWidth);
	p3 = rg_polar(p2, DTR(90), sHeight);
	rg_line(p2, p3, -1, 0);
}

void ToolsDraw::DrawRoomName(AcGePoint3d pt, double area)
{
	int in=0;
	AcGePoint3dArray ptr;
	AcGePoint3d p1, p2, p3;
	double sHeight = m_pUD->m_SSizeH*acdbCurDwg()->ltscale();
	double sWidth = m_pUD->m_SSizeW*acdbCurDwg()->ltscale();
	double tSize = m_pUD->m_TSize*acdbCurDwg()->ltscale();

	p1 = pt;
	p2 = rg_polar(p1, 0, sWidth*2);
	rg_MakeLine(p1, p2, m_pUD->m_SLayer, -1);
	rg_lineOffset(p1, p2, sHeight*(-1), p1, p2); 
	rg_MakeLine(p1, p2, m_pUD->m_SLayer, -1);
	rg_lineOffset(p1, p2, sHeight*(-1), p1, p2); 
	rg_MakeLine(p1, p2, m_pUD->m_SLayer, -1);
	p2 = pt; p3 = p1;
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
	rg_lineOffset(p2, p3, sWidth*2, p2, p3); 
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
	p2 = rg_polar(p1, 0, sWidth);
	p3 = rg_polar(p2, DTR(90), sHeight);
	rg_MakeLine(p2, p3, m_pUD->m_SLayer, -1);
	
	double area1 = area / 1000000.0 ;
	double area2 = area1 / 3.3058;

	p2 = rg_polar(pt, 0, sWidth);
	p2 = rg_polar(p2, DTR(270), sHeight*0.5);
	rg_MakeText(m_pUD->m_SN_Name, p2, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);
	p2 = rg_polar(pt, 0, sWidth*0.5);
	p2 = rg_polar(p2, DTR(270), sHeight*1.5);
	rg_MakeText(rg_strFtos(area1, m_pUD->m_TPCS), p2, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);
	p2 = rg_polar(p2, 0, sWidth);
	rg_MakeText(rg_strFtos(area2, m_pUD->m_TPCS), p2, tSize, 5, 0.0, m_pUD->m_TStyle, 1.0, m_pUD->m_TLayer);
}

void ToolsDraw::NomalizeVertex()
{
	AcDbObjectIdArray EntIdArr;
	AcDbObjectId OutEntId, InEntId;
	AcDbPolyline* pOutPLine = NULL;
	AcDbPolyline* pInPLine = NULL;

	acutPrintf(_T("\n 바깥 레일 선택 : "));
	
	EntIdArr.removeAll();
	rg_getEntList(EntIdArr, PLW_TYPE);
	if(EntIdArr.length() > 0)
	{
		OutEntId = EntIdArr[0];
		pOutPLine = (AcDbPolyline*)rg_OpenEntity(OutEntId, true, false);
		if(!pOutPLine){
			AfxMessageBox(_T("바깥 레일 PolyLine을 가져오지 못했습니다."));
			return;
		}
	}

	acutPrintf(_T("\n 안쪽 레일 선택 : "));

	EntIdArr.removeAll();
	rg_getEntList(EntIdArr, PLW_TYPE);
	if(EntIdArr.length() > 0)
	{
		InEntId = EntIdArr[0];
		pInPLine = (AcDbPolyline*)rg_OpenEntity(InEntId, true, false);
		if(!pInPLine){
			AfxMessageBox(_T("안쪽 레일 PolyLine을 가져오지 못했습니다."));
			pOutPLine->close();
			return;
		}
	}

	AcGePoint3dArray RetOutArr, RetInArr;
	ReCalcVertex(pOutPLine, pInPLine, &RetOutArr, &RetInArr);
	
	if(RetOutArr.length() != RetInArr.length()){
		AfxMessageBox(_T("계산된 레일의 정점 개수가 다릅니다."));
		return;
	}

	rg_MakePLine(RetOutArr, false, 0.0);
	rg_MakePLine(RetInArr, false, 0.0);

	pOutPLine->close();
	pInPLine->close();

	rg_EntDelete(OutEntId);
	rg_EntDelete(InEntId);
}

void ToolsDraw::ReCalcVertex(AcDbPolyline* pOutPLine, AcDbPolyline* pInPLine, 
							 AcGePoint3dArray* RetOutArr, AcGePoint3dArray* RetInArr)
{
	int OutVertCnt = pOutPLine->numVerts();
	int InVertCnt = pInPLine->numVerts();
	
	if(OutVertCnt == 0 || InVertCnt == 0 || OutVertCnt != InVertCnt){
		AfxMessageBox(_T("레일의 정점 개수가 없거나 다릅니다."));
		return;
	}

	RetOutArr->removeAll();
	RetInArr->removeAll();

	double OutDist = 0, InDist = 0, OutLength = 0, OutGep = 0;
	AcGePoint3d pt1, pt2;
	AcGePoint3d OutPt, InPt;

	while(1)
	{
		if(Acad::eOk != pOutPLine->getPointAtDist(OutDist, OutPt))
			break;

		RetOutArr->append(OutPt);

		pInPLine->getClosestPointTo(OutPt, InPt);
		RetInArr->append(InPt);

		OutDist += 100;
	}
}