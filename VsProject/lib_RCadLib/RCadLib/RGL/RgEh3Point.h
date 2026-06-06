#pragma once

#include "RgEhObject.h"

class RgEh3Point : public RgEhObject
{
public:
	RgEh3Point(void);
	~RgEh3Point(void);

	void				Get3Point(AcGePoint3dArray& ptArr);
	void				GetBoxBy3Point(AcGePoint3dArray& ptArr);
	void				SetFirstPoint(AcGePoint3d& pt);
	void				SetSecondPoint(AcGePoint3d& pt);
	void				SetDirPoint(AcGePoint3d& pt);
	virtual void		Draw(const AcGePoint3d& pt);			
		
protected:
	AcGePoint3dArray	m_ptArr;
	bool				m_bPreviewBox;
};

inline void RgEh3Point::SetFirstPoint(AcGePoint3d& pt)
{
	if(m_ptArr.length() > 0)
		m_ptArr[0] = pt;
	else
		m_ptArr.append(pt);
	Erase(true);
}

inline void RgEh3Point::SetSecondPoint(AcGePoint3d& pt)
{
	if(m_ptArr.length() > 1)
		m_ptArr[1] = pt;
	else
		m_ptArr.append(pt);
	Erase(true);
}

inline void RgEh3Point::SetDirPoint(AcGePoint3d& pt)
{
	if(m_ptArr.length() > 2)
		m_ptArr[2] = pt;
	else
		m_ptArr.append(pt);
	Erase(true);
}

