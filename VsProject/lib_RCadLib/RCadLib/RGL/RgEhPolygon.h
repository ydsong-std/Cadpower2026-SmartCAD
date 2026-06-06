#pragma once

//#include "RgEhObject.h"

class RgEhPolygon : public RgEhObject
{
public:
	RgEhPolygon(void);
	~RgEhPolygon(void);

	void				GetPolygon(AcGePoint3dArray& ptArr);
	void				AddPoint(const AcGePoint3d& pt);	
	void				RemoveLastPoint();	
	virtual void		Draw(const AcGePoint3d& pt);			
		
	
protected:
	AcGePoint3dArray	m_ptArr;

};

inline void RgEhPolygon::AddPoint(const AcGePoint3d& pt)
{
	m_ptArr.append(pt);
	Erase(true);
}

inline void	RgEhPolygon::RemoveLastPoint()
{
	m_ptArr.removeLast();
	Erase(true);
}
