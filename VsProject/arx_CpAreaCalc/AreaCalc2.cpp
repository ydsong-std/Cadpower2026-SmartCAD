#include "stdafx.h"
#include "AreaCalc2.h"
#include "AreaDlg2.h"


//////////////////////////////////////////////////////////////////////////

extern "C" void AreaCalcSecond()
{
	// ACRX_CMD_SESSION 
	ads_printf(_T("\n>> 면적 계산..."));

	//-- by iknow... 2007.2.26 --//
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}   

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);
		return;
	}

	AreaDlg2::StartDlg();	
}


//////////////////////////////////////////////////////////////////////////

int	InputProcess(CString& rStrResult);

// modeless 대화상자에서 "-boundary" 명령 사용을 위해 별도 명령으로 처리..
extern "C" void AreaCalcInput()
{
	AreaDlg2* pDlg = AreaDlg2Ptr();
	if (pDlg==NULL)		return;

	int nSel = pDlg->m_List.GetNextItem(-1, LVIS_SELECTED);

	CString strRet;
	int nRet = InputProcess(strRet);

	if (nRet==1)	// 계산식..
		pDlg->m_List.SetItemText(nSel, 1, strRet);
	else if (nRet==2)	// CAD 구적치..
	{
		pDlg->m_List.SetItemText(nSel, 1, STRING_CAD_INPUT);
		pDlg->m_List.SetItemText(nSel, 3, strRet);
	}
	if (nRet!=0)	pDlg->UpdateList();
}

