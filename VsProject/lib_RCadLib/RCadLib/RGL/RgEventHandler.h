#pragma once

//#include "RgEhObject.h"

class RgEventHandler
{
public:
	RgEventHandler(void);
	~RgEventHandler(void);

	void		Start(RgEhObject* pEhObj);
	void		End();
	RgEhObject* GetEhObject();

protected:
	RgEhObject*	m_pEhObj;	
};


inline RgEhObject* RgEventHandler::GetEhObject()
{
	return m_pEhObj;
}