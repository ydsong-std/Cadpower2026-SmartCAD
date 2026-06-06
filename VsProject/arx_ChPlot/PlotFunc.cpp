// PlotFunc.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>
																


#include "comutil.h"
#pragma comment(lib, "comsupp.lib")




AcDbObjectId GetLayoutId(void)
{
	AcDbLayoutManager *pLayoutManager = acdbHostApplicationServices()->layoutManager(); 
	AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();

	AcDbBlockTableRecord *pBTR;
	AcDbObjectId layoutId;
	if (acdbOpenObject(pBTR, btrId, AcDb::kForRead)==Acad::eOk) {
		layoutId = pBTR->getLayoutId();
		pBTR->close();
	}

	return layoutId;
}

void SelectDevice(LPCTSTR device)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite);

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

	AcDbPlotSettings *pPlotSet = NULL;
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForWrite)==Acad::eOk) {
		//CString device;
		//m_comboDevice.GetLBText(m_comboDevice.GetCurSel(), device);
		pPSV->setPlotCfgName(pPlotSet, device);
		// Update the media for this device...
		pPSV->refreshLists(pPlotSet);
		pPlotSet->close();
	}

	acDocManager->unlockDocument(acDocManager->curDocument());
//	FillMedia();	// Media refresh...
}


bool GetDevice(void)
{
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kRead);

	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
	//m_comboDevice.ResetContent();

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();
	pPSV->plotDeviceList(tArray);
	for(int i=0;i<tArray.length();i++)
	{
		ads_printf(_T("\n%s"), tArray[i]);  // Unicode 2006.05	
		//char* pszTemp = strdup(tArray[i]);
		//if (pszTemp) {
		//	_strupr(pszTemp);
		//	if (strstr(pszTemp, "DWF") && strstr(pszTemp, ".PC3"))
		//		m_comboDevice.AddString(tArray[i]);
		//	ads_printf("\n%s", tArray[i]);
		//}
	}
	acDocManager->unlockDocument(acDocManager->curDocument());

	return true;
}

bool GetMedia(void)
{
	acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kRead);	

	AcArray<const TCHAR*> tArray;  // Unicode 2006.05	
//	m_comboMedia.ResetContent();

	AcDbPlotSettingsValidator* pPSV = NULL;
	pPSV = (AcDbPlotSettingsValidator*)acdbHostApplicationServices()->plotSettingsValidator();

	AcDbPlotSettings *pPlotSet = NULL;
	if (acdbOpenObject(pPlotSet, GetLayoutId(), AcDb::kForRead)==Acad::eOk) {
		pPSV->canonicalMediaNameList(pPlotSet,tArray);
		pPlotSet->close();
	}

	for(int i=0;i<tArray.length();i++)
	{
		//m_comboMedia.AddString(tArray[i]);
		ads_printf(_T("\n%s"), tArray[i]);  // Unicode 2006.05	
	}
	acDocManager->unlockDocument(acDocManager->curDocument());

	//if (m_comboMedia.SelectString(0, m_strMediaTemp)==-1)
	//	m_comboMedia.SetCurSel(0);
	pPlotSet->close();

	return true;
}

             

