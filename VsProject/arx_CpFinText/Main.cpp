//
//
#include "stdafx.h"
#include "TextDlg.h"
#include "AcExtensionModule.h"
#include "RoomName.h"
#include "RoomFin.h"
#include "FinText.h"
//#include <fstream.h>		//-- by iknow... 2006.5.15 --//

//#include "swlock.h"
#include "ConfigDlg.h"
#include "utility.h"

//#include "isActiveCmd.h"
#include "io.h"
//#include "cpReg.h"

//#include "CpVersion.h" // modified by lado

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

tROOMRECORD	*pDATA;

extern TCHAR *m_DataFileExtention;	


extern "C" void FinText();
extern "C" void FinTextStretch();

static int  CpFinTextRegen();
static BOOL AskSaveDwg();
static void SetAcadWindowTitle();
static void ReadDwgFileProject (const TCHAR *DwgPath,	
								TCHAR *Project, 
								TCHAR *Building, 
								TCHAR *DwgName);	
//void sendCommandToAutoCAD(CString cmd);
static void ShowCpFinTextInfo();
CString GetFinishMaterialString(const int OrderId, tROOMRECORD *pData);

AcDbObjectId gmCurLayerId;
AcDbObjectId gmCurStyleId;
Adesk::Int16 gmCurOsmode;

