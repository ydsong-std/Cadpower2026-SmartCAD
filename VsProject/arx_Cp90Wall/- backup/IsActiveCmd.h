#ifndef __ISACTIVECMD_H_19990608
#define __ISACTIVECMD_H_19990608

#include "acdocman.h"

BOOL isActiveCmd(CString &DwgName);
BOOL isActiveCmd(CString Cmd, CString &DwgName);
void activeCmdList();

#endif