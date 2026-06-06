#ifndef __TOOLS_MANAGER_H__
#define __TOOLS_MANAGER_H__

#include "resource.h"

class CloudeData
{
public:
	int          m_iType;    //0:A, 1:B
	double		  m_ArcDir;
	BOOL         m_bChkNum;
	CString		  m_Num;
	BOOL         m_bHold;
	double		  m_HoldTextSize;

	CString		  m_Layer;
	CString		  m_TextStyle;
	int          m_Color;

public:
	CloudeData(){
		m_iType = 0;
		m_ArcDir = 1000;
		m_bChkNum = TRUE;
		m_Num = _T("1");
		m_bHold = FALSE;
		m_HoldTextSize = 3.0;
		m_Layer = _T("0");
		m_TextStyle = _T("돋움체");
		m_Color = 7;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("TOOLS_CLOUDEDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("I_TYPE"), m_iType, m_iType, inifile);	
		_LoadPro(section, _T("D_ARCDIR"), m_ArcDir, m_ArcDir, inifile);	
		_LoadPro(section, _T("B_CHKNUM"), m_bChkNum, m_bChkNum, inifile);	
		_LoadPro(section, _T("S_NUM"), m_Num, m_Num, inifile);	
		_LoadPro(section, _T("B_HOLD"), m_bHold, m_bHold, inifile);	
		_LoadPro(section, _T("D_HOLDTEXTSIZE"), m_HoldTextSize, m_HoldTextSize, inifile);

		_LoadPro(section, _T("S_LAYER"), m_Layer, m_Layer, inifile);	
		_LoadPro(section, _T("S_TEXTSTYLE"), m_TextStyle, m_TextStyle, inifile);
		_LoadPro(section, _T("I_COLOR"), m_Color, m_Color, inifile);

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("TOOLS_CLOUDEDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("I_TYPE"), m_iType, inifile);	
		_SavePro(section, _T("D_ARCDIR"), m_ArcDir, inifile);	
		_SavePro(section, _T("B_CHKNUM"), m_bChkNum, inifile);	
		_SavePro(section, _T("S_NUM"), m_Num, inifile);	
		_SavePro(section, _T("B_HOLD"), m_bHold, inifile);	
		_SavePro(section, _T("D_HOLDTEXTSIZE"), m_HoldTextSize, inifile);	

		_SavePro(section, _T("S_LAYER"), m_Layer, inifile);	
		_SavePro(section, _T("S_TEXTSTYLE"), m_TextStyle, inifile);
		_SavePro(section, _T("I_COLOR"), m_Color, inifile);

		return TRUE;
	}
};

class StpData
{
public:
	double		  m_DetVal;
	double		  m_DistGap;

public:
	StpData(){
		m_DetVal = 1.0;
		m_DistGap = 500;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("TOOLS_SPLINETOPLINE");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("D_DETVAL"), m_DetVal, m_DetVal, inifile);	
		_LoadPro(section, _T("D_DISTGAP"), m_DistGap, m_DistGap, inifile);	

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("TOOLS_SPLINETOPLINE");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("D_DETVAL"), m_DetVal, inifile);	
		_SavePro(section, _T("D_DISTGAP"), m_DistGap, inifile);	

		return TRUE;
	}
};

class MulDistData
{
public:
	double		  m_txtHeight;
	int		      m_digit;

public:
	MulDistData(){
		m_txtHeight = 3.0;
		m_digit = 1;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("TOOLS_MULTIDIST");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("D_TXTHEIGHT"), m_txtHeight, m_txtHeight, inifile);	
		_LoadPro(section, _T("D_DIGIT"), m_digit, m_digit, inifile);	

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("TOOLS_MULTIDIST");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("D_TXTHEIGHT"), m_txtHeight, inifile);	
		_SavePro(section, _T("D_DIGIT"), m_digit, inifile);	

		return TRUE;
	}
};


class UpdData
{
public: 
	BOOL    m_Type;		//0=면적표, 1=실명
	
	CString m_AS_Name;	//면적표의 실명
	double  m_AS_Area1; //면적표의 면적(m2)
	double  m_AS_Area2; //면적표의 면적(평)

	CString m_SN_Name;	//실명의 실명
	
	double  m_TSize;	//문자 크기
	CString m_TStyle;	//문자 유형
	CString m_TLayer;	//문자 레이어
	double  m_SSizeW;	//셀 가로 크기
	double  m_SSizeH;	//셀 세로 크기
	CString m_SLayer;	//셀 레이어 

	int		m_TPCS;		//소수점 자리수;

	void Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	
		
		_LoadPro(_T("UPD_NEW_DATA"), _T("TYPE"), m_Type, 0, inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("AS_NAME"), m_AS_Name, _T(""), inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("AS_AREA1"), m_AS_Area1, 0, inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("AS_AREA2"), m_AS_Area2, 0, inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("SN_NAME"), m_SN_Name, _T(""), inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("TSIZE"), m_TSize, 3, inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("TSTYLE"), m_TStyle, _T(""), inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("TLAYER"), m_TLayer, _T("0"), inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("SSIZEW"), m_SSizeW, 20, inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("SSIZEH"), m_SSizeH, 8, inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("SLAYER"), m_SLayer, _T("0"), inifile);	
		_LoadPro(_T("UPD_NEW_DATA"), _T("TPCS"), m_TPCS, 2, inifile);	
	}

	void Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	
		
		_SavePro(_T("UPD_NEW_DATA"), _T("TYPE"), m_Type, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("AS_NAME"), m_AS_Name, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("AS_AREA1"), m_AS_Area1, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("AS_AREA2"), m_AS_Area2, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("SN_NAME"), m_SN_Name, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("TSIZE"), m_TSize, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("TSTYLE"), m_TStyle, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("TLAYER"), m_TLayer, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("SSIZEW"), m_SSizeW, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("SSIZEH"), m_SSizeH, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("SLAYER"), m_SLayer, inifile);	
		_SavePro(_T("UPD_NEW_DATA"), _T("TPCS"), m_TPCS, inifile);	
	}

};

class ToolsMan : public CWnd 
{
public:
	ToolsMan();
	virtual ~ToolsMan();
	
public:
	
	void DrawCloude();

	void ChangeSplineToPline();
	
	void MultiDist();

	void InversSelection();

	void DrawUnitPlanDraw();
	static double	Get_Area();

	void NomalizeVertex();
};

#endif 