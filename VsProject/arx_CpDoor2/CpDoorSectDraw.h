// KcPweDraw.h
//

#ifndef __KCDOORSECTDRAW__H__INCLUDED
#define __KCDOORSECTDRAW__H__INCLUDED

//-- by iknow... 2004.01.28 --//
#include "CpWall.h"	
//#include "../CpWindow2/CpWall.h"


#define DEFAULT_FINNISH_THK   15
#define FRAME_EXT_WID   45
#define FRAME_EXT_THK   15
#define SECT_TYPE3_THICK 20

class CpDoorSectData {
public:
	int     m_nOffset;          // 떨어진거리
	int     m_nSize;            // 문크기
	int     m_nCapDist;         // Cap 간격
	int     m_nFrameWidth;      // 문틀폭
	int     m_nFrameThk;        // 문틀두께
	int     m_nFrameExt;        // 돌출길이
	int     m_nFrameAlign;      // 문틀정렬
	BOOL	m_bBottomFrame;		// 바닥 문틀 그리기
	BOOL	m_bSill;			// Sill그리기
    BOOL    m_bWallBreak;       // 벽체선 정리
	int     m_nSelect;          // 선택방법(0:1점, 1:3점)
	BOOL    m_bCenter;          // 중심선 제외
	CString m_strCenLayer;      // 중심선 레이어
	BOOL    m_bHand;            // 손잡이 그리기(TRUE/FALSE)(단면문)
	int     m_nHandPos;         // 손잡이 위치(단면문)	
	BOOL	m_bFix;				// 고정창 그리기
	int		m_nFixHeight;		// 고정창 높이
	int     m_nWallType;        // 벽체정리 형태
	int     m_nFrameType;       // 문틀 형태	
	CString m_strDoorLayer;     // 문 레이어
	int     m_nDoorColor;       // 문색상
	int     m_nFrameColor;      // 문틀 색상
	int     m_nSillColor;       // Sill 색상
	
	void	Draw();
private:	

	double				m_Size;		   // 창문크기
	AcGePoint3dArray	m_OpenPt;
	AcGePoint3dArray	m_Frame1;      // 첫번째 문틀 좌표
	AcGePoint3dArray	m_Frame2;      // 두번째 문틀 좌표
	AcGePoint3dArray	m_Frame3;      // 고정창 문틀 좌표
	double				m_BaseAng;     // 그려질 각도
	double				m_FrameAng;    // 문틀 각도	
	AcGePoint3d			m_FrameSpt;
	AcGePoint3d			m_FrameEpt;
	CpWall				m_Wall;
	
	void	SetBaseData();
	BOOL	GetPoint3p(AcGePoint3dArray& pa);	
	void	GetFrame();
	void	CalFrameWidth();
	void	GetOneFrame(AcGePoint3d& spt,AcGePoint3d& ept,double inAng,AcGePoint3dArray& pa,int nFrameType);
	void	GetFrameAlignData(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& tspt,AcGePoint3d& tept);
	void	DrawSectFrame();
	void	DrawFrameLine(AcGePoint3dArray& frame,AcGePoint3d& pt);
	void	DrawSill();
	void	DrawDoorType();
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
	void	DrawSectLine();
	void	DrawSectDoorHand(AcGePoint3d& bpt,double dang);

};


#endif // __KCDOORELEVDRAW__H__INCLUDED