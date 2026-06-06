#include "stdafx.h"
#include "StdReactorAtt.h"
#include "WorkPaletteMan.h"

CStdReactorAtt::CStdReactorAtt()
{

}

CStdReactorAtt::~CStdReactorAtt()
{

}

void CStdReactorAtt::beginQuiescentState()
{
	WorkPaletteMan::PostMessagePalette(3, MSG_SELCHANGE, 0, 0);
}