#include "stdafx.h"
#include "LegalDrawMaster.h"
#include "AreaPropDlg.h"

bool CALLBACK CBExecuteByPoint(RgEhObject*, void*);
bool CALLBACK CBExecuteBy3Point(RgEhObject*, void*);
bool CALLBACK CBExecuteByPolygon(RgEhObject*, void*);

CLegalDrawMaster::CLegalDrawMaster()
{

}

CLegalDrawMaster::~CLegalDrawMaster()
{

}

bool CLegalDrawMaster::ExecuteClosed(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr)
{
	CString sStr;
	CString sStr2 = _T("시작점 지정 또는 [3점(A)/2점(B)/객체선택(S)]");
	CString sStr3 = _T("첫 번째점 지정 또는 [객체선택(S)]");

	int ret = 0;
	AcGePoint3d sp, ep;
	RgStringArray sKeyArr;

	if(acedGetAcadDwgView()) acedGetAcadDwgView()->SetFocus(); 

	sKeyArr.Append(_T("A")); 
	sKeyArr.Append(_T("B")); 
	sKeyArr.Append(_T("S"));

	sStr.Format(_T("\n>> %s : "), sStr2);
	ret = rg_getPoint(sp, sStr, &sKeyArr);

	if(ret >= 0) //input key
	{ 
		if(sKeyArr[ret].CompareNoCase(_T("A")) == 0)
			return ExecuteBy3Point(ptr);
		else if(sKeyArr[ret].CompareNoCase(_T("B")) == 0)
			return ExecuteBy2Point(ptr);
		else if(sKeyArr[ret].CompareNoCase(_T("S")) == 0)
			return ExecuteBySelect(objIDArr);
	}
	else if(ret == -1) //점지정
	{ 
		// 시작점 추가 이후 폴리곤 영역그리기 시작
		ptr.append(sp);
		return ExecuteByPolygon(ptr);
	}
	else if(ret == -3) //취소
	{ 
		return false;
	}

	return true;
}

bool CLegalDrawMaster::ExecuteOpened(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr)
{
	CString sStr;
	CString sStr2 = _T("시작점 지정 또는 [객체선택(S)]");

	int ret = 0;
	AcGePoint3d sp, ep;
	RgStringArray sKeyArr;

	if(acedGetAcadDwgView()) acedGetAcadDwgView()->SetFocus(); 

	sKeyArr.Append(_T("S"));

	sStr.Format(_T("\n>> %s : "), sStr2);
	ret = rg_getPoint(sp, sStr, &sKeyArr);

	if(ret >= 0) //input key
	{ 
		if(sKeyArr[ret].CompareNoCase(_T("S")) == 0)
			return ExecuteBySelect(objIDArr);
	}
	else if(ret == -1) // 점지정
	{ 
		// 시작점 추가 이후 폴리라인 그리기 시작
		ptr.append(sp);
		return ExecuteByPoint(ptr);
	}
	else if(ret == -3) //취소
	{ 
		return false;
	}

	return true;
}

