//----------------------------------------------------------------
//
//  rxTextFile.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib textfile handling module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

//================================================================
// Class : rxOutputFileText
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxOutputFileText::openFile
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxOutputFileText::openFile(const TCHAR* filename, BOOL speakOnFail,
							 OverwriteType writeType, UINT openFlags)
{
	if (writeType == rxOutputFileText::kAsk) {
		CFileStatus status;
		if (CFile::GetStatus(filename, status)!= 0) {
			TCHAR str[256];
			_stprintf(str, _T("Overwrite file \"%s\""), status.m_szFullName);
			if (rxUtils::yesNoCancelAlert(str, IDCANCEL) != IDYES) {
				return(FALSE);
			}
		}
	}

	CFileException pError;
	if (!Open(filename, openFlags, &pError)) {
		if (speakOnFail) {
			TCHAR str[256], errMsg[256];
			pError.GetErrorMessage(errMsg, 255);
			_stprintf(str, _T("Cannot open for write.\n%s"), filename);
			rxUtils::alertBox(str);
		}
		return(FALSE);
	}
	else
		return(TRUE);
}

//================================================================
// Class : rxInputFileText
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxInputFileText::openFile
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxInputFileText::openFile(const TCHAR* filename, BOOL speakOnFail, UINT openFlags)
{
	CFileException pError;
	if (!Open(filename, openFlags, &pError)) {
		if (speakOnFail) {
			TCHAR str[256], errMsg[256];
			pError.GetErrorMessage(errMsg, 255);
			_stprintf(str, _T("Cannot open for read.\n%s"), filename);
			rxUtils::alertBox(str);
		}
		return(FALSE);
	}
	else
		return(TRUE);
}
