#pragma once


class RgRubObject
{
public:
	RgRubObject(void);
	~RgRubObject(void);
	
	void				AddBasePoint(const AcGePoint3d& bpt);
	AcGePoint3d			CurBasePoint();
	AcGePoint3d			NextBasePoint();
	void				GetBasePointArray(AcGePoint3dArray& ptArr);

	void				AddLine(const AcGePoint3d& ptStart, const AcGePoint3d& ptEnd);
	void				AddPolyline(const AcGePoint3dArray& ptArr);
	void				AddPolygon(const AcGePoint3dArray& ptArr);
	void				AddBox(const AcGePoint3d& bpt,double width,double height);
	void				AddBox(const AcGePoint3d& ptMin,const AcGePoint3d& ptMax);
	void				AddBox(const AcDbExtents& ext);
	
	AcDbExtents			GetExtents();
	double				Width();
	double				Height();

	void				SetColor(int nColorIndex);
	virtual void		Draw(const AcGeMatrix3d& mat,int nColorIndex=-1);

protected:
	AcGeDoubleArray		m_lineList;
	int					m_nLineCount;

	AcGePoint3dArray	m_basePtArr;			
	int					m_nBasePointIndex;		
	int					m_nColorIndex;

	AcDbExtents			m_ext;

	bool				GetLine(int index, AcGePoint3d& startPt, AcGePoint3d& endPt);
};


inline void RgRubObject::SetColor(int nColorIndex)
{
	m_nColorIndex = nColorIndex;
}

inline void RgRubObject::GetBasePointArray(AcGePoint3dArray& ptArr)
{
	ptArr.append(m_basePtArr);
}


inline AcDbExtents RgRubObject::GetExtents()
{
	return m_ext;
}

inline double RgRubObject::Width()
{
	return m_ext.maxPoint().x - m_ext.minPoint().x;
}

inline double RgRubObject::Height()
{
	return m_ext.maxPoint().y - m_ext.minPoint().y;
}
