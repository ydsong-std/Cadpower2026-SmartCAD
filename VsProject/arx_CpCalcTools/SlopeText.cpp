#include "stdafx.h"
#include "SlopeText.h"


//////////////////////////////////////////////////////////////////////////

//	경사도 계산공식..
//	(%) -> (˚) : ATAN(p/100)/3.14*180 
//	(˚) -> (%) : TAN(q*3.14/180)*100 

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

void CSlopeText::Run()
{
	CString str;
	CString strClayer, strStyle;
	double dTextH;
	VarGetString(_T("CLAYER"), strClayer);
	VarGetString(_T("TEXTSTYLE"), strStyle);
	VarGetReal(_T("TEXTSIZE"), dTextH);

	SlopeTextData STData;
	STData.Load();

	while(1){
		AcDbObjectId idObject;
		acedInitGet(RSG_OTHER, _T("H U "));
		int nRet = EntSel(_T("\n문자크기(H)/취소(U)/<경사면 선택> : "), idObject, m_ptPickRes);
		if (nRet==RTCAN)	break;
		else if (nRet==RTKWORD)
		{
			TCHAR szKwd[10] = {0};		
			if (acedGetInput(szKwd)==RTNORM && szKwd[0]==_T('H'))
			{
				STData.Load();
				str.Format(_T("\n>> 문자크기 <%.1f> :"), STData.m_TextHeight);
				
				double rval=0;
				int result = acedGetReal(str.GetBuffer(str.GetLength()-1), &rval);
				if(result == RTNORM)
					STData.m_TextHeight = rval;

				STData.Save();
				continue;
			}
			else if (acedGetInput(szKwd)==RTNORM && szKwd[0]==_T('U'))
			{
				cpcxUndo();
				continue;
			}
		}
		else if	(nRet!=RTNORM)	continue;

		dTextH = STData.m_TextHeight * acdbCurDwg()->ltscale();
		m_Text.SetLayer(strClayer);
		m_Text.SetTextStyle(strStyle);
		m_Text.SetTextHeight(dTextH);

		cpcxUndoBegin();

		TextDraw(idObject);

		cpcxUndoEnd();
	}
}

void CSlopeText::TextDraw(AcDbObjectId idObject)
{
	try
	{
		AcGePoint3d pt1, pt2;
		AcDbEntity* pEnt = NULL;
		EOK(acdbOpenObject(pEnt, idObject, AcDb::kForRead));
		if (pEnt->isA()==AcDbLine::desc())	
		{
			AcDbLine* pLine = AcDbLine::cast(pEnt);
			if (pLine==NULL)	throw _T("AcDbLine cast failed...");
			pt1 = pLine->startPoint();
			pt2 = pLine->endPoint();
			double dAngle = cpgxAngle(pt1, pt2);
			TextDrawSub(dAngle, m_ptPickRes);
		}
		else if (pEnt->isA()==AcDbPolyline::desc())	
		{
			// 폴리선의 경우 절점을 반복하며...... 문자 생성..
			AcDbPolyline* pPoly = AcDbPolyline::cast(pEnt);
			if (pPoly==NULL)	throw _T("AcDbPolyline cast failed...");
			int nVert = pPoly->numVerts();
			for (int i=1;i<nVert;i++)
			{
				pPoly->getPointAt(i-1, pt1);
				pPoly->getPointAt(i, pt2);
				double dAngle = cpgxAngle(pt1, pt2);
				AcGePoint3d ptMid = cpgxMidPoint(pt1, pt2);				
				TextDrawSub(dAngle, ptMid);
			}			
		}
		else
			throw _T("지원되지 않는 객체 입니다!");
		pEnt->close();
	}
	catch (LPCTSTR lpszMsg)
	{
		acutPrintf(_T("\n<*ERROR*> %s"), lpszMsg);		
	}
}

void CSlopeText::TextDrawSub(double dAngle, const AcGePoint3d& ptBase)
{	
	double dTextRotation;	// 문자 각도
	if (dAngle > PI/2 && dAngle <= PI)
		dTextRotation = dAngle + PI;
	else if (dAngle > PI && dAngle <= PI*3/2)
		dTextRotation = dAngle - PI;
	else
		dTextRotation = dAngle;

	m_Text.SetTextAngle(dTextRotation);

	// 문자 내용 지정
	CString strText;
	strText.Format(_T("SLOPE : %0.2f%%"), abs(tan(dAngle))*100);  // 절대값 보정.

	// 삽입..
	AcDbObjectId idText = m_Text.Text(ptBase, strText, AcDb::kTextCenter);

	DragProcess(idText, ptBase);
}


void CSlopeText::DragProcess(AcDbObjectId idText, const AcGePoint3d& ptBase)
{
	// 릭 발생 처리 할것.....

	ads_name ssname, ename;

	// 리스트 생성.
	acedSSAdd(NULL, NULL, ssname);

	if (acdbGetAdsName(ename, idText)!=Acad::eOk)	return;

	// 추가.
	acedSSAdd(ename, ssname, ssname);
	
	ads_point_set(asDblArray(ptBase), __basept);
	int nRet = ComUtilDrag(ssname, NORMAL_CURSOR, DRAG_MOVE);	

	// 취소시 해당객체 삭제..
	if (nRet==RTCAN)	
	{
		Adesk::Int32 len = 0;
		acedSSLength(ssname, &len);
		for (long i=0;i<len;i++)
		{
			ads_name e;
			if (acedSSName(ssname, i, e)==RTNORM)
				acdbEntDel(e);
		}
	}		

	// 정리..
	acedSSFree(ssname);
}