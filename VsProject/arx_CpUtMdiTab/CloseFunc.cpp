// made by lado - 2004/05/06

#include "StdAfx.h"
#include "StdArx.h"

#ifdef _ACR15
	#include <acad15.h>
	#include <acad15_i.c>
#else
	#include <acadi.h>
	#include <acadi_i.c>
#endif //_ACR15

#include <atlbase.h>
#include <COMDEF.H>
//#import "acad.tlb" no_namespace


// 'nSave' value
//	0 : Close all documents without saving
//	1 : Close all documents with saving
//	2 : Check whether to save before closing each document
//
// 현재는 '2'값일 경우 원하는 동작이 되지 않는다. execution context의 문제 때문이다.
// 그래서 일단 이 경우는 caller에서 acedPostCommand로 해결하기로 했다.
//

CString rg_getFilePath(CString spath, TCHAR split)
{
	CString sdir;
	sdir = spath.Left( spath.ReverseFind(split) );
	// "C:" 드라이브 이면
	if (sdir.GetLength()==2 && sdir.GetAt(1)==_T(':'))
		sdir += _T("\\");

	return sdir;
}


bool ComCloseAllDocs_Check(bool bExcCur)
{
	if (bExcCur) {
		AcApDocumentIterator *pIter = acDocManager->newAcApDocumentIterator();
		for (; !pIter->done(); pIter->step())
		{
			if (pIter->document()->database() && pIter->document() != acDocManager->curDocument())
			{
				acDocManager->closeDocument(pIter->document());
				acedGetAcadWinApp()->PumpMessage(); //dispatch the close request - 이걸 해야 제대로 닫힌다.
			}
		}
		delete pIter;
	}
	else 
		icedPostCommand(_T("closeall"));  
 
	return true;
}