bool CLegalDrawMaster::ExecuteLandscapeArea(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr, CString& levelCode)
{
	int           ret       = 0;
	bool          bLoop     = true;
	CString       levelName = _T("");
	CString       sStr1     = _T("조경 면적 그리기");
	CString       sStr2     = _T("%s의 시작점 지정 또는 [3점(A)/2점(B)/객체선택(S)/위치변경(C)]");
	CString       sStr3     = _T("");
	AcGePoint3d   sp;
	RgStringArray sKeyArr;
	CLegalityAreaOption OP;
	// 작업 전 표준 레이어 생성
	rg_CreateLayer(CLegalLayerName::LandscapeAreaName(), 3);

	if(acedGetAcadDwgView()) acedGetAcadDwgView()->SetFocus();

	sKeyArr.Append(_T("A"));
	sKeyArr.Append(_T("B"));
	sKeyArr.Append(_T("S"));
	sKeyArr.Append(_T("C"));

	OP.Load();
	levelCode = OP.m_levelCode;

	while(bLoop)
	{
		switch(levelCode.GetAt(0))
		{
		case 'F':
			levelName = _T("지상층");
			break;
		case 'R':
			levelName = _T("옥상층");
			break;
		case 'P':
			levelName = _T("피로티 등");
			break;
		default:
			levelCode = _T("F");
			levelName = _T("지상층");
			break;
		}
		
		sStr3.Format(_T("\n>> %s "), sStr1);
		ads_printf(sStr3);
		sStr3.Format(sStr2, levelName);
		sStr1.Format(_T("\n>> %s: "), sStr3);

		ret = rg_getPoint(sp, sStr1, &sKeyArr);

		if( ret >= 0 )
		{
			if(sKeyArr[ret].CompareNoCase(_T("A")) == 0)
			{
				return ExecuteBy3Point(ptr);
			}
			else if(sKeyArr[ret].CompareNoCase(_T("B")) == 0)
			{
				return ExecuteBy2Point(ptr);
			}
			else if(sKeyArr[ret].CompareNoCase(_T("S")) == 0)
			{
				if(ExecuteBySelect(objIDArr))
				{
					int idLen = objIDArr.length();
					AcDbEntity* pEnt = NULL;

					for(int i=0; i < idLen; i++)
					{
						pEnt = rg_OpenEntity(objIDArr[i],TRUE);
						if( pEnt != NULL )
						{
							pEnt->setLayer(CLegalLayerName::LandscapeAreaName());
							pEnt->close();
							pEnt = NULL;
						}
					}
					bLoop = false;
				}
			}
			else if(sKeyArr[ret].CompareNoCase(_T("C")) == 0)
			{
				CString keyword = _T("");
				CString sOptionStr = _T("");

				ads_printf(_T("\n>> 현재 면적 위치는 [%s] 입니다."), levelName);
				sOptionStr.Format(_T("\n>> 위치 변경 [지상(F)/지붕(R)/피로티 등(P)]: "));
				rg_getKeyWord(keyword,_T("F R P"),sOptionStr);

				if(!keyword.CompareNoCase(_T("F")))      levelCode = _T("F");
				else if(!keyword.CompareNoCase(_T("R"))) levelCode = _T("R");
				else if(!keyword.CompareNoCase(_T("P"))) levelCode = _T("P");

				OP.m_levelCode = levelCode;
				OP.Save();
			}
		} 
		else if( ret == -1 )
		{
			ptr.append(sp);
			return ExecuteByPolygon(ptr);
		}
		else if( ret == -3 )
		{
			return false;
		}
	}
	return true;
}

bool CLegalDrawMaster::ExecuteFloorArea(AcGePoint3dArray& ptr, AcDbObjectIdArray& objIDArr, CLegalityAreaOption& AO)
{
	RgStringArray sKeyArr;
	int           ret       = 0;
	bool          bLoop     = true;
	CString       sStr1     = _T("층별(바닥) 면적 그리기");
	CString       sStr2     = _T("층별(바닥) 면적 시작점 지정 또는 [3점(A)/2점(B)/객체선택(S)/속성변경(C)]");
	CString       sStr3     = _T("");
	
	rg_CreateLayer(CLegalLayerName::FloorName(), 2);

	if(acedGetAcadDwgView()) acedGetAcadDwgView()->SetFocus();

	sKeyArr.Append(_T("A"));
	sKeyArr.Append(_T("B"));
	sKeyArr.Append(_T("S"));
	sKeyArr.Append(_T("C"));

	sStr3.Format(_T("\n>> %s: "), sStr1);
	ads_printf(sStr3);
	sStr3.Format(_T("\n>> %s: "), sStr2);

	while(bLoop)
	{
		AcGePoint3d sp;

		ret = rg_getPoint(sp,sStr3,&sKeyArr);

		if( ret >= 0 )
		{
			if(sKeyArr[ret].CompareNoCase(_T("A")) == 0)
			{
				return ExecuteBy3Point(ptr);
			}
			else if(sKeyArr[ret].CompareNoCase(_T("B")) == 0)
			{
				return ExecuteBy2Point(ptr);
			}
			else if(sKeyArr[ret].CompareNoCase(_T("S")) == 0)
			{
				if(ExecuteBySelect(objIDArr))
				{
					int idLen = objIDArr.length();
					AcDbEntity* pEnt = NULL;

					for(int i=0; i < idLen; i++)
					{
						pEnt = rg_OpenEntity(objIDArr[i],TRUE);
						if( pEnt != NULL )
						{
							pEnt->setLayer(CLegalLayerName::FloorName());
							pEnt->close();
							pEnt = NULL;
						}
					}
					bLoop = false;
				}
			}
			else if(sKeyArr[ret].CompareNoCase(_T("C")) == 0)
			{
				CAreaPropDlg dlg(AO);

				if(dlg.DoModal() == IDOK)
				{
					
				}
				else
				{
					
				}
			}
		} 
		else if( ret == -1 )
		{
			ptr.append(sp);
			return ExecuteByPolygon(ptr);
		}
		else if( ret == -3 )
		{
			return false;
		}
	}

	return true;
}

