#pragma once

//////////////////////////////////////////////////////////////////////////
//
//  FILE:       
//
//  PROJECT:    -
//
//  COMPONENT:  -
//
//  AUTHOR:     iknow
//
//  DATE:       2006/10/24
//
//  COMMENTS:	Arx app 에서 대화상자 아이콘 표시를 위한 전처리.
//             
//				dll 아이콘 사용시 각 대화상자 마다 하나의 리소스 릭 발생.
//              
//////////////////////////////////////////////////////////////////////////
CMDIFrameWnd* acedGetAcadFrame();

//-- by iknow... 2006.9.6 --// ARX 어플리케이션 대화상자에 아이콘 추가.  
// OnInitDialog 에서  SET_ICON_ARX_APP 호출..
// 필요에 따라 선택 사용 할수 있도록..
// 16x16 만 처리..

// 1. ICON 없음...
//#define		SET_ICON_ARX_APP

// 2. 실행된 AutoCAD ICON
//#define		SET_ICON_ARX_APP		SetIcon(acedGetAcadFrame()->GetIcon(FALSE), FALSE);

// 3. 지정 프로그램 ICON 없으면. AutoCAD ICON
#define		SET_ICON_ARX_APP \
    { \
		CString strPath = acpxLocation(2) + _T("\\") + RES_FILE_NAME; \
		HMODULE hModule = ::LoadLibrary(strPath); \
		if (hModule) \
		{ \
			HICON _hIconT = (HICON)::LoadImage(hModule, _T("APPICON"), IMAGE_ICON, 32, 32, 0); \
			static HICON _hIcon = (HICON)::CopyImage(_hIconT, IMAGE_ICON, 32, 32, 0); \
			::DestroyIcon(_hIconT);::FreeLibrary(hModule); \
			if (!_hIcon) \
				SetIcon(acedGetAcadFrame()->GetIcon(FALSE), FALSE); \
			else \
				SetIcon(_hIcon, TRUE); \
		}\
	}
