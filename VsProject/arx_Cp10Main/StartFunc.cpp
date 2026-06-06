// made by lado

#include "stdafx.h"
#include "stdarx.h"
#include "Resource.h"
//#include "CpCoVariable.h"
//#include "CpVersion.h"	//-- by iknow... 2004.12.13 --//	refactoring...
#include "acestext.h" // acadErrorStatusText();
//#include "textstyle.h"
//#include "CpAcVariable.h"	//-- by iknow... 2004.12.13 --//	refactoring...
#include "ImportFunc.h"
#include "MenuFunc.h"
#include "BlockFunc.h"
#include "PMFunc.h"
//#include "CVar.h"			//-- by iknow... 2004.12.13 --//	refactoring...
#include "CpCoMenuGroup.h"


#include <io.h> // _access();
#include <direct.h> // _chdir();

extern "C" int ads_queueexpr(TCHAR*);  

static bool IsOpenedDWG();
static void InitFromConfig(bool bFormProc);
static void SetSystemVariable();
static void MenuFileProcess(bool bMenuCheck);
static void FormInsertProcess(const TCHAR* pszFormName, const double dScale);  
//static bool LayerProcess();		commonarx 로 이동..

static bool TextStyleProcess();
static bool DimStyleProcess();
bool DDSTARTMain();
//int ProcDDSTARTDlg(char FileName[1024], int& bAutoSave, char WorkPath[2048], 
//					char Scale[1024], int& bForm, char FormName[2048], 
//					int& bChange, int& bMenuCheck, char PaperKinds[1024],
//					int& bWorkPanel, int& bMDITab, int& nUnits, int& nPrecision,
//					char* LineTypeF, char* LayerF, char* TextStyleF, char* DimStyleF);
static int ProcDDSTARTDlg(TCHAR* FileName, int& bAutoSave, TCHAR* WorkPath, TCHAR* Scale);  

bool StartUpProcess()
{
	::OutputDebugString(L"StartUpProcess");
	//ads_name ename;
	//if (ads_entlast(ename) != RTNORM) //---- New DWG
	if (!IsOpenedDWG()) //---- New DWG
	{
		DDSTARTMain();
		
		ads_printf(_T("\n")); //?? 

		//if(CPX::v2009<=AcInfoVersion())
			ads_command(RTSTR, _T("menubar"), RTSHORT, 1, RTNONE); 
	}

	return true;
}

// 현재 도면의 Model Space에 Entity가 하나 이상 있으면 Open된 도면으로 판단한다.
bool IsOpenedDWG()
{
	Acad::ErrorStatus es;
	AcDbBlockTable* pTable;
	es = acdbCurDwg()->getBlockTable(pTable, AcDb::kForRead);
	if (es != Acad::eOk) return false;

	AcDbBlockTableRecord* pRecord;
	es = pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForRead);
	pTable->close();
	if (es != Acad::eOk) return false;

	AcDbBlockTableRecordIterator* pIter;
	es = pRecord->newIterator(pIter);
	if (es != Acad::eOk) { pRecord->close(); return false; }

	int nCount = 0;
	AcDbObjectId idEnt;
	for (pIter->start(); !pIter->done(); pIter->step()) {
		if (pIter->getEntityId(idEnt) == Acad::eOk)
			nCount++;
	}

	delete pIter;
	pRecord->close();

	if (nCount == 0) return false;
	return true;
}