/////////////////////////////////////////////////////////////////////////////
//void CpFinText()
void FinText()
{
	ads_printf(_T("\n>> FinText..."));	

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return;
	}

	//SetAcadWindowTitle();

	gmCurLayerId = acdbCurDwg()->clayer();
	gmCurStyleId = acdbCurDwg()->textstyle();
	VarGetShort(_T("OSMODE"), (int&)gmCurOsmode);	//-- by iknow... 2006.5.23 --// gmCurOsmode = acdbCurDwg()->osmode();	

	pDATA = new tROOMRECORD;
	pCFG.ReadConfigValue();

	int Order;
	{
		CAcModuleResourceOverride thisResource;
		CTextDlg dlg;
		int status = dlg.DoModal();
		if (status != IDOK) {
			delete pDATA;
			return;
		}
		Order = dlg.getOrder();
	}

	setSysVarInt(_T("CMDECHO"), 1);	

	CreateLayer(pCFG.getTextLayer(), pCFG.getTextColor());
	CreateLayer(pCFG.getArrowLayer(), pCFG.getArrowColor());

	if (Order == IDO_ROOMNAME)
	{
		CRoomName RoomName;
		RoomName.DoOrderRoomName(Order,
								pDATA->code,
								pDATA->RoomNo,
								pDATA->RoomName,
								pDATA->Height,		
								pDATA->Area);
	}
	else if (Order == IDO_ROOMFIN)
	{
		CRoomFin RoomFin;
		RoomFin.DoOrderRoomFin(Order,
							   pDATA->code,
							   pDATA->RoomNo,
							   pDATA->RoomName,
							   pDATA->Floor1,
							   pDATA->Floor2,
							   pDATA->Base,
							   pDATA->WallExt,
							   pDATA->WallInt,
							   pDATA->WallFin,
							   pDATA->Ceiling1,
							   pDATA->Ceiling2,
							   pDATA->Remark,
							   pDATA->Height,
							   pDATA->Area);
	}
	else if (Order >= IDO_FLOOR && Order <= IDO_REMARK)
	{
		CString csMaterial;
		csMaterial = GetFinishMaterialString(Order, pDATA);
		pFINTEXT.DoOrderFinText(Order, pDATA->code, csMaterial);
	}
	else if (Order == IDO_STRETCH)
	{
		pFINTEXT.DoOrderStretch();
	}
	else if (Order == IDO_REGEN)
	{
		//1.Step 도면이 하나 이상 열렸다면... 도면을 하나만 남기게 한다.
		    //TextDlg.cpp의 도면갱신 기능에서 해결.
		//2.Step SDI 값을 1로 바꾼다.
		    //sdi 모드로 전환하고, acad.lsp가 로드되지 않도록 막는다.
		struct resbuf rbb;
		rbb.restype=RTSHORT;
		rbb.resval.rint=1;
		ads_setvar(_T("SDI"),&rbb);	
		rbb.resval.rint=0;
		ads_setvar(_T("ACADLSPASDOC"), &rbb);	
		////////////////////////////////////////////////////////////
		//3.Step 현재 파일의 경로와 이름을 저장해둔다.(최종 복원)
		CString csLastDwgFile;
		CString DwgPrefix, Dwgname;
		DwgPrefix = getSysVarString(_T("DWGPREFIX"));	
		Dwgname = getSysVarString(_T("DWGNAME"));	
		Dwgname.MakeUpper();
		if (Dwgname.Find(_T("DRAWING")) != -1) csLastDwgFile.Empty();	
		else csLastDwgFile.Format(_T("%s%s"), DwgPrefix, Dwgname);  
		
	
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
		TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
#if defined(_ACR23)
		CString appFileName = acedGetAppName();    
		_tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
		TCHAR *appname = ads_getappname();		
		_tsplitpath(appname, drive, dir, fname, ext);	
#endif	
		TCHAR RgnPath[_MAX_PATH];
		_tmakepath(RgnPath, drive, dir, fname, _T(".rgn"));	

		ifstream fin(RgnPath, ios::in);	 //-- by iknow... 2006.5.15 --// | ios::nocreate
		if (!fin.good()){
			delete pDATA;
			return;
		}
	//	int rc, ok = 1;
		int ok = 1; // modified by lado
		CString cmd;
		//4.Step acedSyncFileOpen으로 작업을 진행한다.
		//CpFinTextRegen();
		//ads_command(RTSTR, _T("_qsave"), 0);

		//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
		char path[_MAX_PATH] = {0}, ch;
		while (ok) {
			fin.get(path, _MAX_PATH).get(ch);
			if (strlen(path) > 0) 
			{
//#if (defined(_ACR17)||defined(_ACR18)||defined(_ACR19)||defined(_ACR23)	)
//				acedSyncFileOpen(CA2T(path));
//#else
				acDocManager->appContextOpenDocument(CA2T(path));
//#endif			
				//
				CpFinTextRegen();
				acdbCurDwg()->saveAs(CA2T(path));
			} else ok = 0;
		}
		fin.close();
		_tunlink(RgnPath);

//#if (defined(_ACR17)||defined(_ACR18))	
//		if (!csLastDwgFile.IsEmpty())
//			acedSyncFileOpen(CA2T(path));
//#else
		if (!csLastDwgFile.IsEmpty())
			acDocManager->appContextOpenDocument(CA2T(path));
//#endif			
		setSysVarInt(_T("FileDia"), 1);	
		//SDI에서 MDI로 바꾼다.
		rbb.resval.rint=0;
		ads_setvar(_T("SDI"),&rbb);	
	}
	else if (Order == IDO_INFO)
	{
		ShowCpFinTextInfo();
	}

	delete pDATA;

	AcDbDatabase* pCurDB = acdbCurDwg();
	if(pCurDB)
	{
		acdbCurDwg()->setClayer(gmCurLayerId);
		acdbCurDwg()->setTextstyle(gmCurStyleId);
		VarSetShort(_T("OSMODE"), gmCurOsmode); //-- by iknow... 2006.5.23 --//acdbCurDwg()->setOsmode(gmCurOsmode);
	}
}
void FinTextStretch()
{
	pCFG.ReadConfigValue();
	pFINTEXT.DoStretchEntity();
}
///////////////////////////////////////////////////////////////////////////////
int CpFinTextRegen()
{
	// When resource from this ARX app is needed, just
	// instantiate a local CTemporaryResourceOverride
	// CTemporaryResourceOverride thisResource;

	setSysVarInt(_T("CMDECHO"), 0);	
	//SetAcadWindowTitle();

	gmCurLayerId = acdbCurDwg()->clayer();
	gmCurStyleId = acdbCurDwg()->textstyle();
	VarGetShort(_T("OSMODE"), (int&)gmCurOsmode);//-- by iknow... 2006.5.23 --//gmCurOsmode = acdbCurDwg()->osmode();

	CString DwgPrefix, Dwgname;
	DwgPrefix = getSysVarString(_T("DWGPREFIX"));	
	Dwgname = getSysVarString(_T("DWGNAME"));	

	ads_printf(_T("\n>>> DwgFilePath = %s%s"), DwgPrefix, Dwgname);	
	
	//////////////
	struct resbuf e1, e2;
    e2.restype = 1001;
    e2.resval.rstring = _T("CPFINTEXT");	
    e2.rbnext = NULL;
    e1.restype = 0;
    e1.resval.rstring = _T("INSERT");	
    e1.rbnext = &e2;

	ads_name sset;
	Adesk::Int32 selectLen, l;
	int edited = 0;
    
	if (ads_ssget(_T("X"), NULL, NULL, &e1, sset) != RTNORM) {	
		ads_printf(_T("\n>>> 마감재 개체가 없습니다.\n"));	
		return(0);
	}
    ads_sslength(sset, &selectLen);
	if (selectLen == 0L) { 
		ads_ssfree(sset); 
		ads_printf(_T("\n>>> 마감재 개체가 없습니다.\n"));	
		return(0); 
	}

    ads_printf(_T("\n>>> Found CpFinText entities = %ld"), selectLen);	

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
#if defined(_ACR23)
	CString appFileName = acedGetAppName();    
    _tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
	TCHAR *appname = ads_getappname();		
	_tsplitpath(appname, drive, dir, fname, ext);	
#endif

	int rc;
	ads_name ename;
	AcDbObjectId objectId, blockId;
	AcDbEntity *pEntity;
	AcDbBlockReference *pBlockRef;
	AcGePoint3d insertPt;
	double Scale;
	int count = 0;
	struct resbuf *pRb, *pb;
	int Order = -1;
	int DataCode = -1, OldDataCode;
	TCHAR DataPath[_MAX_PATH], OldDataPath[_MAX_PATH];
	tFILELIST<tROOMRECORD> DataList;
	memset(DataPath, 0, sizeof(DataPath));	//	strset(DataPath, _T('\0'));

	for (l = 0L; l < selectLen; l++)
	{
		ads_ssname(sset, l, ename);
		acdbGetObjectId(objectId, ename);
		acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
		
		rc = 0;
		if (pEntity->isKindOf(AcDbBlockReference::desc()) == Adesk::kTrue)
		{
			
			pBlockRef = AcDbBlockReference::cast(pEntity);
			insertPt = pBlockRef->position();
			blockId = pBlockRef->blockTableRecord();
			
			count = 0;
			pRb = NULL;
			pRb = pEntity->xData(_T("CPFINTEXT"));	
			if (pRb != NULL) {
				pb = pRb;
				while (pb) {
					if (pb->restype == AcDb::kDxfXdAsciiString)
						pCFG.setProject(pb->resval.rstring);
					else if (pb->restype == AcDb::kDxfXdReal)
						Scale = pb->resval.rreal;
					else if (pb->restype == AcDb::kDxfXdInteger16) {
						if (count == 0) DataCode = pb->resval.rint;
						else if (count == 1) Order = pb->resval.rint;
						else if (count == 2) pCFG.setBoxId(pb->resval.rint);
						count++;
					}
					pb = pb->rbnext;
				}
				ads_relrb(pRb);
			}
			pEntity->close();

		//	sprintf(DataPath, "%sInfo\\%s%s", acpxDataLocation(), pCFG.getProject(), m_DataFileExtention);
			_stprintf(DataPath, _T("%s\\%s%s"), acpxDataLocation(8), pCFG.getProject(), m_DataFileExtention);	
			if (DataList.Open(DataPath, OPEN_EXISTING, sizeof(tROOMHEAD)))
			{
				if (DataList.Read(DataCode, pDATA))
				{
					if (Order == IDO_ROOMNAME)
					{
						//수정되었는지 검토
						CRoomName RoomName;
						if (RoomName.ModifyRoomName(ename, blockId, insertPt, Order,
								pDATA->code, pDATA->RoomNo, pDATA->RoomName,
								pDATA->Height, pDATA->Area))
						{
							edited++;
							rc = 1;
						}
					}
					else if (Order == IDO_ROOMFIN)
					{
						//수정되었는지 검토
						CRoomFin RoomFin;
						if (RoomFin.ModifyRoomFin(ename, blockId, insertPt, Order,
									pDATA->code, pDATA->RoomNo, pDATA->RoomName,
									pDATA->Floor1, pDATA->Floor2, pDATA->Base,
									pDATA->WallExt, pDATA->WallInt, pDATA->WallFin,
									pDATA->Ceiling1, pDATA->Ceiling2,
									pDATA->Remark, pDATA->Height, pDATA->Area))
						{
							edited++;
							rc = 1;
						}
					}
					else 
					{
						CString csMaterial;
						csMaterial = GetFinishMaterialString(Order, pDATA);
						if (pFINTEXT.DoOrderModify(objectId, Order, DataCode, csMaterial))
						{
							edited++;
							rc = 1;
						}
					}
				}
				DataList.Close();
			}
			_tcscpy(OldDataPath, DataPath);	
			OldDataCode = DataCode;
		}
	
		if (rc) ads_printf(_T("\n>>> ReGen CpFinText %ld = EDITED"), l+1L);	
        else    ads_printf(_T("\n>>> ReGen CpFinText %ld = PASSED"), l+1L);	
    }

	ads_ssfree(sset);
	if (edited == 0) ads_printf(_T("\n>>> 수정된 것이 없습니다.\n"));	
    else ads_printf(_T("\n>>> %d 개의 CpFinText가 수정 되었습니다.\n"), edited);	

	AcDbDatabase* pCurDB = acdbCurDwg();
	if(pCurDB)
	{
		acdbCurDwg()->setClayer(gmCurLayerId);
		acdbCurDwg()->setTextstyle(gmCurStyleId);
		VarSetShort(_T("OSMODE"), gmCurOsmode); //-- by iknow... 2006.5.23 --//acdbCurDwg()->setOsmode(gmCurOsmode);
	}

	return(edited);
}

