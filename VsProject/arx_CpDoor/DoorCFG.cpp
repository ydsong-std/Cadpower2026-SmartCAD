// DoorCFG.cpp

#include "stdafx.h"
//#include "aced.h"
//#include "profileFunc.h"
//#include "CpVersion.h"
#include "adsdlg.h"
//#include "common.h"
#include "DoorCFG.h"


CDoorCFG::CDoorCFG()
{
}

CDoorCFG::~CDoorCFG()
{
}


CDoorCFG& CDoorCFG::operator = (CDoorCFG& cfg)
{
	m_nDetailSimple = cfg.m_nDetailSimple;
	m_nDoorType = cfg.m_nDoorType;
	m_nDoorSize = cfg.m_nDoorSize;
	m_nSillType = cfg.m_nSillType;
	m_nPosition = cfg.m_nPosition;
	m_nPositionValue = cfg.m_nPositionValue;
	m_nMethod = cfg.m_nMethod;
	m_nWallDist = cfg.m_nWallDist;
	m_bFrameCheck = cfg.m_bFrameCheck;
	m_nFrameWidth = cfg.m_nFrameWidth;
	m_nWoodSteel = cfg.m_nWoodSteel;
	m_nFrameType = cfg.m_nFrameType;
	m_bFinishCheck = cfg.m_bFinishCheck;
	m_nFinishWidth = cfg.m_nFinishWidth;
	m_nTrimType = cfg.m_nTrimType;
	m_szDoorLayer = cfg.m_szDoorLayer;
	m_nDoorColor = cfg.m_nDoorColor;
	m_nFrameColor = cfg.m_nFrameColor;
	m_nSillColor = cfg.m_nSillColor;
	m_bCheckPoint = cfg.m_bCheckPoint;

	m_nDatumPoint = cfg.m_nDatumPoint;
	return *this;
}

