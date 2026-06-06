========================================================================
       MICROSOFT FOUNDATION CLASS LIBRARY : CadPower
========================================================================


AppWizard has created this CadPower application for you.  This application
not only demonstrates the basics of using the Microsoft Foundation classes
but is also a starting point for writing your application.

This file contains a summary of what you will find in each of the files that
make up your CadPower application.

CadPower.dsp
    This file (the project file) contains information at the project level and
    is used to build a single project or subproject. Other users can share the
    project (.dsp) file, but they should export the makefiles locally.

CadPower.h
    This is the main header file for the application.  It includes other
    project specific headers (including Resource.h) and declares the
    CCadPowerApp application class.

CadPower.cpp
    This is the main application source file that contains the application
    class CCadPowerApp.

CadPower.rc
    This is a listing of all of the Microsoft Windows resources that the
    program uses.  It includes the icons, bitmaps, and cursors that are stored
    in the RES subdirectory.  This file can be directly edited in Microsoft
	Visual C++.

CadPower.clw
    This file contains information used by ClassWizard to edit existing
    classes or add new classes.  ClassWizard also uses this file to store
    information needed to create and edit message maps and dialog data
    maps and to create prototype member functions.

res\CadPower.ico
    This is an icon file, which is used as the application's icon.  This
    icon is included by the main resource file CadPower.rc.

res\CadPower.rc2
    This file contains resources that are not edited by Microsoft 
	Visual C++.  You should place all resources not editable by
	the resource editor in this file.




/////////////////////////////////////////////////////////////////////////////

AppWizard creates one dialog class:

CadPowerDlg.h, CadPowerDlg.cpp - the dialog
    These files contain your CCadPowerDlg class.  This class defines
    the behavior of your application's main dialog.  The dialog's
    template is in CadPower.rc, which can be edited in Microsoft
	Visual C++.


/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named CadPower.pch and a precompiled types file named StdAfx.obj.

Resource.h
    This is the standard header file, which defines new resource IDs.
    Microsoft Visual C++ reads and updates this file.

/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" to indicate parts of the source code you
should add to or customize.

If your application uses MFC in a shared DLL, and your application is 
in a language other than the operating system's current language, you
will need to copy the corresponding localized resources MFC42XXX.DLL
from the Microsoft Visual C++ CD-ROM onto the system or system32 directory,
and rename it to be MFCLOC.DLL.  ("XXX" stands for the language abbreviation.
For example, MFC42DEU.DLL contains resources translated to German.)  If you
don't do this, some of the UI elements of your application will remain in the
language of the operating system.

/////////////////////////////////////////////////////////////////////////////
	Comment - by LADO

< CADPOWER.exe 실행 process >

	CADPOWER Registry 정보 읽어오기
	Live Update 실행 (Synchronously) - 종료시까지 hold
	AutoCAD version 선택 (하나 이상의 AutoCAD version이 깔려있을 경우)
	Lock Check

	Power Manager 실행 (Asynchronously) (StartMode가 PM Mode일 경우)
	(PGP file 설정)
	CADPOWER 전용 profile 생성(AutoCAD version에 따라 다름)
	"CadPower.arx"의 Demand Load 설정
	AutoCAD 실행 (Synchronously) - 받아온 argument 정리하여 적용
	"CadPower.arx"의 Demand Load 설정 해제
	(PGP file 설정 해제)
	Power Manager 종료 (StartMode가 PM Mode일 경우)

- ""로 묶인 이름은 String Resource로 관리하도록 되어 있다.



Command Line을 check하여 AutoCAD가 허용하는 대부분의 argument를 적용할 수 있다.
그에 더하여, CADPOWER가 사용하는 argument(/4pm, /upd, /d, /a, /i, /m)를 추가하였다.

	R14-Specific
전용 profile을 생성한 후에 'MenuFile' 정보를 강제로 박아준다. 이래야 초기에
기본 ACAD 메뉴가 정상적으로 올라온다.
