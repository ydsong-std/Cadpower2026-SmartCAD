#ifndef __CPCEILFRAMEDRAW__H__INCLUDED
#define __CPCEILFRAMEDRAW__H__INCLUDED


class CpCeilFrameData {
public:
	int				m_nType;		// 0:목재, 1:철재
	int				m_nDalDist;		// 달대 시작거리
	int				m_nDalOffset;	// 달대 간격
	int				m_nDalThick;	// 두께
	int				m_nDalPos;		// 달대받이 위치(0:왼쪽,1:오른쪽)
	int				m_nDalSize;		// 달대받이 크기
	BOOL			m_bCurLeft;		// 커튼박스 왼쪽 그리기
	BOOL			m_bCurRight;    // 커튼박스 오른쪽 그리기
	int				m_nCurHor;		// 커튼박스 가로
	int				m_nCurVer;		// 커튼박스 세로
	BOOL			m_bCurThick;	// 커튼박스 두께 여부
	int				m_nCurThick;	// 커튼박스 두께
	int				m_nBanPos;		// 반자틀 위치(0:왼쪽,1:오른쪽)
	int				m_nBanSize1;	// 반자틀 크기1
	int				m_nBanSize2;	// 반자틀 크기2
	int				m_nFinThick;	// 마감두께
	
	CString			m_strLayer;     // 레이어
	int				m_nColor;		// 색상
	
	void	Draw();

private:	
	double			m_ceilAng;
	double			m_drawAng;
	AcGePoint3d		m_ceilSpt;
	AcGePoint3d		m_ceilEpt;
	AcGePoint3d		m_dalSpt;
	AcGePoint3d		m_dalEpt;

	BOOL	        m_bDalDraw;

	void DrawCeilFrame(AcGePoint3d spt,AcGePoint3d ept);
	void DrawCurBox(AcGePoint3d spt,AcGePoint3d ept);
	void DrawCurBoxThick(AcGePoint3d pt1,AcGePoint3d pt2,AcGePoint3d pt3,double vang,double hang);
	void DrawDalDae();
	void DrawOneDalDaw(AcGePoint3d dpt);
	void DrawHalfBox(AcGePoint3d bpt,double size,double hang,double vang);
	void GetDalBasePt(AcGePoint3d spt,AcGePoint3d ept,double ang,AcGePoint3d& rpt);
	void DrawBanFrame(AcGePoint3d bpt);
	void DrawCeilLine(AcGePoint3d cspt,AcGePoint3d cept);

};


#endif 
