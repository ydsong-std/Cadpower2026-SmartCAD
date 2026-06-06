// CpAoLeaderMatchProperties.h: interface for the CpAoLeaderMatchProperties class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPAOLEADERMATCHPROPERTIES_H__7C63B52A_A0C5_491D_8892_F0A9235E6FFA__INCLUDED_)
#define AFX_CPAOLEADERMATCHPROPERTIES_H__7C63B52A_A0C5_491D_8892_F0A9235E6FFA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "dbmatch.h"
#include "dbsymtb.h"



class CpAoLeaderMatchProperties : public AcDbMatchProperties  
{
  public:
    virtual void copyProperties(AcDbEntity* pSrcEntity, AcDbEntity* pTrgEntity,
                                unsigned int flag) const ;
};

class AppEventCatcher: public AcRxDLinkerReactor 
{
  public:
    virtual void rxAppLoaded(const TCHAR* moduleName); 
    static short thisAppLoaded;
};


#endif // !defined(AFX_CPAOLEADERMATCHPROPERTIES_H__7C63B52A_A0C5_491D_8892_F0A9235E6FFA__INCLUDED_)
