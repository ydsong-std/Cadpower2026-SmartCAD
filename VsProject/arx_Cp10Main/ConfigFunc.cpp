// made by lado

#include "stdafx.h"
#include "stdarx.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpAcVariable.h"	//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpCoVariable.h"

static void initProfileSettings();
static void initProfileStartUp();
static void initProfileBlockLib();
//static void initProfileSystemVariable();		CpSysVar.ini 로 대체..

// 현재 profile에 대한 registry 정보가 없을 때에만 초기화 작업이 실행된다.
void initProfile()
{
	initProfileSettings();
	initProfileStartUp();
	initProfileBlockLib();
	//initProfileSystemVariable();	//-- by iknow... 2006.6.13 --//	CpSysVar.ini 로 대체..
}

void initProfileSettings()
{
//-- by iknow... 2005.7.6 --//
	//CpCoVariable varStartMode("Settings\\StartMode", false); // 0:NONE, 1:CLASSIC, 2:PM, 3:BOTH
	//if (varStartMode.Type() == CpCoVariable::VTNONE) 
	//	varStartMode = (int)1;
}

void initProfileStartUp()
{
	CpCoVariable varMenuLoad(_T("StartUp\\MenuLoad")); 
	if (varMenuLoad.Type() == CpCoVariable::VTNONE) 
		varMenuLoad = (int)1;

	CpCoVariable varAlways(_T("StartUp\\AlwaysMode"));        
	if (varAlways.Type() == CpCoVariable::VTNONE) 
		varAlways = (int)0;

	CpCoVariable varMDITab(_T("StartUp\\MDITab")); 
	if (varMDITab.Type() == CpCoVariable::VTNONE)
		varMDITab = (int)1;
	CpCoVariable varWorkPanel(_T("StartUp\\WorkPanel")); 
	if (varWorkPanel.Type() == CpCoVariable::VTNONE) 
		varWorkPanel = (int)1;
	CpCoVariable varPaperSize(_T("StartUp\\PaperSize")); 
	if (varPaperSize.Type() == CpCoVariable::VTNONE) 
		varPaperSize = _T("A1"); 
	CpCoVariable varScale(_T("StartUp\\Scale")); 
	if (varScale.Type() == CpCoVariable::VTNONE) 
		varScale = (double)50.0;
	CpCoVariable varUnits(_T("StartUp\\Units")); 
	if (varUnits.Type() == CpCoVariable::VTNONE) 
		varUnits = (int)2; // Decimal
	CpCoVariable varPrecision(_T("StartUp\\Precision")); 
	if (varPrecision.Type() == CpCoVariable::VTNONE) 
		varPrecision = (int)0;

//-- by iknow... 2005.8.25 --//  HCH CAD 전용...
#ifdef _HCHCAD
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile")); 
	if (varLayerFile.Type() == CpCoVariable::VTNONE) 
		varLayerFile = _T("HCH"); 
	CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile")); 
	if (varLineTypeFile.Type() == CpCoVariable::VTNONE) 
		varLineTypeFile = _T("HCH"); 
#else
	CpCoVariable varLayerFile(_T("StartUp\\LayerFile")); 
	if (varLayerFile.Type() == CpCoVariable::VTNONE) 
		varLayerFile = _T("DEFAULT"); 
	CpCoVariable varLineTypeFile(_T("StartUp\\LineTypeFile")); 
	if (varLineTypeFile.Type() == CpCoVariable::VTNONE) 
		varLineTypeFile = _T("CadPower"); 
#endif

//-- by iknow... 2007.4.23 --// 버전별로 이름 자동 부여...
	CString strVerPostFix = acpxGetArxPathString(AcInfoRelease());
	strVerPostFix.Remove(_T('\\'));
	//CString strTextStyleFile = CString(_T("CpDefault")) + strVerPostFix;
	//CString strDimStyleFile = CString(_T("CpDefault")) + strVerPostFix;
	CString strTextStyleFile = CString(_T("CpDefault"));
	CString strDimStyleFile = CString(_T("CpDefault"));
	CpCoVariable varTextStyleFile(_T("StartUp\\TextStyleFile")); 
	if (varTextStyleFile.Type() == CpCoVariable::VTNONE) 
		varTextStyleFile = strTextStyleFile; 
	CpCoVariable varDimStyleFile(_T("StartUp\\DimStyleFile")); 
	if (varDimStyleFile.Type() == CpCoVariable::VTNONE) 
		varDimStyleFile = strDimStyleFile; 

	CpCoVariable varMenuFile(_T("StartUp\\MenuFile"));
	if (varMenuFile.Type() == CpCoVariable::VTNONE)
		varMenuFile = g_szCpMenu1;


}

void initProfileBlockLib()
{
	CpCoVariable varLibPath(_T("Block&Library\\LibPath")); 
	if (varLibPath.Type() == CpCoVariable::VTNONE)
		varLibPath = acpxLocation()+_T("\\LibNew"); 

	CpCoVariable varFormOption(_T("Block&Library\\FormOption")); // 0:NONE, 1:ALL, 2:SELECT       
	if (varFormOption.Type() == CpCoVariable::VTNONE)
		varFormOption = 2;

//-- by iknow... 2003.09.03 --//
	CpCoVariable varShowAttDlg(_T("Block&Library\\ShowAttDlg")); 
	if (varShowAttDlg.Type() == CpCoVariable::VTNONE)
		varShowAttDlg = 1;

	//-- by iknow... 2005.8.25 --//  HCH CAD 전용...
#ifdef _HCHCAD
//-- by iknow... 2003.10.09 --// 최초 설치시 사용자 편의를 위해 기본 도면폼을 설정.
	CpCoVariable varFormName(_T("StartUp\\FormName")); 
	if (varFormName.Type() == CpCoVariable::VTNONE)
		varFormName = acpxLocation()+_T("\\LibNew\\C기호-9도면 및 조명기호\\도면폼\\A1-도면양식-현종.dwg");  
#else
	CpCoVariable varFormName(_T("StartUp\\FormName")); 
	if (varFormName.Type() == CpCoVariable::VTNONE)
		varFormName = acpxLocation()+_T("\\LibNew\\C기호-9도면 및 조명기호\\도면폼\\dr-fm-A2(1)-D-M.dwg"); 
#endif

//	CpCoVariable varLibMgrTitleMode("Block&Library\\LibMgrTitleMode");
//	if (varLibMgrTitleMode.Type() == CpCoVariable::VTNONE)
//		varLibMgrTitleMode = 1; // 0:FileName, 1:Detail
}


//-- by iknow... 2006.6.13 --//		CpSysVar.ini 로 대체..
//void initProfileSystemVariable()
//{
//	CpCoVariable varFilletRad(_T("SystemVariable\\FilletRad")); 
//	if (varFilletRad.Type() == CpCoVariable::VTNONE)
//		varFilletRad = 0.0;
//
//	CpCoVariable varMButtonPan(_T("SystemVariable\\MButtonPan")); 
//	if (varMButtonPan.Type() == CpCoVariable::VTNONE)
//		varMButtonPan = 1;
//
//	CpCoVariable varFillMode(_T("SystemVariable\\FillMode")); 
//	if (varFillMode.Type() == CpCoVariable::VTNONE)
//		varFillMode = 1;
//
//	CpCoVariable varTextFill(_T("SystemVariable\\TextFill")); 
//	if (varTextFill.Type() == CpCoVariable::VTNONE)
//		varTextFill = 1;
//}
