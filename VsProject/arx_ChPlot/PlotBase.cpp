#include "stdafx.h"
#include "plotbase.h"
#include "DbApplyFunc.h"

//#include "Path.h"
#include "SimpleLog.h"

//#include "ShowPoint.h"


//////////////////////////////////////////////////////////////////////////

#define	ZERO .0001

struct PlotPC3Tag
{
	LPCTSTR szPC3;
	LPCTSTR szExt;
} PlotPC3Array[] = 
{
	{ _T("BMP"), _T(".bmp")},  // Unicode 2006.05	
	{ _T("DWF"), _T(".dwf")},  // Unicode 2006.05	
	{ _T("EPS"), _T(".eps")},  // Unicode 2006.05	
	{ _T("JPG"), _T(".jpg")},  // Unicode 2006.05	
	{ _T("PCX"), _T(".pcx")},  // Unicode 2006.05	
	{ _T("PNG"), _T(".png")},  // Unicode 2006.05	
	{ _T("TGA"), _T(".tga")},  // Unicode 2006.05	
	{ _T("TIF"), _T(".jpg")},  // Unicode 2006.05	
	{ _T("CALS"), _T(".rst")},  // Unicode 2006.05	
	{ _T("PostScript"), _T(".eps")},  // Unicode 2006.05	
	{ _T("JPEG"), _T(".jpg")},  // Unicode 2006.05	
	{ _T("TIFF"), _T(".tif")},  // Unicode 2006.05	
	{ _T("PLT"), _T(".plt")},  // Unicode 2006.05	
	{ 0, 0 }
};

//////////////////////////////////////////////////////////////////////////


PlotBase* CreatePlotAgent(const PLOTITEM& rItem)
{	
	PlotBase* pBase = NULL;
	switch(GetExPlotType(rItem))
	{
	case 0:
	case 1:
	case 2:	pBase = new PlotBase;		break;
	case 3:
	case 4:	pBase = new PlotLayout;		break;	//-- by iknow... 2005.9.21 --//
	case 5:
	case 6:
	case 7:	pBase = new PlotView;		break;
	case 8:	pBase = new PlotBlockRef;	break;
	default:	return	NULL;
	}

	pBase->SetPlotItem(rItem);
	return pBase;	
}


//////////////////////////////////////////////////////////////////////////

PlotBase::PlotBase(void)
{
}

PlotBase::~PlotBase(void)
{
}


//////////////////////////////////////////////////////////////////////////

// PlotToDevice 로 출력이 안돼는 pc3 처리 등 문제처리 함수..   ( 2000 거의.., 2006 에서 eps........)
//
// 실제 장치도  .pc3 형태로 사용이 가능하다....
// .pc3..... 지정 이름이 발견된 경우...	PlotToFile
// 확장자가 pc3 가 아닐 경우..	PlotToDevice 처리..하고..
// 생성된 파일이 있는지 탐색하여... PlotToDevice   이후..파일 확장자 처리...
// 다중 카운트 방안.. - 지정된 이름에 "-001" 추가...



//////////////////////////////////////////////////////////////////////////
//-- by iknow... 2005.9.21 --//

// LT 2000 버전에서 속도 최대화로 문제 발생됨..... 해당 옵션 비활성화...



HRESULT PlotBase::PlotToWhat(VARIANT_BOOL* result, int nMultiCount)
{
	// 출력 이름 구하기....
	CPath path(m_pItem->strFileName);
	CpCoVariable PlotOut(_T("Config\\nPlotOut"));  // Unicode 2006.05	
	int nPlotOut = (PlotOut.Type()==CpCoVariable::VTINT)?(int)PlotOut:0;
	CpCoVariable PlotName(_T("Config\\strPlotName"));  // Unicode 2006.05	
	CString strPlotName = (PlotName.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)PlotName:STRING_PLOT_OUT_PATH;
	CpCoVariable PlotDir(_T("Config\\strPlotDir"));  // Unicode 2006.05	
	CString strPlotDir = (PlotDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)PlotDir:acpxDataLocation()+_T("\\Temp");
	CString strPath;
	switch(nPlotOut) 
	{
	case 0:	strPath = path.GetLocation();	break;
	case 1:	
		{
			strPath = path.GetLocation() + strPlotName;
			::CreateDirectory(strPath, NULL);
			strPath += _T("\\");
			break;
		}
	case 2:	
		{
			strPath = strPlotDir + _T("\\");
			break;
		}
	default:	break;
	}
	CString strOutTitle = strPath + path.GetFileTitle();
	CString strDwgTitle = path.GetLocation() + path.GetFileTitle();

	_variant_t varDevice(m_pItem->strDevice);
	CString strCount;
	if (nMultiCount>0)
		strCount.Format(_T("-%.3d"), nMultiCount);  // Unicode 2006.05	

	// 1. 확장자가 .pc3 이고 지정 이름이 있을경우.
	HRESULT hr;
	if (m_pItem->strDevice.Right(4).CompareNoCase(_T(".pc3"))==0)  // Unicode 2006.05	
	{
		CString strOutExt;
		for (PlotPC3Tag* pTag=PlotPC3Array;pTag->szPC3;pTag++)
		{
			if (m_pItem->strDevice.Find(pTag->szPC3)!=-1)
			{				
				CString strTmp = strOutTitle + strCount + pTag->szExt;
				_bstr_t bstrOut(strTmp);
				hr = m_pPlot->PlotToFile(bstrOut, varDevice, result);
				if (hr==S_OK)	
					SIMPLE_LOG(_T("파일 플롯 성공 : %s, %s"), m_pItem->strFileName, strTmp);  // Unicode 2006.05	
				else
					SIMPLE_LOG(_T("파일 플롯 실패 : %s, %s"), m_pItem->strFileName, strTmp);  // Unicode 2006.05	
				return hr;
			}
		}
	}

	// 2. 나머지는 우선 PlotToDevice 처리..
	CString strResMsg;
	CTime tmStart = CTime::GetCurrentTime();
	tmStart -= CTimeSpan(0, 0, 0, 10);

	hr = m_pPlot->PlotToDevice(varDevice, result);
	if (hr==S_OK)	
		strResMsg.Format(_T("플롯 성공 : %s, %s"), m_pItem->strFileName, m_pItem->strDevice);  // Unicode 2006.05	
	else
	{
		SIMPLE_LOG(_T("플롯 실패 : %s, %s"), m_pItem->strFileName, m_pItem->strDevice);  // Unicode 2006.05	
		return hr;
	}

	CTime tmEnd = CTime::GetCurrentTime();
	tmEnd += CTimeSpan(0, 0, 0, 10);


	// 3. 생성된 파일이 있을경우 생성 시간을 비교해서 맞다고 판단 되면. 파일명 변경..
	CFileFind finder;
	CString strFilter = strDwgTitle + _T("-") + lookUpDictEntryName(m_layoutId) + _T("*.*");
	BOOL bWorking = finder.FindFile(strFilter);

	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		if (finder.IsDots()) continue;
		if (!finder.IsDirectory())
		{
			CString strOld = finder.GetFilePath();	//	C:\\Plan-Layout1.jpg 
			CFileStatus status;
			CFile::GetStatus(strOld, status);
			if (tmStart <= status.m_mtime && status.m_mtime <= tmEnd)	// 대상도면 획득..
			{
				CString strNew = strOutTitle + strCount + strOld.Right(4);
				if (::CopyFile(strOld, strNew, FALSE))
					strResMsg.Format(_T("파일 플롯 성공 : %s, %s"), m_pItem->strFileName, strNew);  // Unicode 2006.05	
				::DeleteFile(strOld);				
			}			
		}		
	}

	SIMPLE_LOG(strResMsg);
	return hr;
}


