#pragma once

#include "RgRubObject.h"
#include "RgEhObject.h"

#define REHM_BASEPOINT	1
#define REHM_BASELINE	2
#define REHM_ROTATION	4
#define REHM_MIRRORING	8

class RgEhBlock;

class RgEhBlock : public RgEhObject
{
public:	
	RgEhBlock(void);
	~RgEhBlock(void);		

	void				SetRubObject(RgRubObject* pRubObject);
	RgRubObject*		GetRubObject();
	
	void				SetBaseLineType(RgIntArray& entTypes,RgStringArray& layers,double tolDist);

	void				SetBaseLineOffset(double offset);

	void				SetInsertPoint(const AcGePoint3d& pt);
	AcGePoint3d			GetInsertPoint();

	void				SetRotationAngle(double angle);
	double				GetRotationAngle();	
	int					GetRotationMode() { return m_nRotationMode;}

	void				SetEventOption(int nOption);    // REHM_BASELINE+REHM_ROTATION+REHM_MIRRORING

	void				SetCurEventMode(UINT nMode);
	UINT				CurEventMode();	

	AcGeMatrix3d		GetObjectTransform() ;
	AcDbObjectId		GetBaseLineId();

	bool				IsOnEventMode(UINT nMode);	

	virtual bool		CheckBaseLine(const AcGePoint3d& pt,AcDbObjectId& baseLineId,AcGePoint3d& ptOn,double& angle);

	virtual void		OnMouseMove(UINT nFlag, const AcGePoint3d& pt);	
	virtual void		OnKeyDown(UINT nChar);

	virtual void		Draw(const AcGePoint3d& pt);	

	virtual void		DrawBasePointMode(const AcGePoint3d& pt);	
	virtual void		DrawBaseLineMode(const AcGePoint3d& pt);	
	virtual void		DrawRotationMode(const AcGePoint3d& pt);	
	virtual void		DrawMirroringMode(const AcGePoint3d& pt);	

	virtual void		ChangeBasePointOption();
	virtual void		ChangeBaseLineOption();
	virtual void		ChangeRotationOption();

protected:
	AcGePoint3d			m_insertPoint;		//사용자가 입력한 삽입점
	double				m_rotAngle;	
	bool				m_bSticked;			//기준선에 붙었는지 여부

	int					m_nBaseLineMode;	
	int					m_nRotationMode;
	int					m_nMirrorMode;

	double				m_offsetBaseLine;	//기준선에서 이격거리
	AcDbObjectId		m_baseLineId;
	RgIntArray			m_baseLineTypes;
	RgStringArray		m_baseLineLayers;
	double				m_baseLineTolerance;
	int					m_nBaseLineModeColor;

	RgRubObject*		m_pRubObject;	

	UINT				m_nEventOption;	  //사용가능한 보드
	UINT				m_nCurEventMode;  //현재 모드	

	AcGeMatrix3d		m_transform;

protected:
	void				ChangeOptioinMode();
	void				ChangeBasePoint();
	void				GetBaseLineModeState(double& angle,bool& bMirror);	
	AcGeMatrix3d		GetRotationTransform(double angle);
	AcGeMatrix3d		GetBasePointTransform(const AcGePoint3d& pt);

};

inline void RgEhBlock::SetRubObject(RgRubObject* pRubObject)
{
	m_pRubObject = pRubObject;
}

inline RgRubObject*	RgEhBlock::GetRubObject()
{
	return m_pRubObject;
}


inline void RgEhBlock::SetEventOption(int nOption)
{
	m_nEventOption = nOption;
}

inline UINT RgEhBlock::CurEventMode()
{
	return m_nCurEventMode;
}


inline void	RgEhBlock::SetInsertPoint(const AcGePoint3d& pt)
{
	m_insertPoint = pt;
}

inline AcGePoint3d RgEhBlock::GetInsertPoint()
{
	return m_insertPoint;
}

inline double RgEhBlock::GetRotationAngle()
{
	return m_rotAngle;
}



inline void RgEhBlock::SetBaseLineOffset(double offset)
{
	m_offsetBaseLine = offset;
}



inline AcDbObjectId	RgEhBlock::GetBaseLineId()
{
	return m_baseLineId;
}