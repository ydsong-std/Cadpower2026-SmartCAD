#include "stdafx.h"
#include <string.h>
#include "adesk.h"
#include "aced.h"
#include "acdocman.h"
#include "docreactor.h"
#include "layerMgrDlg.h"

AsdkDocReactor*      gpDocReactor;  
extern CLayerMgrDlg* pDlg;

CString DocName;
/*void 
AsdkDocReactor::documentCreated(AcApDocument* pDoc)
{
    if (pDoc)
        acutPrintf("DOCUMENT: Created %s\n", pDoc->fileName());
}*/

// Notification of when a document is destroyed
// Always uses the documentCount() API to detect when the last document
// is destroyed. Apps. may use this API to detect when AutoCAD is 
// going to the zero document state or if an action needs to be performed
// before the last database is destroyed.
/*void 
AsdkDocReactor::documentToBeDestroyed(AcApDocument* pDoc)
{
    if (!acDocManager) 
		return;

    if (acDocManager->documentCount() == 1) {
        // Last document destroyed going to zero document state or quitting
        acutPrintf("LAST DOCUMENT: To be destroyed %s\n", pDoc->fileName());
		if (pDlg) {
			pDlg->DestroyWindow();
			delete pDlg;
			pDlg = NULL;
		}
    } 
}*/

void AsdkDocReactor::documentDestroyed(const TCHAR *filename)	
{
	if (DocName.CompareNoCase(filename) == 0) {
		if (pDlg) pDlg->ClearScreen();
		DocName.Empty();
	}
}

// Notification of when a document is to be activated
// Advance applications can use this API along with sendStringToExecute()
// to "Pass Commands" across documents. One example of this is
// the MATCHPROP command whihc allows properties to be "painted"
// across documents as well as within the same document.

void 
AsdkDocReactor::documentToBeActivated(AcApDocument* pActivatingDoc)
{
#ifdef _DEBUG
		ads_printf(_T("\nDocument Activated...(Called InitOpenedDwg %s)"), DocName);	
#endif
	
	if(pActivatingDoc==NULL) {
		// NEWTABMODE가 1인 경우 이 부분 빠지면 오류 발생, 2014-11-30 추가함, kslee
		return; 
	}
	if (DocName.IsEmpty() ||  
		//문서가 바뀌었다면...
		DocName.CompareNoCase(pActivatingDoc->fileName())) {	
		DocName =  pActivatingDoc->fileName();	
		if (pDlg) pDlg->InitOpenedDwg();	
	}
}

/*
// Notification of when a document is deactivated. Useful if an
// application needs notification when a document they may be performing
// an action in is about to be suspended
void 
AsdkDocReactor::documentToBeDeactivated(AcApDocument* pDeactivatingDoc)
{
    if (pDeactivatingDoc) 
        acutPrintf("DOCUMENT: To be DEActivated %s\n", pDeactivatingDoc->fileName());
}


// Notification of when cross document activation is turned on or off. 
// Useful if an
// application needs notification when another application has disabled
// document activation
void 
AsdkDocReactor::documentActivationModified(bool bActivation)
{
	if (bActivation)
		acutPrintf("DOCUMENT Activation is ON. \n");
	else
		acutPrintf("DOCUMENT Activation is OFF. \n");
}

void 
AsdkDocReactor::documentLockModeChanged(AcApDocument* pDoc,
                                        AcAp::DocLockMode myPrevMode,
                                        AcAp::DocLockMode myCurMode,
                                        AcAp::DocLockMode curMode,
                                        const char* pCommandName)
{
	if(!pDoc)
		return;

    acutPrintf("%s %sLOCK %s CHANGED TO %s FOR %s\n", pDoc->fileName(), 
        acDocManager->isApplicationContext() ? "APP " : "",
                                               modeStr(myPrevMode),
                                               modeStr(myCurMode),
                                               pCommandName);
}*/

/*void 
AsdkDocReactor::documentBecameCurrent(AcApDocument* pDoc)
{
	if(pDoc) {
#ifdef _DEBUG
		ads_printf("\nDocument Became Current...");
#endif
        acutPrintf("DOCUMENT: Became current %s\n", pDoc->fileName());
	}
}*/
