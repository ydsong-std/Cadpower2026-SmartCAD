#ifndef _ApRasterImage_H
#define _ApRasterImage_H 1

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers
#include <afxwin.h>         // MFC core and standard components

// ism
#include "imgdef.h"		// AcDbRasterImageDef and reactors, 	
#include "imgent.h"		// AcDbRasterImage
#include "imgvars.h"	// AcDbRasterVariables
#include "dbmain.h"		// Adesk, Acad
#include "dbdict.h"		// AcDbDictionary
#include "dbsymtb.h"	// AcDbBlockTable, AcDbBlockTableRecord


class AcDbRasterImage;
class AcDbRasterImageDef;
class AcDbRasterImageDefReactor;
class ApRasterImage;

class ApRasterImage 
{
public:	
	ApRasterImage();
	
	//inline void	setImageName(CString szImageName){ m_strImageName = szImageName; };
	void	    setImagePath(CString szImagePath);
	inline void setWidth(double width){ m_width = width;};
	inline void setHeight(double height){ m_height = height;};
	inline void setOrigin(AcGePoint3d pt){ m_origin = pt;};
	
	void		setClipBoundary(AcGePoint3dArray pa);

	BOOL attach(AcDbObjectId& imageId);
	BOOL createRasterImageDef(AcDbObjectId& defId);
	
	BOOL createRasterImage (AcDbObjectId& imageId, AcDbObjectId defId);
	BOOL createRasterImageDefReactor(AcDbObjectId& reactorId, AcDbObjectId  defId, AcDbObjectId imageId);
	BOOL appendToPaperOrModelSpace (AcDbEntity* pEntity, Adesk::Boolean parbToPaperSpace);
	

	static BOOL		clipImage(AcDbObjectId imageId,AcGePoint3dArray pa);
	static CString	suggestName(CString szImagePath);
	static CString	getFileTitle(CString szImagePath);
	static BOOL		getClipBoundary(AcDbObjectId imageId,AcGePoint3dArray& pa);
	static BOOL	    getImageName(AcDbObjectId imageId,CString& strImageName);
	static BOOL		getSourceFileName(AcDbObjectId imageId,CString& strSourceFileName);
	static void		changeImage(AcDbObjectId imageId,CString strNewImageFile);
	static void     changeImage(AcDbObjectId imageId,CString strNewImageFile,AcGePoint3d bpt,double width,double height,AcGePoint3dArray pa);
	static BOOL		detach(AcDbObjectId imageId,BOOL bDelete=TRUE);
	static void     changeOnlyImage(AcDbObjectId imageId,CString strNewImageFile);
	static BOOL		createRasterImageDef(CString strImageName, CString strImagePath,AcDbObjectId& defId);
	static void	    purge();
private:
	CString			 m_strImageName;
	CString			 m_strImagePath;
	AcGePoint3d		 m_origin;
	double			 m_width;
	double			 m_height;
	AcGePoint3dArray m_clipArr;

	


};


#endif // _ApRasterImage_H


