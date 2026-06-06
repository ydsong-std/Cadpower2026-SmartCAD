#pragma once


class SlopeTextData
{
public:
	double		  m_TextHeight;

public:
	SlopeTextData(){
		m_TextHeight = 3.0;
	}

	BOOL Load()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("CALCTOOL_SLOPETEXT");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_LoadPro(section, _T("D_TEXTHEIGHT"), m_TextHeight, m_TextHeight, inifile);	

		return TRUE;
	}

	BOOL Save()
	{
		TCHAR inifile[_MAX_PATH]=_T("\0"), section[] = _T("CALCTOOL_SLOPETEXT");	
		_stprintf(inifile, _T("%s\\CPCFG.info"), acpxDataLocation(8));	

		_SavePro(section, _T("D_TEXTHEIGHT"), m_TextHeight, inifile);	

		return TRUE;
	}
};

class CSlopeText
{
public:
	CSlopeText(void) { };
	~CSlopeText(void) { };

	EntMaker	m_Text;
	AcGePoint3d m_ptPickRes;

	void Run();
	void TextDraw(AcDbObjectId idObject);
	void TextDrawSub(double dAngle, const AcGePoint3d& ptBase);
	void DragProcess(AcDbObjectId idText, const AcGePoint3d& ptBase);
};


