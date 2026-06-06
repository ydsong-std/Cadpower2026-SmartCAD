#pragma once


//-- 프로젝트중 ARX 모듈을 위한 헤더...


#include "StdProject.h"


#ifndef _CPARX
	#define _CPARX
	#pragma message(">> _CPARX defined...")
#endif


#include "LibArxLibrary.h"

#ifdef _BREPARXLIB
	#include "LibArxBrepLibrary.h"
#endif


#include "LibCommonArx.h"



