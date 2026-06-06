// KcPweDraw.h
//

#ifndef __CPWALL__H__INCLUDED
#define __CPWALL__H__INCLUDED

#define MAX_WALL_WIDTH 600

struct WallOpenTrim {
	ads_real opensize;
	short method;
	ads_real autowid;
	short sill;
	short trimtype;
	ads_real trimwidth;
};

class CpWall {
public:
	CpWall();
	~CpWall();

	void				SetCenter(BOOL bCenter){ m_bCenter=bCenter;};
	void				SetCenLayer(CString szLayer){ m_strCenLayer=szLayer;};
	void				SetOpenSize(double dSize){ m_Size=dSize;};
	void				SetWallOpenType(int nType){ m_nWallType=nType;};
	void				SetCapDist(int nDist){ m_nCapDist=nDist;};
	void				SetOffset(int nOffset) { m_nOffset=nOffset;};
	AcGePoint3d			GetBasePt(){return m_BasePt;};
	double				GetThick(){ return m_WallThick;};
	double				GetAngle(){ return m_WallAng;};
	double				GetLength(){ return m_WallLength;};
	AcGePoint3dArray	GetOpenPt(){ return m_OpenPt;};
	BOOL				GetWallInfo(AcGePoint3d pt);
	BOOL				OpenWall();
	void				SetBaseLineInfo(AcGePoint3d spt,AcGePoint3d ept);
	void				Translate(double dAng,double dist);
	void				AddWallLayer(CString strLayer){ m_wallLayerList.AddTail(strLayer);};
private:	
	BOOL				m_bCenter;
	CString				m_strCenLayer;
	double				m_WallAng;
	double				m_WallThick;
	AcDbObjectIdArray	m_wallArr;
	AcGePoint3d			m_BasePt;
	double				m_Size;      // Open Size
	AcGePoint3dArray	m_OpenPt;
	int					m_nWallType;
	int					m_nCapDist;
	AcGePoint3d			m_BaseSpt;
	AcGePoint3d			m_BaseEpt;
	BOOL				m_bDetail;
	int					m_nOffset;
	double				m_WallLength;
	CStringList			m_wallLayerList;

 
	BOOL	SelLineList(TCHAR* szOption,AcGePoint3d pt1,AcGePoint3d pt2,AcDbObjectIdArray& idArr); 
	BOOL	GetNearWall(AcDbObjectIdArray& idArr,AcGePoint3d& pt,AcGePoint3d& rpt,double& ang);
	void	SortLines(AcDbObjectIdArray& idArr,AcGePoint3d& spt,AcGePoint3d& ept);
	void	GetBaseMidData(AcGePoint3d& pt,AcGePoint3d& spt,AcGePoint3d& ept);
	BOOL	CalBasePt(AcGePoint3d& pt);
	void	GetMidData(AcGePoint3d& pt,AcGePoint3d& spt,AcGePoint3d& ept);
	void	IntPoints(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3dArray& pa);
	BOOL	GetModulePath(TCHAR * strPath); 
};


#endif 