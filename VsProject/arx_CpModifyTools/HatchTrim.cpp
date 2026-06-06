#include "stdafx.h"
#include "HatchTrim.h"
//#include "EntMaker.h"

//////////////////////////////////////////////////////////////////////////

void CHatchTrim::Run()
{
	AcDbObjectId idOldHatch, idNewHatch;
	AcGePoint3d ptBase;
	for (;;)	// 해치 객체 및 트림 기준 부 선택...
	{
		int nRet = EntSel(_T("\n해치 객체를 선택하세요 ( Trim 기준점 ) : "), idOldHatch, ptBase);
		if (nRet==RTCAN)		return;
		else if (nRet!=RTNORM)	continue;	

		AcDbObjectPointer <AcDbHatch> hat(idOldHatch, AcDb::kForRead);  // 해치 객체이면 다음단계..
		if (hat.openStatus()==Acad::eOk)	break;
	}

	
	EntMaker Edge;
	Edge.SetColor(1);

	AcDbObjectId idEndgePoly;
	AcGePoint3dArray arrEdge;

	AcGePoint3d pt, ptprev;
	int nRet = GetPoint(_T("\nTrim 시작 점 지정 : "), ptprev);
	if (nRet!=RTNORM)	return;

	arrEdge.append(ptprev);
	for (;;)	// 트림 선 지정...
	{
		acedInitGet(RSG_OTHER, _T("u c "));
		int nRet = GetPoint(ptprev, _T("\nTrim 다음 점 지정 또는 [닫기(C)/명령 취소(U)] : "), pt);

		if (nRet==RTNONE)	break;
		else if (nRet==RTCAN)	
		{
			cpdxErase(idEndgePoly);
			return;
		}
		else if (nRet==RTNORM)	
		{
			arrEdge.append(pt);
			ptprev = pt;

			cpcxUndoBegin();

			cpdxErase(idEndgePoly);
			idEndgePoly = Edge.Polyline(arrEdge);

			cpcxUndoEnd();

			continue;
		}

		TCHAR szKwd[10] = {0};			
		if (nRet==RTKWORD && acedGetInput(szKwd)==RTNORM)
		{
			if (_tcsicmp(szKwd, _T("u"))==0)
			{					
				arrEdge.removeLast();
				cpcxUndo();
				continue;
			}
			else if (_tcsicmp(szKwd, _T("c"))==0)
			{					
				arrEdge.append(pt);

				cpdxErase(idEndgePoly);
				idEndgePoly = Edge.Polyline(arrEdge);

				break;
			}
		}
	}

	// 트림선 확인..
	if (!idEndgePoly.isValid())		return;

	// 구해치 의 영역 생성..
	AcDbObjectIdArray arrayBoundary;
	Hatch2Boundary( idOldHatch, arrayBoundary );

	// 구해치 관련 정보와 트림선을 활용해 해치 생성..
	idNewHatch = MakeProcess(ptBase, idOldHatch);

	// 객체 삭제..
	cpdxErase(arrayBoundary);
	cpdxErase(idEndgePoly);

	// 트림선 확인..
	if (idNewHatch.isValid())	
		cpdxErase(idOldHatch);
	else
		acutPrintf(_T("\n<*ERROR*> 해치 트림 실패..."));
}

