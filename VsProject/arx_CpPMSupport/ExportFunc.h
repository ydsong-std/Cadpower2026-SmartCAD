#ifndef _EXPORT_FUNC_H_
#define _EXPORT_FUNC_H_

extern "C" int RegisterForm(long lObjId);
extern "C" bool GetDefaultForm(long* lObjId);

extern "C" bool SetFormBTRwDWGProps(long lObjId);
extern "C" bool SetDWGPropswFormBTR(long lObjId);

extern "C" bool GetDWGProps(CMapStringToString* pMap);
extern "C" bool SetDWGProps(const CMapStringToString* pMap);

#endif