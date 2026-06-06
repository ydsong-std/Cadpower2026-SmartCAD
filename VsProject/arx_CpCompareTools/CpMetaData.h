// CpMetaData.h: interface for the CpMetaData class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPMETADATA_H__FD955B3A_61C1_46BF_9954_47383554D297__INCLUDED_)
#define AFX_CPMETADATA_H__FD955B3A_61C1_46BF_9954_47383554D297__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CpMetaData  
{
public:
	CpMetaData();
	virtual ~CpMetaData();

public:
	BOOL WriteLTData();
	BOOL ReadLTData();
	BOOL WriteScript();
	BOOL ReadScript();
	BOOL WriteData();
	BOOL ReadData();

	CString	m_strLogFile;
	CString	m_strMarkFile;
	CString m_strFinalLog;
	double	m_dTolerance;
	double	m_dSelTol;
	double	m_dDimTol;
	int		m_nMSCount;
	int		m_nPSCount;
	BOOL	m_bUnits;
	BOOL	m_bDimVar;
	BOOL	m_bDimExpCheck;
	int		m_nElimLevel; // level 1, level 2, level 3...

	CStringList	m_strLTContin;
	CStringList	m_strLTCenter;
	CStringList	m_strLTHidden;

	CString	m_strDLayer;
	double	m_dDIntRad;
	double	m_dDExtRad;
	double	m_dDTextSize;

	BOOL	m_bScriptOn;
	CString	m_strScriptFile;

	int	m_nType;
	CString	m_strSource;
	CStringList	m_strTargetList;
	CString m_strTarget;

private:
	static const TCHAR m_szINIFile[];	
	static const TCHAR m_szINILType[];	
};

extern CpMetaData input;

#endif // !defined(AFX_CPMETADATA_H__FD955B3A_61C1_46BF_9954_47383554D297__INCLUDED_)