//-- by iknow... 2005.10.17 --//
//////////////////////////////////////////////////////////////////////////
// 2004 이하의 버전에서.. 중심플롯 하려면 옵셋값을 입력해야 하므로....
// 타 항목 설정후 마지막 호출후 사용한다면...

BOOL PlotBase::CalcPlotOffset(double& dOffsetLeft, double& dOffsetTop)
{
	double dPaperWidth, dPaperHeight; 
	m_pPlotSet->getPlotPaperSize(dPaperWidth, dPaperHeight);
	if (dPaperWidth==0 || dPaperHeight==0)	return FALSE;


	double dXmin, dYmin, dXmax, dYmax;
	m_pPlotSet->getPlotPaperMargins(dXmin, dYmin, dXmax, dYmax);
	if(fabs(dXmin-dYmin)<ZERO && fabs(dYmin-dXmax)<ZERO && fabs(dXmax-dYmax)<ZERO)
	{
		if(fabs(dXmin)<ZERO || fabs(dXmin-3.175)<ZERO)
		{
			return FALSE;
		}
		dXmin = dYmax = 3.175;
	}

	dPaperWidth-=(dXmin+dXmax);
	dPaperHeight-=(dYmin+dYmax);

	// Determine if PaperSize must be swapped for LANDSCAPE mode.
	AcDbPlotSettings::PlotRotation rot = m_pPlotSet->plotRotation();
	if(rot==AcDbPlotSettings::k90degrees || rot==AcDbPlotSettings::k270degrees)
	{
		double dTemp = dPaperWidth;
		dPaperWidth = dPaperHeight;
		dPaperHeight= dTemp;
	}

	double dDwgWidth;
	double dDwgHeight;

	double dXdmin, dYdmin, dXdmax, dYdmax;

	// 뷰 이외에... 플롯 옵션별 입력됐던값...
	m_pPlotSet->getPlotWindowArea(dXdmin, dYdmin, dXdmax, dYdmax);	

	// 뷰 지정시 뷰에 대한 DWG 범위지정시...
	const TCHAR* pBuf = NULL;  // Unicode 2006.05	
	m_pPlotSet->getPlotViewName(pBuf);
	if (pBuf!=NULL && _tcslen(pBuf) > 0)  // Unicode 2006.05	
	{
		AcDbViewTable* pTbl = NULL;
		if(m_pDB->getViewTable(pTbl, AcDb::kForRead)!=Acad::eOk)	return FALSE;
		AcDbViewTableRecord* pRec = NULL;
		if (pTbl->getAt(pBuf, pRec, AcDb::kForRead)==Acad::eOk)
		{
			AcGePoint2d ptCen(pRec->centerPoint().x, pRec->centerPoint().y);
			AcGeVector2d vec(pRec->width(), pRec->height());
			vec/=2;
			AcGePoint2d lf(ptCen-vec);
			AcGePoint2d ur(ptCen+vec);
			dXdmin = lf.x;
			dYdmin = lf.y;
			dXdmax = ur.x;
			dYdmax = ur.y;
			pRec->close();
		}
		pTbl->close();
	}

	dDwgWidth = dXdmax - dXdmin;
	dDwgHeight = dYdmax - dYdmin;

	double dScaleVal;
	m_pPlotSet->getStdScale(dScaleVal);
	dDwgHeight *= dScaleVal;  
	dDwgWidth *= dScaleVal;

	if (dPaperWidth==0 || dPaperHeight==0)	return FALSE;
	double dScaleFac = dDwgWidth/dPaperWidth;

	if(dDwgHeight/dPaperHeight > dScaleFac)
	{
		dScaleFac = dDwgHeight/dPaperHeight;
		dOffsetTop = dYmax-dYmax;
		dOffsetLeft = (dPaperWidth-(dDwgWidth/dScaleFac))/2+dXmin-dXmin;
	}
	else
	{
		dOffsetLeft = dXmin-dXmin;
		dOffsetTop = (dPaperHeight-(dDwgHeight/dScaleFac))/2+dYmax-dYmax;
	}

	// When in LANDSCAPE mode, we must swap the offsets.
	if(rot==AcDbPlotSettings::k90degrees || rot==AcDbPlotSettings::k270degrees)
	{
		double temp = dOffsetTop;
		dOffsetTop = dOffsetLeft;
		dOffsetLeft = temp;
	}

	return TRUE;
}

Acad::ErrorStatus PlotBase::Plot(void)
{
	Acad::ErrorStatus es = Acad::eNotApplicable;
	CFileFind ff;
	if (!ff.FindFile(m_pItem->strFileName))
	{
		SIMPLE_LOG(_T("파일을 찾을수 없음 : %s"), m_pItem->strFileName);  // Unicode 2006.05	
		return Acad::eNotApplicable;
	}
	CString strId, strName;
	//int nVer = getDwgVersion(m_pItem->strFileName, strId, strName);
	int nVer = getFileVersion(m_pItem->strFileName, strId, strName);
	if (nVer<0||12<nVer)
	{
		SIMPLE_LOG(_T("작업 불가 형식 : %s, %s"), m_pItem->strFileName, strName);  // Unicode 2006.05	
		return Acad::eNotApplicable;
	}
	if (AcInfoRelease()<=CPX::r15 && nVer<2)
	{
		SIMPLE_LOG(_T("지원 불가 이전형식 : %s, %s"), m_pItem->strFileName, strName);  // Unicode 2006.05	
		return Acad::eNotApplicable; 
	}

	//////////////////////////////////////////////////////////////////////////

	try
	{
		es = InitProc();
		es = MainProc();
		es = PostProc();
	}
	catch (const _com_error& e)
	{
		acDocManager->unlockDocument(acDocManager->curDocument());
		SIMPLE_LOG(_T("%s : %s"), e.ErrorMessage(), m_pItem->strFileName);  // Unicode 2006.05	
		return Acad::eNotApplicable;
	}

	return es;
}

Acad::ErrorStatus PlotBase::InitProc(void)
{
	m_pAcad = NULL;
	m_pDocs = NULL;
	m_pDoc = NULL;
	m_pPlot = NULL;

	m_pDB = NULL;
	m_pPlotSet = NULL;
	m_layoutId = AcDbObjectId::kNull;

	m_pAcad = (IAcadApplication *)acedGetAcadWinApp()->GetIDispatch(TRUE); 	
	_com_util::CheckError(m_pAcad->get_Documents(&m_pDocs));

	_bstr_t bstrDwg(m_pItem->strFileName);
	_variant_t varReadOnly(VARIANT_TRUE);

#ifdef _ACR15
	_com_util::CheckError(m_pDocs->Open(bstrDwg, varReadOnly, &m_pDoc));
#else
	_variant_t varPass(_T(""));  // Unicode 2006.05	
	_com_util::CheckError(m_pDocs->Open(bstrDwg, varReadOnly, varPass, &m_pDoc));	
#endif

	//-- by iknow... 2006.7.28 --// 타 리습 로딩 에러의 영향 방지...취소명령 두번..
	_com_util::CheckError(m_pDoc->SendCommand(_bstr_t(_T("\x1B\x1B"))));

	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);
	m_pDB = acdbHostApplicationServices()->workingDatabase();

	return Acad::eOk;
}

