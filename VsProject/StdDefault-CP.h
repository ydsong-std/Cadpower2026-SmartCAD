#pragma once

#ifndef _CP2026X
	#define _CP2026X
	#pragma message(">> _CP2026X defined...")
#endif

// COMMON
//////////////////////////////////////////////////////////////////////////
#define STRING_VERSION_FNAME	_T("CpRegInfo.dll")

// 동시 발매, 계열...  레지스터...
#define REG_APP_1_KEY			_T("SOFTWARE\\NCP Global\\CadPower 2026 SmartCAD\\2026")
#define REG_APP_1_VER			_T("2026")
#define REG_APP_1_MGR			_T("CadPower")
#define REG_APP_1_REG_NAME		_T("CadPower 2026 SmartCAD")
#define REG_APP_1_SN_POL		_T("6R")				// 락 모듈만 사용..
#define REG_APP_1_MGR_FILTER		CPX::eAll ^ CPX::eACAD
#define REG_APP_1_PRD_FILTER    	CPX::pUnknown
//#define REG_APP_1_VER_FILTER		CPX::vAll ^ (CPX::v2015) ^ (CPX::v2014) ^ (CPX::v2013) ^ (CPX::v2012) ^ (CPX::v2011) ^ (CPX::v2010) ^ (CPX::v2009) ^ (CPX::v2008) ^ (CPX::v2007)
#define REG_APP_1_VER_FILTER		CPX::vAll ^ (CPX::v2026)
#define REG_APP_1_REL_FILTER		0x0
//

// 
// 다우 프로모션 지원을 위한 부분... 시리얼 끝자리가 5번 일경우. 사용기간 1년으로 고정...
#define DAOU_EDITION_NAME_SUFFIX	_T("한정판")
#define DAOU_EDITION_SN_KEYNUM_5  	_T("5")       //  문자열 5
#define DAOU_EDITION_SN_KEYNUM_7  	_T("7")       //  문자열 7
#define DAOU_EDITION_SN_KEYNUM_9  	_T("9")       //  문자열 9
#define DAOU_EDITION_INFO_MSG_1		_T("본 프로그램은 사용기간이 정해진 \"사용기간 한정 제품\"으로서, \r\n\r\n구입날짜로부터 1년간 사용이 가능합니다")
#define DAOU_EDITION_INFO_MSG_2		_T("본 프로그램은 사용기간이 정해진 \"사용기간 한정 제품\"으로서, \r\n\r\n구입날짜로부터 2년간 사용이 가능합니다")
#define DAOU_EDITION_INFO_MSG_3		_T("본 프로그램은 사용기간이 정해진 \"사용기간 한정 제품\"으로서, \r\n\r\n구입날짜로부터 3년간 사용이 가능합니다")

#define _LOCK_CHK     			// 제거하면 락체크 안함...
#define _LOCK_HARD_CHK			// 제거할경우 파일 존재 유무만 체크.. 각 모듈을 이전 버전의 패치로 사용할 경우 제거..

#define LOCK_FILE_NAME			_T("CPINFO.DLL")
#define DATA_FILE_NAME			_T("CPDATA.DLL")
#define USER_FILE_NAME			_T("CPUSERINFO.DLL")
#define RES_FILE_NAME			_T("CpResource.dll")

#define INI_FILE_NAME			_T("CPDAT.info")
#define ARX_LIST_NAME			_T("CADPOWER.DAT")
#define ARX_LIST_EX_NAME		_T("CADPOWEREX.DAT")

#define SCRAMBLE_KEY_PCODE		CP2026X_KEY_PCODE
#define SCRAMBLE_KEY_VNUM		CP2026X_KEY_VNUM
#define AUTHO_POL_STR			CP2026X_AUTHO_CHAR1

#define NUM_EVAL_DAY			EVAL_DAY_14

#define APPDATA_POSTFIX			CString(_T("\\NCP Global\\")) + acpxProductName()

#define	FILE_PRODUCT_EXE		_T("CadPower 2026 SmartCAD.EXE")

#define PALETTE_FILE_NAME		_T("CADPOWER.ATC")		// LT 공용.
#define	FILE_DDE_NAME			_T("CADPOWER.DWG")		// DDE 용 링크로. LT 공용.

#define STRING_PRODUCT			_T("Cadpower")
#define	HELP_FILE_NAME			_T("Cadpower.chm")	//-- by iknow... 2006.5.15 --//

#define CP_MENU_FILE1			_T("CADPX-2019")

#define REG_KEY_ACAD			_T("SOFTWARE\\SOFTLOID")

//-- by iknow... 2007.5.8 --// cpxloader.arx 로 이름 수정.. CpxLoadList 로 수정..
#define STRING_MODULE_LOADER		_T("cadpower.irx")
#define STRING_APP_REG_DESC		_T("CadPower 2026 Application Loader")

//-- by iknow... 2006.2.20 --// 통합... 변경 및 이전
#define	UPDATE_EXE_NAME			_T("LiveUpd.exe")	// 업데이터..
#define	UPDATE_DLL_DEF			_T("LiveUpd.dl-")	// 복사되어 사용될 원본.
#define	UPDATE_DLL_INST			_T("LiveUpd.dll")	// 실제 실행되는 파일명.
#define	UPDATE_CFG_FILE			_T("LiveUpd.info")

#ifdef _WIN64
	#define	UPDATE_LAST_VER		_T("LastUpdate_x64.txt")
	#define	UPDATE_LIST			_T("list_x64.txt")
#else
	#define	UPDATE_LAST_VER		_T("LastUpdate_x86.txt")
	#define	UPDATE_LIST			_T("list_x86.txt")
#endif

#define	UPDATE_PATCH_INFO		_T("PatchInfo.txt")
#define	UPDATE_LICENSE_TXT		_T("License.txt")


#define	UPDATE_APPLY_MODULE		_T("ApplyUpdate.dll")	// 모듈 사용중 대비 시작전 재실행시 수행되는 모듈..
#define	UPDATE_APPLY_FUNC		"ApplyUpdate"		// 해당 호출 함수.. 아스키..

#define	UPDATE_BONUS_MODULE		_T("BonusFunc.dll")		// 업데이트 실행 여부와 무관... 직전에 호출되는 모듈..
#define	UPDATE_BONUS_FUNC		"BonusFunc"			// 해당 호출 함수..