bool DDSTARTMain()
{
	CpAcVariable varCMDECHO(_T("CMDECHO"));  
	varCMDECHO = (int)0;

	TCHAR FileName[_MAX_PATH], WorkPath[_MAX_PATH], Scale[64];//, FilePath[_MAX_PATH];     
	int bAutoSave;
	FileName[0] = _T('\0'); WorkPath[0] = _T('\0'); Scale[0] = _T('\0');// FilePath[0] = '\0';      

	////////AutoCAD Information Handling//////////////////
	struct resbuf ls;
	ads_getvar(_T("DWGNAME"), &ls);  
	{
		CString fileName; 
		fileName = ls.resval.rstring;  	// x64...
		int index = fileName.ReverseFind(_T('.'));  
		_stprintf(FileName, _T("%s"), fileName.Left(index));  
	}
	ads_getvar(_T("DWGPREFIX"), &ls);  
//	sprintf(FilePath, "%s", ls.resval.rstring);
	if (!ads_wcmatch(FileName, _T("Drawing")))   
		_stprintf(WorkPath, _T("%s"), ls.resval.rstring);  

	ads_getvar(_T("LTSCALE"), &ls);  
	if (ls.resval.rreal > 1) { //도면내의 축적이 1 이상이면 그 축적으로..
		_stprintf(Scale, _T("%.0f"), ls.resval.rreal);  
	} else {
		CpCoVariable varScale(_T("StartUp\\Scale"));  
		if (varScale.Type())
			_stprintf(Scale, _T("%.0f"), (double)varScale); //Default 축척 50      
	}

	///////Main Function///////////////////////////////////
	int ret = ProcDDSTARTDlg(FileName, bAutoSave, WorkPath, Scale);

	if(ret == 5) // 메뉴와, MdiTab, 작업창에 대해서 항상 적용하기로 설정되어 있는 경우를 위해
	{
		acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
		
		CpCoVariable varMenuCheck(_T("StartUp\\MenuLoad"));
		CpCoVariable varWorkPanel(_T("StartUp\\WorkPanel"));
		CpCoVariable varMDITab(_T("StartUp\\MDITab")); 

		int bMenuCheck, bWorkPanel, bMDITab; 

		if (varMenuCheck.Type()) bMenuCheck = (int)varMenuCheck;
		if (varWorkPanel.Type()) bWorkPanel = (int)varWorkPanel;
		if (varMDITab.Type()) bMDITab = (int)varMDITab;
	
		///////Menu Process////////////////////////////////////
		MenuFileProcess(bMenuCheck ? true : false);
		/* ads_command(RTNONE); */ ; /* ads_command(RTNONE); */ ;

		///////MDI Tab/////////////////////////////////////////
		if (bMDITab) ads_command(RTSTR, _T("_mditab"), RTNONE); 

		///////Work Panel//////////////////////////////////////
		if (bWorkPanel) ads_command(RTSTR, _T("_workpanel"), RTNONE); 

		acDocManager->lockDocument(acDocManager->curDocument()); // for R15
		
		/* ads_command(RTNONE); */ ; /* ads_command(RTNONE); */ ;
		icedPostCommand(_T("\x1B\x1B"));

		return false;
	}
	else if (ret < 1)
	{
		/* ads_command(RTNONE); */ ; /* ads_command(RTNONE); */ ;
		icedPostCommand(_T("\x1B\x1B"));
		return false;
	}

	/////////////////////////////////////////////////////////
	//무조건 저장
	{
		struct resbuf ls;
		CString DWGNAME;
		if (WorkPath[0] && !_tchdir(WorkPath)) {
			DWGNAME = WorkPath;  	// x64...
		} else {
			ads_getvar(_T("DWGPREFIX"), &ls);  
			DWGNAME = ls.resval.rstring;  	// x64...
		}
		if (DWGNAME.Right(1) != _T("\\")) DWGNAME += _T("\\");  
		DWGNAME += FileName;
		DWGNAME += _T(".DWG");

		acDocManager->lockDocument(acDocManager->curDocument()); // for R15

		CFileFind ff;
		if (!bAutoSave && ff.FindFile(DWGNAME)) {
			CString msg;
			msg.Format(_T("[%s]\n파일이 이미 존재합니다.\n이전 파일을 덮어쓰시겠습니까?(Y/N)"), DWGNAME);  
			if (AfxMessageBox(msg, MB_YESNO | MB_ICONWARNING) == IDYES)
				acdbCurDwg()->saveAs(DWGNAME);
			else ads_printf(_T("\n<*WARNING*> 작업 화일 생성이 취소되었습니다. SaveAs를 이용하세요."));  
		} 
		else 
			acdbCurDwg()->saveAs(DWGNAME);

		acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
	}

	{
		double scale = _tstof(Scale);
		if (scale == 0.0) scale = 50.0;
		CpCoVariable varScale(_T("StartUp\\Scale"));  
		varScale = scale;
	}

	InitFromConfig(ret == 1 ? true : false);

	/* ads_command(RTNONE); */ ; /* ads_command(RTNONE); */ ;
	icedPostCommand(_T("\x1B\x1B"));

	if (ret == 3) {
		//ads_queueexpr("DWGFORM"); // for R14
		//ads_command(RTSTR, _T("DwgForm "), RTNONE); // for R15      
		icedPostCommand(_T("_DWGFORM")); // for R15
	}

	return true;
}