bool CLegalDrawMaster::ExecuteByPoint(AcGePoint3dArray& ptr)
{
	RgEhPolyline eObj;
	
	if(!ptr.isEmpty())
		eObj.AddPoint(ptr[0]);

	eObj.SetCmdFunction(CBExecuteByPoint, this);

	if(eObj.Execute())
	{
		eObj.GetPolyline(ptr);
		return true;
	}
	return false;
}

bool CLegalDrawMaster::ExecuteBy2Point(AcGePoint3dArray& ptr)
{
	int ret = 0;
	CString sStr  = _T("");
	CString sStr1 = _T("첫 번째 구석점 지정");
	CString sStr2 = _T("다른 구석점 지정");
	AcGePoint3d sp, ep;

	sStr.Format(_T("\n>> %s : "), sStr1);
	ret = rg_getPoint(sp,sStr);

	if(ret == -1)
	{
		sStr.Format(_T("\n>> %s : "), sStr2);
		ret = rg_getPointBox(ep, sStr, sp);

		if(ret == -1)
			rg_twoPointToBox(sp, ep, ptr);
		else
			return false;
	}
	else
		return false;

	return true;
}

bool CLegalDrawMaster::ExecuteBy3Point(AcGePoint3dArray& ptr)
{
	RgEh3Point eObj;

	eObj.SetCmdFunction(CBExecuteBy3Point, this);

	if(eObj.Execute())
	{
		eObj.GetBoxBy3Point(ptr);
		return true;
	}
	return false;
}

bool CLegalDrawMaster::ExecuteByPolygon(AcGePoint3dArray& ptr)
{
	RgEhPolygon eObj;
	// 넘어온 ptr에 좌표값이 들어있으면 첫 점을 찍은 것으로 보고 추가해줌
	if(!ptr.isEmpty())
		eObj.AddPoint(ptr[0]);

	eObj.SetCmdFunction(CBExecuteByPolygon, this);

	if(eObj.Execute())
	{
		eObj.GetPolygon(ptr);
		return true;
	}
	return false;
}

bool CLegalDrawMaster::ExecuteBySelect(AcDbObjectIdArray& objIDArr)
{
	CString sStr;
	AcGePoint3d pt;
	AcDbObjectIdArray idArr;

	BOOL bRet = rg_getEntList(idArr, PLW_TYPE);

	if( bRet) 
		objIDArr = idArr;

	return ( bRet ? true : false);
}

void CLegalDrawMaster::TaskForce(AcDbObjectId objID1,AcDbObjectId objID2, CString layerName, int layerColor)
{
	double minLength = 0.00;
	AcGePoint3dArray TFReport;

	AcDbPolyline* pPoly = (AcDbPolyline*)rg_OpenEntity(objID1,TRUE);
	AcDbPolyline* pTarget = (AcDbPolyline*)rg_OpenEntity(objID2,TRUE);

	if(pPoly != NULL && pTarget != NULL)
	{
		unsigned int numSegs = 0;
		AcDbPolyline::SegType segType;

		rg_CreateLayer(layerName, layerColor);

		if (pPoly->isClosed())
			numSegs = pPoly->numVerts();
		else
			numSegs = pPoly->numVerts() - 1;

		for(unsigned int i=0; i < numSegs; i++)
		{
			segType = pPoly->segType(i);

			AcGeLineSeg3d line;
			AcGeCircArc3d arc;
			Acad::ErrorStatus es;

			switch(segType)
			{
			case AcDbPolyline::kLine:
				es = pPoly->getLineSegAt(i, line);
				TF_NormalProcess(line,pTarget, TFReport, minLength);
				break;
			case AcDbPolyline::kArc:
				es = pPoly->getArcSegAt(i, arc);
				TF_ArcCenterProcess(arc, pTarget, TFReport, minLength);
				break;
			default:
				break;
			}
		}
	}

	if(pPoly   != NULL) pPoly->close();
	if(pTarget != NULL) pTarget->close();

	rg_MakePLine(TFReport,false,0.0,layerName);
}