//***************************************************************
static BOOL AskSaveDwg()
{
	int check = 0;
	TCHAR msg[250];	
	struct resbuf buf;
	TCHAR curpath[_MAX_PATH], curdir[_MAX_PATH];	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT];	

	ads_getvar(_T("DWGPREFIX"), &buf);	
	_tcscpy(curpath, buf.resval.rstring);	
	ads_free(buf.resval.rstring);
	if (curpath[_tcslen(curpath)-1] == _T('\\')) curpath[_tcslen(curpath)-1] = _T('\0');	
	_tcscpy(curdir, curpath);	

	ads_getvar(_T("DWGNAME"), &buf);	
    _tcscpy(msg, buf.resval.rstring);	
    ads_free(buf.resval.rstring);
    _tsplitpath(msg, drive, dir, fname, ext);	
	_tcscat(curpath, _T("\\"));	
	_tcscat(curpath, fname);	
	_tcscat(curpath, ext);	

	if (_tcsicmp(fname, _T("Drawing")) == 0) {	

		ads_name sset;
		Adesk::Int32 maxn;
    
		if (ads_ssget(_T("X"), NULL, NULL, NULL, sset) != RTNORM) return(0);	
		ads_sslength(sset, &maxn);
		ads_ssfree(sset);
		if (maxn == 0L) return(0);

		int dbmod = getSysVarInt(_T("DBMOD"));	
		if (dbmod > 0) {
			CFileDialog FileDlg(FALSE, _T("dwg"), _T("Drawing.dwg"),	
				OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("DWG File(*.dwg)|*.dwg||"), NULL);	
			FileDlg.m_ofn.lpstrInitialDir = curdir;
			if (FileDlg.DoModal() == IDOK) {
				CString PathName = FileDlg.GetPathName();
				TCHAR path[_MAX_PATH];	
				_tcscpy(path, PathName.GetBuffer(PathName.GetLength()));	
				setSysVarInt(_T("FileDia"), 0);	
				ads_command(RTSTR, _T("save"), RTSTR, path, 0);	
				setSysVarInt(_T("FileDia"), 1);	
				return(1);
			}
			return(0);
		}
		return(0);

	}

	struct resbuf rb;
	ads_getvar(_T("DBMOD"), &rb);	
	if (rb.resval.rint == 0) return(1); //수정된것이없음

	TCHAR Project[81], Building[81], DwgName[81];	
	ReadDwgFileProject(curpath, Project, Building, DwgName);
	
	_stprintf(msg, _T("변경 내용을 %s에 저장할까요.?"), curpath);	

	if (_tcslen(DwgName) > 0) {	
		_tcscat(msg, _T("\n\n"));	
		_tcscat(msg, DwgName);	
	}
	if (_tcslen(Building) > 0) {	
		_tcscat(msg, _T(" / "));	
		_tcscat(msg, Building);	
	}
	if (_tcslen(Project) > 0) {	
		_tcscat(msg, _T("\n\n"));	
		_tcscat(msg, Project);	
	}

	int rc = AfxMessageBox(msg, MB_YESNOCANCEL | MB_APPLMODAL | MB_ICONQUESTION);
	if (rc == IDYES) {
		ads_command(RTSTR, _T("_qsave"), 0);	
		return(1);
	}
	else if (rc == IDNO) return(0);
	else return(-1);

}
//****************************************************************************
static void SetAcadWindowTitle()
{
	struct resbuf buf;
	TCHAR curpath[_MAX_PATH], path[_MAX_PATH];	
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT];	

	ads_getvar(_T("DWGPREFIX"), &buf);	
	_tcscpy(curpath, buf.resval.rstring);	
	ads_free(buf.resval.rstring);
	if (curpath[_tcslen(curpath)-1] == _T('\\')) curpath[_tcslen(curpath)-1] = _T('\0');	

	ads_getvar(_T("DWGNAME"), &buf);	
    _tcscpy(path, buf.resval.rstring);	
    ads_free(buf.resval.rstring);
    _tsplitpath(path, drive, dir, fname, ext);	
	_tcscat(curpath, _T("\\"));	
	_tcscat(curpath, fname);	
	_tcscat(curpath, ext);	

	TCHAR Project[81], Building[81], DwgName[81];	
	ReadDwgFileProject(curpath, Project, Building, DwgName);

	TCHAR wintitle[245];	
	_tcscpy(wintitle, _T("SmartCAD"));	

	if (_tcslen(Project) > 0) {	
		_tcscat(wintitle, _T(" : "));	
		_tcscat(wintitle, Project);	
	}

	if (_tcslen(Building) > 0) {	
		_tcscat(wintitle, _T(" : "));	
		_tcscat(wintitle, Building);	
	}

	if (_tcslen(DwgName) > 0) {	
		_tcscat(wintitle, _T(" : "));	
		_tcscat(wintitle, DwgName);	
	}

	SetWindowText(adsw_acadMainWnd(), wintitle);

}
//*********************************************************************

