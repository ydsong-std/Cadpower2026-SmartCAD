#pragma once


//-- by iknow... 2006.5.24 --//
// 초기에는 DLL로(CxImgae.dll) 사용되었으나, CxImgae.dll이 system32 에 위치하여야 하고, 
// CxImgae.dll 을 사용하는 외부의 타 프로그램 등이 해당 dll을 교체 하는 등의 문제가 발생하여
// LIB로(Cximage.lib) 로 변경함...
// R16 까지는 MBCS, R17 부터는 UNICODE 인 관계로. 라이브러리를 각각 버전별로 만들어야 하지만.
// 쉽게 공통으로 MBCS 버전의 Cximage.lib 를 사용하기 위해. 
// 소스중.. CxImage::Load, CxImage::Save, 를 MBCS 소스로 되돌림..
// 유니코드 프로젝트에서 사용시. USES_CONVERSION 및  CT2A 매크로를 이용하여 라이브러리를 사용 할것..
// 추후 R16 계열 지원이 중단된 이후.. UNICODE 버전으로 복원하여 사용할것....

#include "./StdDefault.h"


#include "../lib_CxImgae/cximage599c_full/CxImage/ximage.h"
#define _AUTO_LINK_PATH "../../lib_CxImgae/cximage599c_full/"


#define _AUTO_LINK_PATH_SUFFIX "x64_Release"

#pragma comment(lib, _AUTO_LINK_PATH "png/" _AUTO_LINK_PATH_SUFFIX "/png.lib")
#pragma comment(lib, _AUTO_LINK_PATH "jpeg/" _AUTO_LINK_PATH_SUFFIX "/jpeg.lib")
#pragma comment(lib, _AUTO_LINK_PATH "zlib/" _AUTO_LINK_PATH_SUFFIX "/zlib.lib")
#pragma comment(lib, _AUTO_LINK_PATH "tiff/" _AUTO_LINK_PATH_SUFFIX "/tiff.lib")
#pragma comment(lib, _AUTO_LINK_PATH "j2k/" _AUTO_LINK_PATH_SUFFIX "/j2k.lib")
#pragma comment(lib, _AUTO_LINK_PATH "jbig/" _AUTO_LINK_PATH_SUFFIX "/jbig.lib")
#pragma comment(lib, _AUTO_LINK_PATH "jasper/" _AUTO_LINK_PATH_SUFFIX "/jasper.lib")
#pragma comment(lib, _AUTO_LINK_PATH "CxImage/" _AUTO_LINK_PATH_SUFFIX "/Cximage.lib")

#pragma message(">> Automatically include library header & link with " _AUTO_LINK_PATH)
