#ifndef _TEXT_FUNC_H_
#define _TEXT_FUNC_H_

extern "C" {
void CharChange();
void NumAlphaDraw();
void TextSizeModify();
void TextAllSame();
void TextScaleChange();
void BoxTextDraw();
void TextBoxDraw();

void TextChange();
void ChangeText();
void TextStrMod();
void TextJustifyModify();
//-- by iknow... 2005.12.7 --//
void TextChange_();	
void ChangeText_();
void TextStrMod_();
void TextJustifyModify_();
//
void ChangeStyle();
void ChangeHeight();
void SmallNumberText();
void SelectTextStyle();
void TextCutMerge();
void TextRotate();
void TextSizeModify2();
void TextStyleModify();
void TextSelectDraw();
void TextWidthFactor();
void LineTextDraw();
void WindowSymbolText();
void TextExplode();
}

BOOL CheckFunction();

#endif // _TEXT_FUNC_H_