// CpAoLeaderMain.cpp : Initialization functions
#include "StdAfx.h"
#include "resource.h"



HINSTANCE _hdllInstance = NULL;
HINSTANCE m_hInstanceOld = NULL;


static AppEventCatcher* appEventCatcher = NULL;	// MatchProperties
static CpAoLeaderMatchProperties* pMatch;
short AppEventCatcher::thisAppLoaded = 0;


Adesk::Boolean addMatchLeader()
{
    AcRxObject *pTemp;
    if (pTemp = acrxServiceDictionary->at(_T("MatchProperties"))) { 
        AcRxService *pSvc = AcRxService::cast(pTemp);  
        if (pSvc == NULL)
          acrx_abort(_T("\n Problem with service dictionary\n")); 
        pSvc->addDependency();
        
        pMatch = new CpAoLeaderMatchProperties;
        CpAoLeader::desc()->addX(AcDbMatchProperties::desc(), pMatch);       
        AppEventCatcher::thisAppLoaded = 1;        
        return Adesk::kTrue;
    }
    return Adesk::kFalse;
}

void AppEventCatcher::rxAppLoaded(const TCHAR* moduleName) 
{
    if (!thisAppLoaded)
        addMatchLeader();
}

void InitMatch()	
{	
	if (!acrxClassDictionary->at(_T("MatchProperties"))) { 
		appEventCatcher = new AppEventCatcher();
		acrxDynamicLinker->addReactor(appEventCatcher);
	}
}

void UnloadMatch()
{
	if (appEventCatcher != NULL) {
		acrxDynamicLinker->removeReactor(appEventCatcher);
		delete appEventCatcher;
	}
	AcRxObject* pTemp;
	if (pTemp = acrxServiceDictionary->at(_T("MatchProperties"))) { 
		CpAoLeader::desc()->delX(CpAoLeaderMatchProperties::desc());
		delete pMatch;
		AcRxService *pSvc = AcRxService::cast(pTemp);          
		if (pSvc != NULL)
			pSvc->removeDependency();
        }
}

// This command registers an ARX command.
void AddCommand(const TCHAR* cmdGroup, const TCHAR* cmdInt, const TCHAR* cmdLoc, 
				const int cmdFlags, const AcRxFunctionPtr cmdProc, const int idLocal = -1);


// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_MSG
void InitApplication();
void UnloadApplication();
//}}AFX_ARX_MSG

// NOTE: DO NOT edit the following lines.
//{{AFX_ARX_ADDIN_FUNCS
//}}AFX_ARX_ADDIN_FUNCS

////////////////////////////////////////////////////////////////////////////
//
// Define the sole extension module object.
AC_IMPLEMENT_EXTENSION_MODULE(CpAoLeaderUiDLL);

// Now you can use the CAcModuleResourceOverride class in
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
		CpAoLeaderUiDLL.AttachInstance(hInstance);
		InitAcUiDLL();

		m_hInstanceOld = AfxGetResourceHandle(); // 리소스 변경 시험......

	} else if (dwReason == DLL_PROCESS_DETACH) {
		// Terminate the library before destructors are called
		CpAoLeaderUiDLL.DetachInstance();

	}
	return TRUE;    // ok
}

/////////////////////////////////////////////////////////////////////////////
// ObjectARX EntryPoint
extern "C" AcRx::AppRetCode 
acrxEntryPoint(AcRx::AppMsgCode msg, void* pkt)
{
	switch (msg) {
	case AcRx::kInitAppMsg:
		// Comment out the following line if your
		// application should be locked into memory		 

		//if (!acrxServiceIsRegistered(CPAOLEADER_DBXSERVICE)) 
		//{
		//	//-- by iknow... 2005.7.10 --// 생각해 볼것..
		//	if (!acrxDynamicLinker->loadModule(_T("CpAoLeader.dbx"), true)) { 
  //  		    return AcRx::kRetError;
  //          }
		//	if (!acrxDynamicLinker->loadModule(_T("CpAoComLeader.dbx"), true)) { 
  //  		    return AcRx::kRetError;
  //          }
		//}

		acrxDynamicLinker->unlockApplication(pkt);
		acrxDynamicLinker->registerAppMDIAware(pkt);
		InitApplication();
		//InitMatch();
		break;
	case AcRx::kUnloadAppMsg:
		//UnloadMatch();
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
	AddCommand(_T("CPAO_LEADER_COMMANDS"), _T("_LeaderDraw2"), _T("LeaderDraw2"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, LeaderDraw2); 
	AddCommand(_T("CPAO_LEADER_COMMANDS"), _T("_LeaderEdit"), _T("LeaderEdit"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, LeaderEdit); 	
	AddCommand(_T("CPAO_LEADER_COMMANDS"), _T("_LeaderArrowMod"), _T("LeaderArrowMod"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, LeaderArrowMod); 
	AddCommand(_T("CPAO_LEADER_COMMANDS"), _T("_LeaderArrowAdd"), _T("LeaderArrowAdd"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, LeaderArrowAdd); 
	AddCommand(_T("CPAO_LEADER_COMMANDS"), _T("_LeaderArrowRem"), _T("LeaderArrowRem"), ACRX_CMD_TRANSPARENT | ACRX_CMD_USEPICKSET, LeaderArrowRem); 
	//}}AFX_ARX_INIT

	// TODO: add your initialization functions
}

// Unload this application. Unregister all objects
// registered in InitApplication.
void UnloadApplication()
{
	// NOTE: DO NOT edit the following lines.
	//{{AFX_ARX_EXIT
	acedRegCmds->removeGroup(_T("CPAO_LEADER_COMMANDS")); 
	//}}AFX_ARX_EXIT

	// TODO: clean up your application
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
