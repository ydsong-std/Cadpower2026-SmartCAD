// CpMetaData.cpp: implementation of the CpMetaData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpMetaData.h"

#include "CpDbObject.h"
#include "CpDbAgg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "CpVersion.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

const TCHAR CpMetaData::m_szINIFile[] = _T("Comp_var.info");	
const TCHAR CpMetaData::m_szINILType[] = _T("Comp_lt.info");	

CpMetaData::CpMetaData()
{
	m_strLogFile = _T("");	
	m_strMarkFile = _T("");	
	m_strFinalLog = _T("");	
	m_dTolerance = 0.0001;
	m_dSelTol = 1.0;
	m_dDimTol = 5.0;
	m_nMSCount = 0;
	m_nPSCount = 0;
	m_bUnits = FALSE;
	m_bDimVar = FALSE;
	m_bDimExpCheck = FALSE;
	m_nElimLevel = 1;

	m_strLTContin.RemoveAll();
	m_strLTCenter.RemoveAll();
	m_strLTHidden.RemoveAll();

	m_strDLayer = _T("");	
	m_dDIntRad = 8.0;
	m_dDExtRad = 10.0;
	m_dDTextSize = 5.0;

	m_bScriptOn = FALSE;
	m_strScriptFile = _T("");	

	m_nType = 0;
	m_strSource = _T("");	
	m_strTargetList.RemoveAll();
	m_strTarget = _T("");	
}

CpMetaData::~CpMetaData()
{
	
}

BOOL CpMetaData::ReadData()
{
//	CString filename = CpDbAgg::GetAppPath("EATC.irx") + m_szINIFile;
	CString filename = acpxDataLocation(8) + _T("\\") + m_szINIFile;	
	TCHAR buf[40];	
	CString section;

	section.Format(_T("GENERAL"));	
	::GetPrivateProfileString(section, _T("logfile"), _T("(log)"), buf, 40, filename);	
	m_strLogFile.Format(buf);
	::GetPrivateProfileString(section, _T("markfile"), _T("(marked)"), buf, 40, filename);	
	m_strMarkFile.Format(buf);
	::GetPrivateProfileString(section, _T("finallog"), _T("final.log"), buf, 40, filename);	
	m_strFinalLog.Format(buf);
	::GetPrivateProfileString(section, _T("tolerance"), _T("0.0001"), buf, 40, filename);	
	m_dTolerance = _tstof(buf);	
	::GetPrivateProfileString(section, _T("seltol"), _T("1.0"), buf, 40, filename);	
	m_dSelTol = _tstof(buf);	
	::GetPrivateProfileString(section, _T("dimtol"), _T("5.0"), buf, 40, filename);	
	m_dDimTol = _tstof(buf);	

	m_nMSCount = ::GetPrivateProfileInt(section, _T("mscount"), 0, filename);	
	m_nPSCount = ::GetPrivateProfileInt(section, _T("pscount"), 0, filename);	
	m_bUnits = (BOOL)::GetPrivateProfileInt(section, _T("units"), 0, filename);	
	m_bDimVar = (BOOL)::GetPrivateProfileInt(section, _T("dimvar"), 0, filename);	
	m_bDimExpCheck = (BOOL)::GetPrivateProfileInt(section, _T("dimexpcheck"), 0, filename);	
	m_nElimLevel = ::GetPrivateProfileInt(section, _T("elimlevel"), 0, filename);	

	section.Format(_T("DONUT"));	
	::GetPrivateProfileString(section, _T("layer"), _T("Donut"), buf, 40, filename);	
	m_strDLayer.Format(buf);
	::GetPrivateProfileString(section, _T("inside"), _T("10"), buf, 40, filename);	
	m_dDIntRad = _tstof(buf);	
	::GetPrivateProfileString(section, _T("outside"), _T("12"), buf, 40, filename);	
	m_dDExtRad = _tstof(buf);	
	::GetPrivateProfileString(section, _T("textsize"), _T("5"), buf, 40, filename);	
	m_dDTextSize = _tstof(buf);	

	if (!m_bScriptOn) return TRUE;

	section.Format(_T("SCRIPT"));	
	m_bScriptOn = (BOOL)::GetPrivateProfileInt(section, _T("scripton"), 0, filename);	
	BOOL result;
	if (m_bScriptOn) {
		TCHAR scriptfile[_MAX_PATH];	
		::GetPrivateProfileString(section, _T("scriptfile"), _T(""), scriptfile, 40, filename);	
		m_strScriptFile.Format(scriptfile);
		result = ReadScript();
	}
	else m_strScriptFile.Empty();

	if (m_bScriptOn && !result) return FALSE;
	else return TRUE;
}