// 실패0, 산식1, 구적치2...
int	InputProcess(CString& rStrResult)
{
	AreaDlg2* pDlg = AreaDlg2Ptr();
	if (pDlg==NULL)		return 0;

	CString strFormat0, strFormat1, strFormat2;	// 산식, 결정면적, CAD구적치
	strFormat0.Format(_T("0.%d"), pDlg->m_nEdt0);
	strFormat0 = _T('%') + strFormat0 + _T('f');
	strFormat0 = strFormat0 + _T("X") + strFormat0;
	strFormat2.Format(_T("0.%d"), pDlg->m_nEdt2);
	strFormat2 = _T('%') + strFormat2 + _T('f');

//-- by iknow... 2007.7.23 --// 사용됐던값 저장하도록 수정 요청...
	//int nType = 1;
	//CString strMsg;
	//strMsg.Format(_T("\n면적 지정방법 선택 [(1)점지정/(2)점지정/(3)점지정] - <%d>: "), nType);
	//int nRet = acedGetInt(strMsg, &nType);
	//if (nRet!=RTNORM)	return 0;
	acutPrintf(_T("\n>>면적 지정방법 [(1)점지정/(2)점지정/(3)점지정] ..."));
	static int nType = 0;	
	if (nType==0)
	{
		int nRet = acedGetInt(_T("\n>>지정방법을 선택하세요 [1/2/3] : "), &nType);
		if (nRet!=RTNORM)	return 0;
	}
	acutPrintf(_T("\n>>%d점 지정을 사용한 면적지정 선택됌"), nType);
	if (nType==1)	goto PT1;
	if (nType==2)	goto PT2;
	if (nType==3)	goto PT3;
PT1 :
	{
		nType = 1;
		AcGePoint3d pt1;
		//-- by iknow... 2007.7.23 --// 사용됐던값 저장하도록 수정 요청...
		acedInitGet(RSG_OTHER, _T("23 "));
		int nRet = GetPoint(_T("\n내부점 지정 또는 [(2)점/(3)점 지정으로 변경] : "), pt1);
		if (nRet==RTCAN)		return 0;
		else if (nRet==RTKWORD)	
		{
			TCHAR szKwd[10] = {0};			
			if (acedGetInput(szKwd)==RTNORM)
			{
				if (szKwd[0]==_T('2'))	goto PT2;
				else if (szKwd[0]==_T('3'))	goto PT3;
			}
		}

		else if (nRet!=RTNORM)	goto PT1;

		ads_name ename, siteobj;
		ads_entlast(ename);
		ads_command(RTSTR, _T("-boundary"), RTPOINT, asDblArray(pt1), RTSTR, _T(""), RTNONE);
		ads_entlast(siteobj);

		if (ads_name_equal(ename, siteobj)) 
		{
			ads_printf(_T("\n<*ERROR*> 경계를 찾을 수 없습니다."));
			goto PT1;
		}

		AcDbObjectId idSite;
		acdbGetObjectId(idSite, siteobj);
		AcDbObjectPointer <AcDbCurve> curve(idSite, AcDb::kForRead);
		if (curve.openStatus()!=Acad::eOk)
		{
			ads_printf(_T("\n<*ERROR*> 경계를 찾을 수 없습니다."));
			return 0;
		}

		double dParam, dArea;
		if (curve->getEndParam(dParam)==Acad::eOk)
		{
			if (curve->getArea(dArea)==Acad::eOk)
			{
//-- by iknow... 2007.7.23 --// M2 단위로 수정...
				dArea *= 0.000001;
				rStrResult.Format(strFormat2, dArea);
				return 2;
			}
		}
	}
PT2 :
	{
		nType = 2;
		acutPrintf(_T("\n산식 : %s"), rStrResult);
		AcGePoint3d pt1, pt2;
		acedInitGet(RSG_OTHER, _T("13 "));
		int nRet = GetPoint(_T("\n시작점 지정 [(1)점/(3)점 지정으로 변경] : "), pt1);
		if (nRet==RTNORM)
		{
			if (GetCorner(pt1, _T("\n 다음점 지정 : "), pt2)==RTNORM)
			{
				double dx = pt1.x - pt2.x;
				double dy = pt1.y - pt2.y;
//-- by iknow... 2007.7.23 --// M2 단위로 수정...
				dx *= 0.001;
				dy *= 0.001;
				if (dx<0)	dx = -dx;
				if (dy<0)	dy = -dy;
				if (dx<dy)	swap(dx,dy);

				CString strTmp;
				strTmp.Format(strFormat0, dx, dy);

				if (!rStrResult.IsEmpty())
					rStrResult = rStrResult + _T('+');
				rStrResult += strTmp;

				goto PT2;
			}
		}
		else if (nRet==RTKWORD)	
		{
			TCHAR szKwd[10] = {0};			
			if (acedGetInput(szKwd)==RTNORM)
			{
				if (szKwd[0]==_T('1'))	goto PT1;
				else if (szKwd[0]==_T('3'))	goto PT3;
			}
		}
		else
			return (rStrResult.IsEmpty())?0:1;
	}
PT3 :
	{
		nType = 3;
		acutPrintf(_T("\n산식 : %s"), rStrResult);
		AcGePoint3d pt1, pt2, pt3;
		acedInitGet(RSG_OTHER, _T("12 "));
		int nRet = GetPoint(_T("\n시작점 지정 [(1)점/(2)점 지정으로 변경] : "), pt1);
		if (nRet==RTNORM)
		{
			if (GetPoint(pt1, _T("\n 너비점 지정 : "), pt2)==RTNORM)
			{
				if (GetPoint(pt2, _T("\n 높이점 지정 : "), pt3)==RTNORM)
				{					
					double dx = cpgxDistance(pt1, pt2);
					double dy = cpgxDistance(pt2, pt3);
//-- by iknow... 2007.7.23 --// M2 단위로 수정...
					dx *= 0.001;
					dy *= 0.001;
					if (dx<dy)	swap(dx,dy);

					CString strTmp;
					strTmp.Format(strFormat0, dx, dy);

					if (!rStrResult.IsEmpty())
						rStrResult = rStrResult + _T('+');
					rStrResult += strTmp;

					goto PT3;
				}
			}
		}
		else if (nRet==RTKWORD)	
		{
			TCHAR szKwd[10] = {0};			
			if (acedGetInput(szKwd)==RTNORM)
			{
				if (szKwd[0]==_T('1'))	goto PT1;
				else if (szKwd[0]==_T('2'))	goto PT2;
			}
		}
		else
			return (rStrResult.IsEmpty())?0:1;
	}
	return TRUE;
}


//////////////////////////////////////////////////////////////////////////

AreaCalc2::AreaCalc2(void)
{
}

AreaCalc2::~AreaCalc2(void)
{
}

// 그리기
// 좌상단, 0,0 기준... 그린후  변환...
void AreaCalc2::Draw()
{
	AcGePoint3d	pt1, pt2;	// 사용자 지정점..
	int nRet;
	nRet = GetPoint(_T("\n기준점 지정: "), pt1);
	if (nRet!=RTNORM)	return;
	nRet = GetCorner(pt1, _T("\n폭 기준점 지정: "), pt2);
	if (nRet!=RTNORM)	return;
	acedPostCommandPrompt();

	m_bpt.x = (pt1.x<pt2.x)?pt1.x:pt2.x;
	m_bpt.y = (pt1.y<pt2.y)?pt1.y:pt2.y;

	m_dWidth = pt1.x-pt2.x;		// 표 너비 산출
	if (m_dWidth<0)		m_dWidth = -m_dWidth;

	Init();
	DrawProcess();

	ads_name ssname;
	acedSSAdd(NULL, NULL, ssname);
	m_Poly.SSAdd(ssname);
	m_Line.SSAdd(ssname);
	m_Text.SSAdd(ssname);

	AcDbExtents ext;
	EntMaker::GetExtents(ssname, ext);

	AcGeMatrix3d mat;
	mat.setToTranslation(m_bpt-ext.minPoint());
	EntMaker::TransFormBy(ssname, mat);

	if (ads_name_nil(ssname))
		acedSSFree(ssname);
}

