#include "stdafx.h"
#include "AcDocReactor.h"

int gnSavedDocCount =0;

extern BOOL gbMsgWatcherStart;
extern BOOL gbCloseDocument;


BOOL CloseAllDocument();
BOOL CloseDocument(AcApDocument* pDoc);
BOOL GetDocumentPath(CString& strPath);
CString GetNewFileName(CString strFileName);


// Notification when a SAVE is complete Typical method to detect when
// a document has been renamed
void 
AsdkEditorReactor::saveComplete (AcDbDatabase*, const TCHAR* pActualName)
{
	AcApDocument* pDoc = acDocManager->curDocument();
	if (pDoc){
		gnSavedDocCount++;

		if(gnSavedDocCount == acDocManager->documentCount() && gbCloseDocument){	
			
			icedPostCommand(_T("QUIT"));
			gbCloseDocument = FALSE;
		}
		
	}
}

BOOL CloseAllDocument()
{	
	AcApDocumentIterator* iter = acDocManager->newAcApDocumentIterator();
	AcApDocument* pDoc = NULL;

	while(!iter->done()) {   
		pDoc = iter->document();

		if(pDoc){

			if(!CloseDocument(pDoc)){
				if(iter) delete iter;
				return FALSE;
			}		
		}

		iter->step();
	}
	if(iter) delete iter;
	return TRUE;
}

BOOL CloseDocument(AcApDocument* pDoc)
{
	CString strFileName;
	AcDbDatabase* pDb = NULL;

	strFileName = pDoc->fileName();
	pDb = pDoc->database();

	CFileFind fd;

	CString strPath;
	GetDocumentPath(strPath);

	if(fd.FindFile(strFileName)==FALSE)
	{
		CString strPath;
		GetDocumentPath(strPath);

		strFileName = strPath+strFileName;
	}

	if(pDb==NULL) return FALSE;

	CString strNewFile;
	
	strNewFile = GetNewFileName(strFileName);

	CString strCmd;	

//-- by iknow... 2005.9.27 --//		 LT 버전에서는 _T('/') 만 가능...
	strNewFile.Replace(_T('\\'), _T('/'));

	strCmd.Format(_T("%c%cFILEDIA 0\nSAVE %s\nFILEDIA 1\n"),27,27,strNewFile); // 27:ESC
	
	acDocManager->sendStringToExecute(pDoc, (LPCTSTR)strCmd,false,true,false);
	
	return TRUE;
}

BOOL GetDocumentPath(CString& strPath)
{
	TCHAR szPath[MAX_PATH];

	if(SUCCEEDED(SHGetSpecialFolderPath(NULL, szPath,CSIDL_PERSONAL,FALSE)))
	{
		strPath.Format(_T("%s\\"),szPath);
		return TRUE;
	}
	return FALSE;
}

CString GetNewFileName(CString strFileName)
{	
	int count=1;
	CString strNewFileName,strTemp;

	TCHAR drive[_MAX_DRIVE];
	TCHAR dir[_MAX_DIR];
	TCHAR fname[_MAX_FNAME];
	TCHAR ext[_MAX_EXT];

	_tsplitpath((LPCTSTR)strFileName, drive, dir, fname, ext );
	
	CTime t = CTime::GetCurrentTime();
	CString s = t.Format( _T("%y%m%d%H%M%S") );
	
	strNewFileName.Format(_T("%s%s%s_%s%s"),drive,dir,fname,s,ext);

/*

	for(;;){
		strNewFileName = strFileName;

		strTemp.Format(_T("_%04d"),count++);

		strNewFileName.Format("%s%s%s%s%s",drive,dir,fname,strTemp,ext);

		CFileFind finder;
		if(finder.FindFile(strNewFileName)==FALSE) break;		
	} 
*/
	return strNewFileName;
}








