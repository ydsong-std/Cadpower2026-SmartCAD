#if !defined(__RG_IMAGELIST_H__)
#define __RG_IMAGELIST_H__


////////////////////////////////////////////////////////////////////////
////
class  RgImageList : public CImageList
{
public:
	RgImageList();
	virtual ~RgImageList();

public:
	RgIntArray		m_intExtDatList;
	RgStringArray	m_strExtDatList;


public:
	BOOL	DeleteImageList();
	void	clearExtData();

	int		GetExtPos(int extDat);		// integer형 ExtData의 위치를 얻는다 
	int		GetExtPos(LPCTSTR extDat);	// String형

	int		AddBitmap(CBitmap* pbmp, COLORREF crMask, int extDat=-1);
	int		AddBitmap(CBitmap* pbmp, COLORREF crMask, LPCTSTR extDat=NULL);

	int		AddIcon(HICON hicon, int extDat);

};

#endif // !defined(__RG_IMAGELIST_H__)