//-- by iknow... 2006.6.16 --//unicode 지원..
static void ReadDwgFileProject (const TCHAR *DwgPath, TCHAR *Project, TCHAR *Building, TCHAR *DwgName)
{
	TCHAR Path[_MAX_PATH] = {0};
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT];	
	_tsplitpath(DwgPath, drive, dir, fname, ext);	
	_tmakepath(Path, drive, dir, fname, _T(".dcp"));	

	memset(Project, 0, sizeof(Project));
	memset(Building, 0, sizeof(Building));
	memset(DwgName, 0, sizeof(DwgName));

	ifstream fin(Path, ios::in); //-- by iknow... 2006.5.15 --// | ios::nocreate
	if (!fin.good()) return;

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...
	USES_CONVERSION;
	char ch, szProject[_MAX_PATH] = {0}, szBuilding[_MAX_PATH] = {0}, szDwgName[_MAX_PATH] = {0};
	fin.get(szProject, 80).get(ch);
	fin.get(szBuilding, 80).get(ch);
	fin.get(szDwgName, 80).get(ch);
	_tcscpy(Project, CA2T(szProject));
	_tcscpy(Building, CA2T(szBuilding));
	_tcscpy(DwgName, CA2T(szDwgName));
    fin.close();
}

//***********************************************************************
// Utility function to send a command
// to AutoCAD.
//void sendCommandToAutoCAD(CString cmd)
//{
//  COPYDATASTRUCT cmdMsg;
//  cmdMsg.dwData = (DWORD)1;
//  cmdMsg.cbData = (DWORD)_tcslen(cmd) + 1;
//  cmdMsg.lpData = cmd.GetBuffer(cmd.GetLength()+1) ;                   
//  SendMessage(adsw_acadMainWnd(), WM_COPYDATA, (WPARAM)adsw_acadMainWnd(), 
//             (LPARAM)&cmdMsg);
//}
//***************************************************************************
static void ShowCpFinTextInfo()
{
	ads_name ename;
    ads_point pt;

	int rc = EntSel(_T("\n정보를 원하는 CpFinText 오브젝트를 선택하세요: "), ename, pt);	
	if (rc != RTNORM){
		AfxMessageBox(_T("Nothing selected."));	
		return;
	}

	AcDbObjectId objectId;
	Acad::ErrorStatus es;
	es = acdbGetObjectId(objectId, ename);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..ShowCpFinTextInfo : %d"), acadErrorStatusText(es));	
		return;
	}

	AcDbEntity *pEntity;
	es = acdbOpenAcDbEntity(pEntity, objectId, AcDb::kForRead);
	if (es != Acad::eOk) {
		acrx_abort(_T("Error..ShowCpFinTextInfo : %d"), acadErrorStatusText(es));	
		return;
	}
	if (pEntity->isKindOf(AcDbBlockReference::desc()) != Adesk::kTrue) {
		AfxMessageBox(_T("선택한 것이 CpFinText Object가 않입니다.!"));	
		return;
	}
	AcDbBlockReference *pBlockRef;
	pBlockRef = AcDbBlockReference::cast(pEntity);
	AcGePoint3d insertPt = pBlockRef->position();

	int Order;
	double scale;
	int count = 0;
	struct resbuf *pRb, *pb;
	pRb = pEntity->xData(_T("CPFINTEXT"));	
	if (pRb != NULL)
	{
		pb = pRb;
		while (pb)
		{
			if (pb->restype == AcDb::kDxfXdAsciiString)
				pCFG.setProject(pb->resval.rstring);
			else if (pb->restype == AcDb::kDxfXdReal)
				scale = pb->resval.rreal;
			else if (pb->restype == AcDb::kDxfXdInteger16) {
				if (count == 0) pDATA->code = pb->resval.rint;
				else if (count == 1) Order = pb->resval.rint;
				count++;
			}
			pb = pb->rbnext;
		}
		ads_relrb(pRb);
	}
	else
	{
		pEntity->close();
		AfxMessageBox(_T("선택한 것이 CpFinText Object가 아닙니다.!"));	
		return;
	}

	AcDbObjectId blockId = pBlockRef->blockTableRecord();
	if (blockId == AcDbObjectId::kNull) {
		pEntity->close();
		AfxMessageBox(_T("블록 ID를 찾지 못하였습니다!"));	
		return;
	}
	pEntity->close();

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR];	
	TCHAR fname[_MAX_FNAME], ext[_MAX_EXT];	
