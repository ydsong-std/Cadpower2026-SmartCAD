// WorkPanelAgg.cpp: implementation of the WorkPanelAgg class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "WorkPanelAgg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

WorkPanelAgg::WorkPanelAgg()
{

}

WorkPanelAgg::~WorkPanelAgg()
{

}

bool WorkPanelAgg::Open(LPCTSTR lpctDPNE)
{
	//if(IsOpened(lpctDPNE)) return false;

	return true;
}

bool WorkPanelAgg::IsOpened(LPCTSTR lpctDPNE)
{
	CStringArray stDocNameArr;
	if(!ListDocs(stDocNameArr)) return false;
	for(int i=0 ;i<stDocNameArr.GetSize(); i++)
	{
		if(stDocNameArr[i].Compare(lpctDPNE) == 0)
			return true;
	}
	return false;
}

bool WorkPanelAgg::ListDocs(CStringArray &stDocNameArr)
{
    AcApDocument* pDoc;
    AcApDocumentIterator* pDocIter;

    pDocIter = acDocManager->newAcApDocumentIterator();

    for ( ; !pDocIter->done(); pDocIter->step()) {
        pDoc = pDocIter->document();
		CString msg;
		msg =  pDoc->fileName();   // x64...
        stDocNameArr.Add(msg); 
    }
    delete pDocIter;
	return true;
}

bool WorkPanelAgg::ActivateDoc()
{
 /*   AcApDocument* pDoc = selectDocument();

    if (pDoc == NULL) {
        acutPrintf("No document selected.\n");
        return;
    } 
   
    acDocManager->activateDocument(pDoc);*/
	return true;
}

bool WorkPanelAgg::OpenDoc(LPCTSTR lpctDPNE)
{
/*	acedCommand(RTSTR, "open",
			RTSTR, "c:\\test.dwg",
			RTNONE);*/
    //Acad::ErrorStatus st = acDocManager->openDocument();
//    static char pData[] = lpctDPNE;

	// begin-lado
    AcApDocumentIterator* pDocIter = acDocManager->newAcApDocumentIterator();
	if (pDocIter) {
		AcApDocument* pDoc;
		for ( ; !pDocIter->done(); pDocIter->step()) {
			pDoc = pDocIter->document();
			if (_tcsicmp(lpctDPNE, pDoc->fileName()) == 0) {   
				acDocManager->activateDocument(pDoc);
				delete pDocIter;
				return true;
			}
		}

		delete pDocIter;
	}
	// end-lado

    Acad::ErrorStatus st = acDocManager->appContextOpenDocument(lpctDPNE);
	return true;
}