Acad::ErrorStatus PlotBase::MainProc(void)
{
	// AcDbPlotSettingsValidator 설정 순서에 따라 안돼기도함...
	Acad::ErrorStatus es;

	AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();

	AcDbBlockTableRecord *pBTR;
	RXOK(acdbOpenObject(pBTR, btrId,AcDb::kForRead));
	m_layoutId = pBTR->getLayoutId();
	RXOK(pBTR->close());


	RXOK(acdbOpenObject(m_pPlotSet, m_layoutId, AcDb::kForWrite));
	AcDbPlotSettingsValidator *pPSV = acdbHostApplicationServices()->plotSettingsValidator();
	RXNULL(pPSV);

	pPSV->setPlotCfgName(m_pPlotSet, m_pItem->strDevice);
	pPSV->refreshLists(m_pPlotSet);

	CString strCanName;
	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
	pPSV->canonicalMediaNameList(m_pPlotSet,tArray);

	for(int j=0;j<tArray.length();j++)
	{
		const TCHAR* szLocName;  // Unicode 2006.05	
		pPSV->getLocaleMediaName(m_pPlotSet, tArray[j], szLocName);

		if (_tcsicmp(m_pItem->strMediaName, szLocName)==0)  // Unicode 2006.05	
		{
			strCanName = tArray[j];
			break;
		}
	}

	es = pPSV->setCanonicalMediaName(m_pPlotSet, strCanName);	//	CanonicalMediaNam 으로 지정..

	struct resbuf rb;
	acedGetVar(_T("PSTYLEMODE"), &rb); // Unicode 2006.05	
	if(rb.resval.rint)
		es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrCTB(*m_pItem));
	else
		es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrSTB(*m_pItem));


	m_pDB->updateExt();



	// 플롯 타입....... 
	es = pPSV->setPlotType(m_pPlotSet, GetPlotType(*m_pItem));

	//	플롯 회전
	es = pPSV->setPlotRotation(m_pPlotSet, static_cast<AcDbPlotSettings::PlotRotation>(m_pItem->nRotation));

	// 플롯 단위.. 자동으로 추정함...
	es = pPSV->setPlotPaperUnits(m_pPlotSet, static_cast<AcDbPlotSettings::PlotPaperUnits>(1));

	// 플롯 축척.
	if (m_pItem->bScaleToFit)
	{
		es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
		es = pPSV->setStdScaleType(m_pPlotSet, AcDbPlotSettings::kScaleToFit);
	}
	else
	{
		AcDbPlotSettings::StdScaleType eType;
		if (IsStdScaleType(*m_pItem, eType))
		{
			es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
			es = pPSV->setStdScaleType(m_pPlotSet, eType);	
		}
		else
		{
			es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kFalse);
			es = pPSV->setCustomPrintScale(m_pPlotSet, GetStrUnitScale(*m_pItem),GetStrMediaScale(*m_pItem));	
		}
	}

	if (m_pPlotSet->modelType())
		es = pPSV->setPlotWindowArea(m_pPlotSet, m_pDB->extmin().x, m_pDB->extmin().y, m_pDB->extmax().x, m_pDB->extmax().y);
	else
		es = pPSV->setPlotWindowArea(m_pPlotSet, m_pDB->pextmin().x, m_pDB->pextmin().y, m_pDB->pextmax().x, m_pDB->pextmax().y);

	//	플롯 옵셋
	//// 2005 부터는 setPlotCentered 에서 Offset 자동계산됨..
	//if (CPX::v2005 <= AcInfoVersion())
	{
		es = pPSV->setPlotCentered(m_pPlotSet, m_pItem->bCenter);
		if (!m_pItem->bCenter)
			es = pPSV->setPlotOrigin(m_pPlotSet, m_pItem->dOffsetX, m_pItem->dOffsetY);
	}

	m_pPlotSet->close();

	_com_util::CheckError(m_pDoc->get_Plot(&m_pPlot));
	VARIANT_BOOL vbRes = 0;

	_com_util::CheckError(m_pPlot->put_NumberOfCopies(m_pItem->nCopies));	// 장치일경우 기본 제공 파일일 경우 제거..

	_com_util::CheckError(PlotToWhat(&vbRes));

	return (vbRes==1)?Acad::eOk:Acad::eNotApplicable;
}



Acad::ErrorStatus PlotBase::PostProc(void)
{
	acDocManager->unlockDocument(acDocManager->curDocument());

	long lCount = 0;
	if (m_pDocs)
		_com_util::CheckError(m_pDocs->get_Count(&lCount));
	if (lCount > 1)
	{
		_variant_t vSave(VARIANT_FALSE);
		_variant_t vFile(_T(""));  // Unicode 2006.05	
		_com_util::CheckError(m_pDoc->Close(vSave, vFile));
	}

	if (m_pPlot)	m_pPlot->Release();
	if (m_pDoc)		m_pDoc->Release();
	if (m_pDocs)	m_pDocs->Release();
	if (m_pAcad)	m_pAcad->Release();

	return Acad::eOk;
}

//////////////////////////////////////////////////////////////////////////


PlotView::PlotView(void)
{
}

PlotView::~PlotView(void)
{
}

