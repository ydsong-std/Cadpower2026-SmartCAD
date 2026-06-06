#ifndef _LAYER_H
#define _LAYER_H


Acad::ErrorStatus getLayerIdFromString(const TCHAR* pStr, AcDbObjectId& id);//레이어 명으로부터 레이어 아이디를 획득한다
Acad::ErrorStatus getLayerIdFromPartialString(const TCHAR* pStr, AcDbObjectId& id);//주어진 문자열로 시작하는 레이어 아이디를 획득한다.

AcDbObjectId    getLayerId(AcDbObjectId objId);//open... pEnt->layerId()
//char* getLayer(AcDbObjectId objId);  //open... pEnt->layer()  //you must free returned data.
void getLayer(AcDbObjectId objId, LPTSTR str);

BOOL isLayerExist(const TCHAR *layer); //해당 레이어가 존재하는지 검색한다.
BOOL addLayer(const TCHAR *layer);    //레이어 추가
BOOL setLayer(const TCHAR *layer);   //Current 레이어로 설정 
BOOL setLayer(AcDbObjectId id);
int getLayerColor(const TCHAR *layer); //현재 레이어의 색상 획득


#endif  