//int ProcDDSTARTDlg(char FileName[1024], int& bAutoSave, char WorkPath[2048], 
//					char Scale[1024], int& bForm, char FormName[2048], 
//					int& bChange, int& bMenuCheck, char PaperKinds[1024],
//					int& bWorkPanel, int& bMDITab, int& nUnits, int& nPrecision,
//					char* LineTypeF, char* LayerF, char* TextStyleF, char* DimStyleF)
int ProcDDSTARTDlg(TCHAR* FileName, int& bAutoSave, TCHAR* WorkPath, TCHAR* Scale)   
{
	TCHAR PaperKinds[64], FormName[_MAX_PATH] = {0};  // 2007.1 x64 Migration
	int bForm, bChange, bMenuCheck;
	int bWorkPanel, bMDITab, nUnits, nPrecision, bAlwaysMode;
	TCHAR LineTypeF[64], LayerF[64], TextStyleF[64], DimStyleF[64];  
	LineTypeF[0] = LayerF[0] = TextStyleF[0] = DimStyleF[0] = _T('\0');  

	///////Data Initialization/////////////////////////////
//	CString oldPath = CpCoVariable::GetRegPath();
//	CpCoVariable::SetRegPath(oldPath + "\\StartUp");

	CpCoVariable varAlwaysMode(_T("StartUp\\AlwaysMode")); 
	CpCoVariable varWorkPath(_T("StartUp\\WorkPath")); 
	CpCoVariable varAutoSave(_T("StartUp\\AutoSave")), varFormLoad(_T("StartUp\\FormLoad")); 
	CpCoVariable varFormName(_T("StartUp\\FormName")), varCWP(_T("StartUp\\ChangeWorkPath")); 
	CpCoVariable varMenuCheck(_T("StartUp\\MenuLoad")), varPaperSize(_T("StartUp\\PaperSize")); 
	CpCoVariable varWorkPanel(_T("StartUp\\WorkPanel")), varMDITab(_T("StartUp\\MDITab")); 
	CpCoVariable varUnits(_T("StartUp\\Units")), varPrec(_T("StartUp\\Precision")); 
	CpCoVariable varLAH(_T("StartUp\\LayerFile")), varLIN(_T("StartUp\\LineTypeFile")); 
	CpCoVariable varTSL(_T("StartUp\\TextStyleFile")), varDSL(_T("StartUp\\DimStyleFile")); 
	if (varAlwaysMode.Type()) bAlwaysMode = (int)varAlwaysMode; 
	if (varWorkPath.Type()) _tcscpy(WorkPath, varWorkPath); 
	if (varAutoSave.Type()) bAutoSave = (int)varAutoSave;
	if (varFormLoad.Type()) bForm = (int)varFormLoad;
	if (varFormName.Type()) _tcscpy(FormName, varFormName); 
	if (varCWP.Type()) bChange = (int)varCWP;
	if (varMenuCheck.Type()) bMenuCheck = (int)varMenuCheck;
	if (varPaperSize.Type()) _tcscpy(PaperKinds, varPaperSize); 
	if (varWorkPanel.Type()) bWorkPanel = (int)varWorkPanel;
	if (varMDITab.Type()) bMDITab = (int)varMDITab;
	if (varUnits.Type()) nUnits = (int)varUnits;
	if (varPrec.Type()) nPrecision = (int)varPrec;
	if (varLIN.Type()) _tcscpy(LineTypeF, varLIN); 
	if (varLAH.Type()) _tcscpy(LayerF, varLAH); 
	if (varTSL.Type()) _tcscpy(TextStyleF, varTSL); 
	if (varDSL.Type()) _tcscpy(DimStyleF, varDSL); 

	CString buf;
	bool bFixedPath = GetPredefPath(buf); // 외부 ini 파일에서 정보를 가져옴.
	if (bFixedPath) {
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR]; 
		TCHAR fname[_MAX_FNAME], ext[_MAX_EXT]; 
		_tsplitpath(buf, drive, dir, fname, ext); 
		dir[_tcslen(dir)-1] = _T('\0'); // '\\'를 제거하기 위함.     

		_stprintf(WorkPath, _T("%s%s"), drive, dir); 
		_tcscpy(FileName, fname); 
	}

	///////Main Function Call!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	int ret = CallDDSTARTDlg(
		bFixedPath, bAlwaysMode, FileName, bAutoSave, WorkPath, Scale, bForm, FormName,
		bChange, bMenuCheck, PaperKinds, bWorkPanel, bMDITab, nUnits, nPrecision, 
		LineTypeF, LayerF, TextStyleF, DimStyleF
	);
	if (ret < 1) {
		if(bAlwaysMode)
		{
			varWorkPanel = bWorkPanel;
			varMDITab = bMDITab;
			varMenuCheck = bMenuCheck;
			
			return 5;
		}
	//	CpCoVariable::SetRegPath(oldPath);
		return ret;
	}

	///////Set CP Variable/////////////////////////////////

	varWorkPath = WorkPath;
	varAutoSave = bAutoSave;
	varFormLoad = bForm;
	if (FormName[0]) varFormName = FormName;
	varCWP = bChange;
	varMenuCheck = bMenuCheck;
	if (PaperKinds[0]) varPaperSize = PaperKinds;
	varWorkPanel = bWorkPanel;
	varMDITab = bMDITab;
	varUnits = nUnits;
	varPrec = nPrecision;
	if (LineTypeF[0]) varLIN = LineTypeF;
	if (LayerF[0]) varLAH = LayerF;
	if (TextStyleF[0]) varTSL = TextStyleF;
	if (DimStyleF[0]) varDSL = DimStyleF;