void CLegalDrawMaster::TF_NormalProcess(AcGeLineSeg3d& line, AcDbPolyline* pLine, AcGePoint3dArray& ptr, double& minLength)
{
	AcGePoint3d sp, ep;
	AcGePoint3d rPT;

	sp = line.startPoint();
	ep = line.endPoint();

	for(int i=0; i<2; i++)
	{
		double dLength = 0.00;
		AcGePoint3d pt;
		AcGePoint3dArray arr;

		switch(i)
		{
		case 0:
			pt = sp;
			break;
		case 1:
			pt = ep;
			break;
		}

		pLine->getClosestPointTo(pt,rPT);

		arr.append(pt);
		arr.append(rPT);
		// 가상의 선을 그어 그 길이를 구하고 전달된 길이보다 짧으면 최소길이값을 교체한다
		AcDbPolyline* pNewLine = new AcDbPolyline();
		pNewLine->addVertexAt(0,AcGePoint2d(pt.x,pt.y));
		pNewLine->addVertexAt(1,AcGePoint2d(rPT.x,rPT.y));
		pNewLine->getDistAtPoint(rPT, dLength);

		if(minLength > dLength || minLength == 0)
		{
			minLength = dLength;
			ptr = arr;
		}
		delete pNewLine;
		pNewLine = NULL;
	}
}

void CLegalDrawMaster::TF_ArcCenterProcess(AcGeCircArc3d& arc, AcDbPolyline* pLine, AcGePoint3dArray& ptr, double& minLength)
{
	double           dRadius = 0.00;
	double           dLength = 0.00;
	AcGePoint3d      sp, ep, rPT, centerPT;
	AcGePoint3d      px1, px2;
	AcGePoint3dArray arr;
	dRadius = arc.radius();
	centerPT = arc.center();
	pLine->getClosestPointTo(centerPT,rPT);

	AcDbPolyline* pNewLine = new AcDbPolyline();
	pNewLine->addVertexAt(0,AcGePoint2d(centerPT.x,centerPT.y));
	pNewLine->addVertexAt(1,AcGePoint2d(rPT.x,rPT.y));
	pNewLine->getDistAtPoint(rPT, dLength);
	pNewLine->getStartPoint(sp);
	pNewLine->getEndPoint(ep);
	// 아크 접점과 대상 폴리선과의 최단 접점(직교점)을 찾음
	rg_lAinters(sp,ep,centerPT,arc.startPoint(),arc.endPoint(),px1,px2);
	pLine->getClosestPointTo(px1,rPT);
	// 거리를 계산해서 가장 짧은 거리인 경우 작도점을 갱신함
	AcDbPolyline* pVirtualLine = new AcDbPolyline();
	pVirtualLine->addVertexAt(0,AcGePoint2d(px1.x,px1.y));
	pVirtualLine->addVertexAt(1,AcGePoint2d(rPT.x,rPT.y));
	pVirtualLine->getDistAtPoint(rPT, dLength);

	arr.append(px1);
	arr.append(rPT);

	if(minLength > dLength || minLength == 0)
	{
		minLength = dLength;
		ptr = arr;
	}
	delete pVirtualLine;
	delete pNewLine;
	pVirtualLine = NULL;
	pNewLine     = NULL;
}

