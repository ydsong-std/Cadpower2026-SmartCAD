#pragma once
# include "StdAfx.h"

class CStdSheetData
{
public:
	int          m_iPaper;   // 0:A0,1:A1,2:A2,3:A3
	int          m_sheetDir; // 0:Vertical,1:Horizontal
	double       m_dScale;
	
	CString      m_prjName;          // 프로젝트 명
	CString      m_prjCode;          // 프로젝트 코드
	CString      m_subject;          // 전문분야
	CString      m_phase;            // 설계단계
	CString      m_client;           // 건축주
	CString      m_office;           // 설계사무소
	CString      m_appClient;        // 건축주 승인
	CString      m_approved;         // 승인
	CString      m_appDate;          // 최종 승인 날짜
	CString      m_chk1;             // 검토-1
	CString      m_chk2;             // 검토-2
	CString      m_drawn;            // 작성
	CString      m_consultant;       // 협력업체
	CString      m_dwgTitle;         // 도면명
	CString      m_scale;            // 축척 (도면상 축척)
	CString      m_sheetNum;         // 편철번호
	CString      m_dwgNum;           // 도면번호
public:
	CStdSheetData()
	{
		m_iPaper     = 3;
		m_sheetDir   = 0;
		m_dScale      = 100.0;

		m_prjName    = _T("");
		m_prjCode    = _T("");
		m_subject    = _T("");
		m_phase      = _T("");
		m_client     = _T("");
		m_office     = _T("");
		m_appClient  = _T("");
		m_approved   = _T("");
		m_appDate    = _T("");
		m_chk1       = _T("");
		m_chk2       = _T("");
		m_drawn      = _T("");
		m_consultant = _T("");
		m_dwgTitle   = _T("");
		m_scale      = _T("");
		m_sheetNum   = _T("");
		m_dwgNum     = _T("");
	}

	CStdSheetData(AcDbObjectId sheetID)
	{
		RgBlockAttr blkAttr(sheetID, true);

		blkAttr.GetData(_T("212"), m_prjName);
		blkAttr.GetData(_T("211"), m_prjCode);
		blkAttr.GetData(_T("215"), m_subject);
		blkAttr.GetData(_T("214"), m_phase);
		blkAttr.GetData(_T("201"), m_client);
		blkAttr.GetData(_T("202"), m_office);	 
		blkAttr.GetData(_T("309"), m_appClient);
		blkAttr.GetData(_T("306"), m_approved);
		blkAttr.GetData(_T("302"), m_appDate);
		blkAttr.GetData(_T("304"), m_chk1);
		blkAttr.GetData(_T("305"), m_chk2);
		blkAttr.GetData(_T("303"), m_drawn);
		blkAttr.GetData(_T("308"), m_consultant);
		blkAttr.GetData(_T("222"), m_dwgTitle);
		blkAttr.GetData(_T("223"), m_scale);
		blkAttr.GetData(_T("226"), m_sheetNum);
		blkAttr.GetData(_T("221"), m_dwgNum);
	}

