#ifndef __RG_REGISTRY_H__
#define __RG_REGISTRY_H__

 BOOL	  rg_GetRegValue(HKEY hRoot, LPCTSTR sPost, LPCTSTR sName, CString& sValue);
 BOOL	  rg_SetRegValue(HKEY hRoot, LPCTSTR sPost, LPCTSTR sName, LPCTSTR sValue);
 BOOL	  rg_DeleteRegValue(HKEY hRoot, LPCTSTR sPost, LPCTSTR sName);
 void	  rg_DeleteRegKey(HKEY hRoot, LPCTSTR sPost);
 BOOL	  rg_CreateRegKey(HKEY hRoot, LPCTSTR sPost);
 BOOL	  rg_GetRegEnumKey(HKEY hRoot, LPCTSTR sPost, RgStringArray& slist);
 BOOL	  rg_GetRegEnumValue(HKEY hRoot, LPCTSTR sPost, RgStringArray& svalList, RgStringArray& sdataList);
 BOOL	  rg_SetRegEnum(HKEY hRoot, LPCTSTR sPost, RgStringArray svalList, RgStringArray sdataList);
 BOOL     rg_SetRegEnum(HKEY hRoot, LPCTSTR sPost, RgStringArray slist);
 void	  rg_SetIconReg(LPCTSTR sExt, LPCTSTR sDefaultIcon, LPCTSTR ExtName, LPCTSTR Description);
 BOOL	  rg_GetCommandReg(LPCTSTR sExt, CString& sExcutable);

#endif