bool CALLBACK CBExecuteByPoint(RgEhObject* pObj, void* pCaller)
{
	int              mode     = 0;
	CString          sStr     = _T("다음점 지정: ");
	CString          sStr2    = _T("다음점 지정 또는 [이전(U)/완료(Enter)]: ");
	CString          sTmp     = _T("");
	AcGePoint3d      pt;
	AcGePoint3d      sp;
	AcGePoint3d      ep;
	AcGePoint3dArray ptr;
	RgStringArray    sKeyArr;

	RgEhPolyline* pEhPline = (RgEhPolyline*)pObj;

	int ret = 0;

	while(true)	
	{
		sKeyArr.RemoveAll();

		switch(mode)
		{
		case 0:
			sTmp.Format(_T("\n>> %s"),sStr);
			break;
		default:
			sTmp.Format(_T("\n>> %s"),sStr2);
			sKeyArr.Append(_T("U"));
			break;
		}

		ret = rg_getPoint(pt, sTmp, &sKeyArr);

		if(ret >= 0)
		{
			if(sKeyArr[ret].CompareNoCase(_T("U")) == 0)
			{
				pEhPline->RemoveLastPoint();
				continue;
			}
		}
		else if(ret == -1)
			pEhPline->AddPoint(pt);
		else if(ret == -2)
			break;
		else
			return false;

		mode++;
	}
	return true;
}

bool CALLBACK CBExecuteBy3Point(RgEhObject* pObj, void* pCaller)
{
	CString sStr;
	CString sStr1 = _T("첫번째 점 지정");
	CString sStr2 = _T("두번째 점 지정");
	CString sStr3 = _T("방향점 지정");

	RgEh3Point* pEh3Point= (RgEh3Point*)pObj;

	AcGePoint3d pt1, pt2, pt3;
	sStr.Format(_T("\n>> %s : "), sStr1);
	if(-1 != rg_getPoint(pt1, sStr))
		return false;

	pEh3Point->SetFirstPoint(pt1);

	sStr.Format(_T("\n>> %s : "), sStr2);
	if(-1 != rg_getPoint(pt2, sStr))
		return false;

	pEh3Point->SetSecondPoint(pt2);

	sStr.Format(_T("\n>> %s : "), sStr3);
	if(-1 != rg_getPoint(pt3, sStr))
		return false;

	pEh3Point->SetDirPoint(pt3);

	return true;
}

bool CALLBACK CBExecuteByPolygon(RgEhObject* pObj, void* pCaller)
{
	CString sStr    = _T("");
	CString sTmpStr = _T("");
	CString sStr1   = _T("다음점 지정");
	CString sStr2   = _T("다음점 지정 또는 [이전(U)]");
	CString sStr3   = _T("다음점 지정 또는 [이전(U)/완료(Enter)]");

	AcGePoint3d pt, sp, ep;
	AcGePoint3dArray ptr;
	RgStringArray sKeyArr;
	RgEhPolygon* pEhPolygon = (RgEhPolygon*)pObj;

	int ret = 0;
	int mode = 0;

	while(true)	
	{
		sKeyArr.RemoveAll();

		if(mode == 0)
			sTmpStr = sStr1;
		else if(mode == 1)
		{
			sKeyArr.Append(_T("U"));
			sTmpStr = sStr2;
		}
		else if(mode >= 2)
		{
			sKeyArr.Append(_T("U"));
			sTmpStr = sStr3;	
		}

		sStr.Format(_T("\n>> %s : "), sTmpStr);
		ret = rg_getPoint(pt, sStr, &sKeyArr);

		if(ret >= 0)
		{   //input key
			if(sKeyArr[ret].CompareNoCase(_T("U")) == 0)
			{
				pEhPolygon->RemoveLastPoint();
				if(0<mode) mode--;
				continue;
			}
		}
		else if(ret == -1)
			pEhPolygon->AddPoint(pt); //점지정
		else if(ret == -2)
			break; //Enter
		else
			return false; //취소

		mode++;
	}
	return true;
}

bool CLegalDrawMaster::IsClosed(AcGePoint3dArray& ptr)
{
	int nLength = ptr.length();

	if( nLength > 1 )
		return ptr[0] == ptr[nLength-1];

	return false;
}

void CLegalDrawMaster::MakeZeroZAxis(AcGePoint3dArray& ptr)
{
	for(int i=0; i < ptr.length(); i++)
		ptr[i].z = 0;
}