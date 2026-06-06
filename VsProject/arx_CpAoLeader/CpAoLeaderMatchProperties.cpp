// CpAoLeaderMatchProperties.cpp: implementation of the CpAoLeaderMatchProperties class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "resource.h"
#include "CpAoLeaderMatchProperties.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


void CpAoLeaderMatchProperties::copyProperties(AcDbEntity *pSrcEntity,
											   AcDbEntity *pTrgEntity,
											   unsigned int gMatchFlag) const
{
    // COLOR
    if (gMatchFlag & kColorFlag)
        pTrgEntity->setColorIndex(pSrcEntity->colorIndex());

    //LAYER
    if (gMatchFlag & kLayerFlag)
        pTrgEntity->setLayer(pSrcEntity->layerId());

	// 둘다 리더인 경우.
    if (pSrcEntity->isKindOf(CpAoLeader::desc())
				|| pTrgEntity->isKindOf(CpAoLeader::desc())) {

		CpAoLeader* Src = CpAoLeader::cast(pSrcEntity);
		CpAoLeader* Trg = CpAoLeader::cast(pTrgEntity);

		Trg->setDimensionStyle((Src->dimensionStyle()));
	}	
}


