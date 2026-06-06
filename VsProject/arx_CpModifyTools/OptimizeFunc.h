#pragma once

void DeleteGhost();
void DeleteGroup();
void InitUcs();

Acad::ErrorStatus deleteEmptyGroup(AcDbDatabase* pDb, int& nCount);
Acad::ErrorStatus deleteGhostEntity(AcDbDatabase* pDb, int& nCount); // 현재는 모델스페이스만 지원..
Acad::ErrorStatus InitEntityUcs(AcDbDatabase* pDb, int& nCount);
