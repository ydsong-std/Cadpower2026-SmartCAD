#pragma once

#include "../lib_Common/DoubleLinkList.hpp"
#include "../lib_Common/GetAppPath.h"
#include "../lib_Common/ButtonColor.h"
#include "../lib_Common/CBButton.h"
#include "../lib_Common/BmpButton.h"
#include "../lib_Common/SlideButton.h"
#include "../lib_Common/CpTokenizer.h"
#include "../lib_Common/Token.h"
#include "../lib_Common/EditEx.h"
#include "../lib_Common/HttpFormSender.h"
#include "../lib_Common/ini2.h"
#include "../lib_Common/MemDC.h"
#include "../lib_Common/Path.h"
#include "../lib_Common/profileFunc.h"
#include "../lib_Common/RegistFunc.h"
#include "../lib_Common/RegistryEx.h"
#include "../lib_Common/Registry.h"
#include "../lib_Common/SADirRead.h"
#include "../lib_Common/TabCtrlSSL.h"
#include "../lib_Common/TabPageSSL.h"
//#include "../lib_Common/TextFile.h"			//-- by iknow... 2007.4.25 --//  UNICODE 미지원...
#include "../lib_Common/XBrowseForFolder.h"
#include "../lib_Common/XComboList.h"
#include "../lib_Common/XHeaderCtrl.h"
#include "../lib_Common/XHyperLink.h"
#include "../lib_Common/XListCtrl.h"

#include "../lib_Common/BtnST.h"	//-- by iknow... 2007.4.23 --//

#include "../lib_Common/CpUtlib.h" // ryu code (2009.04.01) : 추가
#include "Uxtheme.h"
#pragma comment (lib , "UxTheme.lib") //[20120704]JGKang_WIN7 테마 관련 문제 때문에 추가

//-- by iknow... 2007.1.22 --//
// 컴파일러 버전에 따른 LIB 자동 링크...  R14, R15, R16 -> MBCS, R17 -> UNICODE
//////////////////////////////////////////////////////////////////////////

// define...
#define _AUTO_LINK_FILE "Common.lib"
#define _AUTO_LINK_PATH "../../@Bin/Common/"//#define _AUTO_LINK_PATH "../../lib_Common/VC8/"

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