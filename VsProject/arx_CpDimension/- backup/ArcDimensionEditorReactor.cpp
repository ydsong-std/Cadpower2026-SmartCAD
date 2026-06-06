// ArcDimensionEditorReactor.cpp: implementation of the ArcDimensionEditorReactor class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CpDimensionFunc.h"
#include "ArcDimensionEditorReactor.h"
#include "resource.h"



#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

ArcDimensionEditorReactor::ArcDimensionEditorReactor(const bool autoInitAndRelease)
{
	m_autoInitAndRelease = autoInitAndRelease;
	if (m_autoInitAndRelease)
		if (NULL != acedEditor)
			acedEditor->addReactor(this);
		else
			m_autoInitAndRelease = false;
}

ArcDimensionEditorReactor::~ArcDimensionEditorReactor()
{
	if (m_autoInitAndRelease)
		if (NULL != acedEditor)
			acedEditor->removeReactor(this);
}

void ArcDimensionEditorReactor::commandEnded(const TCHAR* cmdStr)	// Unicode 2006.05
{
	// TODO: implement this function.
	updateArcDim();
}