Acad::ErrorStatus PlotView::MainProc(void)	// 뷰 이름 지정.... 모든뷰.
{
	Acad::ErrorStatus es;

//-- by iknow... 2005.10.5 --//	모델스페이스로 바꿔서 진행..
	AcDbBlockTable* pTbl;
	RXOK(m_pDB->getBlockTable(pTbl, AcDb::kForRead));

	AcDbBlockTableRecord* pBTR;
	RXOK2(pTbl->getAt(ACDB_MODEL_SPACE, pBTR,AcDb::kForRead), pTbl->close());
	RXOK(pTbl->close());
	m_layoutId = pBTR->getLayoutId();
	RXOK(pBTR->close());

	AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	pLayoutManager->setCurrentLayoutId(m_layoutId);

	//AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	//AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();

	//AcDbBlockTableRecord *pBTR;
	//RXOK(acdbOpenObject(pBTR, btrId,AcDb::kForRead));
	//m_layoutId = pBTR->getLayoutId();
	//RXOK(pBTR->close());
//

	CStringArray array;
	int nType = GetExPlotType(*m_pItem);
	if (5==nType)
	{
		RXOK(GetViewNameArray(m_pDB, GetPlotTypeDetail(*m_pItem), array));
	}
	else if (6==nType)
	{
		RXOK(GetViewNameArray(m_pDB, NULL, array));
	}
	else if (7==nType)
	{
		RXOK(GetViewNameArray(m_pDB, STRING_POWER_PLOT_VIEW_TAG, array));
	}

	int nLen = array.GetSize();
	for (int i=0;i<nLen;i++)
	{
		RXOK(acdbOpenObject(m_pPlotSet, m_layoutId, AcDb::kForWrite));
		AcDbPlotSettingsValidator *pPSV = acdbHostApplicationServices()->plotSettingsValidator();
		RXNULL(pPSV);

		pPSV->setPlotCfgName(m_pPlotSet, m_pItem->strDevice);
		pPSV->refreshLists(m_pPlotSet);

		CString strCanName;
		AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
		pPSV->canonicalMediaNameList(m_pPlotSet,tArray);
		for(int j=0;j<tArray.length();j++)
		{
			const TCHAR* szLocName;  // Unicode 2006.05	
			pPSV->getLocaleMediaName(m_pPlotSet, tArray[j], szLocName);
			if (_tcsicmp(m_pItem->strMediaName, szLocName)==0)  // Unicode 2006.05	
			{
				strCanName = tArray[j];
				break;
			}
		}
		es = pPSV->setCanonicalMediaName(m_pPlotSet, strCanName);	//	CanonicalMediaNam 으로 지정..

		struct resbuf rb;
		acedGetVar(_T("PSTYLEMODE"), &rb);  // Unicode 2006.05	
		if(rb.resval.rint)
			es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrCTB(*m_pItem));
		else
			es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrSTB(*m_pItem));


		m_pDB->updateExt();

		// 뷰의 경우 별도 지정...
		es = pPSV->setPlotViewName(m_pPlotSet, array.GetAt(i));

		// 플롯 타입....... 
		es = pPSV->setPlotType(m_pPlotSet, GetPlotType(*m_pItem));

		//	플롯 회전
		es = pPSV->setPlotRotation(m_pPlotSet, static_cast<AcDbPlotSettings::PlotRotation>(m_pItem->nRotation));

		// 플롯 단위.. 자동으로 추정함...
		es = pPSV->setPlotPaperUnits(m_pPlotSet, static_cast<AcDbPlotSettings::PlotPaperUnits>(1));

		// 플롯 축척.
		if (m_pItem->bScaleToFit)
		{
			es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
			es = pPSV->setStdScaleType(m_pPlotSet, AcDbPlotSettings::kScaleToFit);
		}
		else
		{
			AcDbPlotSettings::StdScaleType eType;
			if (IsStdScaleType(*m_pItem, eType))
			{
				es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
				es = pPSV->setStdScaleType(m_pPlotSet, eType);	
			}
			else
			{
				es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kFalse);
				es = pPSV->setCustomPrintScale(m_pPlotSet, GetStrUnitScale(*m_pItem),GetStrMediaScale(*m_pItem));	
			}
		}

		if (m_pPlotSet->modelType())
			es = pPSV->setPlotWindowArea(m_pPlotSet, m_pDB->extmin().x, m_pDB->extmin().y, m_pDB->extmax().x, m_pDB->extmax().y);
		else
			es = pPSV->setPlotWindowArea(m_pPlotSet, m_pDB->pextmin().x, m_pDB->pextmin().y, m_pDB->pextmax().x, m_pDB->pextmax().y);

		//	플롯 옵셋
		//// 2005 부터는 setPlotCentered 에서 Offset 자동계산됨..
		//if (CPX::v2005 <= AcInfoVersion())
		{
			es = pPSV->setPlotCentered(m_pPlotSet, m_pItem->bCenter);
			if (!m_pItem->bCenter)
				es = pPSV->setPlotOrigin(m_pPlotSet, m_pItem->dOffsetX, m_pItem->dOffsetY);
		}

		m_pPlotSet->close();

		_com_util::CheckError(m_pDoc->get_Plot(&m_pPlot));
		_variant_t varDevice(m_pItem->strDevice);
		VARIANT_BOOL vbRes = 0;

		_com_util::CheckError(m_pPlot->put_NumberOfCopies(m_pItem->nCopies));	// 장치일경우 기본 제공 파일일 경우 제거..

		if (nLen > 1)
			_com_util::CheckError(PlotToWhat(&vbRes, i+1));
		else
			_com_util::CheckError(PlotToWhat(&vbRes));
	}

	return Acad::eOk;
}

Acad::ErrorStatus PlotView::GetViewNameArray(AcDbDatabase* pDb, LPCTSTR lpszViewName, CStringArray& rArray)
{
	AcDbViewTable* pTbl;
	RXOK(pDb->getViewTable(pTbl, AcDb::kForRead));

	AcDbViewTableIterator* pIter;
	RXOK2(pTbl->newIterator(pIter), pTbl->close());
	pTbl->close();

	for (;!pIter->done();pIter->step())
	{
		AcDbViewTableRecord* pRec = NULL;
		if (pIter->getRecord(pRec, AcDb::kForRead)==Acad::eOk)
		{
			const TCHAR* pBuf = NULL;  // Unicode 2006.05	
			if (pRec->getName(pBuf)==Acad::eOk)	
			{
				CString strName(pBuf);
				if (lpszViewName==NULL || _tcslen(lpszViewName)==0 || strName.Find(lpszViewName)!=-1)
					rArray.Add(pBuf);
			}
			pRec->close();
		}	
	}
	delete pIter;
	return Acad::eOk;
}

//////////////////////////////////////////////////////////////////////////


PlotLayout::PlotLayout(void)
{
}

PlotLayout::~PlotLayout(void)
{
}


