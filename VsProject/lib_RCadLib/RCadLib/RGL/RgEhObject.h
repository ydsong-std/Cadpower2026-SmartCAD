#pragma once

//#include "RgRubObject.h"

#define REHM_BASEPOINT	1
#define REHM_BASELINE	2
#define REHM_ROTATION	4
#define REHM_MIRRORING	8

class RgEhObject;


typedef bool (CALLBACK* RGEH_CMDS_FUNC)(RgEhObject* pEhObject,void* pCaller);

class RgEhObject
{
public:
	RgEhObject(void);
	~RgEhObject(void);		


	void				SetCmdFunction(RGEH_CMDS_FUNC pCmdFunction,void* pCaller);	
	bool				Execute();
	
	void				SetRubColor(int nColorIndex);
	void				Erase(bool bInitialize=false);	
	bool				IsOrthoMode();	
	
	virtual void		OnMouseMove(UINT nFlag, const AcGePoint3d& pt);
	virtual void		OnMouseWheel(UINT nFlag, const AcGePoint3d& pt);
	virtual void		OnKeyDown(UINT nChar);

	virtual void		Initialize();	
	virtual void		Draw(const AcGePoint3d& pt);		
	virtual void		OnEnd();		

protected:		
	RGEH_CMDS_FUNC		m_pCmdFunction;	
	void*				m_pCaller;
	int					m_nRubColor;

	bool				CalcOrthoPoint(const AcGePoint3d& pt,const AcGePoint3d& ptPrev,AcGePoint3d& ptNew);
	bool				IsPressedShiftKey();
	bool				IsPressedControlKey();
	void				DrawCurrentPosition();		
	double				ModAngle(double angle);	
	
};

inline void	RgEhObject::SetCmdFunction(RGEH_CMDS_FUNC pCmdFunction,void* pCaller=NULL)
{
	m_pCmdFunction = pCmdFunction;
	m_pCaller = pCaller;
}
