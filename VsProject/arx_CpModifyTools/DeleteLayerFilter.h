// DeleteLayerFilter.h: interface for the DeleteLayerFilter class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DELETELAYERFILTER_H__C8B29222_94D6_4AF7_B1ED_A3FFB69FC2FA__INCLUDED_)
#define AFX_DELETELAYERFILTER_H__C8B29222_94D6_4AF7_B1ED_A3FFB69FC2FA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


extern "C" void DelFilter();
extern "C" void autoDelFilter();

class DeleteLayerFilter  
{
public:
	DeleteLayerFilter();
	virtual ~DeleteLayerFilter();

	void autoDelFilter();
	void delFilter();
	void deleteFilterProc();	// 삭제 프로세스..
};

#endif // !defined(AFX_DELETELAYERFILTER_H__C8B29222_94D6_4AF7_B1ED_A3FFB69FC2FA__INCLUDED_)
