#ifndef __CPELEVATORDRAW__H__INCLUDED
#define __CPELEVATORDRAW__H__INCLUDED

//-- by iknow... 2004.01.28 --//
#include "CpWall.h"	
//#include "../CpWindow2/CpWall.h"

class CpElevatorData {
public:
	void Draw();
	
	int		m_nMethod;
	int		m_nDist;
	int		m_nType;
	int		m_nMan;
	int		m_nElevNum;
	int		m_nWidth;
	int		m_nOffset;
	int		m_nInWidth;
	int		m_nInDepth;
	int		m_nOutWidth;
	int		m_nOutDepth;
	int		m_dWallThick;
	
	CString	m_strElevLayer;
	CString	m_strWallLayer;
	int		m_nElevColor;
	int		m_nWallColor;

private:	
	double				m_Size;		   
	AcGePoint3dArray	m_OpenPt;
	AcGePoint3dArray	m_Frame1;      // 첫번째 문틀 좌표
	AcGePoint3dArray	m_Frame2;      // 두번째 문틀 좌표
	AcGePoint3dArray	m_Frame3;      // 고정창 문틀 좌표
	double				m_BaseAng;     // 그려질 각도
	double				m_FrameAng;    // 문틀 각도	
	AcGePoint3d			m_FrameSpt;
	AcGePoint3d			m_FrameEpt;
	AcGePoint3d			m_InsPt;
	CpWall				m_Wall;
	AcDbObjectIdArray	m_objArr;

	BOOL	GetOpenData(AcGePoint3d bspt,AcGePoint3d bept,AcGePoint3d pt,int nOffset);	
	BOOL	GetSimpleOpenData(AcGePoint3d pt);
	BOOL	GetDetailOpenData(AcGePoint3d bspt,AcGePoint3d bept,AcGePoint3d pt,int nOffset);
	void	SetBaseData();
	BOOL	SelectBaseLine(AcGePoint3d& spt,AcGePoint3d& ept);
	void	Translate(double dAng,double dist);
	void	GetFrame();
	void	GetOneFrame(AcGePoint3d& spt,AcGePoint3d& ept,double inAng,AcGePoint3dArray& pa);
	void	DrawFrame();
	void	DrawGuide();
	void	DrawOneGuide(AcGePoint3d& spt,AcGePoint3d& ept,AcGePoint3d& pt);
	void	ElevOneDraw(AcGePoint3d bpt,double dAng);
	void	ElevDrawMain();
	void	ElevDrawMainBox1(AcGePoint3d bpt,AcGePoint3d bpt1,AcGePoint3d bpt2,double dAng);
	void	ElevDrawMainBox2(AcGePoint3d bpt,AcGePoint3d bpt1,AcGePoint3d bpt2,double dAng);
	void	ElevDrawOneBox(AcGePoint3d bpt,double dAng,double dWidth,double dThick);
	void	ElevDrawOneTrunk(AcGePoint3d bpt,double dAng,int tWidth,int tDepth);
	void	ElevDrawOneLine(AcGePoint3d cpt,double thick,double dang);
	void	MakeGroup();
	CString GetGroupName();
	void	ElevDrawWallBox(double nWidth);

};


#endif