//	CpCoVariable::SetRegPath(oldPath);
	return ret;
}

//-- by iknow... 2004.07.21 --// 4 CP2005 메뉴 체계 변경.
void MenuFileProcess(bool bMenuCheck)
{
	if (bMenuCheck)
	{
		if (!IsLoadProuctMenu())
			ReloadProductMenuSet();
		else
		{
			int nMenuNum = GetCurrentMenu();
			//if (2==nMenuNum)
			//	CpLoadMenu3();
			//else if (1==nMenuNum)
			//	CpLoadMenu2();
			//else
			//	CpLoadMenu1();		// 없거나 다른 모든 경우.. 캐드파워 1째 메뉴..
			if (1 == nMenuNum)
				CpLoadMenu3();
			else
				CpLoadMenu1();		// 없거나 다른 모든 경우.. 캐드파워 1째 메뉴..
		}
	}
	else	// 이미 올라가 있을경우 상태만 표시..
	{
		SetMenuChgState(GetCurrentMenu());
	}
}

void FormInsertProcess(const TCHAR* pszFormName, const double dScale) 
{
	acDocManager->lockDocument(acDocManager->curDocument()); // for R15

//-- by iknow... 2003.10.22 --//
//	ImportDwgAsBlock 로  도면 폼 삽입시 굴림체 등의 폰트가 FONTALT의
//	폰트로 대체되는 현상 발생.	FONTALT가 "." 일 경우. 정상적으로 나옴.
	TCHAR buf[64]; 
	VarGetString(_T("FONTALT"), buf); 
	VarSetString(_T("FONTALT"), _T(".")); 
//
	AcDbObjectId idBlkDef;
	if (!ImportDwgAsBlock(pszFormName, NULL, idBlkDef)) {
		acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
		ads_alert(_T("도면폼을 삽입할 수 없습니다.")); 
		VarSetString(_T("FONTALT"), buf);	//-- by iknow... 2003.10.22 --//          
		return;
	}
	VarSetString(_T("FONTALT"), buf);		//-- by iknow... 2003.10.22 --//           

//	CMapStringToString map;
//	GetPredefData(map);
//	SetAttDef(idBlkDef.asOldId(), map);
//	ClearPredefInfo();

//-- by iknow... 2004.01.29 --//
//	AutoCAD LT 2000, AutoCAD LT2000. 에서 CpPmSupport 로딩시, 사용시 라이브러리 문제로 충돌발생.
//	처리전까지 기능을 사용하지 않도록 함.
//	SetFormBTRwDWGProps(idBlkDef.asOldId());

	AcDbObjectId idBlkRef;
//-- by iknow... 2003.12.30 --//
//	Z축척이 다를경우. 도면폼 분해시 블록내 내포된 폴리라인 까지 모두 분해되는 문제.
//	Z축척이 다를경우. 삽입된 도면폼이 블록 편집으로 수정이 안돼던 문제점.
	CreateBlockRef(idBlkDef, idBlkRef, AcGePoint3d(0, 0, 0), AcGeScale3d(dScale, dScale, dScale));
//	CreateBlockRef(idBlkDef, idBlkRef, AcGePoint3d(0, 0, 0), AcGeScale3d(dScale, dScale, 1));

//-- by iknow... 2003.09.03 --// 속성 편집 대화상자 안볼수 있도록 수정
	CpCoVariable varShowAttDlg(_T("Block&Library\\ShowAttDlg")); 
	bool show = (int)varShowAttDlg;
	if (show)
		CallAttrDlg((LONG_PTR)idBlkRef.asOldId());

	bool bRegister = false;
//	CpCoVariable varFormOption("Block&Library\\FormOption");
//	if ((int)varFormOption == 1) bRegister = true;
//	else if ((int)varFormOption == 2 &&
//		AfxMessageBox("이 도면폼을 현재 도면의 기본 폼으로 등록하시겠습니까?", MB_YESNO|MB_ICONQUESTION) == IDYES)
		bRegister = true;

//-- by iknow... 2004.01.29 --//
//	AutoCAD LT 2000, AutoCAD LT2000. 에서 CpPmSupport 로딩시, 사용시 라이브러리 문제로 충돌발생.
//	처리전까지 기능을 사용하지 않도록 함.
//	if (bRegister) {
//		if (RegisterForm(idBlkRef.asOldId())<0)
//			ads_alert("\n도면폼을 등록할 수 없습니다! ");
//	//	if (!g_pSIReactor) g_pSIReactor = new CpSummaryInfoReactor();
//	}

	acDocManager->unlockDocument(acDocManager->curDocument()); // for R15
}

