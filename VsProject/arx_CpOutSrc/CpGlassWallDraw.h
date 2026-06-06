#ifndef __CPGLASSWALLDRAW__H__INCLUDED
#define __CPGLASSWALLDRAW__H__INCLUDED


class CpGlassWallData {
public:
	int				m_nType;			// 0:커튼월, 1:강화유리벽, 2:칸막이벽
	int				m_nDrawPos;			// 그릴위치(0:왼쪽, 1:가운데, 2:오른쪽)
	int				m_nFrameMode;		// 0: 간격,1:갯수
	int				m_nFrameOffset;		// Frame 간격
	int				m_nFrameNum;		// Frame 갯수
	int				m_nFrameThick;		// Frame 두께
	int				m_nFrameWidth;		// Frame 폭
	int				m_nFrameType;		// 0: 철재,1:목재
	int				m_nWinAlign;		// 창문 위치
	int				m_nDrawType;		// 그리기 방법(0:점선택, 1:객체 선택)
	int				m_nDetail;			// 0: 단순, 1:상세
	int				m_nPanThick;		// 판두께
	BOOL			m_bSill;			// Sill 그리기

	CString			m_strGlassLayer;
	CString			m_strFrameLayer;
	CString			m_strSillLayer;
	int				m_nGlassColor;
	int				m_nFrameColor;
	int				m_nSillColor;	

	void Draw();
	void GetGrColor();
	
private:	
	int				m_gFrameColor;
	int				m_gGlassColor;
	int				m_gSillColor;

	void			PointMode();
	void			SelectMode();
	void			DrawWallLine(AcGePoint3dArray pa,AcDbIntArray modeArr,AcGeDoubleArray valArr,int mode);	
	void			ResetPoint(AcGePoint3d bpt,AcGePoint3d& pt);
	BOOL			GetDistInfo();
	void			DrawOneWall(AcGePoint3d bspt,AcGePoint3d bept,int distMode,double val,int mode);
	void			DrawFrameBox(AcGePoint3d bpt,double dang,int mode,AcGePoint3d& mrpt);
	void			DrawFrameBox(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,
					AcGePoint3d pt4,AcGePoint3d pt5,AcGePoint3d pt6,int mode);
	void			DrawSillLine(AcGePoint3d bsp,AcGePoint3d bep,double dang,int mode);
	AcDbObjectId	AddEntity(AcDbCurve* pCurve,AcDbCurve* pBaseCurve);
	void			GetOffsetPoint(AcGePoint3dArray pa,double dist,AcGePoint3dArray& rpa);
	void			DrawFrameLine(AcGePoint3d bpt,double dang,int mode);
	void			DrawInGlassLine(AcGePoint3d bsp,AcGePoint3d bep,double dang,int mode);
	void			DrawOutGlassLine(AcGePoint3dArray lpa,AcGePoint3dArray rpa,int mode);
	void			DrawOnePolyline(AcGePoint3dArray pa,int gColor,BOOL closed,int mode);
	int				GetLayerColor(CString& strLayer);
	void			GetBasePoint(AcGePoint3d lspt,AcGePoint3d lept,AcGePoint3d rspt,AcGePoint3d rept,
					double iang,double dang,AcGePoint3d& rpt);
	void			GetAngleArr(AcGePoint3dArray pa,AcGeDoubleArray& angArr);
	BOOL			GetPolyPoints(AcDbObjectId eid,AcGePoint3dArray& pa);
};


#endif // __KCDOORELEVDRAW__H__INCLUDED