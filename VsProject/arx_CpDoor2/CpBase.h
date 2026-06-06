#ifndef __CPBASE_H__
#define __CPBASE_H__

//extern CString	gcpRootPath;
//extern CString	gcpSlidePath;
//extern CString	gcpSlbName;
//extern CString  gcpBlockPath;
//extern CString  gcpDataPath;
//extern CString	gcpRegRoot;
extern HKEY		gcpHKEY;

extern void		CpInitVar();
extern CString	CpGetDefaultLayer(const TCHAR* szCode);	

#endif
