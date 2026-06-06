// Main.cpp : Initialization functions
#include "StdAfx.h"
#include "StdArx.h"
#include "resource.h"
#include <afxdllx.h>

#include "CpUiTabConfig.h"
#include "MenuFunc.h"


#include "rEditorReactor.h"
EditorReactor* gpEditorReactor = NULL;



HINSTANCE _hdllInstance =NULL ;
//Cp10EditorReactor *g_pEditorReactor = NULL;


// This command registers an ARX command.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc,  
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal = -1);


// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_MSG
void InitApplication();
void UnloadApplication();
void OnkInitDialogMsg(CAdUiTabExtensionManager* pXtabManager);
void OnkLoadDwgMsg();
//}}AFX_ARX_MSG

// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_ADDIN_FUNCS
//}}AFX_ARX_ADDIN_FUNCS

void initProfile();

CCpUiTabConfig g_tabConfig(NULL, _hdllInstance);

bool GetMyName(TCHAR* strName);  

extern void* g_pAppID;
extern "C" Adesk::Boolean remAllContextMenu();

extern "C" int ads_queueexpr(TCHAR*); 

bool MsgHookFunc(MSG* pMsg);

#include <set>

class CpDocReactor : public AcApDocManagerReactor
{
private:
	std::set<AcApDocument*> m_processedDocs;
public:
	virtual void documentCreated(AcApDocument* pDoc) override
	{
		OutputDebugString(_T("\n[CpDocReactor] documentCreated called!\n"));
		
		if (pDoc && m_processedDocs.find(pDoc) == m_processedDocs.end()) {
			OutputDebugString(_T("\n[CpDocReactor] Processing new document! Registering Idle Hook...\n"));
			m_processedDocs.insert(pDoc);
			
			// 도면이 생성되자마자 띄우면 Start Page 위에서 뜨는 문제가 있으므로,
			// 캐드 UI가 완전히 준비된(Idle) 상태가 될 때까지 기다리는 훅을 등록합니다.
			acedRegisterFilterWinMsg(MsgHookFunc);
		} else {
			OutputDebugString(_T("\n[CpDocReactor] Document skipped (already processed or null).\n"));
		}
	}
	
	virtual void documentDestroyed(const TCHAR* fileName) override
	{
		// (Optional) 메모리 관리가 필요하다면 추가 처리 가능
	}

	virtual void documentBecameCurrent(AcApDocument* pDoc) override
	{
		OutputDebugString(_T("\n[CpDocReactor] documentBecameCurrent called!\n"));
	}
};

CpDocReactor* gpDocReactor = NULL;

////////////////////////////////////////////////////////////////////////////
//
// Define the sole extension module object.
AC_IMPLEMENT_EXTENSION_MODULE(MainDLL);

// Now you can use the CAcModuleRecourceOverride class in
// your application to switch to the correct resource instance.
// Please see the ObjectARX Documentation for more details

/////////////////////////////////////////////////////////////////////////////
// DLL Entry Point
extern "C"
BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpReserved*/)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
        _hdllInstance = hInstance;
		// Extension DLL one time initialization
		MainDLL.AttachInstance(hInstance);
		//-- by iknow... 2006.6.22 --//
		//InitAcUiDLL();
	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		MainDLL.DetachInstance();

	}
	return TRUE;    // ok
}

bool GetMyName(TCHAR* strName)  
{
	TCHAR strFileName[_MAX_PATH];  
	if (::GetModuleFileName((HMODULE)_hdllInstance, strFileName, _MAX_PATH) < 1 )
		return false;

	TCHAR Drive[_MAX_DRIVE];  
	TCHAR Path[_MAX_PATH];  
	TCHAR Filename[_MAX_FNAME];  
	TCHAR Ext[_MAX_EXT];  
	_tsplitpath(strFileName, Drive, Path, Filename, Ext);  

	_tcscpy(strName, Filename);  
	return true;
}

/////////////////////////////////////////////////////////////////////////////
// ObjectARX EntryPoint
extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kLoadDwgMsg:
		OnkLoadDwgMsg();
		break;
	case AcRx::kInitDialogMsg:
		OnkInitDialogMsg((CAdUiTabExtensionManager*) pkt);
		break;
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory
		acrxDynamicLinker->unlockApplication(pkt);
		acrxDynamicLinker->registerAppMDIAware(pkt);
		g_pAppID = pkt;
		InitApplication();	
		break;
	case AcRx::kUnloadAppMsg:
		UnloadApplication();
		break;
	}

	return AcRx::kRetOK;
}

