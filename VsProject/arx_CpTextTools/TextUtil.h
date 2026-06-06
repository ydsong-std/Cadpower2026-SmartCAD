#ifndef _TEXT_UTIL_H_
#define _TEXT_UTIL_H_

AcDbObjectId getTextStyleId(ads_name ename);
AcDbObjectId getTextStyleId(CString textstyle);

//-- by iknow... 2004.02.17 --//	postToDb.h 수정본 사용...
//Acad::ErrorStatus PostToDb(AcDbEntity *pEnt);
//Acad::ErrorStatus PostToDb(AcDbEntity *pEnt, AcDbObjectId &eId);

BOOL GetDwgText(CString & text);

//-- by iknow... 2007.5.3 --//  CommonArx AcSelection.h 사용..
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray, ads_name selection);
//Acad::ErrorStatus SelectEntity(AcDbObjectIdArray& idArray);
//Acad::ErrorStatus GetEntitySelection(AcDbObjectIdArray& idArray);

bool GetTextString(AcDbObjectId objId, CString& rStr);
bool GetTextString(const AcDbEntity* pEnt, CString& rStr);
bool SetTextString(AcDbObjectId objId, const TCHAR* pszStr); 
bool SetTextString(AcDbEntity* pEnt, const TCHAR* pszStr); 

AcDbObjectId MakeTextBox(AcDbObjectId idText, int nClr);

//-- by iknow... 2004.07.28 --//
void MakeTextstyle(const TCHAR* lpszStyle, const TCHAR* lpszFont, const TCHAR* lpszBigFont); 
extern "C" {
	void DansunText();
	void BoksunText();
	void BatangText();
	void DodumText();
	void GulimText();
}


#endif // _TEXT_UTIL_H_