bool ComCloseAllDocs_NotCheck(bool bExcCur)
{
	CWinApp* pWinApp = acedGetAcadWinApp();
	if(!pWinApp) return false;
	
	CComPtr<IDispatch> pDisp = pWinApp->GetIDispatch(TRUE);
	if(!pDisp) return false;
	
	CComPtr<IAcadApplication> pComApp;
	HRESULT hr = pDisp->QueryInterface(IID_IAcadApplication,(void**)&pComApp);  
	if(FAILED(hr)) return false;

	CComPtr<IAcadPreferences> pPrefs;
	hr = pComApp->get_Preferences(&pPrefs);
	if(FAILED(hr)) return false;
	
	CComPtr<IAcadPreferencesOpenSave> pPrefOpenSave;
	hr = pPrefs->get_OpenSave(&pPrefOpenSave);
	if(FAILED(hr)) return false;

	AcSaveAsType SaveAsType;
	hr = pPrefOpenSave->get_SaveAsType(&SaveAsType);
	if(FAILED(hr)) return false;
	
	CComPtr<IAcadDocuments> pDocs; 
	if(SUCCEEDED(pComApp->get_Documents(&pDocs)))    
	{
		long cnt = 0, index = 0;
		pDocs->get_Count(&cnt);		
		if(cnt <= 0) return false;

		for(int in=0; in<cnt; in++)
		{
			CComPtr<IAcadDocument> pDoc;
			hr = pDocs->Item(_variant_t(index), &pDoc);
			if (FAILED(hr)) continue;

			CComPtr<IAcadDatabase> pDB;
			hr = pDoc->get_Database(&pDB);
			if (FAILED(hr)) continue;

			VARIANT_BOOL vbActive;
			hr = pDoc->get_Active(&vbActive);
			if (bExcCur && vbActive == VARIANT_TRUE) { index = 1l; continue; }
			
			BSTR fFullName, fName;
			hr = pDoc->get_FullName(&fFullName);			
			if (FAILED(hr)) continue;
			hr = pDoc->get_Name(&fName);
			if (FAILED(hr)) continue;

			//hr = pDoc->SendCommand(_bstr_t(_T("\x1B\x1B")));   
			//acedGetAcadWinApp()->PumpMessage();

			CString strFullName;
			strFullName.Format(_T("%ls"), fFullName);
			if (strFullName.IsEmpty())
			{
				strFullName.Format(_T("%s\\%ls"), acpxDataLocation(), fName);	// 한번도 저장안됀 파일은 캐드파워 실행경로로 저장돼도록..   
	
				BSTR bstrTemp = strFullName.AllocSysString();
			
				VARIANT saveTypes, secParam;
				saveTypes.vt = VT_I4;   
				saveTypes.lVal = SaveAsType;   
				secParam.vt = VT_EMPTY;   

				hr = pDoc->SaveAs(bstrTemp, saveTypes, secParam);
			}
			else
			{
				hr = pDoc->Save();
			}

			VARIANT saveChanges, fileName;
			saveChanges.vt = VT_BOOL;   
			saveChanges.boolVal = VARIANT_FALSE;   
			fileName.vt = VT_BSTR;   
			fileName.scode = DISP_E_PARAMNOTFOUND;  
			hr = pDoc->Close(saveChanges, fileName);  

			acedGetAcadWinApp()->PumpMessage(); //dispatch the close request - 이걸 해야 제대로 닫힌다.
		}
	}

	//CWinApp* pWinApp = acedGetAcadWinApp();
	//if(!pWinApp) return false;
	//
	//CComPtr<IDispatch> pDisp = pWinApp->GetIDispatch(TRUE);
	//if(!pDisp) return false;
	//
	//CComPtr<IAcadApplication> pComApp;
	//HRESULT hr = pDisp->QueryInterface(IID_IAcadApplication,(void**)&pComApp);  
	//if(FAILED(hr)) return false;

	//CComPtr<IAcadPreferences> pPrefs;
	//hr = pComApp->get_Preferences(&pPrefs);
	//if(FAILED(hr)) return false;
	//
	//CComPtr<IAcadPreferencesOpenSave> pPrefOpenSave;
	//hr = pPrefs->get_OpenSave(&pPrefOpenSave);
	//if(FAILED(hr)) return false;

	//AcSaveAsType pSaveAsType;
	//hr = pPrefOpenSave->get_SaveAsType(&pSaveAsType);
	//if(FAILED(hr)) return false;

	///////////////////////////////////////////////////////////////////////////////
	//CComPtr<IAcadDocuments> pDocs; 
	//if(SUCCEEDED(pComApp->get_Documents(&pDocs)))    
	//{
	//	long cnt = 0, index = 0;
	//	pDocs->get_Count(&cnt);		
	//	if(cnt <= 0) return false;
	//	
	//	CComPtr<IAcadDocument> pAcitveDoc;
	//	hr = pComApp->get_ActiveDocument(&pAcitveDoc);
	//	if (FAILED(hr)) return false;

	//	for(int in=0; in<cnt; in++)
	//	{
	//		CComPtr<IAcadDocument> pDoc, pCurDoc;
	//		hr = pDocs->Item(_variant_t(index), &pDoc);
	//		if (FAILED(hr)) continue; 

	//		BSTR fName;
	//		hr = pDoc->get_Name(&fName);
	//		if (FAILED(hr)) continue;
	//		
	//		pComApp->put_ActiveDocument(pDoc);

	//		if (bExcCur && pAcitveDoc == pDoc) { index = 1l; continue; }

	//		BSTR fFullName;
	//		hr = pDoc->get_FullName(&fFullName);
	//		CString strFullName;
	//		strFullName.Format(_T("%ls"), fFullName);

	//		hr = pDoc->SendCommand(_bstr_t(_T("\x1B\x1B")));   

	//		if (strFullName.IsEmpty())
	//			strFullName.Format(_T("%s\\%ls"), acpxLocation(), fName);	// 한번도 저장안됀 파일은 캐드파워 실행경로로 저장돼도록..   

	//		hr = pDoc->SaveAs(strFullName.AllocSysString(), _variant_t(pSaveAsType), _variant_t(NULL));
	//		if (FAILED(hr)) return false;

	//		hr = pDoc->Close(_variant_t(VARIANT_TRUE), _variant_t(strFullName));
	//		if (FAILED(hr)) return false;

	//	}
	//}

	return true;
}

bool ComCloseAllDocs_NotSave(bool bExcCur)
{
	CWinApp* pWinApp = acedGetAcadWinApp();
	if(!pWinApp) return false;
	
	CComPtr<IDispatch> pDisp = pWinApp->GetIDispatch(TRUE);
	if(!pDisp) return false;
	
	CComPtr<IAcadApplication> pComApp;
	HRESULT hr = pDisp->QueryInterface(IID_IAcadApplication,(void**)&pComApp);  
	if(FAILED(hr)) return false;
	
	CComPtr<IAcadDocuments> pDocs; 
	if(SUCCEEDED(pComApp->get_Documents(&pDocs)))    
	{
		long cnt = 0, index = 0;
		pDocs->get_Count(&cnt);		
		if(cnt <= 0) return false;

		for(int in=0; in<cnt; in++)
		{
			CComPtr<IAcadDocument> pDoc;
			hr = pDocs->Item(_variant_t(index), &pDoc);
			if (FAILED(hr)) continue;
			
			CComPtr<IAcadDatabase> pDB;
			hr = pDoc->get_Database(&pDB);
			if (FAILED(hr)) continue;

			VARIANT saveChanges, fileName;
		    saveChanges.vt = VT_BOOL;   
			saveChanges.boolVal = VARIANT_FALSE;   
			fileName.vt = VT_BSTR;   
			fileName.scode = DISP_E_PARAMNOTFOUND;  
			
			VARIANT_BOOL vbActive;
			hr = pDoc->get_Active(&vbActive);
			if (bExcCur && vbActive == VARIANT_TRUE) { index = 1l; continue; }
	
			pDoc->Close(saveChanges, fileName);
		}
	}
	
	return true;
}