BOOL CpMetaData::WriteData()
{
//	CString filename = CpDbAgg::GetAppPath("EATC.irx") + m_szINIFile;
	CString filename = acpxDataLocation(8) + _T("\\") + m_szINIFile;	
	CString section, buf;

	section.Format(_T("GENERAL"));	
	buf.Format(_T("%d"), m_bScriptOn ? 1 : 0);	
	::WritePrivateProfileString(section, _T("scripton"), buf, filename);	
	::WritePrivateProfileString(section, _T("scriptfile"), m_bScriptOn ? m_strScriptFile : _T(""), filename);	
	::WritePrivateProfileString(section, _T("logfile"), m_strLogFile, filename);	
	::WritePrivateProfileString(section, _T("markfile"), m_strMarkFile, filename);	
	::WritePrivateProfileString(section, _T("finallog"), m_strFinalLog, filename);	
	buf.Format(_T("%lf"), m_dTolerance);	
	::WritePrivateProfileString(section, _T("tolerance"), buf, filename);	
	buf.Format(_T("%lf"), m_dSelTol);	
	::WritePrivateProfileString(section, _T("seltol"), buf, filename);	
	buf.Format(_T("%lf"), m_dDimTol);	
	::WritePrivateProfileString(section, _T("dimtol"), buf, filename);	
	buf.Format(_T("%d"), m_nMSCount);	
	::WritePrivateProfileString(section, _T("mscount"), buf, filename);	
	buf.Format(_T("%d"), m_nPSCount);	
	::WritePrivateProfileString(section, _T("pscount"), buf, filename);	
	buf.Format(_T("%d"), m_bUnits ? 1 : 0);	
	::WritePrivateProfileString(section, _T("units"), buf, filename);	
	buf.Format(_T("%d"), m_bDimVar ? 1 : 0);	
	::WritePrivateProfileString(section, _T("dimvar"), buf, filename);	
	buf.Format(_T("%d"), m_bDimExpCheck ? 1 : 0);	
	::WritePrivateProfileString(section, _T("dimexpcheck"), buf, filename);	
	buf.Format(_T("%d"), m_nElimLevel);	
	::WritePrivateProfileString(section, _T("elimlevel"), buf, filename);	

	section.Format(_T("DONUT"));	
	::WritePrivateProfileString(section, _T("layer"), m_strDLayer, filename);	
	buf.Format(_T("%lf"), m_dDIntRad);	
	::WritePrivateProfileString(section, _T("inside"), buf, filename);	
	buf.Format(_T("%lf"), m_dDExtRad);	
	::WritePrivateProfileString(section, _T("outside"), buf, filename);	
	buf.Format(_T("%lf"), m_dDTextSize);	
	::WritePrivateProfileString(section, _T("textsize"), buf, filename);	

	return TRUE;
}

BOOL CpMetaData::ReadScript()
{
//	CString filename = CpDbAgg::GetAppPath("EATC.irx") + m_strScriptFile;
	CString filename = acpxDataLocation(8) + _T("\\") + m_strScriptFile;	
	TCHAR buf[_MAX_PATH];	
	CString section, key;

	section.Format(_T("TYPE"));	
	m_nType = ::GetPrivateProfileInt(section, _T("data"), 0, filename);	

	section.Format(_T("SOURCE"));	
	::GetPrivateProfileString(section, _T("data"), _T("none"), buf, _MAX_PATH, filename);	
	m_strSource.Format(buf);
	if (m_strSource == _T("none")) return FALSE;	

	section.Format(_T("TARGET"));	
	int count = ::GetPrivateProfileInt(section, _T("count"), 0, filename);	
	if (count<1) return FALSE;

	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope º¯°æ...
	for (i=0; i<count; i++) {
		key.Format(_T("data%d"), i+1);	
		::GetPrivateProfileString(section, key, _T("none"), buf, _MAX_PATH, filename);	
		if (_tcscmp(buf, _T("none")) == 0) break;	
		m_strTargetList.AddTail(buf);
	}
	if (i<count) return FALSE;

	return TRUE;
}

