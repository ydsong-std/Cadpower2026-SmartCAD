#ifndef _RESENT_FILE_FUNC_H_
#define _RESENT_FILE_FUNC_H_

bool RegResentFile(const TCHAR* pszFileName);   
bool GetResentFile(CStringList& lstFiles);
bool LoadResentFile();
bool SaveResentFile();

#endif // _RESENT_FILE_FUNC_H_