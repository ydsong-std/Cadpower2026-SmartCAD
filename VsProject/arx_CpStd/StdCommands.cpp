//
// ObjectARX defined commands, created by  [2004-07-19], , 

#include "StdAfx.h"
#include "StdArx.h"
#include "fnStd.h"
//-----------------------------------------------------------------------------
// This is command 'STD, by  [2004-07-19], , 
void CpStd()
{
#ifdef OARXWIZDEBUG
	acutPrintf (_T("\nOARXWIZDEBUG - CpStd() called.")); 
#endif // OARXWIZDEBUG

	// TODO: Implement the command
	fnStd fn;
	fn.Run();
}

