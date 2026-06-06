#ifndef _LAYER_FUNC_H_
#define _LAYER_FUNC_H_

extern "C" void LayerMgr();
extern "C" void LayerCur();
extern "C" void LayerOff();
extern "C" void LayerExceptOff();
extern "C" void LayerOn();
extern "C" void LayerFreeze();
extern "C" void LayerExceptFreeze();
extern "C" void LayerThaw();
extern "C" void LayerLock();
extern "C" void LayerUnLock();
extern "C" void LayerRegen();

extern "C" void LayerOffset();
extern "C" void LayerChange();
extern "C" void CurLayerChangeOffset();
extern "C" void AllByLayerColor();
extern "C" void AllByLayerLineType();
extern "C" void AllByLayerLineWeight();
extern "C" void AllByLayerProp();

#endif // _LAYER_FUNC_H_