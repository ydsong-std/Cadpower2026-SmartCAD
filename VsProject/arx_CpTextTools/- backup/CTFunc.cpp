// CTFunc.cpp: implementation of the CTFunc class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CTDialog.h"
#include "CTFunc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CTFunc::CTFunc()
{

}

CTFunc::~CTFunc()
{

}

void CTFunc::go()
{
	if(!CheckFunction())	return;
	ads_printf(_T("\n>> 문자 부분 바꾸기(Text String Modify)... ")); // Unicode 2006.05

	CTDialog::StartDlg();

	//CAcModuleResourceOverride over;
	//CTDialog::StartDlg(acDocManager->curDocument());
}
