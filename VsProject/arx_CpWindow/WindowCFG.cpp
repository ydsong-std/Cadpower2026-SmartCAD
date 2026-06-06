// WindowCFG.cpp

#include "stdafx.h"
//#include "profileFunc.h"
//#include "CpVersion.h"
#include "adsdlg.h"
//#include "common.h"
#include "WindowCFG.h"

CWindowCFG::CWindowCFG()
{
}

CWindowCFG::~CWindowCFG()
{
}


CWindowCFG& CWindowCFG::operator = (CWindowCFG& cfg)
{
	//m_nDetailSimple = cfg.m_nDetailSimple;	// Detail/Simple
	m_nWindowType = cfg.m_nWindowType;		// 유형
	m_nSideType = cfg.m_nSideType;			// Side 유형 (유형 7의 경우만)
	m_nTrimType = cfg.m_nTrimType;			// 마구리 정리
	m_nFinishWidth = cfg.m_nFinishWidth;	// Finish Width
	m_bFinishCheck = cfg.m_bFinishCheck;	// Finish Full Size
	m_nOpenSize = cfg.m_nOpenSize;			// Opening Size
	m_nSlideSize = cfg.m_nSlideSize;		// Slide Size
	m_nSlideSize1 = cfg.m_nSlideSize1;		// Slide Size 1
	m_nSlideSize2 = cfg.m_nSlideSize2;		// Slide Size 2
	m_nMethod = cfg.m_nMethod;				// Auto Pick / Base Point
	m_nWallDist = cfg.m_nWallDist;			// 벽끝선에서 거리
	m_nGapSize = cfg.m_nGapSize;			// 벽마구리와 창문틀 Gap Space
	m_nMarginSelect = cfg.m_nMarginSelect;	// Margin Select (벽체중심/위치지정)
	m_nMargin = cfg.m_nMargin;				// Margin
	m_nWoodSize = cfg.m_nWoodSize;			// Wood Size
	m_nSteelSize = cfg.m_nSteelSize;		// Steel Size
	m_bWoodCheck = cfg.m_bWoodCheck;		// Wood Frame Full Size
	m_bSteelCheck = cfg.m_bSteelCheck;		// Steel Frame Full Size
	m_nSillType = cfg.m_nSillType;			// Sill Type
	m_szWindowLayer = cfg.m_szWindowLayer;	// 창문 레이어
	m_nWindowColor = cfg.m_nWindowColor;	// 창문 색상
	m_nFrameColor = cfg.m_nFrameColor;		// 문틀 색상
	m_nSillColor = cfg.m_nSillColor;		// 문턱 색상

	m_nDatumPointType = cfg.m_nDatumPointType; // ryu code : 기준점 옵션
	return *this;
}

void CWindowCFG::saveWindowCFG()
{
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); 
	_SavePro(_T("WINDOWCFG"), _T("DetailSimple"), m_nDetailSimple, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("WindowType"), m_nWindowType, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SideType"), m_nSideType, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("TrimType"), m_nTrimType, inifile); 	
	_SavePro(_T("WINDOWCFG"), _T("FinishWidth"), m_nFinishWidth, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("FinishCheck"), m_bFinishCheck, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("OpenSize"), m_nOpenSize, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SlideSize"), m_nSlideSize, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SlideSize1"), m_nSlideSize1, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SlideSize2"), m_nSlideSize2, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("Method"), m_nMethod, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("WallDist"), m_nWallDist, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("GapSize"), (int)m_nGapSize, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("MarginSelect"), m_nMarginSelect, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("Margin"), m_nMargin, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("WoodSize"), m_nWoodSize, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SteelSize"), m_nSteelSize, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("WoodCheck"), m_bWoodCheck, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SteelCheck"), m_bSteelCheck, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SillType"), m_nSillType, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("WindowLayer"), m_szWindowLayer, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("WindowColor"), (int)m_nWindowColor, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("FrameColor"), (int)m_nFrameColor, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("SillColor"), (int)m_nSillColor, inifile); 
	_SavePro(_T("WINDOWCFG"), _T("CheckPoint"), m_bCheckPoint, inifile); 

	_SavePro(_T("WINDOWCFG"), _T("DatumPointType"), m_nDatumPointType, inifile); 
}

void CWindowCFG::loadWindowCFG()
{
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info"); 
	_LoadPro(_T("WINDOWCFG"), _T("DetailSimple"), m_nDetailSimple, CWindowCFG::Detail, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("WindowType"), m_nWindowType, CWindowCFG::WindowType1, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SideType"), m_nSideType, CWindowCFG::LeftSide, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("TrimType"), m_nTrimType, CWindowCFG::TrimType1, inifile);	 
	_LoadPro(_T("WINDOWCFG"), _T("FinishWidth"), m_nFinishWidth, 25, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("FinishCheck"), m_bFinishCheck, TRUE, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("OpenSize"), m_nOpenSize, 1200, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SlideSize"), m_nSlideSize, 600, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SlideSize1"), m_nSlideSize1, 300, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SlideSize2"), m_nSlideSize2, 300, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("Method"), m_nMethod, CWindowCFG::AutoPick, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("WallDist"), m_nWallDist, 500, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("GapSize"), (int&)m_nGapSize, 0, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("MarginSelect"), m_nMarginSelect, CWindowCFG::Center, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("Margin"), m_nMargin, 0, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("WoodSize"), m_nWoodSize, 100, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SteelSize"), m_nSteelSize, 80, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("WoodCheck"), m_bWoodCheck, FALSE, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SteelCheck"), m_bSteelCheck, FALSE, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SillType"), m_nSillType, CWindowCFG::Sill, inifile); 
	TCHAR szTemp[256]; 
	setlayer(_T("C07"), szTemp); 
	_LoadPro(_T("WINDOWCFG"), _T("WindowLayer"), m_szWindowLayer, szTemp, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("WindowColor"), (int&)m_nWindowColor, 256, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("FrameColor"), (int&)m_nFrameColor, 256, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("SillColor"), (int&)m_nSillColor, 256, inifile); 
	_LoadPro(_T("WINDOWCFG"), _T("CheckPoint"), m_bCheckPoint, FALSE, inifile); 

	_LoadPro(_T("WINDOWCFG"), _T("DatumPointType"), m_nDatumPointType, FALSE, inifile); 
}