	BOOL Load()	
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("STDTOOL_SHEETDATA");
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));

		_LoadPro(section, _T("I_PAPER"), m_iPaper, m_iPaper, inifile);
		_LoadPro(section, _T("I_SHEETDIR"), m_sheetDir, m_sheetDir, inifile);
		_LoadPro(section, _T("D_SCALE"), m_dScale, m_dScale, inifile);

		_LoadPro(section, _T("S_PRJNAME"), m_prjName, m_prjName, inifile);
		_LoadPro(section, _T("S_PRJCODE"), m_prjCode, m_prjCode, inifile);
		_LoadPro(section, _T("S_SUBJECT"), m_subject, m_subject, inifile);
		_LoadPro(section, _T("S_PHASE"), m_phase, m_phase, inifile);
		_LoadPro(section, _T("S_CLIENT"), m_client, m_client, inifile);
		_LoadPro(section, _T("S_OFFICE"), m_office, m_office, inifile);
		_LoadPro(section, _T("S_APPCLIENT"), m_appClient, m_appClient, inifile);
		_LoadPro(section, _T("S_APPROVED"), m_approved, m_approved, inifile);
		_LoadPro(section, _T("S_APPDATE"), m_appDate, m_appDate, inifile);
		_LoadPro(section, _T("S_CHK1"), m_chk1, m_chk1, inifile);
		_LoadPro(section, _T("S_CHK2"), m_chk2, m_chk2, inifile);
		_LoadPro(section, _T("S_DRAWN"), m_drawn, m_drawn, inifile);
		_LoadPro(section, _T("S_CONSULTANT"), m_consultant, m_consultant, inifile);
		_LoadPro(section, _T("S_DWGTITLE"), m_dwgTitle, m_dwgTitle, inifile);
		_LoadPro(section, _T("S_SCALE"), m_scale, m_scale, inifile);
		_LoadPro(section, _T("S_SHEETNUM"), m_sheetNum, m_sheetNum, inifile);
		_LoadPro(section, _T("S_DWGNUM"), m_dwgNum, m_dwgNum, inifile);
		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("STDTOOL_SHEETDATA");
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));

		_SavePro(section, _T("I_PAPER"), m_iPaper, inifile);
		_SavePro(section, _T("I_SHEETDIR"), m_sheetDir, inifile);
		_SavePro(section, _T("D_SCALE"), m_dScale, inifile);

		_SavePro(section, _T("S_PRJNAME"), m_prjName, inifile);
		_SavePro(section, _T("S_PRJCODE"), m_prjCode, inifile);
		_SavePro(section, _T("S_SUBJECT"), m_subject, inifile);
		_SavePro(section, _T("S_PHASE"), m_phase, inifile);
		_SavePro(section, _T("S_CLIENT"), m_client, inifile);
		_SavePro(section, _T("S_OFFICE"), m_office, inifile);
		_SavePro(section, _T("S_APPCLIENT"), m_appClient, inifile);
		_SavePro(section, _T("S_APPROVED"), m_approved, inifile);
		_SavePro(section, _T("S_APPDATE"), m_appDate, inifile);
		_SavePro(section, _T("S_CHK1"), m_chk1, inifile);
		_SavePro(section, _T("S_CHK2"), m_chk2, inifile);
		_SavePro(section, _T("S_DRAWN"), m_drawn, inifile);
		_SavePro(section, _T("S_CONSULTANT"), m_consultant, inifile);
		_SavePro(section, _T("S_DWGTITLE"), m_dwgTitle, inifile);
		_SavePro(section, _T("S_SCALE"), m_scale, inifile);
		_SavePro(section, _T("S_SHEETNUM"), m_sheetNum, inifile);
		_SavePro(section, _T("S_DWGNUM"), m_dwgNum, inifile);

		return TRUE;
	}
};

class CLegalLayerName
{
public:
	static CString SheetName()           { return CString(_T("AA-BORD")); }
	static CString LandBorderName()      { return CString(_T("AA-STXM-STEB")); }
	static CString RealLandAreaName()    { return CString(_T("AA-STXM-STER")); }
	static CString ExceptedAreaName()    { return CString(_T("AA-STXM-SEXC")); }
	static CString RoadName()            { return CString(_T("AA-STMX-ROAD")); }
	static CString CenterRoadName()      { return CString(_T("AA-STMX-RCEN")); }
	static CString ArchName()            { return CString(_T("AA-STMX-ARCH")); }
	static CString CenterOutlineName()   { return CString(_T("AA-STMX-BLDG")); }
	static CString OutlineName()         { return CString(_T("AA-STMX-BDOL")); }
	static CString PublicAreaName()      { return CString(_T("AA-STMX-PUBS")); }
	static CString DistToArchName()      { return CString(_T("AA-STMX-BTBA")); }
	static CString DistToLandBorderName(){ return CString(_T("AA-STMX-BTBL")); }
	static CString LandscapeAreaName()   { return CString(_T("AA-STMX-LNDO")); }
	static CString FloorName()           { return CString(_T("AA-AXIS-FARA")); }

	static void GetStdLayerList(CStringArray& cstrArr) {
		cstrArr.Add(CString(_T("AA-STXM-STEB")));
		cstrArr.Add(CString(_T("AA-STXM-STER")));
		cstrArr.Add(CString(_T("AA-STXM-SEXC")));
		cstrArr.Add(CString(_T("AA-STMX-ROAD")));
		cstrArr.Add(CString(_T("AA-STMX-RCEN")));
		cstrArr.Add(CString(_T("AA-STMX-ARCH")));
		cstrArr.Add(CString(_T("AA-STMX-BLDG")));
		cstrArr.Add(CString(_T("AA-STMX-BDOL")));
		cstrArr.Add(CString(_T("AA-STMX-PUBS")));
		cstrArr.Add(CString(_T("AA-STMX-BTBA")));
		cstrArr.Add(CString(_T("AA-STMX-BTBL")));
		cstrArr.Add(CString(_T("AA-STMX-LNDO")));
		cstrArr.Add(CString(_T("AA-AXIS-FARA")));
	}

