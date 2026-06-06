#pragma once

//#include "RgEhObject.h"

class RgEhPolyline : public RgEhObject
{
public:
	RgEhPolyline(void);
	~RgEhPolyline(void);

	void				GetPolyline(AcGePoint3dArray& ptArr);
	void				AddPoint(const AcGePoint3d& pt);
	void				RemoveLastPoint();
	virtual void		Draw(const AcGePoint3d& pt);			
		
	
protected:
	AcGePoint3dArray	m_ptArr;

};

inline void RgEhPolyline::AddPoint(const AcGePoint3d& pt)
{
	m_ptArr.append(pt);
	Erase(true);
}

inline void	RgEhPolyline::RemoveLastPoint()
{
	m_ptArr.removeLast();
	Erase(true);
}
