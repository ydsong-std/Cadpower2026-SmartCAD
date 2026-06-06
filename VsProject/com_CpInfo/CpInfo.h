// CpInfo.h : CpInfo DLL의 기본 헤더 파일입니다.
//

#pragma once

#ifndef __AFXWIN_H__
	#error include _T('stdafx.h') before including this file for PCH  
#endif

#include "resource.h"		// 주 기호입니다.


// CCpInfoApp
// 이 클래스의 구현을 보려면 CpInfo.cpp를 참조하십시오.
//

class CCpInfoApp : public CWinApp
{
public:
	CCpInfoApp();

// 재정의
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
