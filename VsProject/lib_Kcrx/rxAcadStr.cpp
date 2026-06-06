//----------------------------------------------------------------
//
//  rxAcadStr.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib autocad string module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
//#include "rxLib.h"

// AutoCAD system variables
const TCHAR* rxAcadVar::adserr		= _T("errno");
const TCHAR* rxAcadVar::cmdecho		= _T("cmdecho");
const TCHAR* rxAcadVar::cvport		= _T("cvport");
const TCHAR* rxAcadVar::filedia		= _T("filedia");
const TCHAR* rxAcadVar::snapang		= _T("snapang");
const TCHAR* rxAcadVar::viewdir		= _T("viewdir");
const TCHAR* rxAcadVar::viewsize		= _T("viewsize");

// AutoCAD command names
const TCHAR* rxAcadCmd::linetype		= _T("'_.LINETYPE");
const TCHAR* rxAcadCmd::menuload		= _T("_.MENULOAD");
const TCHAR* rxAcadCmd::menuunload	= _T("_.MENUUNLOAD");
const TCHAR* rxAcadCmd::pan			= _T("'_.-PAN");
const TCHAR* rxAcadCmd::zoom			= _T("'_.ZOOM");

// AutoCAD command options
const TCHAR* rxAcadCmdOpt::load		= _T("_LOAD");

// AutoCAD API strings
const TCHAR* rxAcadApi::colorDbox	= _T("acad_colordlg");

// AutoCAD common strings
const TCHAR* rxAcadString::continuous	= _T("CONTINUOUS");		// needs to be translated
const TCHAR* rxAcadString::bylayer		= _T("BYLAYER");		// needs to be translated
const TCHAR* rxAcadString::byblock		= _T("BYBLOCK");		// needs to be translated
const TCHAR* rxAcadString::zero			= _T("0");				// default layer
const TCHAR* rxAcadString::wcAll			= _T("*");				// wild card for all
const TCHAR* rxAcadString::nullStr		= _T("");				// ""
const TCHAR* rxAcadString::openBrace		= _T("{");
const TCHAR* rxAcadString::endBrace		= _T("}");
const TCHAR* rxAcadString::standard		= _T("STANDARD");
const TCHAR* rxAcadString::varies1		= _T("*VARIES*");
const TCHAR* rxAcadString::varies2		= _T("VARIES");

// AutoCAD files
const TCHAR* rxAcadFile::ltypesStandard	= _T("acad.lin");
const TCHAR* rxAcadFile::ltypesComplex	= _T("ltypeshp.lin");

