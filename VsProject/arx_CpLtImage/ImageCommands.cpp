//
// ObjectARX defined commands

#include "StdAfx.h"
#include "StdArx.h"
#include "CustomImage.h"
#include "ImageListDlg.h"
//#include "IsActiveCmd.h"

	
extern "C" int ads_queueexpr(TCHAR*);	


bool CheckFunction()
{
	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return false;
	}	

	//-- by iknow... 2006.9.4 --// 모듈 로딩시 실행하면 에러 때문에 이동..
	if (!isModuleLoaded(_T("ISM")))  acrxLoadApp(_T("ISM"));  // 에러방지위해 실행전 이미지 관련 모듈 로드


	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);	
		return false;
	}
	return true;
}


// This is command 'CPIMAGEATTACH'
void AttachImage()
{
	// TODO: Implement the command
	acutPrintf(_T("\n>> CP 이미지 부착..."));	

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	CString DwgName;
	struct resbuf * pRb = acutBuildList(RTSHORT, 0, RTNONE);
	if(pRb==NULL) {acutPrintf(_T("Error1")); return;}	
	if(acedSetVar(_T("cmdecho"), pRb)!=RTNORM) {	
		acutPrintf(_T("Error2"));	
		acutRelRb(pRb); 
		return;
	}
	acutRelRb(pRb);

	struct resbuf version;
	acedGetVar(_T("acadver"), &version);
	double ver = _tstof(version.resval.rstring);

//-- by iknow... 2005.12.19 --// ISM 모듈 올리기로 대체 수정됨.
//	acedCommand(RTSTR, "-image", RTSTR, "?", RTSTR, " ", RTNONE); // acismui.irx 올리기...

	// Undo 설정...
	ads_command(RTSTR, _T("undo"), RTSTR, _T("begin"), RTNONE);	

	CAcModuleResourceOverride override;

	CCustomImage lado;
	if(lado.CheckImageDic()) {
		CImageListDlg Dlg;
		Dlg.bIsAttach = TRUE;
		int result = Dlg.DoModal();
		if (result == IDC_ATTACH || result == IDOK) {
			if (Dlg.ImageToAttach() != _T(""))	
				lado.ExistImageAttach(Dlg.ImageToAttach());
			else {
				if (ver < 15.05)
					lado.NewImageAttach();
				else
					//acedCommand(RTSTR, "imageattach", RTNONE);
					//ads_queueexpr("imageattach ");
					icedPostCommand(_T("imageattach"));	
			}
		}
	}
	else {
		if (ver < 15.05)
			lado.NewImageAttach();
		else
			//acedCommand(RTSTR, "imageattach", RTNONE);
			//ads_queueexpr("imageattach ");
			icedPostCommand(_T("imageattach"));	
	}

	ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);	
}

// This is command 'CPIMAGEDETACH'
void DetachImage()
{
	// TODO: Implement the command
	acutPrintf(_T("\n>> CP 이미지 분리..."));	

	//-- by iknow... 2005.7.6 --//
	if (!CheckFunction())	return;

	struct resbuf * pRb = acutBuildList(RTSHORT, 0, RTNONE);
	if(pRb==NULL) {acutPrintf(_T("Error1")); return;}	
	if(acedSetVar(_T("cmdecho"), pRb)!=RTNORM) {	
		acutPrintf(_T("Error2"));	
		acutRelRb(pRb); 
		return;
	}
	acutRelRb(pRb);

//-- by iknow... 2005.12.19 --// ISM 모듈 올리기로 대체 수정됨.
	//acedCommand(RTSTR, _T("-image"), RTSTR, _T("?"), RTSTR, _T(" "), RTNONE); // acismui.irx 올리기...

	// Undo 설정...
	ads_command(RTSTR, _T("undo"), RTSTR, _T("begin"), RTNONE);	

	CAcModuleResourceOverride override;

	CCustomImage lado;
	if(lado.CheckImageDic()) {
		CImageListDlg Dlg;
		Dlg.bIsAttach = FALSE;
		if(Dlg.DoModal()==IDOK) 
			for(int i=0; i<Dlg.CountDetachList(); i++) 
				lado.ImageDetach(Dlg.ImageToDetach(i));
	}
	else AfxMessageBox(_T("부착된 이미지가 없습니다."));	

	ads_command(RTSTR, _T("undo"), RTSTR, _T("end"), RTNONE);	
}