Acad::ErrorStatus PlotLayout::MainProc(void)	
{
	Acad::ErrorStatus es;

	AcDbObjectIdArray array;
	int nType = GetExPlotType(*m_pItem);
	if (3==nType)
	{
		RXOK(GetLayoutIdArray(m_pDB, GetPlotTypeDetail(*m_pItem), array));		
	}
	else if (4==nType)
	{
		RXOK(GetLayoutIdArray(m_pDB, NULL, array));
	}

	int nLen = array.length();
	for (int i=0;i<nLen;i++)
	{
		m_layoutId = array.at(i);	//	for PlotToWhat...

		AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
		pLayoutManager->setCurrentLayoutId(m_layoutId);

		RXOK(acdbOpenObject(m_pPlotSet, m_layoutId, AcDb::kForWrite));

		AcDbPlotSettingsValidator *pPSV = acdbHostApplicationServices()->plotSettingsValidator();
		RXNULL(pPSV);

		pPSV->setPlotCfgName(m_pPlotSet, m_pItem->strDevice);
		pPSV->refreshLists(m_pPlotSet);

		CString strCanName;
		AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
		pPSV->canonicalMediaNameList(m_pPlotSet,tArray);
		for(int j=0;j<tArray.length();j++)
		{
			const TCHAR* szLocName;  // Unicode 2006.05	
			pPSV->getLocaleMediaName(m_pPlotSet, tArray[j], szLocName);
			if (_tcsicmp(m_pItem->strMediaName, szLocName)==0)  // Unicode 2006.05	
			{
				strCanName = tArray[j];
				break;
			}
		}
		es = pPSV->setCanonicalMediaName(m_pPlotSet, strCanName);	//	CanonicalMediaName 으로 지정..

		struct resbuf rb;
		acedGetVar(_T("PSTYLEMODE"), &rb);  // Unicode 2006.05	
		if(rb.resval.rint)
			es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrCTB(*m_pItem));
		else
			es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrSTB(*m_pItem));
	

		m_pDB->updateExt();

		// 플롯 타입....... 
		es = pPSV->setPlotType(m_pPlotSet, GetPlotType(*m_pItem));	

		//	플롯 회전
		es = pPSV->setPlotRotation(m_pPlotSet, static_cast<AcDbPlotSettings::PlotRotation>(m_pItem->nRotation));

		// 플롯 단위.. 자동으로 추정함...
		es = pPSV->setPlotPaperUnits(m_pPlotSet, static_cast<AcDbPlotSettings::PlotPaperUnits>(1));

		// 플롯 축척.
		if (m_pItem->bScaleToFit)
		{
			es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
			es = pPSV->setStdScaleType(m_pPlotSet, AcDbPlotSettings::kScaleToFit);
		}
		else
		{
			AcDbPlotSettings::StdScaleType eType;
			if (IsStdScaleType(*m_pItem, eType))
			{
				es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
				es = pPSV->setStdScaleType(m_pPlotSet, eType);	
			}
			else
			{
				es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kFalse);
				es = pPSV->setCustomPrintScale(m_pPlotSet, GetStrUnitScale(*m_pItem),GetStrMediaScale(*m_pItem));	
			}
		}

		if (m_pPlotSet->modelType())
			es = pPSV->setPlotWindowArea(m_pPlotSet, m_pDB->extmin().x, m_pDB->extmin().y, m_pDB->extmax().x, m_pDB->extmax().y);
		else
			es = pPSV->setPlotWindowArea(m_pPlotSet, m_pDB->pextmin().x, m_pDB->pextmin().y, m_pDB->pextmax().x, m_pDB->pextmax().y);

		//	플롯 옵셋
		//// 2005 부터는 setPlotCentered 에서 Offset 자동계산됨..
		//if (CPX::v2005 <= AcInfoVersion())
		{
			es = pPSV->setPlotCentered(m_pPlotSet, m_pItem->bCenter);
			if (!m_pItem->bCenter)
				es = pPSV->setPlotOrigin(m_pPlotSet, m_pItem->dOffsetX, m_pItem->dOffsetY);
		}

		m_pPlotSet->close();

		_com_util::CheckError(m_pDoc->get_Plot(&m_pPlot));
		_variant_t varDevice(m_pItem->strDevice);
		VARIANT_BOOL vbRes = 0;

		_com_util::CheckError(m_pPlot->put_NumberOfCopies(m_pItem->nCopies));				// 장치일경우 기본 제공 파일일 경우 제거..

		if (nLen > 1)
			_com_util::CheckError(PlotToWhat(&vbRes, i+1));
		else
			_com_util::CheckError(PlotToWhat(&vbRes));
	}

	return Acad::eOk;
}

// 레이아웃 idarray.. 구하기.
Acad::ErrorStatus PlotLayout::GetLayoutIdArray(AcDbDatabase* pDb, LPCTSTR lpszLayoutName, AcDbObjectIdArray& rArray)
{
	AcDbDictionary* pLayoutDict;
	RXOK(pDb->getLayoutDictionary(pLayoutDict, AcDb::kForRead));

	AcDbDictionaryIterator* pIter = pLayoutDict->newIterator();
	if (pIter!=NULL)
	{
		for (;!pIter->done();pIter->next())
		{
			CString strName(pIter->name());
			if (strName==_T("Model"))	continue;
			if (lpszLayoutName==NULL || _tcslen(lpszLayoutName)==0 || strName.Find(lpszLayoutName)!=-1)
				rArray.append(pIter->objectId());
		}				
		delete pIter;
	}
	return pLayoutDict->close();		
}


//////////////////////////////////////////////////////////////////////////


PlotBlockRef::PlotBlockRef(void)
{
}

PlotBlockRef::~PlotBlockRef(void)
{
}

Acad::ErrorStatus PlotBlockRef::MainProc(void)
{
	Acad::ErrorStatus es;

//-- by iknow... 2005.10.5 --//	모델스페이스로 바꿔서 진행..
	AcDbBlockTable* pTbl;
	RXOK(m_pDB->getBlockTable(pTbl, AcDb::kForRead));

	AcDbBlockTableRecord* pBTR;
	RXOK2(pTbl->getAt(ACDB_MODEL_SPACE, pBTR,AcDb::kForRead), pTbl->close());
	RXOK(pTbl->close());
	m_layoutId = pBTR->getLayoutId();
	RXOK(pBTR->close());

	AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	pLayoutManager->setCurrentLayoutId(m_layoutId);

	//AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	//AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();

	//AcDbBlockTableRecord *pBTR;
	//RXOK(acdbOpenObject(pBTR, btrId,AcDb::kForRead));
	//m_layoutId = pBTR->getLayoutId();
	//RXOK(pBTR->close());
//

	AcDbExtentsArray ExtArray;
	RXOK(GetBlockRefExtentsArray(m_pDB, GetPlotTypeDetail(*m_pItem), ExtArray));

	int nLen = ExtArray.length();	
	if (nLen>0)		//-- by iknow... 2005.11.7 --//  블록 참조가 있는경우만
	{
		//-- by iknow... 2005.11.4 --// 첫번째 블록참조가 화면범위로 인쇄되는 버그 해결.. 한번 저장후.. 닫기..
		RXOK(acdbOpenObject(m_pPlotSet, m_layoutId, AcDb::kForWrite));
		AcDbPlotSettingsValidator *pPSV = acdbHostApplicationServices()->plotSettingsValidator();
		RXNULL(pPSV);
		pPSV->setPlotCfgName(m_pPlotSet, m_pItem->strDevice);
		pPSV->refreshLists(m_pPlotSet);
		AcGePoint3d ptMin = ExtArray.at(0).minPoint();
		AcGePoint3d ptMax = ExtArray.at(0).maxPoint();
		es = pPSV->setPlotWindowArea(m_pPlotSet, ptMin.x, ptMin.y, ptMax.x, ptMax.y);
		m_pPlotSet->close();
		//
	}

	for (int i=0;i<nLen;i++)
	{
		RXOK(acdbOpenObject(m_pPlotSet, m_layoutId, AcDb::kForWrite));
		AcDbPlotSettingsValidator *pPSV = acdbHostApplicationServices()->plotSettingsValidator();
		RXNULL(pPSV);

		pPSV->setPlotCfgName(m_pPlotSet, m_pItem->strDevice);
		pPSV->refreshLists(m_pPlotSet);

		CString strCanName;
		AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
		pPSV->canonicalMediaNameList(m_pPlotSet,tArray);
		for(int j=0;j<tArray.length();j++)
		{
			const TCHAR* szLocName;  // Unicode 2006.05	
			pPSV->getLocaleMediaName(m_pPlotSet, tArray[j], szLocName);
			if (_tcsicmp(m_pItem->strMediaName, szLocName)==0) // Unicode 2006.05	
			{
				strCanName = tArray[j];
				break;
			}
		}
		es = pPSV->setCanonicalMediaName(m_pPlotSet, strCanName);	//	CanonicalMediaNam 으로 지정..

		struct resbuf rb;
		acedGetVar(_T("PSTYLEMODE"), &rb);  // Unicode 2006.05	
		if(rb.resval.rint)
			es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrCTB(*m_pItem));
		else
			es = pPSV->setCurrentStyleSheet(m_pPlotSet, GetStrSTB(*m_pItem));


		m_pDB->updateExt();

		// 플롯 타입....... 
		es = pPSV->setPlotType(m_pPlotSet, GetPlotType(*m_pItem));

		//	플롯 회전
		es = pPSV->setPlotRotation(m_pPlotSet, static_cast<AcDbPlotSettings::PlotRotation>(m_pItem->nRotation));

		// 플롯 단위.. 자동으로 추정함...
		es = pPSV->setPlotPaperUnits(m_pPlotSet, static_cast<AcDbPlotSettings::PlotPaperUnits>(1));

		// 플롯 축척.
		if (m_pItem->bScaleToFit)
		{
			es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
			es = pPSV->setStdScaleType(m_pPlotSet, AcDbPlotSettings::kScaleToFit);
		}
		else
		{
			AcDbPlotSettings::StdScaleType eType;
			if (IsStdScaleType(*m_pItem, eType))
			{
				es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kTrue);
				es = pPSV->setStdScaleType(m_pPlotSet, eType);	
			}
			else
			{
				es = pPSV->setUseStandardScale(m_pPlotSet, Adesk::kFalse);
				es = pPSV->setCustomPrintScale(m_pPlotSet, GetStrUnitScale(*m_pItem),GetStrMediaScale(*m_pItem));	
			}
		}

		// .  윈도우 영역으로 출력		
		AcGePoint3d ptMin = ExtArray.at(i).minPoint();
		AcGePoint3d ptMax = ExtArray.at(i).maxPoint();
		es = pPSV->setPlotWindowArea(m_pPlotSet, ptMin.x, ptMin.y, ptMax.x, ptMax.y);
	
		//	플롯 옵셋
		//// 2005 부터는 setPlotCentered 에서 Offset 자동계산됨..
		//if (CPX::v2005 <= AcInfoVersion())
		{
			es = pPSV->setPlotCentered(m_pPlotSet, m_pItem->bCenter);
			if (!m_pItem->bCenter)
				es = pPSV->setPlotOrigin(m_pPlotSet, m_pItem->dOffsetX, m_pItem->dOffsetY);
		}

		m_pPlotSet->close();

		_com_util::CheckError(m_pDoc->get_Plot(&m_pPlot));
		_variant_t varDevice(m_pItem->strDevice);
		VARIANT_BOOL vbRes = 0;

		_com_util::CheckError(m_pPlot->put_NumberOfCopies(m_pItem->nCopies));	// 장치일경우 기본 제공 파일일 경우 제거..

		if (nLen > 1)
			_com_util::CheckError(PlotToWhat(&vbRes, i+1));
		else
			_com_util::CheckError(PlotToWhat(&vbRes));
	}

	return Acad::eOk;
}

