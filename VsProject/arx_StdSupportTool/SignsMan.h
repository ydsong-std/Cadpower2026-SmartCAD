#ifndef __SIGNS_MANAGER_H__
#define __SIGNS_MANAGER_H__

#include "resource.h"

class PsedData
{
public:
	int          m_iType;    //0:평면, 1:입면, 2:단면, 3:전개
	int          m_iTypeImg; //Type 리소스 ID
	CString      m_TextA;    
	CString      m_TextB;
	CString      m_TextC;
	CString      m_TextD;
	CString      m_TextI;
	CString      m_TextN;
	
	CString      m_Layer;
	CString      m_TextStyle;
	double       m_TextHeight;
	double       m_Diameter;
	double       m_WidthFactor;	
	double       m_BoxLineWidth;
	double       m_ArrowHeadWidth;
	double       m_ArrowHeadLen;
	int          m_SignColor;
	int          m_TextColor;

	double       m_wTail;
	double       m_hTail;

public:
	PsedData(){
		m_iType = 0;
		m_iTypeImg = IDB_TYPE_PLN_A;
	
		m_TextA = _T("1");    
		m_TextB = _T("2");
		m_TextC = _T("3");
		m_TextD = _T("4");
		m_TextI = _T("1");
		m_TextN = _T("-");
		
		m_Layer = _T("0");
		m_TextStyle = _T("돋움체");
		m_TextHeight = 3.0;
		m_Diameter = 12.0;
		m_WidthFactor = 0.7;		
		m_BoxLineWidth = 2;
		m_ArrowHeadWidth = 2;
		m_ArrowHeadLen = 3;
		m_SignColor = 7;
		m_TextColor = 7;

		m_wTail = 2;
		m_hTail = 6;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_PSEDDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("I_TYPE"), m_iType, m_iType, inifile);	
		_LoadPro(section, _T("I_TYPEIMAGE"), m_iTypeImg, m_iTypeImg, inifile);	

		_LoadPro(section, _T("S_TEXTA"), m_TextA, m_TextA, inifile);	
		_LoadPro(section, _T("S_TEXTB"), m_TextB, m_TextB, inifile);	
		_LoadPro(section, _T("S_TEXTC"), m_TextC, m_TextC, inifile);	
		_LoadPro(section, _T("S_TEXTD"), m_TextD, m_TextD, inifile);	
		_LoadPro(section, _T("S_TEXTI"), m_TextI, m_TextI, inifile);	
		_LoadPro(section, _T("S_TEXTN"), m_TextN, m_TextN, inifile);	

		_LoadPro(section, _T("S_LAYER"), m_Layer, m_Layer, inifile);	
		_LoadPro(section, _T("S_TEXTSTYLE"), m_TextStyle, m_TextStyle, inifile);	
		_LoadPro(section, _T("D_THEIGHT"), m_TextHeight, m_TextHeight, inifile);	

		_LoadPro(section, _T("D_DIAMETER"), m_Diameter, m_Diameter, inifile);	
		_LoadPro(section, _T("D_WIDTHFACTOR"), m_WidthFactor, m_WidthFactor, inifile);	
		
		_LoadPro(section, _T("D_BOXLINEWIDTH"), m_BoxLineWidth, m_BoxLineWidth, inifile);	
		_LoadPro(section, _T("D_ARROWHEADWIDTH"), m_ArrowHeadWidth, m_ArrowHeadWidth, inifile);	
		_LoadPro(section, _T("D_ARROWHEADLEN"), m_ArrowHeadLen, m_ArrowHeadLen, inifile);	

		_LoadPro(section, _T("I_SIGNCOLOR"), m_SignColor, m_SignColor, inifile);	
		_LoadPro(section, _T("I_TEXTCOLOR"), m_TextColor, m_TextColor, inifile);

		_LoadPro(section, _T("D_WTAIL"), m_wTail, m_wTail, inifile);	
		_LoadPro(section, _T("D_HTAIL"), m_hTail, m_hTail, inifile);

