// CustomImage.h: interface for the CCustomImage class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CUSTOMIMAGE_H__C40334ED_AF5D_46AB_8098_44A447BCA37F__INCLUDED_)
#define AFX_CUSTOMIMAGE_H__C40334ED_AF5D_46AB_8098_44A447BCA37F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CCustomImage  
{
public:
	CCustomImage();
	virtual ~CCustomImage();

	BOOL ExistImageAttach(CString name);
	BOOL CheckImageDic();
	BOOL ImageDetach(CString name);
	BOOL NewImageAttach();
	Acad::ErrorStatus appendToPaperOrModelSpace(AcDbEntity* parEntity, Adesk::Boolean parbToPaperSpace);
	Acad::ErrorStatus createAcDbRasterImageDefReactor(AcDbObjectId &parReactorId, AcDbObjectId parObjectId, AcDbObjectId parEntityId);
	Acad::ErrorStatus createAcDbRasterImage(AcDbObjectId &parEntityId, AcDbObjectId parObjectId);
	Acad::ErrorStatus getAcDbRasterImageDef(AcDbObjectId &parObjectId, CString parImageName);
	Acad::ErrorStatus createAcDbRasterImageDef(AcDbObjectId &parObjectId, CString parImageName, CString parImagePath);

private:
	ads_real m_dRotateAngle; // in radian
	ads_real m_dScale;
	ads_point m_ptInsert;
	double m_pixelHeight;
	double m_pixelWidth;
};

#endif // !defined(AFX_CUSTOMIMAGE_H__C40334ED_AF5D_46AB_8098_44A447BCA37F__INCLUDED_)
