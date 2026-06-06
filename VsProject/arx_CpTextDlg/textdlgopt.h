#ifndef __TEXTDLGOPT_H
#define __TEXTDLGOPT_H

#include "stdafx.h"
#include <afxtempl.h>

struct CTextInfo {
	ads_point ip; //Insertion point
	ads_name en; //entity name
	CString text; //text data
};

class TextDlgOpt {
public:
	TextDlgOpt();
	virtual ~TextDlgOpt(); // added by lado
public:
	void AddText(CString text);
	CString GetNextText(POSITION& pos);
	POSITION GetTextHeadPosition();
	int GetTextCount();
	void AddText(LPCTSTR str);
	void RemoveAllText();

	int m_hjustify, m_vjustify;
	COLORREF m_color;
	double	m_linespace;
	double	m_angle;
	double	m_height;
	double	m_width;
	double	m_winheight;
	double	m_winwidth;
	int		m_set_space;
	BOOL m_stylechk, m_layerchk, m_colorchk, m_heightchk, m_widthchk, m_anglechk;
	BOOL m_horchk, m_verchk;
	TCHAR *m_style; 
	TCHAR *m_layer; 

	//Text Buffer
	CStringList m_MTextBuf;
	CTypedPtrList<CPtrList, CTextInfo *> m_TextList;
	ads_name m_ssname;
};

extern class TextDlgOpt _TDO;

#endif