		return TRUE;

	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_PSEDDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("I_TYPE"), m_iType, inifile);	
		_SavePro(section, _T("I_TYPEIMAGE"), m_iTypeImg, inifile);	

		_SavePro(section, _T("S_TEXTA"), m_TextA, inifile);	
		_SavePro(section, _T("S_TEXTB"), m_TextB, inifile);	
		_SavePro(section, _T("S_TEXTC"), m_TextC, inifile);	
		_SavePro(section, _T("S_TEXTD"), m_TextD, inifile);	
		_SavePro(section, _T("S_TEXTI"), m_TextI, inifile);	
		_SavePro(section, _T("S_TEXTN"), m_TextN, inifile);	

		_SavePro(section, _T("S_LAYER"), m_Layer, inifile);	
		_SavePro(section, _T("S_TEXTSTYLE"), m_TextStyle, inifile);	
		_SavePro(section, _T("D_THEIGHT"), m_TextHeight, inifile);	

		_SavePro(section, _T("D_DIAMETER"), m_Diameter, inifile);	
		_SavePro(section, _T("D_WIDTHFACTOR"), m_WidthFactor, inifile);	//-- by iknow... 2008.9.22 --// 희림 장평 추가 요청..		

		_SavePro(section, _T("D_BOXLINEWIDTH"), m_BoxLineWidth, inifile);	
		_SavePro(section, _T("D_ARROWHEADWIDTH"), m_ArrowHeadWidth, inifile);	
		_SavePro(section, _T("D_ARROWHEADLEN"), m_ArrowHeadLen, inifile);	

		_SavePro(section, _T("I_SIGNCOLOR"), m_SignColor, inifile);	
		_SavePro(section, _T("I_TEXTCOLOR"), m_TextColor, inifile);	

		_SavePro(section, _T("D_WTAIL"), m_wTail, inifile);	
		_SavePro(section, _T("D_HTAIL"), m_hTail, inifile);	

		return TRUE;
	}	
};

class DwgNameData
{
public:
	int          m_iType;    //0:A, 1:B
	CString      m_TextI;
	CString      m_TextN;
	CString      m_DwgName;
	double       m_Scale;
	
	CString      m_Layer;
	CString      m_TextStyle;
	double       m_TextHeight1;
	double       m_TextHeight2;
	int          m_Color;

	double       m_TagDia;
	double       m_TagWidthFactor;
	double       m_wOffset;
	double       m_hOffset;

public:
	DwgNameData(){
		m_iType = 0;
		m_TextI = _T("1");
		m_TextN = _T("-");
		m_DwgName = _T("도  면  명");
		m_Scale = 100;

		m_Layer = _T("0");
		m_TextStyle = _T("돋움체");
		m_TextHeight1 = 7.0;
		m_TextHeight2 = 3.0;
		m_Color = 7;

		m_TagDia = 16.0;
		m_TagWidthFactor = 0.7;
		m_wOffset = 8;
		m_hOffset = 3;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_DWGNAMEDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("I_TYPE"), m_iType, m_iType, inifile);	
		_LoadPro(section, _T("S_TEXTI"), m_TextI, m_TextI, inifile);	
		_LoadPro(section, _T("S_TEXTN"), m_TextN, m_TextN, inifile);
		_LoadPro(section, _T("S_DWGNAME"), m_DwgName, m_DwgName, inifile);
		_LoadPro(section, _T("D_SCALE"), m_Scale, m_Scale, inifile);	

		_LoadPro(section, _T("S_LAYER"), m_Layer, m_Layer, inifile);	
		_LoadPro(section, _T("S_TEXTSTYLE"), m_TextStyle, m_TextStyle, inifile);	
		_LoadPro(section, _T("D_THEIGHT1"), m_TextHeight1, m_TextHeight1, inifile);	
		_LoadPro(section, _T("D_THEIGHT2"), m_TextHeight2, m_TextHeight2, inifile);	
		_LoadPro(section, _T("I_COLOR"), m_Color, m_Color, inifile);	

		_LoadPro(section, _T("D_TAGDIA"), m_TagDia, m_TagDia, inifile);	
		_LoadPro(section, _T("D_TAGWIDTHFACTOR"), m_TagWidthFactor, m_TagWidthFactor, inifile);	
		_LoadPro(section, _T("D_WOFFSET"), m_wOffset, m_wOffset, inifile);	
		_LoadPro(section, _T("D_HOFFSET"), m_hOffset, m_hOffset, inifile);	

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_DWGNAMEDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("I_TYPE"), m_iType, inifile);	
		_SavePro(section, _T("S_TEXTI"), m_TextI, inifile);	
		_SavePro(section, _T("S_TEXTN"), m_TextN, inifile);
		_SavePro(section, _T("S_DWGNAME"), m_DwgName, inifile);
		_SavePro(section, _T("D_SCALE"), m_Scale, inifile);	

		_SavePro(section, _T("S_LAYER"), m_Layer, inifile);	
		_SavePro(section, _T("S_TEXTSTYLE"), m_TextStyle, inifile);	
		_SavePro(section, _T("D_THEIGHT1"), m_TextHeight1, inifile);	
		_SavePro(section, _T("D_THEIGHT2"), m_TextHeight2, inifile);	
		_SavePro(section, _T("I_COLOR"), m_Color, inifile);	

		_SavePro(section, _T("D_TAGDIA"), m_TagDia, inifile);	
		_SavePro(section, _T("D_TAGWIDTHFACTOR"), m_TagWidthFactor, inifile);	
		_SavePro(section, _T("D_WOFFSET"), m_wOffset, inifile);	
		_SavePro(section, _T("D_HOFFSET"), m_hOffset, inifile);	

		return TRUE;
	}

};