#if defined(_ACR23)
	CString appFileName = acedGetAppName();    
    _tsplitpath_s(appFileName, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
#else
	TCHAR *appname = ads_getappname();  
	_tsplitpath(appname, drive, dir, fname, ext); 
#endif

	CString msg;
	TCHAR DataPath[_MAX_PATH];	
	tFILELIST<tROOMRECORD> DataList;

	_stprintf(DataPath, _T("%s\\%s%s"), acpxDataLocation(8), pCFG.getProject(), m_DataFileExtention);

//-- by iknow... 2006.6.16 --// unicode 지원...
	if (DataList.Open(DataPath, OPEN_EXISTING, sizeof(tROOMHEAD)))
	{
		if (DataList.Read(pDATA->code, pDATA))
		{
			msg.Format(_T("프로젝트: %s\n데이터파일명: %s\n레코드번호: %d\n실명: %s"),
				pCFG.getProject(), DataPath, pDATA->code, pDATA->RoomName);
			if (Order == IDO_ROOMNAME) 
				msg += _T("\n종류: 실명");
			else if (Order == IDO_FLOOR) 
				msg += _T("\n종류: 바닥마감");	
			else if (Order == IDO_BASE) 
				msg += _T("\n종류: 걸레받이");	
			else if (Order == IDO_WALLEXT) 
				msg += _T("\n종류: 외측벽마감");	
			else if (Order == IDO_WALLINT) 
				msg += _T("\n종류: 내측벽마감");	
			else if (Order == IDO_CEILING) 
				msg += _T("\n종류: 천정마감");	
			else if (Order == IDO_ROOMFIN) 
				msg += _T("\n종류: 실마감");	
		}
		else
		{
			msg.Format(_T("%s 데이터 파일의\n%d번의 레코드를 읽지 못했습니다.!"),	
				DataPath, pDATA->code);
		}
		DataList.Close();
	}
	else
	{
		msg.Format(_T("%s 데이터 파일을 찾지 못했습니다.!"), DataPath);	
	}
	AfxMessageBox(msg);

}

