#ifndef __RG_XDATA_H__
#define __RG_XDATA_H__

 void		rg_addXdataList(RgRbList& rbList, int xType, LPCTSTR sData, double rData, int iData);
 void		rg_setXdataList(AcDbObject* pEnt, LPCTSTR lpApp, LPCTSTR lpSubj, RgStringArray& svList);
 void		rg_getXdataList(AcDbObject* pEnt, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList);
 CString	rg_getXdata(AcDbObject* pEnt, LPCTSTR lpApp);
 void		rg_getXdata(AcDbObject* pEnt, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList);

 BOOL		rg_NewString(LPCTSTR source, TCHAR *&target);
 void		rg_setXdataList(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, RgStringArray& svList);
 void		rg_setXdata(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, LPCTSTR sValue);
 void		rg_getXdataList(AcDbObjectId EntId, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList);
 void		rg_getXdata(AcDbObjectId EntId, LPCTSTR lpApp, CString& sSubj, CString& sValue);
 CString	rg_getXdata(AcDbObjectId EntId, LPCTSTR lpApp);
 void		rg_getXdata(AcDbObjectId EntId, LPCTSTR lpApp, CString& sSubj, RgStringArray& svList);
 void		rg_resetXdata(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, RgStringArray& svList);
 void		rg_resetXdata(AcDbObjectId EntId, LPCTSTR lpApp, LPCTSTR lpSubj, LPCTSTR sValue);

#endif