bool Convert2DWF(LPCTSTR lpszDwg)
{ 
	CString device = (_T("myjpg.pc3"));  // Unicode 2006.05	
	CString media = (_T("Super_XGA_(1280.00_x_1024.00_Pixels)"));  // Unicode 2006.05	
	CString ctb = (_T("aclt.ctb"));   // Unicode 2006.05	
	CString stb = (_T("aclt.stb"));  // Unicode 2006.05	


	//CString device = "cpjpg.pc3";
	//CString media = "normal";
	//CString ctb = "aclt.ctb";
	//CString stb = "aclt.stb";

	
//	CString device = ("myjpg.pc3");
////	CString media = ("Super XGA (1280.00 x 1024.00 pixels)");
//	CString media = ("Super_XGA_(1280.00_x_1024.00_Pixels)");
//	CString ctb = ("acad.ctb");
//	CString stb = ("acad.stb");

	//CString device = ("PublishToWeb JPG.pc3");
	//CString media = ("Super XGA (1280.00 x 1024.00 화소)");
	//CString ctb = ("acad.ctb");
	//CString stb = ("acad.stb");

	int units = 1;
	int type = 1;
	int rotation = 0;
	int scale = 0;

	HRESULT hr; 
	Acad::ErrorStatus es = Acad::eUnknownHandle;
	IAcadApplication* pAcad = NULL;
	IAcadDocuments* pDocs = NULL;
	IAcadDocument* pDoc = NULL;
	pAcad = (IAcadApplication *)acedGetAcadWinApp()->GetIDispatch(TRUE); 	
	pAcad->get_Documents(&pDocs);

	_bstr_t bstrDwg(lpszDwg);  
	_variant_t varReadOnly(VARIANT_TRUE);
	_variant_t varPass(_T(""));  // Unicode 2006.05	

#ifdef _ACR15
	hr = pDocs->Open(bstrDwg, varReadOnly, &pDoc);	
	//	pDoc = pDocs->Open(bstrDwg, varReadOnly);
#else
	hr = pDocs->Open(bstrDwg, varReadOnly, varPass, &pDoc);	
#endif

	bool bOk = false;
	if(acDocManager->lockDocument(acDocManager->curDocument(),AcAp::kWrite)!=Acad::eOk)
		return bOk;

	AcDbDatabase *curDocDB = acdbHostApplicationServices()->workingDatabase();

	AcApLayoutManager *pLayoutManager = (AcApLayoutManager*)acdbHostApplicationServices()->layoutManager();
	AcDbObjectId btrId = pLayoutManager->getActiveLayoutBTRId();
	AcDbBlockTableRecord *pBTR;
	es = acdbOpenObject(pBTR, btrId,AcDb::kForRead);
	AcDbObjectId layoutId=pBTR->getLayoutId();
	pBTR->close();

	AcDbPlotSettings *pPlotSet = NULL;
	es = acdbOpenObject(pPlotSet, layoutId, AcDb::kForWrite);
	AcDbPlotSettingsValidator *pPSV = acdbHostApplicationServices()->plotSettingsValidator();
	pPSV->refreshLists(pPlotSet);
	es = pPSV->setPlotCfgName(pPlotSet, device, media);		// 장치. 미디어...

	struct resbuf rb;
	acedGetVar(_T("PSTYLEMODE"), &rb);  // Unicode 2006.05	
	if(rb.resval.rint)
		es = pPSV->setCurrentStyleSheet(pPlotSet, ctb);		// CTB or STB set... by	PSTYLEMODE
	else
		es = pPSV->setCurrentStyleSheet(pPlotSet, stb);

	// set the window to plot as the extents of the drawing
	es = pPSV->setPlotWindowArea(pPlotSet, 
		curDocDB->extmin().x,
		curDocDB->extmin().y,
		curDocDB->extmax().x,
		curDocDB->extmax().y);

	// set the orgin
	es = pPSV->setPlotOrigin(pPlotSet, 
		curDocDB->extmin().x,
		curDocDB->extmin().y);

	es = pPSV->setPlotCentered(pPlotSet, true);

	// unit...	kInches	kMillimeters kPixels     
	es = pPSV->setPlotPaperUnits(pPlotSet, static_cast<AcDbPlotSettings::PlotPaperUnits>(units));	 

	// type...	kDisplay kExtents kLimits
	es = pPSV->setPlotType(pPlotSet, static_cast<AcDbPlotSettings::PlotType>(type));	 

	// rotation...	k0degrees k90degrees k180degrees k270degrees
	es = pPSV->setPlotRotation(pPlotSet, static_cast<AcDbPlotSettings::PlotRotation>(rotation));

	// scale...
	//	es = pPSV->setCustomPrintScale(pPlotSet, 0, 0);	// CustomScale...
	es = pPSV->setStdScaleType(pPlotSet, static_cast<AcDbPlotSettings::StdScaleType>(scale));

	// we have to close the layout here because the last parameter of 
	// findLayoutNamed is true, leave layout open
	pPlotSet->close();


	IAcadPlot* pPlot = NULL;
	hr = pDoc->get_Plot(&pPlot);

//	IAcadPlotPtr pPlot = pDoc->GetPlot();

    
	TCHAR szBuf[_MAX_PATH] = {0};
	_tcscpy(szBuf, lpszDwg);
	TCHAR* pPos = _tcsrchr(szBuf, _T('.'));  // Unicode 2006.05	
	_tcscpy(pPos, _T(".jpg"));  // Unicode 2006.05	

	
	_bstr_t bstrOut(szBuf);  
	_variant_t varDevice(device);
	VARIANT_BOOL vbRes = 0;

	hr = pPlot->PlotToFile(bstrOut, varDevice, &vbRes);

	//vbRes = pPlot->PlotToFile(bstrOut, _variant_t(device));
	//pPlot->PlotToFile(bstrOut, _variant_t(device));


	acDocManager->unlockDocument(acDocManager->curDocument());

	long lCount;
	pDocs->get_Count(&lCount);
	if (lCount > 1)
	{
		_variant_t vSave(VARIANT_FALSE);
		_variant_t vFile(_T(""));  // Unicode 2006.05	
		pDoc->Close(vSave, vFile);
	}	


	pPlot->Release();
	pDoc->Release();
	pAcad->Release();


	return (vbRes==1);
}




