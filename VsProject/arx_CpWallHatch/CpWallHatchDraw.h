#ifndef __CPWALLHATCHDRAW__H__INCLUDED
#define __CPWALLHATCHDRAW__H__INCLUDED


#define MAX_WALL_WIDTH 600

class CpWallHatchData {
public:
	void Draw();	
	
	double		m_dScale;
	CObList		m_hatchList;	

private:	
	int				 m_nWallLines;
	int				 m_nWallCount;
	CStringList		 m_wallLayerList;
	int				 m_nInsulType;
	double			 m_dInsulOffset;
	double			 m_dInsulRadius;
	AcGePoint3dArray m_insPointArr;
	AcGeDoubleArray  m_insBulgeArr;
	BOOL			 m_bInsulData;	
	AcGePoint3d		 m_ptTemp;
	
	AcDbVoidPtrArray m_tempArr;

	void	DrawWallHatch(AcGePoint3dArray pa,AcGeDoubleArray bulArr);
	void	AddWallLayer(CString strCode);
	int		CheckArcSide(AcGePoint3d pt1,AcGePoint3d pt2,double bul,AcGePoint3d tpt);
	AcDbPolyline* CreateTempPolyline(AcGePoint3dArray ptArr,AcGeDoubleArray bulArr);
	AcDbPolyline* OffsetEntity(AcDbPolyline* pPline,double dist,int side);
	BOOL	GetWallOffsetInfo(AcGePoint3d pt,double ang,AcGePoint3dArray& offsetPointArr);
	BOOL	SelWallEntList(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3dArray& offsetPointArr);
	BOOL	CheckSelCurve(AcDbEntity* pBaseEntity,AcGePoint3d spt,AcGePoint3d ept,AcGePoint3d& rpt);
	void	GetCheckInfo(AcGePoint3d spt,AcGePoint3d ept,double bulge,AcGePoint3d& mpt,double& cang);
	void	SortPoints(AcGePoint3dArray& ptArr,AcGePoint3d bspt);
	void	GetOneGroup(AcDbObjectIdArray wallArr,int nPos,AcDbObjectIdArray& oneArr);
	void	DrawHatch(AcDbPolyline* pPoly1,AcDbPolyline* pPoly2,CString strHatchName,CString strLayer,int nColor,double scale,AcGePoint3d pt1,AcGePoint3d pt2);
	BOOL	GetHatchInfo(int nIndex,CString& strHatchName,CString& strLayer,int& nColor,double& scale);
	BOOL	GetCurvePoint(AcDbObjectId eid,AcGePoint3d bpt,AcGePoint3d& spt,AcGePoint3d& ept);
	void	DrawInsul(AcDbPolyline* pPoly1,AcDbPolyline* pPoly2,CString strLayer,int nColor,AcGePoint3d pt1,AcGePoint3d pt2);
	void	DrawLineInsul(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2);	
	void	GetInsulData();	
	void	GetBoxData(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2, AcGePoint3d box[4]);
	BOOL	CheckInters(AcGePoint3d bspt,AcGePoint3d bept,AcGePoint3d pt1,AcGePoint3d pt2,int mode,double bulge,
			AcGePoint3d& rpt,double& rbulge);

	
	void	GetPointArray(AcDbPolyline* pPoly,AcGePoint3dArray& pa,AcGeDoubleArray& bul);	
	void	ResetFirstPoint(AcDbPolyline* pPoly,AcGePoint3d bpt,AcGePoint3dArray& pa,AcGeDoubleArray& bul);
	void	ResetLastPoint(AcDbPolyline* pPoly,AcGePoint3d bpt,AcGePoint3dArray& pa,AcGeDoubleArray& bul);
	void	ResetPoint(AcGePoint3dArray& pa,int ss,int ee,int pos,AcGePoint3d pt);
	void	SwapPoint(AcGePoint3d& spt,AcGePoint3d& ept);
	void	CalInsulSeg(AcGePoint3d bspt,double dang,double hang,double thick,int side,
			AcGePoint3dArray& ptArr,AcGeDoubleArray& bulArr);	
	double	GetTagentAngle(AcGePoint3d cpt1,AcGePoint3d cpt2,double radius);
	double	GetIncAngle(double radius,double dist);
	void	DrawArcInsul(AcGePoint3d spt1,AcGePoint3d ept1,AcGePoint3d spt2,AcGePoint3d ept2,double bulge);
	void	CalArcInsulSeg(AcGePoint3d cpt,double brad,AcGePoint3d bspt,double bang,double hang,double nang,double thick,
			int side,AcGePoint3dArray& ptArr,AcGeDoubleArray& bulArr);
	void	GetInsulSegInfo(AcGePoint3d cpt1,AcGePoint3d cpt2,double radius,double hang1,double hang2,int side,
			AcGePoint3dArray& ptArr,AcGeDoubleArray& bulArr);
	void	TrimLeftPolyline(AcGePoint3dArray pa,AcGeDoubleArray bul,AcGePoint3d bspt,AcGePoint3d bept,
			AcGePoint3dArray& npa,AcGeDoubleArray& nbul);									   
	void	TrimRightPolyline(AcGePoint3dArray pa,AcGeDoubleArray bul,AcGePoint3d bspt,AcGePoint3d bept,
			AcGePoint3dArray& npa,AcGeDoubleArray& nbul);									   

};


#endif