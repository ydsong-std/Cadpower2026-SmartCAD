#include "stdafx.h"
#include "aced.h"
#include "isActiveCmd.h"


#ifndef _ACR14


//CurDocument와 ActiveDocument의 차이점
//CurDocument는 실제 얻어오는 데이타의 주소에 해당.
//ActiveDocument는 실제 보이는 화면을 말한다.
//즉, ActiveDocument가 4이고 CurDocuement가 3이면..
//document에 의해 통제되지 않는 명령어군들이 사용될 때는 CurDocument의 정보들을
//가져오게 된다.
//ex) ads_printf는 항상 curdocument에 출력이 된다.

BOOL isActiveCmd(CString &DwgName)
{
	//현재 사용되는 명령어를 가져온다.
	CString Cmd;
	struct resbuf rb;
	ads_getvar(_T("CMDNAMES"), &rb);
	Cmd =  rb.resval.rstring;	// x64...
	if (Cmd.IsEmpty()) return FALSE;
	return isActiveCmd(Cmd, DwgName);
}

BOOL isActiveCmd(CString Cmd, CString &DwgName)
{
    AcApDocumentIterator* iter = acDocManager->newAcApDocumentIterator();
    AcApDocument* pDoc = NULL, *CurDoc=NULL;
	struct resbuf rb;
	BOOL isActive = FALSE;

	/////////////////////////////////////
	CurDoc = acDocManager->curDocument();
    while(!iter->done()) {   // Tiptoe through the tulips
        pDoc = iter->document();
		if (pDoc == CurDoc) { //현재 작업중인 document이면 무시..
			iter->step();
			continue;
		}
//ryu code : 도면이 많을경우 깜빡임이 생기고 시간이 많이 걸림
		//TCHAR* tempCmd = NULL;
		//acedGetCommandForDocument(pDoc, tempCmd);
		//if(Cmd.CompareNoCase(tempCmd) == 0)
		//{
		//	DwgName = pDoc->docTitle();
		//	isActive = TRUE;
		//	break;
		//}

		acDocManager->setCurDocument(pDoc);
		ads_getvar(_T("CMDNAMES"), &rb);
		if (!Cmd.CompareNoCase(rb.resval.rstring)) {
			DwgName = pDoc->docTitle();
			isActive = TRUE;
			break;
		}
		//acDocManager->setCurDocument(oldCurDoc);
		//ads_printf("\n%s--%s", fileName, rb.resval.rstring);
        iter->step();
    }
    if(iter)
        delete iter;
	acDocManager->setCurDocument(CurDoc);
	return isActive;
}

void activeCmdList()
{
    AcApDocumentIterator* iter = acDocManager->newAcApDocumentIterator();
    AcApDocument* pDoc = NULL, *CurDoc=NULL;
	struct resbuf rb;

	CurDoc = acDocManager->curDocument();
    while(!iter->done()) {   // Tiptoe through the tulips
        pDoc = iter->document();
		acDocManager->setCurDocument(pDoc);
		ads_getvar(_T("CMDNAMES"), &rb);
		acDocManager->setCurDocument(CurDoc);
		ads_printf(_T("\n%s -- %s"), pDoc->docTitle(), rb.resval.rstring);
        iter->step();
    }
    if(iter)
        delete iter;
	acDocManager->setCurDocument(CurDoc);
}

#endif//_ACR14