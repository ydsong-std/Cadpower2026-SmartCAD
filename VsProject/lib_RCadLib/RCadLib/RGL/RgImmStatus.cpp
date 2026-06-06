#include "StdAfx.h"
#include "RgImmStatus.h"
#include "Imm.h"

#pragma comment( lib, "imm32.lib" )

RgImmStatus::RgImmStatus(CWnd* pWnd,DWORD fdwConversion)
{
	m_pWnd = pWnd;
	
	if(m_pWnd)
	{
		HIMC himc = ImmGetContext(m_pWnd->GetSafeHwnd());

		ImmGetConversionStatus(himc,&m_oldFdwConversion,&m_oldFdwSentence);

		ImmSetConversionStatus(himc, fdwConversion, IME_SMODE_NONE);
	}
}


RgImmStatus::~RgImmStatus()
{
	if(m_pWnd)
	{
		HIMC himc = ImmGetContext(m_pWnd->GetSafeHwnd());
		ImmSetConversionStatus(himc, m_oldFdwConversion, m_oldFdwSentence);
	}
}