Acad::ErrorStatus PlotBlockRef::GetBlockRefExtentsArray(AcDbDatabase* pDb, LPCTSTR lpszBlockName, AcDbExtentsArray& rArray)
{
	AcDbBlockTable* pTbl;
	RXOK(pDb->getBlockTable(pTbl, AcDb::kForRead));

	AcDbBlockTableIterator* pIter;
	RXOK2(pTbl->newIterator(pIter), pTbl->close());
	pTbl->close();

	AcDbObjectIdArray idArray;
	for (;!pIter->done();pIter->step())
	{
		AcDbBlockTableRecord* pRec = NULL;
		if (pIter->getRecord(pRec, AcDb::kForRead)!=Acad::eOk)	continue;

		const TCHAR* pBuf = NULL;  // Unicode 2006.05	
		if (pRec->getName(pBuf)==Acad::eOk)
		{
			CString strName(pBuf);
			if (lpszBlockName!=NULL && _tcslen(lpszBlockName)!=0 && strName.Find(lpszBlockName)!=-1)
			{
				AcDbObjectIdArray tmpArray;
				if (pRec->getBlockReferenceIds(tmpArray)==Acad::eOk)
					idArray.append(tmpArray);
			}
		}
		pRec->close();
	}
	delete pIter;

	long lLen = idArray.length();
	for(long i=0; i<lLen; i++)
	{
		for(long j=i+1; j<lLen; j++)
		{
			if(idArray[i].handle() > idArray[j].handle())
				idArray.swap(i, j);
		}
	}

	lLen = idArray.length();
	for (long i=0;i<lLen;i++)
	{
		AcDbBlockReference* pRef;
		if (acdbOpenObject(pRef, idArray.at(i), AcDb::kForRead)==Acad::eOk)	
		{
			AcDbExtents ext;
			if (pRef->getGeomExtents(ext)==Acad::eOk)
				rArray.append(ext);		
			pRef->close();
		}
	}
	return Acad::eOk;
}

//////////////////////////////////////////////////////////////////////////