void InitFromConfig(bool bFormProc)
{
	CpAcVariable varCMDECHO(_T("CMDECHO")); 
	varCMDECHO = (int)0;

//	CpAcVariable varCLAYER("CLAYER");
//	varCLAYER = "0"; // form insert를 ads_command로 구현할 경우엔 필요하겠지...

	acDocManager->lockDocument(acDocManager->curDocument()); // for R15

	DimStyleProcess();	//-- by iknow... 2003.08.11 --//

	/////// LineType Process.../////////////////////////////

	/////// Layer Process...////////////////////////////////
	LayerProcess();		//-- by iknow... 2006.6.12 --// commonarx 의 함수 사용..

	/////// Text Style Process...///////////////////////////
	TextStyleProcess();

//-- by iknow... 2003.08.11 --//
//  치수 유형 복사과정의. 치수블록 복사과정내부. wblockCloneObjects 함수 사용으로 블록 정의레이어까지 복사되어
//	레이어 설정이 바뀌는 문제로 인해. LayerProcess 이전으로 옮기고.	
//	LayerProcess 수정(레이어 존재시. 속성 복사.)
//	DimStyleProcess();

	/////// Set System Variable...//////////////////////////
	SetSystemVariable();

	acDocManager->unlockDocument(acDocManager->curDocument()); // for R15

	CpCoVariable varScale(_T("StartUp\\Scale")); 
	CpCoVariable varMenuCheck(_T("StartUp\\MenuLoad")), varPaperSize(_T("StartUp\\PaperSize")); 
	CpCoVariable varWorkPanel(_T("StartUp\\WorkPanel")), varMDITab(_T("StartUp\\MDITab")); 
	CpCoVariable varUnits(_T("StartUp\\Units")), varPrec(_T("StartUp\\Precision")); 
	CpCoVariable varFormLoad(_T("StartUp\\FormLoad")), varFormName(_T("StartUp\\FormName")); 

	double scale; TCHAR PaperKinds[16]; int bMenuCheck; 
	int bWorkPanel, bMDITab, nUnits, nPrecision;
	int bFormLoad; TCHAR FormName[_MAX_PATH] = {0}; // 2007.1 x64 Migration

	if (varScale.Type()) scale = (double)varScale;
	if (varMenuCheck.Type()) bMenuCheck = (int)varMenuCheck;
	if (varPaperSize.Type()) _tcscpy(PaperKinds, varPaperSize); 
	if (varWorkPanel.Type()) bWorkPanel = (int)varWorkPanel;
	if (varMDITab.Type()) bMDITab = (int)varMDITab;
	if (varUnits.Type()) nUnits = (int)varUnits;
	if (varPrec.Type()) nPrecision = (int)varPrec;
	if (varFormLoad.Type()) bFormLoad = (int)varFormLoad;
	if (varFormName.Type()) _tcscpy(FormName, varFormName); 

	///////Menu Process////////////////////////////////////
	MenuFileProcess(bMenuCheck ? true : false);

	/* ads_command(RTNONE); */ ; /* ads_command(RTNONE); */ ;
	//icedPostCommand("\x1B\x1B"); // for LT 2004

	///////MDI Tab/////////////////////////////////////////
	if (bMDITab) ads_command(RTSTR, _T("_mditab"), RTNONE); 
	//if (bMDITab) icedPostCommand("mditab "); // for LT 2004

	///////Work Panel//////////////////////////////////////
	if (bWorkPanel) ads_command(RTSTR, _T("_workpanel"), RTNONE); 
	//if (bWorkPanel) icedPostCommand("workpanel "); // for LT 2004

	///////Set Units, Precision////////////////////////////
	CpAcVariable varLUNITS(_T("LUNITS")), varLUPREC(_T("LUPREC")), varDIMDEC(_T("DIMDEC")); 
	varLUNITS = nUnits; varLUPREC = nPrecision; varDIMDEC = nPrecision;

	///////Set scale///////////////////////////////////////
	if (scale == 0.0) scale = 50.0;
	CpAcVariable varLTSCALE(_T("LTSCALE")), varDIMSCALE(_T("DIMSCALE")); 
	varLTSCALE = scale; varDIMSCALE = scale;

	///////Set Paper Size//////////////////////////////////
	int x = 0, y = 0;
	TCHAR LIMITS[50]=_T("\0"); 
	switch (PaperKinds[1]) {
	case _T('0') : //A0      
		x = 1189 * (int)scale;
		y = 841 * (int)scale;
		break;
	case _T('1') : //A1      
		x = 841 * (int)scale;
		y = 594 * (int)scale;
		break;
	case _T('2') : //A2      
		x = 594 * (int)scale;
		y = 420 * (int)scale;
		break;
	case _T('3') : //A3      
		x = 420 * (int)scale;
		y = 297 * (int)scale;
		break;
	case _T('4') : //A4      
		x = 297 * (int)scale;
		y = 210 * (int)scale;
		break;
	}
	//sprintf(LIMITS, "%d,%d", x, y);
	//ads_command(RTSTR, "limits", RTSTR, "0,0", RTSTR, LIMITS, RTNONE);
	struct resbuf rb;
	rb.restype = RTPOINT;
	rb.resval.rpoint[0] = x; rb.resval.rpoint[1] = y; rb.resval.rpoint[2] = 0.0;
	ads_setvar(_T("LIMMAX"), &rb);  

	/////// Last.../////////////////////////////////////////
	ads_command(RTSTR, _T("zoom"), RTSTR, _T("a"), RTNONE); // for R15    
	//icedPostCommand("zoom a ");  // for LT 2004

	///////도면 삽입////////////////////////////////////////
	if (bFormProc && bFormLoad && _tcslen(FormName)>1) {  
		if (_taccess(FormName, 0) != -1) 
		{  
			//// R14에서는 안되지만 객체 수가 많아도 수월하게 작동함]

			int iAttREQ;
			get_var_int(_T("ATTREQ"), iAttREQ);

			set_var_int(_T("ATTREQ"), 0);

			ads_point pt = { 0, 0, 0 };
			ads_command(RTSTR, _T("_insert"), RTSTR, FormName, RTPOINT, pt,
				RTREAL, scale, RTREAL, scale, RTREAL, 0.0, RTNONE); 

			set_var_int(_T("ATTREQ"), iAttREQ);

			AcDbObjectId idLastObject;
			ads_name ssname, ename;
			acedSSGet(_T("_L"), NULL, NULL, NULL, ssname);

			Adesk::Int32 nLen;
			acedSSLength(ssname, &nLen);
			if (nLen==1)	
			{
				acedSSName(ssname, 0, ename);
				acdbGetObjectId(idLastObject, ename);
			}
			else{
				acutPrintf(_T("\n도면 선택 실패."));
				return;
			}

			CAcModuleResourceOverride resOverride;

			CpCoVariable varShowAttDlg(_T("Block&Library\\ShowAttDlg")); 
			bool show = (int)varShowAttDlg;
			if (show)
				CallAttrDlg((LONG_PTR)idLastObject.asOldId());

			//객체수가 많거나 spline or hatch가 많으면 scale 조정할때 Delay가 심함
			//FormInsertProcess(FormName, scale);

			ads_command(RTSTR, _T("zoom"), RTSTR, _T("e"), RTNONE); // for R15          
		}
		else {
			ads_printf(_T("\n<*ERROR*> 설정된 폼 도면을 찾을 수 없습니다."));  
			return;
		}
	}
}

