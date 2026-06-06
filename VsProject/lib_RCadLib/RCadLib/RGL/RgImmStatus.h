#ifndef	_RG_IMMSTATUS_H_
#define _RG_IMMSTATUS_H_

class RgImmStatus
{
public:

	// »ç¿ë¿¹ : RgImmStatus rimm(acedGetAcadTextCmdLine(),IME_CMODE_ALPHANUMERIC);

	//
	//fdwConversion : IME_CMODE_ALPHANUMERIC/IME_CMODE_HANGEUL
	RgImmStatus(CWnd* pWnd,DWORD fdwConversion);
	~RgImmStatus();

protected:
	CWnd*	m_pWnd;
	DWORD   m_oldFdwConversion;
	DWORD	m_oldFdwSentence;

};

#endif