// 대화상자에 정해진 명령수행.. 작동..
bool ExcuteUserCommand(LPCTSTR lpszCmdSet)
{
	CString strCommand = _T("");

	//-- by iknow... 2006.2.3 --//   ....|| 연속 파이프시 엔터로 처리하기 위해.. 수정..
	CString strNextSet(lpszCmdSet);
	int nPos = strNextSet.Find(_T('|'));  // Unicode 2006.05	
	if (nPos==-1)	
	{
		SIMPLE_LOG(_T("명령셋이 바르지 않음 : %s"), lpszCmdSet);  // Unicode 2006.05	
		return false;
	}
	CString strFilePath = strNextSet.Left(nPos);
	strNextSet = strNextSet.Mid(nPos+1);
	//CToken tok(lpszCmdSet, "|");
	//std::string token;
	//tok.Next(token);
	//strFilePath = token.c_str();

	CFileFind ff;
	if (!ff.FindFile(strFilePath))
	{
		SIMPLE_LOG(_T("파일을 찾을수 없음 : %s"), strFilePath);  // Unicode 2006.05	
		return false;
	}
	CString strId, strName;
	//int nVer = getDwgVersion(strFilePath, strId, strName);
	int nVer = getFileVersion(strFilePath, strId, strName);
	if (nVer<0||11<nVer)
	{
		SIMPLE_LOG(_T("작업 불가 포맷 : %s, %s"), strFilePath, strName);  // Unicode 2006.05	
		return false;
	}
	if (AcInfoRelease()<=CPX::r15 && nVer<2)
	{
		SIMPLE_LOG(_T("지원 불가 상위 포맷 : %s, %s"), strFilePath, strName);  // Unicode 2006.05	
		return false;
	}

	//////////////////////////////////////////////////////////////////////////	

	CPath path(strFilePath);
	CpCoVariable CmdOut(_T("Config\\nCmdOut"));  // Unicode 2006.05	
	int nCmdOut = (CmdOut.Type()==CpCoVariable::VTINT)?(int)CmdOut:1;
	CpCoVariable CmdName(_T("Config\\strCmdName"));  // Unicode 2006.05	
	CString strCmdName = (CmdName.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)CmdName:STRING_CMD_OUT_PATH;
	CpCoVariable CmdDir(_T("Config\\strCmdDir"));  // Unicode 2006.05	
	CString strCmdDir = (CmdDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)CmdDir:acpxDataLocation()+_T("\\Temp");
	CString strPath;
	switch(nCmdOut) 
	{
	case 0:	strPath = path.GetLocation();	break;
	case 1:	
		{
			strPath = path.GetLocation() + strCmdName;
			::CreateDirectory(strPath, NULL);
			strPath += _T("\\");
			break;
		}
	case 2:	
		{
			strPath = strCmdDir + _T("\\");
			break;
		}
	default:	break;
	}

	//////////////////////////////////////////////////////////////////////////

	try
	{
		Acad::ErrorStatus es = Acad::eUnknownHandle;
		IAcadApplication* pAcad = NULL;
		IAcadDocuments* pDocs = NULL;
		IAcadDocument* pDoc = NULL;

		pAcad = (IAcadApplication *)acedGetAcadWinApp()->GetIDispatch(TRUE); 	
		_com_util::CheckError(pAcad->get_Documents(&pDocs));


		_bstr_t bstrDwg(strFilePath);  
		_variant_t varReadOnly((nCmdOut==0)?VARIANT_FALSE:VARIANT_TRUE);

#ifdef _ACR15
		_com_util::CheckError(pDocs->Open(bstrDwg, varReadOnly, &pDoc));
#else
		_variant_t varPass(_T(""));  // Unicode 2006.05	
		_com_util::CheckError(pDocs->Open(bstrDwg, varReadOnly, varPass, &pDoc));	
#endif

		es = acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);
		if(es!=Acad::eOk)	
		{		
			SIMPLE_LOG(_T("%s : %s"), acadErrorStatusText(es), strFilePath);  // Unicode 2006.05	
			return false;
		}

		acedSetOLELock(1);			//-- by iknow... 2005.8.16 --//

		AcDbDatabase* pDb = acdbHostApplicationServices()->workingDatabase();
		pDb->setRegenmode(true);	// 저장시 경고창으로 인한 중지 방지 할것..

		while(1)
		{
			int nPos = strNextSet.Find(_T('|'));  // Unicode 2006.05	
			if (nPos==-1)	break;

			strCommand = strNextSet.Left(nPos);
			strNextSet = strNextSet.Mid(nPos+1);

			if (!strCommand.IsEmpty())
				_com_util::CheckError(pDoc->SendCommand(_bstr_t(strCommand)));
			_com_util::CheckError(pDoc->SendCommand(_bstr_t(_T("\x0D"))));  // space 대신 엔터키로...    // Unicode 2006.05	
		}

		_bstr_t bstrApply(strPath+path.GetFileName());
		_variant_t varType;

		if(path.GetExtension() == _T(".dwg"))
			varType = static_cast<short>(acNative);
		else if(path.GetExtension() == _T(".dxf"))
			varType = static_cast<short>(acNative+1);

		acDocManager->unlockDocument(acDocManager->curDocument());
		acedClearOLELock(1);	//-- by iknow... 2005.8.16 --//

#ifdef _ACR15
		_com_util::CheckError(pDoc->SaveAs(bstrApply, varType));
#else
		_variant_t varSecParam;
		_com_util::CheckError(pDoc->SaveAs(bstrApply, varType, varSecParam));
#endif
		SIMPLE_LOG(_T("사용자 명령 실행 성공 : %s, %s"), strFilePath, strPath+path.GetFileName());  // Unicode 2006.05	

		long lCount;
		if (pDocs)
			_com_util::CheckError(pDocs->get_Count(&lCount));
		if (lCount > 1)
		{
			_variant_t vSave(VARIANT_FALSE);
			_variant_t vFile(_T(""));  // Unicode 2006.05	
			_com_util::CheckError(pDoc->Close(vSave, vFile));
		}

		if (pDoc)
			pDoc->Release();
		if (pDocs)
			pDocs->Release();
		if (pAcad)
			pAcad->Release();

	}
	catch (const _com_error& e)
	{
		SIMPLE_LOG(_T("%s : %s, %s"), e.ErrorMessage(), strFilePath, strCommand);   // Unicode 2006.05	
		return false;
	}

	return true;
}

bool ExcuteBkgCommand(LPCTSTR lpszFileName, int nChkVal, int nFormat)
{
	CFileFind ff;
	if (!ff.FindFile(lpszFileName))
	{
		SIMPLE_LOG(_T("파일을 찾을수 없음 : %s"), lpszFileName);  // Unicode 2006.05	
		return false;
	}
	CString strId, strName;
	//int nVer = getDwgVersion(lpszFileName, strId, strName);
	int nVer = getFileVersion(lpszFileName, strId, strName);
	if (nVer<0||6<nVer)
	{
		SIMPLE_LOG(_T("배경 작업 불가 포맷 : %s, %s"), lpszFileName, strName);  // Unicode 2006.05	
		return false;
	}
	if (AcInfoRelease()<=CPX::r15 && nVer<2)
	{
		SIMPLE_LOG(_T("지원 불가 상위 포맷 : %s, %s"), lpszFileName, strName);  // Unicode 2006.05	
		return false;
	}

	//////////////////////////////////////////////////////////////////////////
	
	Acad::ErrorStatus es;
	es = acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);
	if(es!=Acad::eOk)	
	{		
		SIMPLE_LOG(_T("%s : %s"), acadErrorStatusText(es), lpszFileName);  // Unicode 2006.05	
		return false;
	}