void AreaCalc2::Init()
{
	AreaDlg2* pDlg = AreaDlg2Ptr();
	if (pDlg==NULL)		return;

	// 줄간격값, 줄높이 값.. dat에서 읽어올것...	
	CString strSec = _T("AreaCalc2");
	CString strIni = acpxDataLocation(8) + _T("\\") + INI_FILE_NAME;
	double dRowHeightFac;	// 문자 크기의 2.4배...
	_LoadPro(strSec, _T("RowHeightFac"), dRowHeightFac, 2.4, strIni);
	dRowHeightFac = pDlg->m_dTextSize * dRowHeightFac;
	_LoadPro(strSec, _T("ColFac"), m_strColFac, _T("5.0|14.0|52.0|16.0|13.0"), strIni);		// 백분율 환산할것..

	CStringArray strArr;
	SplitSectionLine(m_strColFac, strArr);

	double dTotal = 0;
	int i;
	for (i=0;i<strArr.GetSize();i++)
		dTotal += (strArr[i].IsEmpty())?0.0:_tstof(strArr[i]);	
	for (i=0;i<strArr.GetSize();i++)
	{
		double dVal = (strArr[i].IsEmpty())?0.0:_tstof(strArr[i]);
		if (dTotal==0)	dTotal = 100.0;
		if (dVal==0)	dVal = 1.0;
		m_arrGapX.append(m_dWidth*dVal/dTotal);
	}

	VarGetReal(_T("LTSCALE"), m_dScaleFac);
	m_dGapY = m_dScaleFac * dRowHeightFac;

	m_dColMargin2 = m_dScaleFac * 0.5;
	m_dColMargin3 = m_dScaleFac * 2;
	m_dColMargin4 = m_dScaleFac * 0.5;

	// 문자 크기 지정시....
	m_Text.SetTextStyle(pDlg->m_strTextStyle);
	m_Text.SetTextHeight(pDlg->m_dTextSize * m_dScaleFac);
	m_Text.SetLayer(pDlg->m_strLayer1);
	m_Text.SetColor(pDlg->m_nClr1);

	m_Line.SetLayer(pDlg->m_strLayer0);
	m_Line.SetColor(pDlg->m_nClr0);
	m_Poly.SetLayer(pDlg->m_strLayer0);
	m_Poly.SetColor(pDlg->m_nClr0);




	//AreaDlg2* pDlg = AreaDlg2Ptr();
	//if (pDlg==NULL)		return;

	//// 문자 크기 지정시....
	//m_Text.SetTextStyle(pDlg->m_strTextStyle);
	//m_Text.SetTextHeight(pDlg->m_dTextSize);
	//m_Text.SetLayer(pDlg->m_strLayer1);
	//m_Text.SetColor(pDlg->m_nClr1);

	//m_Line.SetLayer(pDlg->m_strLayer0);
	//m_Line.SetColor(pDlg->m_nClr0);
	//m_Poly.SetLayer(pDlg->m_strLayer0);
	//m_Poly.SetColor(pDlg->m_nClr0);


	//// 줄간격값, 줄높이 값.. dat에서 읽어올것...	
	//CString strSec = _T("AreaCalc2");
	//CString strIni = acpxDataLocation(8) + _T("\\") + PROFILE_INI_NAME;
	//_LoadPro(strSec, _T("TextHeight"), m_dTextHeight, 2.5, strIni);
	//_LoadPro(strSec, _T("RowHeight"), m_dRowHeight, 6.0, strIni);
	//_LoadPro(strSec, _T("ColFac"), m_strColFac, _T("5.0|14.0|52.0|16.0|13.0"), strIni);		// 백분율 환산할것..

	//CStringArray strArr;
	//SplitSectionLine(m_strColFac, strArr);

	//double dTotal = 0;
	//int i;
	//for (i=0;i<strArr.GetSize();i++)
	//	dTotal += (strArr[i].IsEmpty())?0.0:_tstof(strArr[i]);	
	//for (i=0;i<strArr.GetSize();i++)
	//{
	//	double dVal = (strArr[i].IsEmpty())?0.0:_tstof(strArr[i]);
	//	if (dTotal==0)	dTotal = 100.0;
	//	if (dVal==0)	dVal = 1.0;
	//	m_arrGapX.append(m_dWidth*dVal/dTotal);
	//}

	//VarGetReal(_T("LTSCALE"), m_dScaleFac);
	//m_dGapY = m_dScaleFac*m_dRowHeight;

	//m_dColMargin2 = m_dScaleFac *0.5;
	//m_dColMargin3 = m_dScaleFac *2;
	//m_dColMargin4 = m_dScaleFac *0.5;
}

