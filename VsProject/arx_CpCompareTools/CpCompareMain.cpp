// CpCompareMain.cpp: implementation of the CpCompareMain class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpObjList.h"
#include "CpDbCompare.h"
#include "CpDbFile.h"
#include "CpCompareMain.h"

#include "CompareDlg.h"
#include "CpDbAgg.h"

#include "CpMetaData.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpCompareMain::CpCompareMain()
{

}

CpCompareMain::~CpCompareMain()
{

}

int CpCompareMain::LoadDlg()
{
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.20 --//
	CCompareDlg dlg;
	if (dlg.DoModal() != IDOK) return 0;
	return 1;
}

int CpCompareMain::Compare()
{
	// Set 'Tolerance' value...

	// Open source file
	CpDbFile* pSourceFile = new CpDbFile(input.m_strSource);
	if (!pSourceFile->OpenFile()) {
		delete pSourceFile;
		return -1;
	}

	// create target file
	CpDbFile* pTargetFile = new CpDbFile(input.m_strTarget, pSourceFile);

	// Open target file
	if (!pTargetFile->OpenFile()) {
		delete pTargetFile;
		pSourceFile->CloseFile();
		delete pSourceFile;
		return -1;
	}

	// initialize log file
	if (!CpDbAgg::InitLog(input.m_strTarget)) {
		ads_alert(_T("Error initializing log file!!"));	
		pTargetFile->CloseFile();
		delete pTargetFile;
		pSourceFile->CloseFile();
		delete pSourceFile;
		return -1;
	}

	// Compare...
	int result = pTargetFile->Compare();

	// Write log file
	CString buf;
	if (result >= 0) {
		if (pTargetFile->LogProcess()<0) {
			buf.Format(_T("Failed to write log file!!\n%s"), input.m_strTarget);	
			acedAlert(buf);
		}
	} else {
		buf.Format(_T("Failed to compare %d!!\n%s"), result, input.m_strTarget);	
		acedAlert(buf);
	}

	// Reset Source file
	pSourceFile->GetModelEntList()->ResetFlag();
	pSourceFile->GetPaperEntList()->ResetFlag();

	// Close target file
	if (!pTargetFile->CloseFile()) {
		delete pTargetFile;
		pSourceFile->CloseFile();
		delete pSourceFile;
		return -1;
	}

	// destroy target file
	delete pTargetFile;

	// Close source file
	if (!pSourceFile->CloseFile()) {
		delete pSourceFile;
		return -1;
	}

	delete pSourceFile;

	// Restore 'Tolerance' value...

	return 1;
}

int CpCompareMain::Run()
{
	if (!LoadDlg()) return 0;

	return Compare();
}
