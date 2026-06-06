//////////////////////////////////////////////////////////////
//
// 'Cp90Modify1' Project
//   - CADPOWER 'CP90'에서 분리..
// 
// Release 1 : 2002/02/05 by iknow (search with keyword 'iknow')
// Release 2 :
// ...
//
//

#ifndef _ARXMFCDLL_H
#define _ARXMFCDLL_H



extern "C" {
	void ModifyTools();

	void ModifyTools1();
	void ModifyTools2();
	void ModifyTools3();

	void Fillet1Point();	//-- by iknow... 2004.07.21 --//	명령 분할..
	void WindowFillet();
	void ExtendFillet();
	void XCrossClear();
	void XTee3pClear();
	void XTee2pClear();
	void CornerOffsetFillet();
	void WallOpenClear();
	void ParallelClear();

	void RecoverEntityTools();
	void BoxCuttingEraseMove();
	void ReferenceRotate();

	void CenterLineFillet();
	void CenterLineExtend();
}

/*
void ModifyTools _((void));
void ModifyTools1 _((void));
void ModifyTools2 _((void));
void ModifyTools3 _((void));
void RecoverEntityTools _((void));
*/

#endif