	static CString GetStdLayerDesc(CString layerName) {
		if(layerName == _T("AA-STXM-STEB"))      return CString(_T("대지 경계선"));
		else if(layerName == _T("AA-STXM-STER")) return CString(_T("실사용 대지면적"));
		else if(layerName == _T("AA-STXM-SEXC")) return CString(_T("제외 면적선"));
		else if(layerName == _T("AA-STMX-ROAD")) return CString(_T("도로선"));
		else if(layerName == _T("AA-STMX-RCEN")) return CString(_T("도로 중심선"));
		else if(layerName == _T("AA-STMX-ARCH")) return CString(_T("건축선"));
		else if(layerName == _T("AA-STMX-BLDG")) return CString(_T("건물 외곽 중심선"));
		else if(layerName == _T("AA-STMX-BDOL")) return CString(_T("건물 외곽선"));
		else if(layerName == _T("AA-STMX-PUBS")) return CString(_T("공개공지 면적"));
		else if(layerName == _T("AA-STMX-BTBA")) return CString(_T("건축선과의 이격거리"));
		else if(layerName == _T("AA-STMX-BTBL")) return CString(_T("인접 대지 경계선과의 거리"));
		else if(layerName == _T("AA-STMX-LNDO")) return CString(_T("조경 면적"));
		else if(layerName == _T("AA-AXIS-FARA")) return CString(_T("층별(바닥) 면적"));
		else return CString(_T(""));
	}
};

class CLegalityAreaOption
{
public:
	CString         m_levelCode;        // 조경면적 층
	bool            m_bMultiBuild;      // 다수 동 여부
	int             m_buildStart;       // 시작 동
	int             m_buildEnd;         // 마지막 동
	bool            m_bMultiFloor;      // 다수 층 여부
	CString         m_levelStartCode;   // 시작 층 구분
	int             m_levelStartFloor;  // 시작 층 번호
	CString         m_levelEndCode;     // 마지막 층 구분
	int             m_levelEndFloor;    // 마지막 층 번호
	CString         m_floorCode;        // 면적 구분
public:
	CLegalityAreaOption()
	{
		m_levelCode = _T("F");
		m_bMultiBuild = false;
		m_buildStart = 0;
		m_buildEnd = 0;
		m_bMultiFloor = false;
		m_levelStartCode = _T("F");
		m_levelStartFloor = 0;
		m_levelEndCode = _T("R");
		m_levelEndFloor = 0;
		m_floorCode = _T("A");
	}

	BOOL Load()	
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("STDTOOL_LEGALOPTION");
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));

		_LoadPro(section, _T("S_LEVELCODE"), m_levelCode, m_levelCode, inifile);
		_LoadPro(section, _T("B_MULTIBUILD"), m_bMultiBuild, m_bMultiBuild, inifile);
		_LoadPro(section, _T("I_BUILDSTART"), m_buildStart, m_buildStart, inifile);
		_LoadPro(section, _T("I_BUILDEND"), m_buildEnd, m_buildEnd, inifile);
		_LoadPro(section, _T("B_MULTIFLOOR"), m_bMultiFloor, m_bMultiFloor, inifile);
		_LoadPro(section, _T("S_LEVELSTARTCODE"), m_levelStartCode, m_levelStartCode, inifile);
		_LoadPro(section, _T("I_LEVELSTARTFLOOR"), m_levelStartFloor, 1, inifile); // 층 정보 없으면 시작층은 무조건 1층부터
		_LoadPro(section, _T("S_LEVELENDCODE"), m_levelEndCode, m_levelEndCode, inifile);
		_LoadPro(section, _T("I_LEVELENDFLOOR"), m_levelEndFloor, m_levelEndFloor, inifile);
		_LoadPro(section, _T("S_FLOORCODE"), m_floorCode, m_floorCode, inifile);

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("STDTOOL_LEGALOPTION");
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));

		_SavePro(section, _T("S_LEVELCODE"), m_levelCode, inifile);
		_SavePro(section, _T("B_MULTIBUILD"), m_bMultiBuild, inifile);
		_SavePro(section, _T("I_BUILDSTART"), m_buildStart, inifile);
		_SavePro(section, _T("I_BUILDEND"), m_buildEnd, inifile);
		_SavePro(section, _T("B_MULTIFLOOR"), m_bMultiFloor, inifile);
		_SavePro(section, _T("S_LEVELSTARTCODE"), m_levelStartCode, inifile);
		_SavePro(section, _T("I_LEVELSTARTFLOOR"), m_levelStartFloor, inifile);
		_SavePro(section, _T("S_LEVELENDCODE"), m_levelEndCode, inifile);
		_SavePro(section, _T("I_LEVELENDFLOOR"), m_levelEndFloor, inifile);
		_SavePro(section, _T("S_FLOORCODE"), m_floorCode, inifile);

		return TRUE;
	}
};