BOOL CHatchTrim::Hatch2Boundary( AcDbObjectId idHatch, AcDbObjectIdArray& rArrayBoundary )
{
	AcDbHatch*pHatch=NULL;   
	acdbOpenObject(pHatch, idHatch, AcDb::kForRead );
	if( pHatch == NULL )	return FALSE;

	int nLoops = pHatch->numLoops();
	for( int i=0;i<nLoops; i++ ) 
	{
		Adesk::Int32 loopType;
		if( pHatch->loopTypeAt( i ) & AcDbHatch::kPolyline ) 
		{         
			AcGePoint2dArray vertices;
			AcGeDoubleArray bulges;
			pHatch->getLoopAt( i, loopType, vertices, bulges );    
			int nVertices = vertices.length();
			AcDbPolyline *pPoly = new AcDbPolyline(nVertices); 
			for( int vx=0;vx<nVertices;vx++ ) 
			{
				double bulge = bulges.length() < nVertices ? 0.0: bulges[vx];
				pPoly->addVertexAt( vx, vertices[vx], bulge );
			}   
			pPoly->setColorIndex(1);						

			AcDbObjectId id;
			postToDb(pPoly, id);
			if (id.isValid())
				rArrayBoundary.append(id);
		}      
		else 
		{         
			AcGePoint2dArray vertices;
			AcGeDoubleArray bulges;
			AcGeVoidPointerArray edgePtrs; 
			AcGeIntArray edgeTypes;  
			pHatch->getLoopAt(i, loopType,edgePtrs, edgeTypes ); 
			for(int j=0; j<edgePtrs.length(); j++)
			{
				switch (edgeTypes[j])
				{
				case AcDbHatch::kLine:
					{
						AcGeLineSeg3d *pGeLine3d = (AcGeLineSeg3d*)edgePtrs[j];
						AcGePoint3d geP1, geP2;
						geP1 = pGeLine3d->startPoint();
						geP2 = pGeLine3d->endPoint();
						AcDbLine *pLine = new AcDbLine(geP1, geP2);
						pLine->setColorIndex(1);
						//
						AcDbObjectId id;
						postToDb(pLine, id);
						if (id.isValid())
							rArrayBoundary.append(id);
					}
					break;
				case AcDbHatch::kCirArc:
					{
						AcGePoint3d geCenter;
						double dRadius, dStartAng, dEndAng;
						AcGeCircArc3d *pGeArc = (AcGeCircArc3d*)edgePtrs[j];
						geCenter = pGeArc->center();
						dRadius = pGeArc->radius();
						dStartAng = pGeArc->startAng();
						dEndAng = pGeArc->endAng();
						double dAngDiff;
						dAngDiff = fabs( dEndAng - dStartAng - atan(double(1))*8 );
						if( dAngDiff > 1e-5 ) // It's an ARC. 
						{
							AcDbArc *pArc = new AcDbArc(geCenter, dRadius, dStartAng, dEndAng);
							pArc->setColorIndex(1);
							//
							AcDbObjectId id;
							postToDb(pArc, id);
							if (id.isValid())
								rArrayBoundary.append(id);
						}
						else	// It's a circle.
						{
							AcGeVector3d geNorm = pGeArc->normal();
							AcDbCircle *pCir = new AcDbCircle(geCenter, geNorm, dRadius);
							pCir->setColorIndex(1);
							//
							AcDbObjectId id;
							postToDb(pCir, id);
							if (id.isValid())
								rArrayBoundary.append(id);
						}
					}
					break;
				case AcDbHatch::kEllArc:
					{
						AcGePoint3d geCenter;
						AcGeVector3d geNorm,dMajorAxis, dMinorAxis;
						double dMajorRadius, dMinorRadius;
						double dStartAng, dEndAng;
						AcGeEllipArc3d *pGeEllip = (AcGeEllipArc3d*)edgePtrs[j];
						geCenter = pGeEllip->center();
						dStartAng = pGeEllip->startAng();
						dEndAng = pGeEllip->endAng();
						geNorm = pGeEllip->normal();
						dMajorAxis = pGeEllip->majorAxis();
						dMinorAxis = pGeEllip->minorAxis();
						dMajorRadius = pGeEllip->majorRadius();
						dMinorRadius = pGeEllip->minorRadius();
						AcDbEllipse *pEllip = new AcDbEllipse();
						// Note: radiusRatio = dMinorRadius/dMajorRadius (must be within [0, 1]) 
						pEllip->set(geCenter,geNorm,dMajorAxis*dMajorRadius,dMinorRadius/dMajorRadius);
						pEllip->setStartParam(dStartAng);
						pEllip->setEndParam(dEndAng);
						if( pEllip->isNull() == Adesk::kTrue)
						{
							acutPrintf(_T("\nFailed to create an ellipse."));
							break;
						}
						else
						{
							pEllip->setColorIndex(1);
							//
							AcDbObjectId id;
							postToDb(pEllip, id);
							if (id.isValid())
								rArrayBoundary.append(id);
						}
					}
					break;
				case AcDbHatch::kSpline:
					{
						Adesk::Boolean bIsFixSpline;
						AcGePoint3dArray fitPoints;
						AcGeTol fitTol;
						Adesk::Boolean bTangentsExist;
						AcGeVector3d startTangent, endTangent;
						int deg;
						AcGeNurbCurve3d  *pGeSpline=(AcGeNurbCurve3d *)edgePtrs[j];
						assert(pGeSpline);
						deg = pGeSpline->degree();
						bIsFixSpline = pGeSpline->getFitData(fitPoints,
							fitTol,
							bTangentsExist,
							startTangent,
							endTangent);
						if( bIsFixSpline == Adesk::kTrue )
						{
							AcDbSpline *pSpline=new AcDbSpline();
							pSpline->setFitData(fitPoints,
								deg,
								fitTol.equalVector(),
								startTangent,
								endTangent);
							if( pSpline->isNull() == Adesk::kTrue)
							{
								acutPrintf(_T("\nFailed to create a spline."));
								break;
							}
							else
							{
								pSpline->setColorIndex(1);
								//
								AcDbObjectId id;
								postToDb(pSpline, id);
								if (id.isValid())
									rArrayBoundary.append(id);

							}
						}
						else
						{
							Adesk::Boolean rational,closed,periodic;
							AcGePoint3dArray gePoints;
							AcGeDoubleArray geWeights;
							AcGePoint3d gePoint;
							AcGeKnotVector geKnots;	
							AcGeDoubleArray dKnots;

							rational = pGeSpline->isRational();
							closed = pGeSpline->isClosed();
							periodic = Adesk::kFalse;
							for(int k=0; k<pGeSpline->numControlPoints(); k++)
							{
								gePoints.append(pGeSpline->controlPointAt(k));
							}
							for(int k=0; k<pGeSpline->numWeights(); k++)
							{
								geWeights.append(pGeSpline->weightAt(k));
							}
							geKnots = pGeSpline->knots();							
							for(int k=0; k<geKnots.length(); k++)
							{
								dKnots.append(geKnots[k]);
							}

							AcDbSpline *pSpline=new AcDbSpline(deg,
								rational,
								closed,
								periodic,
								gePoints,
								dKnots,
								geWeights);
							if( pSpline->isNull() == Adesk::kTrue)
							{
								acutPrintf(_T("\nFailed to create a spline."));
								break;
							}
							else
							{
								pSpline->setColorIndex(1);
								//
								AcDbObjectId id;
								postToDb(pSpline, id);
								if (id.isValid())
									rArrayBoundary.append(id);
							}
						}
					}
					break;
				default:
					break;
				}
			} // for
		} // else
	} // for
	pHatch->close(); 

	if (rArrayBoundary.isEmpty())	return FALSE;
	return TRUE;
}