// Init this application. Register your
// commands, reactors...
void InitApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_INIT
	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_DDSTART"), _T("DDSTART"), ACRX_CMD_MODAL, DDSTART);
	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_StartingUp"), _T("StartingUp"), ACRX_CMD_MODAL, StartingUp);
	//}}AFX_ARX_INIT

	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_SendMail"), _T("SendMail"), ACRX_CMD_MODAL, CpSendMail);

	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_MNUupdate"), _T("MNUupdate"), ACRX_CMD_MODAL, MNUupdate);

	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_ReloadProductMenuSet"), _T("ReloadProductMenuSet"), ACRX_CMD_MODAL, ReloadProductMenuSet);

	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_LoadMenu1"), _T("CpLoadMenu1"), ACRX_CMD_MODAL, CpLoadMenu1);
//	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_LoadMenu2"), _T("CpLoadMenu2"), ACRX_CMD_MODAL, CpLoadMenu2);
	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_LoadMenu3"), _T("CpLoadMenu3"), ACRX_CMD_MODAL, CpLoadMenu3);

#ifdef _HCHCAD
	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_ElecMenu"), _T("ElecMenu"), ACRX_CMD_MODAL, ElecMenu);  
	AddCommand(_T("CP10_MAIN_COMMANDS"), _T("_MechMenu"), _T("MechMenu"), ACRX_CMD_MODAL, MechMenu);  
#endif

	// TODO: add your initialization functions

	_tcscpy(g_szCpMenu1, /*bIsLt?CPLT_MENU_FILE1:*/CP_MENU_FILE1);
//	_tcscpy(g_szCpMenu2, /*bIsLt?CPLT_MENU_FILE2:*/CP_MENU_FILE2);
	_tcscpy(g_szAcMenu, L"SmartCAD");
//

	::LoadLibrary(acpxDataLocation(3) + _T("\\") + g_szCpMenu1 + _T(".DLL"));


	TCHAR buf[_MAX_FNAME];
	GetMyName(buf);
	_tcscat(buf, _T(".irx"));
	acedRegisterExtendedTab(buf, _T("OptionsDialog"));

	gpEditorReactor = new EditorReactor(true);

	// 최신 리액터 등록 (모든 도면 열기/새 도면 감지)
	gpDocReactor = new CpDocReactor();
	acDocManager->addReactor(gpDocReactor);

	initProfile();
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
//	delete g_pEditorReactor;

	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CP10_MAIN_COMMANDS"));  
	//}}AFX_ARX_EXIT

	// TODO: clean up your application

	if(gpEditorReactor)
		delete gpEditorReactor;

	if(gpDocReactor) {
		acDocManager->removeReactor(gpDocReactor);
		delete gpDocReactor;
		gpDocReactor = NULL;
	}

	remAllContextMenu();
}

// This functions registers an ARX command.
// It can be used to read the localized command name
// from a string table stored in the resources.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc, 
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal)
{
	TCHAR cmdLocRes[65]; 

	// If idLocal is not -1, it's treated as an ID for
	// a string stored in the resources.
	if (idLocal != -1) {

		// Load strings from the string table and register the command.
		::LoadString(_hdllInstance, idLocal, cmdLocRes, 64);
		acedRegCmds->addCommand(cmdGroup, cmdInt, cmdLocRes, cmdFlags, cmdProc);

	} else
		// idLocal is -1, so the 'hard coded'
		// localized function name is used.
		acedRegCmds->addCommand(cmdGroup, cmdInt, cmdLoc, cmdFlags, cmdProc);
}

// Entry point message handler function
void OnkInitDialogMsg(CAdUiTabExtensionManager* pXtabManager)
{
	// TODO: Implement this message handler
	CAcModuleResourceOverride resOverride;

	pXtabManager->AddTab(_hdllInstance, IDD_TAB_CONFIG1, acpxProductName(), &g_tabConfig);


//	g_tabConfig.StretchControlXY(IDC_);
}

// Entry point message handler function
void OnkLoadDwgMsg()
{
	acedRegisterFilterWinMsg(MsgHookFunc);
}


// 캐드 UI가 완전히 로드되고 입력 대기(Idle) 상태가 되면 대화상자를 띄웁니다.
bool MsgHookFunc(MSG* pMsg)
{
	if (acedGetAcadWinApp()->IsIdleMessage(pMsg) || pMsg->message == WM_MOUSEMOVE || pMsg->message == WM_KEYDOWN)
	{
		acedRemoveFilterWinMsg(MsgHookFunc);
		acDocManager->sendStringToExecute(acDocManager->curDocument(), _T("_StartingUp "));
		//icedPostCommand(_T("_StartingUp"));
	}
	return false;
}
