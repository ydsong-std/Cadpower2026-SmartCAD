// CpProject.cpp: implementation of the CpProject class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"

#include "CpDbObject.h"
#include "CpObjPtrList.h"
#include "CpObjList.h"
#include "CpDbCompare.h"
#include "CpDbFile.h"
#include "CpProject.h"

#include "CpDbAgg.h"

#include "CpMetaData.h"
#include "CpProjectDlg.h"


#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpProject::CpProject()
{

}

CpProject::~CpProject()
{

}

int CpProject::Dialog()
{
	CAcModuleResourceOverride useThis;	//-- by iknow... 2007.4.20 --//
	CpProjectDlg dialog;
	if (dialog.DoModal()!=IDOK) return 0;
	return 1;
}

int CpProject::Compare()
{
	// Input source, target file name
	int result;

	// Open source file
	CpDbFile *pSourceFile = new CpDbFile(input.m_strSource);
	if (!pSourceFile->OpenFile()) {
		delete pSourceFile;
		return -1;
	}

	CpDbFile *pTargetFile;

	CpDbAgg::InitFinal(input.m_strFinalLog); // 최종 로그 파일 초기화...
	// Tolerance값 설정
	double oldpoint, oldvector;
	if (input.m_dTolerance>0) {
		oldpoint = AcGeContext::gTol.equalPoint();
		oldvector = AcGeContext::gTol.equalVector();
		AcGeContext::gTol.setEqualPoint(input.m_dTolerance);
		AcGeContext::gTol.setEqualVector(input.m_dTolerance);
	}
/*
	// Array Process.
	POSITION pos = input.m_strTargetList.GetHeadPosition();
	if (!pos) { delete pSourceFile;	return -1; }
	char strTarget[_MAX_PATH];
	while (pos)
	{
	//	pSourceFile->Select4Text(true);
	//	pSourceFile->Select4Text(false);

		// create target file 
		strcpy(strTarget, input.m_strTargetList.GetNext(pos));
		pTargetFile = new CpDbFile(strTarget, pSourceFile);

		// Open target file
		if (!pTargetFile->OpenFile()) {
			delete pTargetFile;
			continue;
		}

		// initialize log file
		if (!CpDbAgg::InitLog(strTarget)) {
			acedAlert("Error initializing log file!!");
			pTargetFile->CloseFile();
			delete pTargetFile;
			continue;
		}

		// Compare...
		result = pTargetFile->Compare(); 

		// Write log file
		CString buf;
		if (result >= 0) {
			if (pTargetFile->LogProcess()<0) {
				buf.Format("Failed to write log file!!\n%s", strTarget);
				acedAlert(buf);
			}
		}
		else {
			buf.Format("Failed to compare %d!!\n%s", result, strTarget);
			acedAlert(buf);
		}

		// Reset Source file
		pSourceFile->GetModelEntList()->ResetFlag();
		pSourceFile->GetPaperEntList()->ResetFlag();

		// Close target file
		if (!pTargetFile->CloseFile()) {
			delete pTargetFile;
			continue;
		}

		// destroy target file
		delete pTargetFile;
	}
*/
	// create target file 
	pTargetFile = new CpDbFile(input.m_strTarget, pSourceFile);

	// Open target file
	if (!pTargetFile->OpenFile()) {
		delete pTargetFile;
		return -1;
	}

	// initialize log file
	if (!CpDbAgg::InitLog(input.m_strTarget)) {
		acedAlert(_T("Error initializing log file!!"));	
		pTargetFile->CloseFile();
		delete pTargetFile;
		return -1;
	}

	// Compare...
	result = pTargetFile->Compare(); 

	// Write log file
	CString buf;
	if (result >= 0) {
		if (pTargetFile->LogProcess()<0) {
			buf.Format(_T("Failed to write log file!!\n%s"), input.m_strTarget);	
			acedAlert(buf);
		}
	}
	else {
		buf.Format(_T("Failed to compare %d!!\n%s"), result, input.m_strTarget);	
		acedAlert(buf);
	}

	// Reset Source file
	pSourceFile->GetModelEntList()->ResetFlag();
	pSourceFile->GetPaperEntList()->ResetFlag();

	// Close target file
	if (!pTargetFile->CloseFile()) {
		delete pTargetFile;
		return -1;
	}

	// destroy target file
	delete pTargetFile;

	if (input.m_dTolerance>0) {
		AcGeContext::gTol.setEqualPoint(oldpoint);
		AcGeContext::gTol.setEqualVector(oldvector);
	}
	// 근데... 이걸 굳이 이전 값으로 되돌려놀 필요가 있을까..?

	// Close source file
	if (!pSourceFile->CloseFile()) {
		delete pSourceFile;
		return -1;
	}

	delete pSourceFile;
	return result;
}

int CpProject::Run()
{
	if (Dialog() != 1) return 0;

	return Compare();
}
