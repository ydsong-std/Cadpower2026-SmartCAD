#include <stdafx.h>
//#include "RgImageList.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

RgImageList::RgImageList()
{
}

RgImageList::~RgImageList()
{
}

void RgImageList::clearExtData()
{
	m_intExtDatList.RemoveAll();
	m_strExtDatList.RemoveAll();
}

BOOL RgImageList::DeleteImageList()
{
	clearExtData();
	return CImageList::DeleteImageList();
}

int RgImageList::GetExtPos(int extDat)
{
	if (m_intExtDatList.Length()==0)
		return -1;

	long index;
	if (m_intExtDatList.Find(extDat, index))
		return (int)index;
	return -1;
}

int RgImageList::GetExtPos(LPCTSTR extDat)
{
	if (m_strExtDatList.Length()==0)
		return -1;

	long index;
	if (m_strExtDatList.Find(extDat, index))
		return (int)index;
	return -1;
}


int RgImageList::AddBitmap(CBitmap* pbmp, COLORREF crMask, int extDat)
{
	if (extDat==-1)
		return Add(pbmp, crMask);

	int index = GetExtPos(extDat);
	if (index==-1)
	{
		m_intExtDatList.Append(extDat);
		return Add(pbmp, crMask);
	}
	return index;
}

int RgImageList::AddBitmap(CBitmap* pbmp, COLORREF crMask, LPCTSTR extDat)
{
	if (extDat==NULL)
		return Add(pbmp, crMask);

	int index = GetExtPos(extDat);
	if (index==-1)
	{
		m_strExtDatList.Append(extDat);
		return Add(pbmp, crMask);
	}
	return index;
}

int RgImageList::AddIcon(HICON hicon, int extDat)
{
	if (extDat==-1)
		return Add(hicon);

	int index = GetExtPos(extDat);
	if (index==-1)
	{
		m_intExtDatList.Append(extDat);
		return Add(hicon);
	}
	return index;

/*
	int cx = (bSmall ? 16 : 32);
	int iconType = SHGFI_SYSICONINDEX | SHGFI_ICON;
	if (bSmall)
		iconType = SHGFI_SYSICONINDEX | SHGFI_SMALLICON;


	SHFILEINFO shinfo;
	SHGetFileInfo( spath, NULL, 
				   &shinfo, 
				   sizeof(shinfo), 
				   iconType);
	CClientDC dc(NULL);


	NsBitmap  Bitmap;
	Bitmap.PrepareDC(&dc, cx, cx);
	Bitmap.Draw_FillColor(0,0,-1,-1,backclr);

//	NsBitmap  Bitmap;
//	Bitmap.SetBitmap(&dc, shinfo.hIcon, cx, cx, backclr);
	int icon = shinfo.iIcon;

	return AddBitmap(&Bitmap, backclr, icon);
*/
}

/*
int NsImageList::ReplaceBitmap(int index, CBitmap* pbmp, COLORREF crMask, int extDat)
{
	if (extDat==NULL)
		return Replace(index, pbmp, );

	int index = GetExtPos(extDat);
	if (index==-1)
	{
		m_strExtDatList.Append(extDat);
		return Add(pbmp, crMask);
	}
	return index;

}
*/

