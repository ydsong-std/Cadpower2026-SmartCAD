///////////////////////////////////////////////////////////////////////////////
//
//	MainFunc.cpp
//		- made by lado - 2002/01/23
//

#include "StdAfx.h"
#include "adslib.h"
//#include "adsdlg.h"
//#include "MainFunc.h"


//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpReg.h"
//#include "CpVersion.h"
//#include "swLock.h"



extern "C" int ads_queueexpr(TCHAR*); 
 

// modified by lado
int DDSTART1(void)
{
	//return ads_command(RTSTR, "DDSTART", RTNONE); // 이러면 이후에 lisp문이 안먹는다.
	//ads_command(RTSTR, "DDSTART", RTNONE); // 이러면 이후에 lisp문이 안먹는다.
	ads_queueexpr(_T("DDSTART"));  
	//icedPostCommand("DDSTART ");icedPostCommand("\x1B\x1B");
	return RTNORM;

	// 이 function은 실제로 cadpower loading 초기에 ddstart를 띄워주는 용도 이외에는
	// 거의 쓰이지 않는다는 점에서 볼 때, 이 function이 쓰이는 시기는 대부분
	// AcRx::kInitAppMsg message가 보내지는 시점이 된다. 이때에는 ads_command()가 
	// 먹지 않으므로 위와 같이 ads_command() 대신 ads_queueexpr()를 사용하였다.
	// 만일 ads_command()를 사용할 경우 위 주석처럼 그 이후에 실행 시도되는 
	// 모든 lisp문이 먹통이되는 최악의 사태가 벌어진다 !! - R14에서만 그렇다.

	// ads_queueexpr()나 icedPostCommand()를 사용해도 문제는 역시 존재한다.
	// lisp문을 command line에 쓰는 것은 먹으나, lisp으로 짜진 command가 전혀 먹지 않는다.
	// 아무래도 AcRx::kInitAppMsg message 내에서 다른 명령을 실행시키는 ads command를 
	// 실행시키는 방식 자체의 문제가 아닌가 싶다. - 역시 R14에서만 그렇다.
	// 현재(R10) 이 함수(명령)는 사용되지 않는다.
}	

int CADP__LOCK()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		ads_retint(-1); 
		return RTERROR;
	}
    
	return RTNORM;
}






