// include all of the ARX header files in our stdafx.h


#pragma once


#pragma warning (disable: 4100)

// suppresssing acad warnings
#pragma warning (disable: 4201)
#pragma warning (disable: 4244)
#pragma warning (disable: 4239)

#include <arxHeaders.h>

#include "acedCmdNF.h"
#define ads_command acedCommandS
#define ads_cmd acedCmdS

// renable warnings
#pragma warning (default: 4201)
#pragma warning (default: 4244)
#pragma warning (default: 4239)

// Added for global command execution in IntelliCAD
extern void icedPostCommand(const TCHAR *cname);


