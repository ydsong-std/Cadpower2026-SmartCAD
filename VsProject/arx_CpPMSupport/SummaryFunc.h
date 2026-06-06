#ifndef _SUMMARY_FUNC_H_
#define _SUMMARY_FUNC_H_

bool PutFormData2DWGProps(const AcDbObjectId& idForm);
bool PutFormBTR2DWGProps(const AcDbObjectId& idFormBTR);
bool PutDWGProps2FormData(const AcDbObjectId& idForm);
bool PutDWGProps2FormBTR(const AcDbObjectId& idFormBTR);
bool GetFromDWGProps(CMapStringToString& map);
bool Put2DWGProps(const CMapStringToString& map);
bool InitDWGProps();
bool RegForm2DWG(const AcDbObjectId& idForm);
//bool RegReactor(AcDbDatabase* pDB);

#endif // _SUMMARY_FUNC_H_