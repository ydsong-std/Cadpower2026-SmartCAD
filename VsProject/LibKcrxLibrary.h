#pragma once



#include "../Lib_Kcrx/rxAcadStr.h"
#include "../Lib_Kcrx/rxCmdPrompt.h"
#include "../Lib_Kcrx/rxConst.h"
#include "../Lib_Kcrx/rxEntity.h"
#include "../Lib_Kcrx/rxGeo.h"
#include "../Lib_Kcrx/rxResbufList.h"
#include "../Lib_Kcrx/rxSelSet.h"
#include "../Lib_Kcrx/rxStrList.h"
#include "../Lib_Kcrx/rxStrObjId.h"
#include "../Lib_Kcrx/rxSymTbl.h"
#include "../Lib_Kcrx/rxSysVar.h"
#include "../Lib_Kcrx/rxTextFile.h"
#include "../Lib_Kcrx/rxUtils.h"
#include "../Lib_Kcrx/rxXData.h"



//-- by iknow... 2007.1.22 --//
// 컴파일러 버전에 따른 LIB 자동 링크...  R14, R15, R16 -> MBCS, R17 -> UNICODE
//////////////////////////////////////////////////////////////////////////

// define...
#define _AUTO_LINK_FILE "Kcrxlib.lib"
#define _AUTO_LINK_PATH "../../@Bin/KcrxLib/"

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
