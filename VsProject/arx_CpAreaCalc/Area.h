#ifndef __AREA_H__
#define __AREA_H__

//#include "doublelinklist.hpp"	//-- by iknow... 2006.5.22 --//


typedef struct t_vertex {
    AcGePoint3d	pt;
} tVERTEX;

typedef struct t_arc {
    AcGePoint3d p10;
    AcGePoint3d p11;
    double		bulge;
} tARC;

typedef struct t_area {
	CString name;
	int no;
    CString	string;
    double	area;
	AcDbObjectId objectId;
} tAREA;

typedef struct t_selent {
    ads_name  origin;
    ads_name  ename;
    ads_point pt;
    int       flag;
} tSELENT;


/////////////////////////////////////////////////////////////

class CArea
{
public:
	CArea();
	~CArea();
	BOOL DoAreaCalc(AcDbObjectId PolyId, const int AddMode);
	void ClearVertexList();
	void DrawAreaBox();

	int			 m_AddMode;
	double		 m_Scale;
	AcGePoint3d	 m_BoxPt;
	double		 m_LengthPolyline;

private:
	
	tDoubleLinkList<tVERTEX>	m_VertexList;
	tDoubleLinkList<tARC>		m_ArcList;
	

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