static BOOL DealData(LPCTSTR lpszSource)
{
	if (!lpszSource) return FALSE;

	CString name;
	struct resbuf* pRb = NULL;

	LPTSTR lpszTemp = _tcsdup(lpszSource);
	LPTSTR pos = _tcstok(lpszTemp, _T("="));
	if (!pos) { free(lpszTemp); return FALSE; }

	name = pos;
	pos = _tcstok(NULL, _T("="));
	if (!pos) { free(lpszTemp); return FALSE; }

	if (pos[0] == _T('\"')) {
		pRb = ads_newrb(RTSTR);
		pos[_tcslen(pos)-1] = _T('\0');
		pRb->resval.rstring = _tcsdup(pos+1);
	}
	else if (pos[0] == _T('#')) {
		pRb = ads_newrb(RTREAL);
		pRb->resval.rreal = _tcstod(pos+1, NULL);
	}
	else {
		pRb = ads_newrb(RTSHORT);
		pRb->resval.rint = _ttoi(pos);
	}

	if (pRb) {
		if (name.CompareNoCase(_T("DIMSTYLE"))!=0)  
			ads_setvar(name, pRb);

		ads_relrb(pRb);
	}

	free(lpszTemp);

	return TRUE;
}

void SetSystemVariable()
{
/*
	CpCoVariable varFilletRad("SystemVariable\\FilletRad");
	if (varFilletRad.Type()) VarSetReal("FILLETRAD", varFilletRad);

	CpCoVariable varMButtonPan("SystemVariable\\MButtonPan");
	if (varMButtonPan.Type()) VarSetShort("MBUTTONPAN", (int)varMButtonPan);

	CpCoVariable varFillMode("SystemVariable\\FillMode");
	if (varFillMode.Type()) VarSetShort("FILLMODE", (int)varFillMode);

	CpCoVariable varTextFill("SystemVariable\\TextFill");
	if (varTextFill.Type()) VarSetShort("TEXTFILL", (int)varTextFill);
*/
	CString strINIFile = acpxDataLocation(8) + _T("\\CpSysVar.info");  

	{// deal 'DIMSTYLE' first !!
		TCHAR buf[64];  
		::GetPrivateProfileString(_T("CP System Variable"), _T("DIMSTYLE"), _T("(none)"), buf, 64, strINIFile);  
		if (_tcsicmp(buf, _T("(none)"))!=0) {  
			TCHAR value[64];   
			//::lstrcpyn(value, buf+1, strlen(buf)-1);
			::lstrcpy(value, buf); // '"' 따로 parcing 해줄 필요 없다.

			AcDbDimStyleTable* pTable;
			if (acdbCurDwg()->getDimStyleTable(pTable, AcDb::kForRead) == Acad::eOk) {
				AcDbObjectId idStyle;
				Acad::ErrorStatus es = pTable->getAt(value, idStyle);
				pTable->close();

				if (es == Acad::eOk) {
					acdbCurDwg()->setDimstyleData(idStyle);
					acdbCurDwg()->setDimstyle(idStyle);
				}
			}
		}
	}

//-- by iknow... 2006.6.13 --// 
	DWORD nSize = SHRT_MAX;	// SHRT_MAX	32767... win98 최대치..
	LPTSTR pBuf = new TCHAR[nSize];
	DWORD ret = ::GetPrivateProfileSection(_T("CP System Variable"), pBuf, nSize, strINIFile);
	//DWORD nSize = 0, ret = 0;
	//LPTSTR pBuf = NULL;// = new TCHAR[10];
	//while (1) 
	//{
	//	nSize += 16;
	//	pBuf = new TCHAR[nSize];
	//	ret = ::GetPrivateProfileSection(_T("CP System Variable"), pBuf, nSize, strINIFile);
	//	if (ret == 0) 
	//		break;
	//	if (nSize == ret + 2) 
	//		delete [] pBuf;
	//	else 
	//		break;
	//}
//
	if (ret == 0) 
	{ 
		if (pBuf) 
			delete [] pBuf; 
		return; 
	}
	int i=0;
	LPTSTR pTemp = pBuf;
	while (pTemp[0]) 
	{
		DealData(pTemp);
		pTemp += _tcslen(pTemp) + 1; //-- by iknow... 2006.6.13 --// 글자수 기준이라... sizeof(char)
	}

	if (pBuf) delete [] pBuf;
}