BOOL CpMetaData::WriteScript()
{
//	CString filename = CpDbAgg::GetAppPath("EATC.irx") + m_strScriptFile;
	CString filename = acpxDataLocation(8) + _T("\\") + m_strScriptFile;	
	CString section, key, buf;
	int i = 1;

	section.Format(_T("TYPE"));	
	buf.Format(_T("%d"), m_nType);	
	::WritePrivateProfileString(section, _T("data"), buf, filename);	

	section.Format(_T("SOURCE"));	
	::WritePrivateProfileString(section, _T("data"), m_strSource, filename);	

	section.Format(_T("TARGET"));	
	buf.Format(_T("%d"), m_strTargetList.GetCount());	
	::WritePrivateProfileString(section, _T("count"), buf, filename);	

	POSITION pos = m_strTargetList.GetHeadPosition();
	if (!pos) return FALSE;
	while (pos) {
		key.Format(_T("data%d"), i++);	
		::WritePrivateProfileString(section, key, m_strTargetList.GetNext(pos), filename);
	}

	return TRUE;
}

BOOL CpMetaData::ReadLTData()
{
//	CString filename = CpDbAgg::GetAppPath("EATC.irx") + m_szINILType;
	CString filename = acpxDataLocation(8) + _T("\\") + m_szINILType;	
	TCHAR buf[40];	
	CString section, key;
	int i, count;

	section.Format(_T("CONTINUOUS"));	
	count = ::GetPrivateProfileInt(section, _T("count"), 0, filename);	
	for (i=0; i<count; i++) {
		key.Format(_T("data%d"), i+1);	
		::GetPrivateProfileString(section, key, section, buf, 40, filename);
		m_strLTContin.AddTail(buf);
	}

	section.Format(_T("CENTER"));	
	count = ::GetPrivateProfileInt(section, _T("count"), 0, filename);	
	for (i=0; i<count; i++) {
		key.Format(_T("data%d"), i+1);	
		::GetPrivateProfileString(section, key, section, buf, 40, filename);
		m_strLTCenter.AddTail(buf);
	}

	section.Format(_T("HIDDEN"));	
	count = ::GetPrivateProfileInt(section, _T("count"), 0, filename);	
	for (i=0; i<count; i++) {
		key.Format(_T("data%d"), i+1);	
		::GetPrivateProfileString(section, key, section, buf, 40, filename);
		m_strLTHidden.AddTail(buf);
	}

	return TRUE;
}

BOOL CpMetaData::WriteLTData()
{
//	CString filename = CpDbAgg::GetAppPath("EATC.irx") + m_szINILType;
	CString filename = acpxDataLocation(8) + _T("\\") + m_szINILType;	
	CString section, key, buf;
	int i=1, j=1, k=1;

	section.Format(_T("CONTINUOUS"));	
	buf.Format(_T("%d"), m_strLTContin.GetCount());	
	::WritePrivateProfileString(section, _T("count"), buf, filename);	
	POSITION pos = m_strLTContin.GetHeadPosition();
	while (pos) {
		key.Format(_T("data%d"), i++);	
		::WritePrivateProfileString(section, key, m_strLTContin.GetNext(pos), filename);
	}

	section.Format(_T("CENTER"));	
	buf.Format(_T("%d"), m_strLTCenter.GetCount());	
	::WritePrivateProfileString(section, _T("count"), buf, filename);	
	while (pos) {
		key.Format(_T("data%d"), j++);	
		::WritePrivateProfileString(section, key, m_strLTCenter.GetNext(pos), filename);
	}

	section.Format(_T("HIDDEN"));	
	buf.Format(_T("%d"), m_strLTHidden.GetCount());	
	::WritePrivateProfileString(section, _T("count"), buf, filename);	
	while (pos) {
		key.Format(_T("data%d"), k++);	
		::WritePrivateProfileString(section, key, m_strLTHidden.GetNext(pos), filename);
	}

	return TRUE;
}
