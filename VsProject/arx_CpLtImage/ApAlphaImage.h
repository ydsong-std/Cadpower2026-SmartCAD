#ifndef _CAP_ALPHAIMAGE_H
#define _CAP_ALPHAIMAGE_H

#include "ApGradientHatchInfo.h"

class CApAlphaImage
{
public:

#if !defined (_ACR15)
	CApAlphaImage();
#endif//_ACR15

	void	SetBoxInfo(AcGePoint3d pt1,AcGePoint3d pt2);
	void	SetImageHatchBoxInfo(AcGePoint3d pt1,AcGePoint3d pt2,double angle);
	void	SetHatchInfo(APGRADIENTHATCHINFO& hi,int opacity);
	void	SetImage(CString strImageFile,int opacity);
	void	SetImageHatchInfo(double xoff,double yoff,double width,double height);
	void	SetFillColor(COLORREF color,int opacity);
	void	SetClipBoundary(AcGePoint3dArray pa);
	void	Draw(AcDbObjectId& imageId);
	void	Draw();

	inline CString GetOutFileName(){ return m_strTempFile;};

private:
	CString			 m_strImageFile;
	CString			 m_strTempFile;
	COLORREF		 m_fillColor;
	APGRADIENTHATCHINFO m_hi;
	int				 m_nOpacity;
	int				 m_nMode;   // 0: fill color, 1: image, 2: gradient hatch
	int				 m_xoff;
	int				 m_yoff;
	int				 m_hwidth;
	int				 m_hheight;

	int				 m_xpos;
	int				 m_ypos;
	int				 m_nWidth;
	int				 m_nHeight;
	int				 m_nvWidth;
	int				 m_nvHeight;
	double			 m_dAspect;
	double			 m_angle;

	AcGePoint3dArray m_clipBoundary;

	void	CreateImage();
	void	CreateTileImage();
	void	DrawTileImage(CDC* pDC);
	void	DrawImage(CString filename,HDC& hDC,CRect rect);
	void	DrawHatchImage(CDC* pDC);
	AcCmEntityColor	ConvertToACEC(COLORREF col);
	BOOL	SaveToBmp();
	CString GetTempBmpFileName();
	CString GetTempJpgFileName();
	CString GenGUID();


};

#endif