//-- by iknow... 2005.11.3 --//  배경작업시 파일 엑세스 에러 발생....파라미터 지정...
	AcDbDatabase *pDb = new AcDbDatabase(false, true);
	es = pDb->readDwgFile(lpszFileName, (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare);	// 일단은 무조건 작업 실행... (AcDbDatabase::OpenMode)AcDbDatabase::kForReadAndAllShare 추가..
	if(es!=Acad::eOk)	
	{		
		delete pDb;
		acDocManager->unlockDocument(acDocManager->curDocument());
		SIMPLE_LOG(_T("%s : %s"), acadErrorStatusText(es), lpszFileName);  // Unicode 2006.05	
		return false;
	}

	if (nChkVal&ApplyFuncDlg::kDelFilter)
		if (deleteLayerFilter(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("deleteLayerFilter"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kDelGhost)
		if (deleteGhostEntity(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("deleteGhostEntity"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kDelEmptyGroup)
		if (deleteEmptyGroup(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("deleteEmptyGroup"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kPurge)
		if (purgeDatabase(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("purgeDatabase"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kUpdateLimits)
		if (updateLimits(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("updateLimits"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kZoomExtents)
		if (dbZoomExtents(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("dbZoomExtents"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kMakePreview)
		if (makeDrawingPreview(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("makeDrawingPreview"));  // Unicode 2006.05	
	if (nChkVal&ApplyFuncDlg::kInitUcs)
		if (InitEntityUcs(pDb)!=Acad::eOk)
			SIMPLE_LOG(_T("배경 작업 실패 : %s, %s"), lpszFileName, _T("InitEntityUcs"));  // Unicode 2006.05	

	CPath path(lpszFileName);
	CString strPath;
	if (nChkVal&ApplyFuncDlg::kConvertFormat)
	{
		CString strName;
		AcApDocument::SaveFormat kFormat = static_cast<AcApDocument::SaveFormat>(nFormat);
		switch(kFormat)
		{
//-- by iknow... 2006.10.23 --//
#if	defined(_ACR15)
		case AcApDocument::kR15_dwg:	strName = _T("AS_R2000_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::kR14_dwg:	strName = _T("AS_R14_DWG");		break;  // Unicode 2006.05	
		case AcApDocument::kR13_dwg:	strName = _T("AS_R13_DWG");		break;  // Unicode 2006.05	
		case AcApDocument::kR15_dxf:	strName = _T("AS_R2000_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::kR14_dxf:	strName = _T("AS_R14_DXF");		break;  // Unicode 2006.05	
		case AcApDocument::kR13_dxf:	strName = _T("AS_R13_DXF");		break;  // Unicode 2006.05	
		case AcApDocument::kR12_dxf:	strName = _T("AS_R12_DXF");		break;  // Unicode 2006.05	
#elif defined(_ACR16)
		case AcApDocument::k2004_dwg:	strName = _T("AS_R2004_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dwg:	strName = _T("AS_R2000_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dxf:	strName = _T("AS_R2004_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dxf:	strName = _T("AS_R2000_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::kR12_dxf:	strName = _T("AS_R12_DXF");		break;  // Unicode 2006.05	
#elif defined(_ACR17)
		case AcApDocument::k2007_dwg:	strName = _T("AS_R2007_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dwg:	strName = _T("AS_R2004_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dwg:	strName = _T("AS_R2000_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::kR14_dwg:	strName = _T("AS_R14_DWG");		break;  // Unicode 2006.05	
		case AcApDocument::k2007_dxf:	strName = _T("AS_R2007_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dxf:	strName = _T("AS_R2004_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dxf:	strName = _T("AS_R2000_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::kR12_dxf:	strName = _T("AS_R12_DXF");		break;  // Unicode 2006.05	
#elif defined(_ACR18)
		case AcApDocument::k2010_dwg:	strName = _T("AS_R2010_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2007_dwg:	strName = _T("AS_R2007_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dwg:	strName = _T("AS_R2004_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dwg:	strName = _T("AS_R2000_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::kR14_dwg:	strName = _T("AS_R14_DWG");		break;  // Unicode 2006.05	
		case AcApDocument::k2010_dxf:	strName = _T("AS_R2010_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2007_dxf:	strName = _T("AS_R2007_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dxf:	strName = _T("AS_R2004_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dxf:	strName = _T("AS_R2000_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::kR12_dxf:	strName = _T("AS_R12_DXF");		break;  // Unicode 2006.05	
#elif (defined(_ACR19) || defined(_ACR23))
		case AcApDocument::k2013_dwg:	strName = _T("AS_R2013_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2010_dwg:	strName = _T("AS_R2010_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2007_dwg:	strName = _T("AS_R2007_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dwg:	strName = _T("AS_R2004_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dwg:	strName = _T("AS_R2000_DWG");	break;  // Unicode 2006.05	
		case AcApDocument::kR14_dwg:	strName = _T("AS_R14_DWG");		break;  // Unicode 2006.05	
		case AcApDocument::k2013_dxf:	strName = _T("AS_R2013_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2010_dxf:	strName = _T("AS_R2010_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2007_dxf:	strName = _T("AS_R2007_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2004_dxf:	strName = _T("AS_R2004_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::k2000_dxf:	strName = _T("AS_R2000_DXF");	break;  // Unicode 2006.05	
		case AcApDocument::kR12_dxf:	strName = _T("AS_R12_DXF");		break;  // Unicode 2006.05	

#endif

		default:	break;
		};
		strPath = path.GetLocation() + strName;
		::CreateDirectory(strPath, NULL);

		if(convertFormat(pDb, lpszFileName, strPath, kFormat)!=Acad::eOk)	
			SIMPLE_LOG(_T("%s : %s, %s"), acadErrorStatusText(es), lpszFileName, strPath);  // Unicode 2006.05	
	}

	// 기본 다른이름으로 저장..
	CpCoVariable BkgOut(_T("Config\\nBkgOut"));  // Unicode 2006.05	
	int nBkgOut = (BkgOut.Type()==CpCoVariable::VTINT)?(int)BkgOut:1;
	CpCoVariable BkgName(_T("Config\\strBkgName"));  // Unicode 2006.05	
	CString strBkgName = (BkgName.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)BkgName:STRING_BKG_OUT_PATH;
	CpCoVariable BkgDir(_T("Config\\strBkgDir"));  // Unicode 2006.05	
	CString strBkgDir = (BkgDir.Type()==CpCoVariable::VTSTRING)?(LPCTSTR)BkgDir:acpxDataLocation()+_T("\\Temp");

	switch(nBkgOut) 
	{
	case 0:	strPath = path.GetLocation();	break;
	case 1:	
		{
			strPath = path.GetLocation() + strBkgName;
			::CreateDirectory(strPath, NULL);
			strPath += _T("\\");
			break;
		}
	case 2:	
		{
			strPath = strBkgDir + _T("\\");
			break;
		}
	default:	break;
	}

	es = convertFormat(pDb, lpszFileName, strPath, AcApDocument::kNative);
	if(es!=Acad::eOk)	
		SIMPLE_LOG(_T("%s : %s, %s"), acadErrorStatusText(es), lpszFileName, strPath);  // Unicode 2006.05	
	else
		SIMPLE_LOG(_T("배경 명령 실행 성공 : %s, %s"), lpszFileName, strPath);  // Unicode 2006.05	
	delete pDb;

	acDocManager->unlockDocument(acDocManager->curDocument());
	return true;
}

//////////////////////////////////////////////////////////////////////////

// 지정 도면 열기...
bool OpenDwgFile(LPCTSTR lpszFileName)
{
	CFileFind ff;
	if (!ff.FindFile(lpszFileName))
	{
		SIMPLE_LOG(_T("파일을 찾을수 없음 : %s"), lpszFileName);  // Unicode 2006.05	
		return false;
	}
	CString strId, strName;
	//int nVer = getDwgVersion(lpszFileName, strId, strName);
	int nVer = getFileVersion(lpszFileName, strId, strName);
	if (nVer<0||11<nVer)
	{
		SIMPLE_LOG(_T("작업 불가 포맷 : %s, %s"), lpszFileName, strName);  // Unicode 2006.05	
		return false;
	}
	if (AcInfoRelease()<=CPX::r15 && nVer<2)
	{
		SIMPLE_LOG(_T("지원 불가 상위 포맷 : %s, %s"), lpszFileName, strName);  // Unicode 2006.05	
		return false;
	}

	//////////////////////////////////////////////////////////////////////////
	try
	{
		IAcadApplication* pAcad = NULL;
		IAcadDocuments* pDocs = NULL;
		IAcadDocument* pDoc = NULL;

		pAcad = (IAcadApplication *)acedGetAcadWinApp()->GetIDispatch(TRUE); 	
		_com_util::CheckError(pAcad->get_Documents(&pDocs));

		_bstr_t bstrDwg(lpszFileName);  
		_variant_t varReadOnly(VARIANT_FALSE);

#ifdef _ACR15
		_com_util::CheckError(pDocs->Open(bstrDwg, varReadOnly, &pDoc));
#else
		_variant_t varPass(_T(""));  // Unicode 2006.05	
		_com_util::CheckError(pDocs->Open(bstrDwg, varReadOnly, varPass, &pDoc));	
#endif

		if (pDoc)
			pDoc->Release();
		if (pDocs)
			pDocs->Release();
		if (pAcad)
			pAcad->Release();

	}
	catch (const _com_error& e)
	{
		SIMPLE_LOG(_T("%s : %s"), e.ErrorMessage(), lpszFileName);  // Unicode 2006.05	
		return false;
	}
	return true;
}





