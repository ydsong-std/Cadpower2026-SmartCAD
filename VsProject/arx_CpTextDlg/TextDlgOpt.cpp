#include "stdafx.h"
#include "textdlgopt.h"
//#include "extDxfLib.h"

TextDlgOpt _TDO;

TextDlgOpt::TextDlgOpt()
{
	//m_linespace = 500.0;
	m_linespace = 10.0; // modified by lado
	m_angle = 0.0;
	m_height = 0.0;
	m_width = 1.0;
	m_winheight = 0.0;
	m_winwidth = 0.0;
	m_set_space = 0;
	m_hjustify = 0;
	m_vjustify = 0;
	m_color = RGB(0, 0, 0);
	//m_style = "STANDARD";
	m_style = _tcsdup(_T("STANDARD")); // modified by lado   
	//m_layer = "0";
	m_layer = _tcsdup(_T("0")); // modified by lado   
	m_stylechk = m_layerchk = m_colorchk = m_heightchk = m_widthchk = FALSE;
	m_anglechk = m_horchk = m_verchk = FALSE;
}

TextDlgOpt::~TextDlgOpt()
{
	if (m_style) delete m_style;
	if (m_layer) delete m_layer;
} // added by lado

void TextDlgOpt::RemoveAllText()
{
	m_MTextBuf.RemoveAll();
}

void TextDlgOpt::AddText(LPCTSTR str)
{
	m_MTextBuf.AddTail(str);
}

void TextDlgOpt::AddText(CString text)
{
	m_MTextBuf.AddTail(text);
}

int TextDlgOpt::GetTextCount()
{
	return m_MTextBuf.GetCount();
}

POSITION TextDlgOpt::GetTextHeadPosition()
{
	return m_MTextBuf.GetHeadPosition();
}

CString TextDlgOpt::GetNextText(POSITION & pos)
{
	return m_MTextBuf.GetNext(pos);
}


