#pragma once



#include "../lib_CommonArx/CpAcInfoFunc.h"
#include "../lib_CommonArx/common.h"
#include "../lib_CommonArx/CpAcLib.h"
//#include "Commonvar.h"
#include "../lib_CommonArx/CpAcVariable.h"
#include "../lib_CommonArx/CpMacro.h"
#include "../lib_CommonArx/CVar.h"
#include "../lib_CommonArx/extDxfLib.h"
#include "../lib_CommonArx/IsActiveCmd.h"
#include "../lib_CommonArx/layer.h"
#include "../lib_CommonArx/postToDb.h"
//#include "../lib_CommonArx/profileFunc.h"
#include "../lib_CommonArx/LayerCodeCombo.h"
#include "../lib_CommonArx/SymbolTableCombo.h"
//#include "RegIO.h"
#include "../lib_CommonArx/AcadColorButton.h"
#include "../lib_CommonArx/CpOsMode.h"
#include "../lib_CommonArx/TCS.h"
#include "../lib_CommonArx/CadMath.h"
#include "../lib_CommonArx/ComboStyle.h"
#include "../lib_CommonArx/VarCommand.h"
#include "../lib_CommonArx/xac.h"
#include "../lib_CommonArx/showPoint.h"
#include "../lib_CommonArx/SetArxAppIcon.h"

#include "../lib_CommonArx/AcSelection.h"		//-- by iknow... 2007.5.3 --//
#include "../lib_CommonArx/EntMaker.h"



//-- by iknow... 2007.1.22 --//
// 컴파일러 버전에 따른 LIB 자동 링크...  R14, R15, R16 -> MBCS, R17 -> UNICODE
//////////////////////////////////////////////////////////////////////////

// define...
#define _AUTO_LINK_FILE "CommonArx.lib"
#define _AUTO_LINK_PATH "../../@Bin/CommonArx/"//#define _AUTO_LINK_PATH "../../lib_CommonArx/VC8/"

// make path...
#define _AUTO_LINK_PATH_SUFFIX0 "x64_"
#define _AUTO_LINK_PATH_SUFFIX1 "Release"

#if defined(_ACR15)
#define _AUTO_LINK_PATH_SUFFIX2 "_R15"
#elif defined(_ACR16)
#define _AUTO_LINK_PATH_SUFFIX2 "_R16"
#elif defined(_ACR17)
#define _AUTO_LINK_PATH_SUFFIX2 "_R17"
#elif defined(_ACR18)
#define _AUTO_LINK_PATH_SUFFIX2 "_R18"
#elif defined(_ACR19)
#define _AUTO_LINK_PATH_SUFFIX2 "_R19"
#elif defined(_ACR20)
#define _AUTO_LINK_PATH_SUFFIX2 "_R20"
#elif defined(_ACR23)
#define _AUTO_LINK_PATH_SUFFIX2 "_R22"
#endif

#if defined(_MT) && defined(_DLL)
#define _AUTO_LINK_PATH_SUFFIX3 ""
#else
#define _AUTO_LINK_PATH_SUFFIX3 "_MT"
#endif

#define _AUTO_LINK_PATH_SUFFIX _AUTO_LINK_PATH_SUFFIX0 _AUTO_LINK_PATH_SUFFIX1 _AUTO_LINK_PATH_SUFFIX2 _AUTO_LINK_PATH_SUFFIX3
#define _AUTO_LINK_FULL_PATH _AUTO_LINK_PATH _AUTO_LINK_PATH_SUFFIX "/" _AUTO_LINK_FILE

// link..
#pragma message(">> Automatically include library header & link with " _AUTO_LINK_FULL_PATH)
#pragma comment(lib, _AUTO_LINK_FULL_PATH)

// clean up...
#undef _AUTO_LINK_FILE
#undef _AUTO_LINK_FULL_PATH
#undef _AUTO_LINK_PATH
#undef _AUTO_LINK_PATH_SUFFIX
#undef _AUTO_LINK_PATH_SUFFIX0
#undef _AUTO_LINK_PATH_SUFFIX1
#undef _AUTO_LINK_PATH_SUFFIX2
#undef _AUTO_LINK_PATH_SUFFIX3

//////////////////////////////////////////////////////////////////////////