//***************************************************************************

//-- by iknow... 2006.6.16 --//  unicode 지원, 하위버전 호환
CString GetFinishMaterialString(const int OrderId, tROOMRECORD *pData)
{
	CString csText;
	csText.Empty();

	switch (OrderId)
	{
	case IDO_FLOOR:
		if (strlen(pData->Floor1) > 0) 
			csText = CA2T(pData->Floor1);
		if (strlen(pData->Floor2) > 0) 
		{
			if (!csText.IsEmpty()) 
				csText += _T("+");
			csText += CA2T(pData->Floor2);
		}
		break;
	case IDO_BASE:
		if (strlen(pData->Base) > 0)
			csText = CA2T(pData->Base);
		break;
	case IDO_WALLEXT:
		if (strlen(pData->WallExt) > 0)
			csText = CA2T(pData->WallExt);
		if (strlen(pData->WallFin) > 0) 
		{
			if (!csText.IsEmpty()) 
				csText += _T("+");
			csText += CA2T(pData->WallFin);
		}
		break;
	case IDO_WALLINT:
		if (strlen(pData->WallInt) > 0) 
			csText = CA2T(pData->WallInt);
		if (strlen(pData->WallFin) > 0) 
		{
			if (!csText.IsEmpty()) 
				csText += _T("+");
			csText += CA2T(pData->WallFin);
		}
		break;
	case IDO_CEILING:
		if (strlen(pData->Ceiling1) > 0) 
			csText = pData->Ceiling1;
		if (strlen(pData->Ceiling2) > 0) 
		{
			if (!csText.IsEmpty()) 
				csText += _T("+");
			csText += CA2T(pData->Ceiling2);
		}
		break;
	}
	return(csText);

}
//////////////////////////////////////////////////////////////////////////////////

