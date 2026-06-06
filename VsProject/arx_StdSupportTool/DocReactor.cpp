#include "stdafx.h"
#include <string.h>
#include "adesk.h"
#include "aced.h"
#include "acdocman.h"
#include "docreactor.h"

#include "WorkLayerDlg.h"
#include "WorkSelectDlg.h"
#include "WorkPaletteMan.h"

AsdkDocReactor*      gpStdDocReactor;  

//CString DocName;

void AsdkDocReactor::documentDestroyed(const TCHAR *filename)	
{

}

void AsdkDocReactor::documentToBeActivated(AcApDocument* pActivatingDoc)
{
	//0=작업내역, 1=선택툴, 2=레이어관리
	WorkPaletteMan::PostMessagePalette(1, DWG_CHANGE_MESSAGE);
	WorkPaletteMan::PostMessagePalette(2, DWG_CHANGE_MESSAGE);
	//
	if(pActivatingDoc==NULL) {
		// NEWTABMODE가 1인 경우 이 부분 빠지면 오류 발생, 2014-11-30 추가함, kslee
		return; 
	}
	if(pActivatingDoc->database())
		WorkPaletteMan::RegResentFile(pActivatingDoc->fileName(), WorkPaletteMan::SM_HEAD);
}
    
void  AsdkDocReactor::documentCreateStarted(AcApDocument* pDocCreating)
{

}

void  AsdkDocReactor::documentCreated(AcApDocument* pDocCreating)
{

}

void  AsdkDocReactor::documentActivated(AcApDocument* pActivatedDoc)
{

	//0=작업내역, 1=선택툴, 2=레이어관리
	WorkPaletteMan::PostMessagePalette(1, DWG_CHANGE_MESSAGE);
	WorkPaletteMan::PostMessagePalette(2, DWG_CHANGE_MESSAGE);
	//
	if(pActivatedDoc==NULL) {
		// NEWTABMODE가 1인 경우 이 부분 빠지면 오류 발생, 2014-11-30 추가함, kslee
		return; 
	}

	if(pActivatedDoc->database())
		WorkPaletteMan::RegResentFile(pActivatedDoc->fileName(), WorkPaletteMan::SM_HEAD);
}