bool TextStyleProcess()
{
	// make CP Predefined Style...
//	CreateTextStyle("HGTXT", "romans.shx", "whgtxt.shx");

	// make User-defined Style(from DWT)...
	CpCoVariable varTSL(_T("StartUp\\TextStyleFile"));  
	if (_tcsicmp(varTSL, _T("(none)"))==0) return false;      

	CString strFile;
	strFile.Format(_T("%s\\%s.dwt"), acpxDataLocation(4), (const TCHAR*)varTSL);    

	try {
		Acad::ErrorStatus es;
	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

		es = extDatabase.readDwgFile(strFile);
		if (es != Acad::eOk) throw es;

		AcDbTextStyleTable* pTable;
		es = extDatabase.getTextStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbTextStyleTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }

		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbTextStyleTableRecord* pRecord;
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			AcDbTextStyleTable* pTargetTbl;
			es = acdbCurDwg()->getTextStyleTable(pTargetTbl, AcDb::kForRead);
			if (es != Acad::eOk) { pRecord->close(); continue; }

			AcDbTextStyleTableRecord* pTargetRcd;
            // Unicode: Leaving as char type
			TCHAR* name;  
			pRecord->getName(name);
			if (pTargetTbl->has(name)) {
				es = pTargetTbl->getAt(name, pTargetRcd, AcDb::kForWrite);
				pTargetTbl->close();
				if (es != Acad::eOk) {
					pRecord->close();
					free(name);
					continue;
				}
			}
			else {
				pTargetRcd = new AcDbTextStyleTableRecord;
				pTargetRcd->setName(name);

				pTargetTbl->upgradeOpen();
				AcDbObjectId idTemp;
				es = pTargetTbl->add(idTemp, pTargetRcd);
				pTargetTbl->close();
				if (es != Acad::eOk) {
					delete pTargetRcd;
					pRecord->close();
					free(name);
					continue;
				}
			}
			free(name);

			es = copySymbolTableRecord(pTargetRcd, pRecord);

			pRecord->close();
			pTargetRcd->close();

			if (es != Acad::eOk) {
				delete pIter;
				pTable->close();
				throw es;
			}
		}

		delete pIter;
		pTable->close();
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생!! 'TextStyleProcess' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}

	return true;
}

