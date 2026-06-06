#ifndef __AREA_H__
#define __AREA_H__

typedef struct t_vertex {
    AcGePoint3d	pt;
} tVERTEX;

typedef struct t_arc {
    AcGePoint3d p10;
    AcGePoint3d p11;
    double		bulge;
} tARC;

typedef struct t_area {
	int no;
    CString	string;
    double	area;
	AcDbObjectId objectId;
} tAREA;

/////////////////////////////////////////////////////////////

class CArea
{
public:
	CArea();
	~CArea();
	BOOL DoAreaCalc(AcDbObjectId PolyId, const int AddMode);
	void ClearVertexList();
	void DrawAreaBox();

	tDoubleLinkList<tAREA>	m_AreaList;
		
	CString		 m_lineLayer;
	int			 m_lineColor;
	CString		 m_textLayer;
	int			 m_textColor;
	CString		 m_textStyle;
	double		 m_textHeight;
	int			 m_digitCalc;

private:
	AcDbObjectIdArray			m_ObjectArray;
	tDoubleLinkList<tVERTEX>	m_VertexList;
	tDoubleLinkList<tARC>		m_ArcList;
	
	int			 m_AddMode; // -1·Î ¼³Á¤
	double		 m_Scale;   
	AcGePoint3d	 m_BoxPt;
	double		 m_LengthPolyline;

	void Make2dPolyLineVertexList(const AcDbObject *pObj);
	void Make3dPolyLineVertexList(const AcDbObject *pObj);

	BOOL IsInSidePolyline(AcGePoint3d pt1, AcGePoint3d pt2);
	BOOL IsInSideArc(const AcGePoint3d pc, const AcGePoint3d pt1);
	void CalcArcArea();
	BOOL FindTriangleArea();
	BOOL FindTrapezoidArea();
	BOOL FindRectangleArea();
	void CalcTriangle(AcGePoint3d p1, AcGePoint3d p2, AcGePoint3d p3);
	void CalcRectangle(const AcGePoint3d p1, const AcGePoint3d p2, 
					   const AcGePoint3d p3, const AcGePoint3d p4);
	void DeleteContinuityVertexNode();
	void DeleteEqualVertex();

};

extern CArea gArea;

#endif //__AREA_H__
