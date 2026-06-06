========================================================================
       DYNAMIC LINK LIBRARY : CallCpHelp
========================================================================


AppWizard has created this CallCpHelp DLL for you.  

This file contains a summary of what you will find in each of the files that
make up your CallCpHelp application.

CallCpHelp.dsp
    This file (the project file) contains information at the project level and
    is used to build a single project or subproject. Other users can share the
    project (.dsp) file, but they should export the makefiles locally.

CallCpHelp.cpp
    This is the main DLL source file.

	When created, this DLL does not export any symbols. As a result, it 
	will not produce a .lib file when it is built. If you wish this project
	to be a project dependency of some other project, you will either need to 
	add code to export some symbols from the DLL so that an export library 
	will be produced, or you can check the "doesn't produce lib" checkbox in 
	the Linker settings page for this project. 

/////////////////////////////////////////////////////////////////////////////
Other standard files:

StdAfx.h, StdAfx.cpp
    These files are used to build a precompiled header (PCH) file
    named CallCpHelp.pch and a precompiled types file named StdAfx.obj.


/////////////////////////////////////////////////////////////////////////////
Other notes:

AppWizard uses "TODO:" to indicate parts of the source code you
should add to or customize.


/////////////////////////////////////////////////////////////////////////////
	Comment - by lado

이 module은 compiled HTML help file (*.chm)을 다루는 기능을 가진 function들을 지닌다.

	int CallCpFunc(LPCTSTR, LPCTSTR);

이 함수가 받는 두개의 인수는 각각 index(command in case of CADPOWER)와 chm file 경로이다.
index가 null인 경우에는 index search 없이 기본 page를 보여주는 chm을 띄우고,
chm file 경로가 null인 경우에는 error로 처리하여 0를 return한다.
정상일 때는 1을 return한다.

보면 알겠지만 이 project는 'Not Using MFC' Option으로 build되므로 MFC library version에
관계없이 사용할 수 있다. 단, lib로 import되어 사용될 경우 VC 6.0 환경에서 사용되어야 한다.
이 project를 build하기 위해서는 'HTML Help Workshop' library가 깔려있어야 한다.
차후 Ugrade시 이 library 또한 upgrade에 신경써야 할 것이다.
