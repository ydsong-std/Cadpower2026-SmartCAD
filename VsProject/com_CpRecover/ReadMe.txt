========================================================================
       MICROSOFT FOUNDATION CLASS LIBRARY : CpRecover
========================================================================


AppWizard has created this CpRecover application for you.  This application
not only demonstrates the basics of using the Microsoft Foundation classes
but is also a starting point for writing your application.

This file contains a summary of what you will find in each of the files that
make up your CpRecover application.

CpRecover.dsp
    This file (the project file) contains information at the project level and
    is used to build a single project or subproject. Other users can share the
    project (.dsp) file, but they should export the makefiles locally.

CpRecover.h
    This is the main header file for the application.  It includes other
    project specific headers (including Resource.h) and declares the
    CCpRecoverApp application class.

CpRecover.cpp
    This is the main application source file that contains the application
    class CCpRecoverApp.

CpRecover.rc
    This is a listing of all of the Microsoft Windows resources that the
    program uses.  It includes the icons, bitmaps, and cursors that are stored
    in the RES subdirectory.  This file can be directly edited in Microsoft
	Visual C++.

CpRecover.clw
    This file contains information used by ClassWizard to edit existing
    classes or add new classes.  ClassWizard also uses this file to store
    information needed to create and edit message maps and dialog data
    maps and to create prototype member functions.

res\CpRecover.ico
    This is an icon file, which is used as the application's icon.  This
    icon is included by the main resource file CpRecover.rc.

res\CpRecover.rc2
    This file contains resources that are not edited by Microsoft 
	Visual C++.  You should place all resources not editable by
	the resource editor in this file.




/////////////////////////////////////////////////////////////////////////////

AppWizard creates one dialog class:

CpRecoverDlg.h, CpRecoverDlg.cpp - the dialog
    These files contain your CCpRecoverDlg class.  This class defines
    the behavior of your application's main dialog.  The dialog's
    template is in CpRecover.rc, which can be edited in Microsoft
	Visual C++.


/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named CpRecover.pch and a precompiled types file named StdAfx.obj.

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
	Comment - by Lado

이 module은 CADPOWER가 실행된 후 예상치 못한 종료 상황이 벌어져 제반 설정들이
CADPOWER 실행 상태로 남아 있는 경우에 그 설정들을 온전한 상태로 복구시키기 위한
utility application이다. 이 module이 하는 작업은 크게 다음과 같다.

	AutoCAD Support Path 정리하기

	Profile 기본값 되돌리기 - v1.1

	CADPOWER loader ARX의 demand load 설정 복구하기

	PGP 파일 설정 복구하기

	Compiled MENU file (.mnu, .mnr, .mns) 삭제...

이 module은 다음과 같은 argument를 받을 수 있다.

	/All - dialog를 띄우지 않고 '모든 AutoCAD 제품'에 대한 recover작업을 수행한다.
	/Last - dialog를 띄우지 않고 가장 최근에 사용한 AutoCAD 제품에 대한 recover 작업을 수행한다.