class RoomNameData
{
public:
	int          m_iType;    //0:A, 1:B, 2:C, 3:D, 4:E, 5:F,
	CString      m_Text_N_A;
	CString      m_Text_I_A;
	CString      m_Text_N_B;
	CString      m_Text_I_B;
	CString      m_Text_H_B;
	CString      m_Text_N_C;
	CString      m_Text_I_C;
	CString      m_Text_N_D;
	CString      m_Text_I_D;
	CString      m_Text_I_E;
	CString      m_Text_N_F;
	CString      m_Text_I_F;
	CString      m_Text_F_F;
	CString      m_Text_S_F;
	
	CString      m_Layer;
	CString      m_TextStyle;
	double       m_LowHeight;
	double       m_TextHeight;
	int          m_LineColor;
	int          m_TxtColor;
	BOOL         m_bHeadLine;


public:
	RoomNameData(){
		m_iType = 0;
		m_Text_N_A = _T("실명");
		m_Text_I_A = _T("실번호");
		m_Text_N_B = _T("실명");
		m_Text_I_B = _T("실번호");
		m_Text_H_B = _T("천장고");
		m_Text_N_C = _T("실명");
	    m_Text_I_C = _T("실번호");
	    m_Text_N_D = _T("실명");
	    m_Text_I_D = _T("실번호");
	    m_Text_I_E = _T("실번호");
	    m_Text_N_F = _T("실명");
	    m_Text_I_F = _T("실번호");
	    m_Text_F_F = _T("FL");
		m_Text_S_F = _T("SL");	

		m_Layer = _T("0");
		m_TextStyle = _T("돋움체");
		m_LowHeight = 6.0;
		m_TextHeight = 3.0;
		m_LineColor = 7;
		m_TxtColor = 7;
		m_bHeadLine = FALSE;
	}

	BOOL Load()
	{

		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_ROOMNAMEDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("I_TYPE"), m_iType, m_iType, inifile);	
		_LoadPro(section, _T("S_TEXT_NA"), m_Text_N_A, m_Text_N_A, inifile);	
		_LoadPro(section, _T("S_TEXT_IA"), m_Text_I_A, m_Text_I_A, inifile);
		_LoadPro(section, _T("S_TEXT_NB"), m_Text_N_B, m_Text_N_B, inifile);	
		_LoadPro(section, _T("S_TEXT_IB"), m_Text_I_B, m_Text_I_B, inifile);		
		_LoadPro(section, _T("S_TEXT_HB"), m_Text_H_B, m_Text_H_B, inifile);	
		_LoadPro(section, _T("S_TEXT_NC"), m_Text_N_C, m_Text_N_C, inifile);
		_LoadPro(section, _T("S_TEXT_IC"), m_Text_I_C, m_Text_I_C, inifile);	
		_LoadPro(section, _T("S_TEXT_ND"), m_Text_N_D, m_Text_N_D, inifile);
		_LoadPro(section, _T("S_TEXT_ID"), m_Text_I_D, m_Text_I_D, inifile);	
		_LoadPro(section, _T("S_TEXT_IE"), m_Text_I_E, m_Text_I_E, inifile);
		_LoadPro(section, _T("S_TEXT_NF"), m_Text_N_F, m_Text_N_F, inifile);	
		_LoadPro(section, _T("S_TEXT_IF"), m_Text_I_F, m_Text_I_F, inifile);
		_LoadPro(section, _T("S_TEXT_FF"), m_Text_F_F, m_Text_F_F, inifile);	
		_LoadPro(section, _T("S_TEXT_SF"), m_Text_S_F, m_Text_S_F, inifile);

