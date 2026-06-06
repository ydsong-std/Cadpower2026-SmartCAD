#ifndef _CPCOMMONVARS_H_
#define _CPCOMMONVARS_H_

#include "ApInsertImageInfo.h"

#define AP_APP_NAME	_T("AP_IMAGE_INFO")	

//-- by iknow... 2005.7.6 --//
//#define AP_REG_ROOT "SOFTWARE\\NCP\\CP\\R12.0"

//extern CString			 gapRegRoot;
//extern CString			 gapRootPath;
extern CString			 gapImageRootPath;
extern CString			 gapImageTempPath;
//extern BOOL				 gapIsLT;

extern APINSERTIMAGEINFO gapImageInfo;


extern BOOL ApInit();

#endif