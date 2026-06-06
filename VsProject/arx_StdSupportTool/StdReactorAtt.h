#pragma once
#include "acedinpt.h"
#include "LegalPaletteDlg.h" // MSG_SELCHANGE 사용을 위해

class CStdReactorAtt : public AcEdInputContextReactor
{
public:
	CStdReactorAtt();
	~CStdReactorAtt();

	virtual void beginQuiescentState();

};