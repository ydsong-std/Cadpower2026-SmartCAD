// KcPweDraw.h
//

#ifndef __KCPDSWDRAW__H__INCLUDED
#define __KCPDSWDRAW__H__INCLUDED

#include "CpWall.h"

#define SECT_WOOD_WIDTH       70.0
#define SECT_WOOD_THICK       40.0
#define SECT_STEEL_WIDTH      50.0
#define SECT_STEEL_THICK      30.0
#define SECT_TYPE3_THICK      20.0
#define SECT_TYPE4_THICK      24.0
#define SECT_TYPE4_LINE_THICK 10.0
#define DEFAULT_FINNISH_THK   15

class CpSectWindowData {
public:
	int		m_nType;			// 창문종류(0-5)
	int		m_nFrameType;		// 문틀종류(1:wood,1:steel)
	BOOL	m_bSill;			// Sill그리기(On/Off)
	BOOL	m_bWallBreak;		// 벽체선정리
	BOOL    m_bDetail;			// 유리창 표시여부
	int		m_nOffset;		    // 떨어진거리
	int		m_nSize;			// 창문크기
	int		m_nCapDist;			// Cap간격	
	int		m_nFrameWidth1;		// 문틀폭(WOOD)
	int     m_nFrameWidth2;     // 문틀폭(STEEL)
	int     m_nFrameThk;        // 문틀두께
	int     m_nFrameExt;        // 돌출길이
	int     m_nFrameAlign;      // 문틀정렬(0:자동,1:안쪽,2:바깥쪽,3:가운데)
	int     m_nSelect;          // 선택방법(0:단순선택, 1:구체적선택)
	BOOL    m_bCenter;          // 중심선 제외
	CString m_strCenLayer;      // 중심선 레이어
	int     m_nWallType;        // 벽체정리 형태(0-3)
	CString m_strWindowLayer;   // 창문레이어
	int     m_nWindowColor;     // 창문 색상
	int     m_nFrameColor;      // 문틀 색상
	int     m_nSillColor;       // Sill 색상
	
	double	m_HalfSize;			// 한쪽 크기(문,창문)
	int		m_nWinNum;

	void	Draw();
private:	
	double				m_Size;		   // 창문크기
	AcGePoint3dArray	m_OpenPt;
	AcGePoint3dArray	m_Frame1;      // 첫번째 문틀 좌표
	AcGePoint3dArray	m_Frame2;      // 두번째 문틀 좌표
	double				m_BaseAng;     // 그려질 각도
	double				m_FrameAng;    // 문틀 각도
	int					m_nFrameWidth; 
	AcGePoint3d			m_FrameSpt;
	AcGePoint3d			m_FrameEpt;
	CpWall				m_Wall;
	
	void	SetBaseData();
	BOOL	GetPoint3p(AcGePoint3dArray& pa);
	BOOL	GetOneSize();
	void	GetFrame();
	void	CalFrameWidth();
	void	GetOneFrame(AcGePoint3d& spt,AcGePoint3d& ept,double inAng,AcGePoint3dArray& pa);
	void	GetFrameAlignData(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& tspt,AcGePoint3d& tept);
	void	DrawSectFrame();
	void	DrawFrameLine(AcGePoint3dArray& frame,AcGePoint3d& pt);
	void	DrawSill();
	void	DrawWindowType();
	void	GetSectWindowData(double& width, double& thick);
	void	DrawSectOnePart(AcGePoint3d& spt1,AcGePoint3d& ept1,AcGePoint3d& spt2,AcGePoint3d& ept2,
			double width,double thick);
	void	DrawWinBox(AcGePoint3d& spt,double dang);
	void	DrawOpenWindow(AcGePoint3d& spt,AcGePoint3d& ept,double thick,double openAng);
	void	DrawOneWindow(AcGePoint3d& spt,AcGePoint3d& ept,double dang,double width,double thick);
	void	HatchBox(AcGePoint3dArray pa);
	BOOL	GetOpenData(BOOL msgOn=TRUE);
	BOOL	GetSimpleOpenData(BOOL msgOn);
	BOOL	GetDetailOpenData(BOOL msgOn);
	BOOL	SelectBaseLine(AcGePoint3d& spt,AcGePoint3d& ept);
};


#endif 