//-- by iknow... 2003.12.04 --//
//	재실행시 기존 사용값을 볼러올 수 있도록 확장.
void CDoorCFG::saveDoorCFG()
{
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info");	
	_SavePro(_T("DOORCFG"), _T("DetailSimple"), m_nDetailSimple, inifile);	
	_SavePro(_T("DOORCFG"), _T("DoorType"), m_nDoorType, inifile);	
	_SavePro(_T("DOORCFG"), _T("DoorSize"), m_nDoorSize, inifile);	
	_SavePro(_T("DOORCFG"), _T("SillType"), m_nSillType, inifile);	
	_SavePro(_T("DOORCFG"), _T("Position"), m_nPosition, inifile);	
	_SavePro(_T("DOORCFG"), _T("PositionValue"), m_nPositionValue, inifile);	
	_SavePro(_T("DOORCFG"), _T("Method"), m_nMethod, inifile);	
	_SavePro(_T("DOORCFG"), _T("WallDist"), m_nWallDist, inifile);	
	_SavePro(_T("DOORCFG"), _T("FrameCheck"), (bool)m_bFrameCheck, inifile);	// 2007.1 x64 Migration
	_SavePro(_T("DOORCFG"), _T("FrameWidth"), m_nFrameWidth, inifile);	
	_SavePro(_T("DOORCFG"), _T("WoodSteel"), m_nWoodSteel, inifile);	
	_SavePro(_T("DOORCFG"), _T("FrameType"), m_nFrameType, inifile);	
	_SavePro(_T("DOORCFG"), _T("FinishCheck"), (bool)m_bFinishCheck, inifile);	// 2007.1 x64 Migration
	_SavePro(_T("DOORCFG"), _T("FinishWidth"), m_nFinishWidth, inifile);	
	_SavePro(_T("DOORCFG"), _T("TrimType"), m_nTrimType, inifile);	
	_SavePro(_T("DOORCFG"), _T("DoorLayer"), m_szDoorLayer, inifile);	
	_SavePro(_T("DOORCFG"), _T("DoorColor"), m_nDoorColor, inifile);	
	_SavePro(_T("DOORCFG"), _T("FrameColor"),m_nFrameColor, inifile);	
	_SavePro(_T("DOORCFG"), _T("SillColor"), m_nSillColor, inifile);	
	_SavePro(_T("DOORCFG"), _T("CheckPoint"), (bool)m_bCheckPoint, inifile);	// 2007.1 x64 Migration
	_SavePro(_T("DOORCFG"), _T("GapSize"), (int)m_nGapSize, inifile);	  // 2007.1 x64 Migration

	_SavePro(_T("DOORCFG"), _T("DatumPoint"), m_nDatumPoint, inifile);	  // ryu code : 작성시 기준점 옵션
}
void CDoorCFG::loadDoorCFG()
{
	CString inifile = acpxDataLocation(8) + _T("\\CPCFG.info");	
	_LoadPro(_T("DOORCFG"), _T("DetailSimple"), m_nDetailSimple, CDoorCFG::Detail, inifile);	
	_LoadPro(_T("DOORCFG"), _T("DoorType"), m_nDoorType, CDoorCFG::DoorType1, inifile);	
	_LoadPro(_T("DOORCFG"), _T("DoorSize"), m_nDoorSize, 900, inifile);	
	_LoadPro(_T("DOORCFG"), _T("SillType"), m_nSillType, CDoorCFG::Sill, inifile);	
	_LoadPro(_T("DOORCFG"), _T("Position"), m_nPosition, CDoorCFG::Center, inifile);	
	_LoadPro(_T("DOORCFG"), _T("PositionValue"), m_nPositionValue, 0, inifile);	
	_LoadPro(_T("DOORCFG"), _T("Method"), m_nMethod, CDoorCFG::OnePoint, inifile);	
	_LoadPro(_T("DOORCFG"), _T("WallDist"), m_nWallDist, 100, inifile);	
	_LoadPro(_T("DOORCFG"), _T("FrameCheck"), (bool&)m_bFrameCheck, TRUE, inifile);	// 2007.1 x64 Migration
	_LoadPro(_T("DOORCFG"), _T("FrameWidth"), m_nFrameWidth, 120, inifile);	
	_LoadPro(_T("DOORCFG"), _T("WoodSteel"), m_nWoodSteel, CDoorCFG::Wood, inifile);	
	_LoadPro(_T("DOORCFG"), _T("FrameType"), m_nFrameType, CDoorCFG::FrameType1, inifile);	
	_LoadPro(_T("DOORCFG"), _T("FinishCheck"), (bool&)m_bFinishCheck, TRUE, inifile);	// 2007.1 x64 Migration
	_LoadPro(_T("DOORCFG"), _T("FinishWidth"), m_nFinishWidth, 25, inifile);	
	_LoadPro(_T("DOORCFG"), _T("TrimType"), m_nTrimType, CDoorCFG::TrimType1, inifile);	
	TCHAR szTemp[256];	
	setlayer(_T("C07"), szTemp);	
	_LoadPro(_T("DOORCFG"), _T("DoorLayer"), m_szDoorLayer, szTemp, inifile);	
	_LoadPro(_T("DOORCFG"), _T("DoorColor"), (int&)m_nDoorColor, 256, inifile);	 // 2007.1 x64 Migration
	_LoadPro(_T("DOORCFG"), _T("FrameColor"), (int&)m_nFrameColor, 256, inifile);	 // 2007.1 x64 Migration
	_LoadPro(_T("DOORCFG"), _T("SillColor"), (int&)m_nSillColor, 256, inifile);	// 2007.1 x64 Migration
	_LoadPro(_T("DOORCFG"), _T("CheckPoint"), (bool&)m_bCheckPoint, FALSE, inifile);	// 2007.1 x64 Migration
	_LoadPro(_T("DOORCFG"), _T("GapSize"), (int&)m_nGapSize, 0, inifile);	// 2007.1 x64 Migration

	_LoadPro(_T("DOORCFG"), _T("DatumPoint"), m_nDatumPoint, 0, inifile);	// ryu code : 작성시 기준점 옵션
}