bool DimStyleProcess()
{
	// make CP Predefined Style...
//	InitDimStyle();

	// make User-defined Style(from DWT)...
	CpCoVariable varDSL(_T("StartUp\\DimStyleFile"));  
	if (_tcsicmp(varDSL, _T("(none)"))==0) return false;  

	CString strFile;
	strFile.Format(_T("%s\\%s.dwt"), acpxDataLocation(4), (const TCHAR*)varDSL);  

	try {
		Acad::ErrorStatus es;
	//	AcDbDatabase extDatabase(Adesk::kFalse); // for R14
		AcDbDatabase extDatabase(false, true); // for R15

		es = extDatabase.readDwgFile(strFile);
		if (es != Acad::eOk) throw es;

		AcDbDimStyleTable* pTable;
		es = extDatabase.getDimStyleTable(pTable, AcDb::kForRead);
		if (es != Acad::eOk) throw es;

		AcDbDimStyleTableIterator* pIter;
		es = pTable->newIterator(pIter);
		if (es != Acad::eOk) { pTable->close(); throw es; }
		
		for (pIter->start(); !pIter->done(); pIter->step()) {
			AcDbDimStyleTableRecord* pRecord;
			es = pIter->getRecord(pRecord, AcDb::kForRead);
			if (es != Acad::eOk) continue;

			es = dealDimStyleStuff(&extDatabase, pRecord, acdbCurDwg(), true);
			if (es != Acad::eOk) {
				pRecord->close();
				delete pIter;
				pTable->close();
				throw es;
			}

			AcDbDimStyleTable* pTargetTbl;
			es = acdbCurDwg()->getDimStyleTable(pTargetTbl, AcDb::kForRead);
			if (es != Acad::eOk) { pRecord->close(); continue; }

			AcDbDimStyleTableRecord* pTargetRcd;
			TCHAR* name;  
			pRecord->getName(name);
			if (pTargetTbl->has(name)) {
				es = pTargetTbl->getAt(name, pTargetRcd, AcDb::kForWrite);
				pTargetTbl->close();
				if (es != Acad::eOk) {
					pRecord->close();
					free(name);
					continue;
				}
			}
			else {
				pTargetRcd = new AcDbDimStyleTableRecord;
				pTargetRcd->setName(name);

				pTargetTbl->upgradeOpen();
				AcDbObjectId idTemp;
				es = pTargetTbl->add(idTemp, pTargetRcd);
				pTargetTbl->close();
				if (es != Acad::eOk) {
					delete pTargetRcd;
					pRecord->close();
					free(name);
					continue;
				}
			}
			free(name);

			es = copySymbolTableRecord(pTargetRcd, pRecord);

			pRecord->close();
			pTargetRcd->close();

			if (es != Acad::eOk) {
				delete pIter;
				pTable->close();
				throw es;
			}
		}

		delete pIter;
		pTable->close();
	}
	catch (Acad::ErrorStatus es) {
		TCHAR buf[133];  
		_stprintf(buf, _T("에러 발생!! 'DimStyleProcess' : %s"), acadErrorStatusText(es));  
		ads_alert(buf);
		return false;
	}

	return true;
}