BOOL AreaCalc2::DrawProcess()
{
	CStringArray strArray;
	CString strDataFile = acpxDataLocation(8) + _T("\\AreaCalc2.dat");
	if (!LoadSection(strDataFile, _T("CurrentData"), strArray))		return FALSE;

	int nColNum = m_arrGapX.length();
	int nClnNum = nColNum+1;
	AcGePoint3dArray arrBpt;
	arrBpt.append(AcGePoint3d(0,0,0));

	int i;
	for (i=1;i<nClnNum;i++)
		arrBpt.append(cpgxPolar(arrBpt[i-1], 0, m_arrGapX[i-1]));
		//cpgxPolar(arrBpt[i-1], 0, m_arrGapX[i-1], arrBpt[i]);

	// 5개 컬럼 지정으로 수정...
	AcGePoint3dArray arrLpt(arrBpt);
	Polar(arrLpt, 1.5*PI, m_dGapY);
	m_Poly.Line(arrBpt[0], arrBpt[5]);
	m_Poly.Line(arrLpt[0], arrLpt[5]);

	AcGePoint3dArray arrTpt(arrBpt);
	cpgxMidPoint(arrBpt[0], arrLpt[1], arrTpt[0]);
	cpgxMidPoint(arrBpt[1], arrLpt[2], arrTpt[1]);
	arrTpt[2] = cpgxDelta(arrBpt[2], 0, m_dColMargin2, -m_dGapY*0.5);	
	arrTpt[3] = cpgxDelta(arrBpt[4], 0, -m_dColMargin3, -m_dGapY*0.5);
	arrTpt[4] = cpgxDelta(arrBpt[5], 0, -m_dColMargin4, -m_dGapY*0.5);
	Polar(arrTpt, 1.5*PI, m_dGapY);

	AcGePoint3d tpt;
	cpgxMidPoint(arrBpt[0], arrLpt[2], tpt);
	m_Text.Text(tpt, _T("구 분"), AcDb::kTextCenter, AcDb::kTextVertMid);
	cpgxMidPoint(arrBpt[2], arrLpt[3], tpt);
	m_Text.Text(tpt, _T("산    식"), AcDb::kTextCenter, AcDb::kTextVertMid);
	cpgxMidPoint(arrBpt[3], arrLpt[4], tpt);
	m_Text.Text(tpt, _T("결정면적"), AcDb::kTextCenter, AcDb::kTextVertMid);
	cpgxMidPoint(arrBpt[4], arrLpt[5], tpt);
	m_Text.Text(tpt, _T("CAD구적치"), AcDb::kTextCenter, AcDb::kTextVertMid);

	CString strDivName = _T("");
	int nDivisionLen = 0;
	int nCount = strArray.GetSize();
	for (i=0;i<nCount;i++)
	{
		CStringArray strArrayLine;
		SplitSectionLine(strArray[i], strArrayLine);

		int nCol = strArrayLine.GetSize();
		if (nCol<4)	continue;
		CString strTmp = strArrayLine[0];

		if (strTmp.GetAt(0)==_T('-'))	// 태그
		{
			nDivisionLen = 0;
			strDivName = strTmp.Mid(2);

			tpt = cpgxMidPoint(arrLpt[0], arrLpt[1]);
			tpt = cpgxPolar(tpt, 1.5*PI, m_dGapY*0.5);
			for (int i=0;i<strDivName.GetLength();i++)
			{
				CString strTmp;
				if(IsDBCSLeadByte(strDivName.GetAt(i)))	// 한글시작..
				{
					strTmp = strDivName.Mid(i, 2);
					i++;
				}
				else
				{
					strTmp = strDivName.Mid(i, 1);
				}

				strTmp.TrimLeft();
				strTmp.TrimRight();
				if (strTmp.IsEmpty()) continue;
				
				m_Text.Text(tpt, strTmp, AcDb::kTextCenter, AcDb::kTextVertMid);
				tpt = cpgxPolar(tpt, 1.5*PI, m_dGapY*0.7);
			}

			continue;
		}
		else if (strTmp.GetAt(0)==_T('*'))	// 소계
		{
			m_Text.Text(arrTpt[1], strTmp.Mid(2), AcDb::kTextCenter, AcDb::kTextVertMid);
			m_Text.Text(arrTpt[3], strArrayLine[2], AcDb::kTextRight, AcDb::kTextVertMid);
			m_Text.Text(arrTpt[4], strArrayLine[3], AcDb::kTextRight, AcDb::kTextVertMid);

			m_Poly.Line(arrLpt[1], arrLpt[5]);
			AcGePoint3d pt1 = cpgxPolar(arrLpt[0], 1.5*PI, m_dGapY);
			AcGePoint3d pt2 = cpgxPolar(arrLpt[5], 1.5*PI, m_dGapY);			
			m_Poly.Line(pt1, pt2);

			nDivisionLen = 0;
			strDivName = _T("");			
		}
		else	// 본문..
		{
			if (!strArrayLine[0].IsEmpty())
				m_Text.Text(arrTpt[1], strArrayLine[0], AcDb::kTextCenter, AcDb::kTextVertMid);
			else 
			{
				tpt = cpgxPolar(arrLpt[1], 1.5*PI, m_dGapY);
				m_Line.Line(tpt, arrLpt[2]);
			}
			if (!strArrayLine[1].IsEmpty())
				m_Text.Text(arrTpt[2], strArrayLine[1], AcDb::kTextLeft, AcDb::kTextVertMid);
			else 
			{
				tpt = cpgxPolar(arrLpt[2], 1.5*PI, m_dGapY);
				m_Line.Line(tpt, arrLpt[3]);
			}
			if (!strArrayLine[2].IsEmpty())
				m_Text.Text(arrTpt[3], strArrayLine[2], AcDb::kTextRight, AcDb::kTextVertMid);
			else 
			{
				tpt = cpgxPolar(arrLpt[3], 1.5*PI, m_dGapY);
				m_Line.Line(tpt, arrLpt[4]);
			}
			if (!strArrayLine[3].IsEmpty())
				m_Text.Text(arrTpt[4], strArrayLine[3], AcDb::kTextRight, AcDb::kTextVertMid);
			else 
			{
				tpt = cpgxPolar(arrLpt[4], 1.5*PI, m_dGapY);
				m_Line.Line(tpt, arrLpt[5]);
			}
			if (nDivisionLen!=0)	m_Line.Line(arrLpt[1], arrLpt[5]);
			++nDivisionLen;
		}

		// 다음행으로..
		Polar(arrLpt, 1.5*PI, m_dGapY);
		Polar(arrTpt, 1.5*PI, m_dGapY);
	}
	m_Poly.Line(arrBpt[0], arrLpt[0]);
	m_Poly.Line(arrBpt[2], arrLpt[2]);
	m_Poly.Line(arrBpt[3], arrLpt[3]);
	m_Poly.Line(arrBpt[4], arrLpt[4]);
	m_Poly.Line(arrBpt[5], arrLpt[5]);

	tpt = cpgxPolar(arrBpt[1], 1.5*PI, m_dGapY);
	m_Poly.Line(tpt, arrLpt[1]);

	return TRUE;
}


void AreaCalc2::Polar(AcGePoint3dArray& rArray, double angle, double dist)
{
	int nLen = rArray.length();
	for (int i=0;i<nLen;i++)
	{
		cpgxPolar(rArray[i], angle, dist, rArray[i]);
	}
}


// 좌상단 0,0 기준... 그린후 matrix 적용..
BOOL AreaCalc2::GridPoint(int nToRight, int nToBottom, AcGePoint3d& pt)
{
	if (nToRight-1>m_arrGapX.length())	return FALSE;

	double dXval = 0;
	if (nToRight>0)
	{
		for (int i=0;i<nToRight;i++)
			dXval += m_arrGapX[i];
	}

	double dYval = nToBottom * m_dGapY;

	pt.x = dXval;
	pt.y = -dYval;

	return TRUE;
}

AcGePoint3d AreaCalc2::GridPoint(int nToRight, int nToBottom)
{
	AcGePoint3d tpt(0,0,0);
	GridPoint(nToRight, nToBottom, tpt);
	return tpt;
}
