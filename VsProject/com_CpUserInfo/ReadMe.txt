========================================================================
       MICROSOFT FOUNDATION CLASS LIBRARY : CpUserInfo
========================================================================


AppWizard has created this CpUserInfo DLL for you.  This DLL not only
demonstrates the basics of using the Microsoft Foundation classes but
is also a starting point for writing your DLL.

This file contains a summary of what you will find in each of the files that
make up your CpUserInfo DLL.

CpUserInfo.dsp
    This file (the project file) contains information at the project level and
    is used to build a single project or subproject. Other users can share the
    project (.dsp) file, but they should export the makefiles locally.

CpUserInfo.h
	This is the main header file for the DLL.  It declares the
	CCpUserInfoApp class.

CpUserInfo.cpp
	This is the main DLL source file.  It contains the class CCpUserInfoApp.


CpUserInfo.rc
    This is a listing of all of the Microsoft Windows resources that the
    program uses.  It includes the icons, bitmaps, and cursors that are stored
    in the RES subdirectory.  This file can be directly edited in Microsoft
	Visual C++.

CpUserInfo.clw
    This file contains information used by ClassWizard to edit existing
    classes or add new classes.  ClassWizard also uses this file to store
    information needed to create and edit message maps and dialog data
    maps and to create prototype member functions.

res\CpUserInfo.rc2
    This file contains resources that are not edited by Microsoft 
	Visual C++.  You should place all resources not editable by
	the resource editor in this file.

CpUserInfo.def
    This file contains information about the DLL that must be
    provided to run with Microsoft Windows.  It defines parameters
    such as the name and description of the DLL.  It also exports
	functions from the DLL.

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named CpUserInfo.pch and a precompiled types file named StdAfx.obj.

Resource.h
    This is the standard header file, which defines new resource IDs.
    Microsoft Visual C++ reads and updates this file.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" to indicate parts of the source code you
should add to or customize.

/////////////////////////////////////////////////////////////////////////////
	Comment - by lado

이 module은 과거 'CpInfo' module에 포함되어 있던 부분중 '권한 코드 부여 신청서'
작성 관련 부분만을 추출하여 따로이 module화시킨 것이다. code에 있는 것과 같이,
User Information은 'HKEY_CURRENT_USER\\Software\\Cospec\\UserInfo'로 들어가고
System Information은 'HKEY_LOCAL_MACHINE\\Software\\Cospec\\SystemInfo'로 들어
가게 해놓았기 때문에 CADPOWER 제품군 외에 다른 제품에서도 공통적으로 사용할 수
있다.