AcDbObjectId CHatchTrim::MakeProcess(AcGePoint3d ptBase, AcDbObjectId idOldHatch)
{
	int nRet = ads_command( 
		RTSTR, _T("-BHATCH"), 
		RTSTR, _T("P"), 
		RTSTR, _T("SOLID"), 			
		RTPOINT, asDblArray(ptBase), 
		RTSTR, _T(""), 
		RTNONE);

	ads_name last;
	ads_entlast(last);
	AcDbObjectId idNewHatch;
	Acad::ErrorStatus es = acdbGetObjectId(idNewHatch, last);
	if (nRet!=RTNORM||es!=Acad::eOk)	return AcDbObjectId::kNull;		

	AcDbObjectPointer <AcDbHatch> OldHatch(idOldHatch, AcDb::kForRead);
	AcDbObjectPointer <AcDbHatch> NewHatch(idNewHatch, AcDb::kForWrite);

	if (OldHatch.openStatus()!=Acad::eOk || NewHatch.openStatus()!=Acad::eOk)		return AcDbObjectId::kNull;		

	AcDbHatch::HatchPatternType eType = OldHatch->patternType();
	double dAngle = OldHatch->patternAngle();
	bool bAssoc = OldHatch->associative();
	CString strName = OldHatch->patternName();
	double dScale = OldHatch->patternScale();
	AcDbObjectId idLayer = OldHatch->layerId();
	Adesk::UInt16 nColor = OldHatch->colorIndex();
	AcDbHatch::HatchStyle style = OldHatch->hatchStyle();

	// 넣어야 해치 스케일 동작...
	NewHatch->setPatternAngle(dAngle);
	NewHatch->setPatternScale(dScale);
	NewHatch->setAssociative(bAssoc);
	NewHatch->setPattern(eType, strName);
	// 넣어줘야 보통의 경우 업데이트됨..
	NewHatch->setLayer(idLayer);
	NewHatch->setColorIndex(nColor);
	NewHatch->setHatchStyle(style);
	NewHatch->evaluateHatch();

	return idNewHatch;
}