		_LoadPro(section, _T("S_LAYER"), m_Layer, m_Layer, inifile);	
		_LoadPro(section, _T("S_TEXTSTYLE"), m_TextStyle, m_TextStyle, inifile);	
		_LoadPro(section, _T("D_LOWHEIGHT"), m_LowHeight, m_LowHeight, inifile);	
		_LoadPro(section, _T("D_THEIGHT"), m_TextHeight, m_TextHeight, inifile);	
		_LoadPro(section, _T("I_LINECOLOR"), m_LineColor, m_LineColor, inifile);	
		_LoadPro(section, _T("I_TEXTCOLOR"), m_TxtColor, m_TxtColor, inifile);
		_LoadPro(section, _T("B_HEADLINE"), m_bHeadLine, m_bHeadLine, inifile);	
		
		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_ROOMNAMEDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("I_TYPE"), m_iType, inifile);	
		_SavePro(section, _T("S_TEXT_NA"), m_Text_N_A, inifile);	
		_SavePro(section, _T("S_TEXT_IA"), m_Text_I_A, inifile);
		_SavePro(section, _T("S_TEXT_NB"), m_Text_N_B, inifile);	
		_SavePro(section, _T("S_TEXT_IB"), m_Text_I_B, inifile);		
		_SavePro(section, _T("S_TEXT_HB"), m_Text_H_B, inifile);	
		_SavePro(section, _T("S_TEXT_NC"), m_Text_N_C, inifile);
		_SavePro(section, _T("S_TEXT_IC"), m_Text_I_C, inifile);	
		_SavePro(section, _T("S_TEXT_ND"), m_Text_N_D, inifile);
		_SavePro(section, _T("S_TEXT_ID"), m_Text_I_D, inifile);	
		_SavePro(section, _T("S_TEXT_IE"), m_Text_I_E, inifile);
		_SavePro(section, _T("S_TEXT_NF"), m_Text_N_F, inifile);	
		_SavePro(section, _T("S_TEXT_IF"), m_Text_I_F, inifile);
		_SavePro(section, _T("S_TEXT_FF"), m_Text_F_F, inifile);	
		_SavePro(section, _T("S_TEXT_SF"), m_Text_S_F, inifile);

		_SavePro(section, _T("S_LAYER"), m_Layer, inifile);	
		_SavePro(section, _T("S_TEXTSTYLE"), m_TextStyle, inifile);	
		_SavePro(section, _T("D_LOWHEIGHT"), m_LowHeight, inifile);
		_SavePro(section, _T("D_THEIGHT"), m_TextHeight, inifile);	
		_SavePro(section, _T("I_LINECOLOR"), m_LineColor, inifile);	
		_SavePro(section, _T("I_TEXTCOLOR"), m_TxtColor, inifile);
		_SavePro(section, _T("B_HEADLINE"), m_bHeadLine, inifile);	
		
		return TRUE;
	}

};

class WindowSignData
{
public:
	int          m_iType;    //0:A, 1:B
	CString      m_TextI;
	CString      m_TextS;
	
	CString      m_Layer;
	CString      m_TextStyle;
	double       m_Diameter;
	double       m_TextHeight;
	int          m_LineColor;
	int          m_TxtColor;

public:
	WindowSignData(){
		m_iType = 0;
		m_TextI = _T("1");
		m_TextS = _T("기호");

		m_Layer = _T("0");
		m_TextStyle = _T("돋움체");
		m_Diameter = 10.0;
		m_TextHeight = 3.0;
		m_LineColor = 7;
		m_TxtColor = 7;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_WINDOWSIGNDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("I_TYPE"), m_iType, m_iType, inifile);	
		_LoadPro(section, _T("S_TEXTI"), m_TextI, m_TextI, inifile);	
		_LoadPro(section, _T("S_TEXTS"), m_TextS, m_TextS, inifile);	

		_LoadPro(section, _T("S_LAYER"), m_Layer, m_Layer, inifile);	
		_LoadPro(section, _T("S_TEXTSTYLE"), m_TextStyle, m_TextStyle, inifile);	
		_LoadPro(section, _T("D_DIAMETER"), m_Diameter, m_Diameter, inifile);
		_LoadPro(section, _T("D_THEIGHT"), m_TextHeight, m_TextHeight, inifile);	
		_LoadPro(section, _T("I_LINECOLOR"), m_LineColor, m_LineColor, inifile);	
		_LoadPro(section, _T("I_TEXTCOLOR"), m_TxtColor, m_TxtColor, inifile);

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("SIGN_WINDOWSIGNDATA");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("I_TYPE"), m_iType, inifile);	
		_SavePro(section, _T("S_TEXTI"), m_TextI, inifile);	
		_SavePro(section, _T("S_TEXTS"), m_TextS, inifile);	

		_SavePro(section, _T("S_LAYER"), m_Layer, inifile);	
		_SavePro(section, _T("S_TEXTSTYLE"), m_TextStyle, inifile);	
		_SavePro(section, _T("D_DIAMETER"), m_Diameter, inifile);
		_SavePro(section, _T("D_THEIGHT"), m_TextHeight, inifile);	
		_SavePro(section, _T("I_LINECOLOR"), m_LineColor, inifile);	
		_SavePro(section, _T("I_TEXTCOLOR"), m_TxtColor, inifile);

		return TRUE;
	}

};

class SignMan : public CWnd 
{
public:
	SignMan();
	virtual ~SignMan();
	
public:
	void DrawSignNameDwg();
	void DrawSignRoomName();
	void DrawSignSpread();
	void DrawSignWindow();

};

#endif 