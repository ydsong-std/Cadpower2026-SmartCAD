// CustomImage.cpp: implementation of the CCustomImage class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "StdArx.h"
#include "resource.h"
#include "CustomImage.h"
#include "ImageJig.h"
//#include "PreviewFileDlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

#if !defined(_ACR23)
extern "C" HWND adsw_acadMainWnd();
#endif

CStringArray existImageList;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCustomImage::CCustomImage()
{

}

CCustomImage::~CCustomImage()
{

}

BOOL CCustomImage::CheckImageDic()
{
	Acad::ErrorStatus ErrorStatus;
	AcDbObjectId DictionaryId, DefId;
	AcDbDictionary* pDictionary;

	// Get Dictionary Id.
    DictionaryId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());
		// check
	    if (DictionaryId.asOldId() == 0) 
		// No Dictionary open.
		{
			return FALSE;
		}

    // Open AcDbDictionary.
	ErrorStatus = acdbOpenObject((AcDbObject*&)pDictionary, DictionaryId, AcDb::kForRead);
		// check
		if (ErrorStatus != Acad::eOk)
		// Failed to open Dictioary.
		{
			return FALSE;
	    }

	if(pDictionary->numEntries()<=0) {
		pDictionary->close();
		return FALSE;
	}

	TCHAR* temp;	
	CString imagename;
	AcDbDictionaryIterator* pIter = pDictionary->newIterator();
	existImageList.RemoveAll();
	for(;!pIter->done(); pIter->next()) {
		DefId = pIter->objectId();
		if(DefId == AcDbObjectId::kNull) continue;
		if(pDictionary->nameAt(DefId, temp) != Acad::eOk) continue;

		AcDbRasterImageDef* pTemp;
		acdbOpenObject((AcDbObject*&)pTemp, DefId, AcDb::kForRead);
		if(pTemp->entityCount()>0) imagename =  temp;		// x64...
		else imagename.Format(_T("\t%s"), temp);	
		existImageList.Add(imagename);
		pTemp->close();
	}
	delete pIter;
	delete temp;

	pDictionary->close();
	return TRUE;
}

Acad::ErrorStatus CCustomImage::createAcDbRasterImageDef(AcDbObjectId &parObjectId, CString parImageName, CString parImagePath)
{
	// declaration
	Acad::ErrorStatus	ErrorStatus;
	
	AcDbObjectId		DictionaryId;
    AcDbDictionary*     pDictionary;
	Adesk::Boolean		bNameInUse;

	AcGeVector2d sizePt;

	// Create new image def object
	AcDbRasterImageDef* pAcDbRasterImageDef = new AcDbRasterImageDef;			
		// check 
		if (pAcDbRasterImageDef == NULL)
		// Failed to create Definition.
			return Acad::eNullObjectPointer;

	// set source file name
	ErrorStatus = pAcDbRasterImageDef->setSourceFileName(parImagePath);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to set source file name.
		{
			ads_printf(_T("Error: Could not find the image file.\n"));	
			delete pAcDbRasterImageDef;
			return ErrorStatus;
		}

	// load image
	ErrorStatus = pAcDbRasterImageDef->load(); 
		// check
		if (ErrorStatus != Acad::eOk) 
		// Unable to load image.
		{
			ads_printf(_T("Error: Could not open the image file.\n"));	
			delete pAcDbRasterImageDef;
			return ErrorStatus;
		}

	// get image size - lado
	sizePt = pAcDbRasterImageDef->size();
	m_pixelWidth = sizePt.x;
	m_pixelHeight = sizePt.y;

	// Get Dictionary Id.
    DictionaryId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());
		// check
	    if (DictionaryId.asOldId() == 0) 
		// No Dictionary open.
		{
			// Create dictionary
			ErrorStatus = AcDbRasterImageDef::createImageDictionary(acdbHostApplicationServices()->workingDatabase(), DictionaryId);
				// check 
				if (ErrorStatus!= Acad::eOk)
				// Failed to create Dictionary.
				{
					delete pAcDbRasterImageDef;
					return ErrorStatus;
				}
		}

    // Open AcDbDictionary.
	ErrorStatus = acdbOpenObject((AcDbObject*&)pDictionary, DictionaryId, AcDb::kForWrite);
		// check
		if (ErrorStatus != Acad::eOk)
		// Failed to open Dictioary.
		{
	        delete pAcDbRasterImageDef;
			return ErrorStatus;
	    }

	// Check if image name already in use.
	bNameInUse = pDictionary->has(parImageName);
	if (!bNameInUse) 
	// name not in use
		// adds a new entry specified by newValue into the dictionary and returns Object Id.
		ErrorStatus = pDictionary->setAt(parImageName, pAcDbRasterImageDef, parObjectId);
	else
	// name in use
	{
		pDictionary->close();
		delete pAcDbRasterImageDef;
		return Acad::eHandleInUse;
	}

	// close Dicionary and Definition.
	pDictionary->close();
	pAcDbRasterImageDef->close();

	return ErrorStatus;
}

Acad::ErrorStatus CCustomImage::getAcDbRasterImageDef(AcDbObjectId &parObjectId, CString parImageName)
{
	// declaration
	Acad::ErrorStatus	ErrorStatus;
	
	AcDbObjectId		DictionaryId;
    AcDbDictionary*     pDictionary;
	Adesk::Boolean		bNameInUse;

	// Get Dictionary Id.
    DictionaryId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());
		// check
	    if (DictionaryId.asOldId() == 0) 
		// No Dictionary open.
		{
			return Acad::eNullObjectId;
		}

    // Open AcDbDictionary.
	ErrorStatus = acdbOpenObject((AcDbObject*&)pDictionary, DictionaryId, AcDb::kForRead);
		// check
		if (ErrorStatus != Acad::eOk)
		// Failed to open Dictioary.
		{
			return ErrorStatus;
	    }

	// Check if image name already in use.
	bNameInUse = pDictionary->has(parImageName);
	if (bNameInUse) {
		ErrorStatus = pDictionary->getAt(parImageName, parObjectId);
	}
	else
	{
		pDictionary->close();
		return Acad::eNotInDatabase;
	}

	AcGeVector2d sizePt;
	AcDbRasterImageDef* pAcDbRasterImageDef;
	ErrorStatus = acdbOpenObject(pAcDbRasterImageDef, parObjectId, AcDb::kForRead);
	if(ErrorStatus != Acad::eOk) return ErrorStatus;

	// get image size - lado
	sizePt = pAcDbRasterImageDef->size();
	m_pixelWidth = sizePt.x;
	m_pixelHeight = sizePt.y;

	// close Dicionary and Definition.
	pAcDbRasterImageDef->close();
	pDictionary->close();

	return ErrorStatus;
}

Acad::ErrorStatus CCustomImage::createAcDbRasterImage(AcDbObjectId &parEntityId, AcDbObjectId parObjectId)
{
	// declaration
	Acad::ErrorStatus	ErrorStatus;
	AcDbRasterImage*	pAcDbRasterImage;	// Entity
		
	// Create a new image entity.
	pAcDbRasterImage = new AcDbRasterImage;
		// check
		if ( pAcDbRasterImage == NULL)
		// Failed to initialize entity.
			return Acad::eNullEntityPointer;

	// Set Defintion id in Entity. ( link it to the specified image definition object)
	ErrorStatus = pAcDbRasterImage->setImageDefId(parObjectId);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to set image def id.
		{
			delete pAcDbRasterImage;
			return ErrorStatus;
		}

	AcGeVector3d u(m_dScale, 0, 0), v(0, m_dScale*m_pixelHeight/m_pixelWidth, 0), z(0, 0, 1);
	u.rotateBy(m_dRotateAngle, z);
	v.rotateBy(m_dRotateAngle, z);
	if(pAcDbRasterImage->setOrientation(asPnt3d(m_ptInsert), u, v) != Adesk::kTrue) 
		return Acad::eNotImplementedYet;

	pAcDbRasterImage->close();
	
	// Appends the entity to model space.
	ErrorStatus = appendToPaperOrModelSpace ((AcDbEntity*) pAcDbRasterImage, Adesk::kFalse);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to append entity to the paper or model space.
		{
			delete pAcDbRasterImage;
			return ErrorStatus;
		}
	
	// Set Entity ID to Attribute.
	parEntityId = pAcDbRasterImage->objectId();

	// close entity.
	pAcDbRasterImage->close();

	return ErrorStatus;
}

Acad::ErrorStatus CCustomImage::createAcDbRasterImageDefReactor(AcDbObjectId &parReactorId, AcDbObjectId parObjectId, AcDbObjectId parEntityId)
{
	// declaration
	Acad::ErrorStatus	ErrorStatus;

	AcDbRasterImage*			pAcDbRasterImage;			// Entity
	AcDbRasterImageDef*			pAcDbRasterImageDef;		// Definition
	AcDbRasterImageDefReactor*	pAcDbRasterImageDefReactor;	// Reactor

	// Disable image definition notification while changing the defintion reactor list.
	AcDbRasterImageDefReactor::setEnable(Adesk::kFalse);

	// open Definition
	ErrorStatus = acdbOpenObject((AcDbObject*&) pAcDbRasterImageDef, parObjectId, AcDb::kForWrite);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to open.
		{
			pAcDbRasterImageDef->close();
			return ErrorStatus;
		}

	// open Entity
	ErrorStatus = acdbOpenObject((AcDbObject*&) pAcDbRasterImage, parEntityId, AcDb::kForWrite);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to open.
		{
			pAcDbRasterImage->close();
			pAcDbRasterImageDef->close();
			return ErrorStatus;
		}

	// Create reactor.
		pAcDbRasterImageDefReactor = new AcDbRasterImageDefReactor;			

		// check 
		if (pAcDbRasterImageDefReactor == NULL)
		// Failed to create Reactor.
			return Acad::eNullObjectPointer;

	// Set the entity to be its owner.
	ErrorStatus = pAcDbRasterImageDefReactor->setOwnerId( parEntityId);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to set owner id.
		{
			pAcDbRasterImage->close();
			pAcDbRasterImageDef->close();
			delete pAcDbRasterImageDefReactor;
			return ErrorStatus;
		}

	// Link it to the definition object.
	ErrorStatus = acdbHostApplicationServices()->workingDatabase()->
					addAcDbObject( parReactorId, pAcDbRasterImageDefReactor);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to set owner id.
		{
			pAcDbRasterImage->close();
			pAcDbRasterImageDef->close();
			delete pAcDbRasterImageDefReactor;
			return ErrorStatus;
		}

	// Set Reactor Id.
	pAcDbRasterImage->setReactorId( parReactorId);

	// Adds the database resident object to the reactor list of the object.
	pAcDbRasterImageDef->addPersistentReactor(parReactorId);

	//close Reactor, Image, Definition.
	pAcDbRasterImageDefReactor->close();
	pAcDbRasterImageDef->close();
	pAcDbRasterImage->close();

	// Re-enable image def notification.
	AcDbRasterImageDefReactor::setEnable(Adesk::kTrue);
		
	return ErrorStatus;
}

Acad::ErrorStatus CCustomImage::appendToPaperOrModelSpace(AcDbEntity *parEntity, Adesk::Boolean parbToPaperSpace)
{
	// declaration
	Acad::ErrorStatus	ErrorStatus;

	AcDbDatabase*			pDataBase;
	AcDbBlockTable*			pBlockTable; 
	AcDbBlockTableRecord*	pBlockTableRecord;

	// get database
    pDataBase	= acdbHostApplicationServices()->workingDatabase();
		// check
	    if (pDataBase == NULL) 
		// No database
			return Acad::eNoDatabase;

	// get block table
	ErrorStatus = pDataBase->getSymbolTable(pBlockTable, AcDb::kForRead);
		// check
		if (ErrorStatus != Acad::eOk) 
		// Failed to get block table
			return ErrorStatus;

	// appends to ...
	if (parbToPaperSpace)
	// ... paper space		
		ErrorStatus = pBlockTable->getAt(ACDB_PAPER_SPACE, pBlockTableRecord, AcDb::kForWrite);
	else
	// ... model space by default
		ErrorStatus = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);

		// check
	    if (ErrorStatus != Acad::eOk)
		// Failed to get block table record
	    {
			pBlockTable->close();
			return ErrorStatus;
	    }
	
	// append entity to block table record
	ErrorStatus = pBlockTableRecord->appendAcDbEntity (parEntity);

    pBlockTableRecord->close();
    pBlockTable->close();
 
	return ErrorStatus;
}

BOOL CCustomImage::NewImageAttach()
{
	CString ImageName, ImagePath;
	AcDbObjectId ObjectId, ReactorId, EntityId;

	TCHAR szFilter[] =
_T("All image files |*.bmp; *.rle; *.dib; *.rst; *.gp4; *.mil; *.cal; *.cg4; *.flc; *.fli; *.bil; *.gif; *.ig4; *.igs; *.jpg; *.pcx; *.pct; *.png; *.rlc;	*.tga; *.tif; *.tiff|\
BMP (*.bmp;*.rle;*.dib)|*.bmp; *.rle; *.dib|\
CALS1 (*.rst;*.gp4;*.mil;*.cal;*.cg4)|*.rst; *.gp4; *.mil; *.cal; *.cg4|\
FLIC (*.flc;*.fli)|*.flc; *.fli|\
GEOSPOT (*.bil)|*.bil|\
GIF (*.gif)|*.gif|\
IG4 (*.ig4)|*.ig4|\
IGS (*.igs)|*.igs|\
JFIF (*.jpg)|*.jpg|\
PCX (*.pcx)|*.pcx|\
PICT (*.pct)|*.pct|\
PNG (*.png)|*.png|\
RLC (*.rlc)|*.rlc|\
TGA (*.tga)|*.tga|\
TIFF (*.tif;*.tiff)|*.tif; *.tiff|\
All Files (*.*)|*.*||");
	// \ 로 이을 때 사이에 tab문자가 있으면 이상한 글자가 나타난다.
	CAcModuleResourceOverride override;

//	CoInitialize(NULL);
	CFileDialog dialog(TRUE, NULL, NULL,
	//CPreviewFileDlg dialog(TRUE, NULL, NULL, 
		OFN_OVERWRITEPROMPT | OFN_EXPLORER | OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,
		szFilter, NULL);
//	dialog.m_ofn.lpstrInitialDir = _T("C:\\share");
	dialog.m_ofn.lpstrTitle = _T("가져올 그림 선택");

	int result = dialog.DoModal();
	if (result != IDOK) return FALSE;
	ImagePath = dialog.GetPathName();
	ImageName = dialog.GetFileTitle();
//	CoUninitialize();

	// Create image definition object.
	if (createAcDbRasterImageDef(ObjectId, ImageName, ImagePath) != Acad::eOk)
		return FALSE;

	if (GetPoint(NULL, _T("\n삽입점: "), m_ptInsert) != RTNORM) return FALSE;	

	AsdkRectJig *pJig = new AsdkRectJig(asPnt3d(m_ptInsert), m_pixelWidth, m_pixelHeight);
	pJig->doIt();
	m_dScale = pJig->Scale();
	m_dRotateAngle = pJig->Rotate();
	delete pJig;

	// Create image entity.
	if (createAcDbRasterImage(EntityId, ObjectId) != Acad::eOk)
		return FALSE;

	// Create image reactor.
	if (createAcDbRasterImageDefReactor(ReactorId, ObjectId, EntityId) != Acad::eOk)
		return FALSE;

	return TRUE;
}

BOOL CCustomImage::ExistImageAttach(CString name)
{
	AcDbObjectId ObjectId, ReactorId, EntityId;

	// Get image definition.
	if (getAcDbRasterImageDef(ObjectId, name) != Acad::eOk)
		return FALSE;

	if(GetPoint(NULL, _T("\n삽입점: "), m_ptInsert) != RTNORM) return FALSE;	

	AsdkRectJig *pJig = new AsdkRectJig(asPnt3d(m_ptInsert), m_pixelWidth, m_pixelHeight);
	pJig->doIt();
	m_dScale = pJig->Scale();
	m_dRotateAngle = pJig->Rotate();
	delete pJig;

	// Create image entity.
	if (createAcDbRasterImage(EntityId, ObjectId) != Acad::eOk)
		return FALSE;

	// Create image reactor.
	if (createAcDbRasterImageDefReactor(ReactorId, ObjectId, EntityId) != Acad::eOk)
		return FALSE;

	return TRUE;
}

BOOL CCustomImage::ImageDetach(CString name)
{
	Acad::ErrorStatus ErrorStatus;
	AcDbObjectId DictionaryId, DefId;
	AcDbDictionary* pDictionary;
	AcDbRasterImageDef* pDef;

    DictionaryId = AcDbRasterImageDef::imageDictionary(
						acdbHostApplicationServices()->workingDatabase());
    if (DictionaryId.asOldId() == 0) return FALSE;

	ErrorStatus = acdbOpenObject((AcDbObject*&)pDictionary, DictionaryId, AcDb::kForWrite);
	if (ErrorStatus != Acad::eOk) return FALSE;

	if(pDictionary->getAt(name, (AcDbObject*&)pDef, AcDb::kForWrite)!=Acad::eOk) {
		pDictionary->close();
		return FALSE;
	}

	// AcDbRasterImage 찾아서 지우기...
	AcDbBlockTable* pTable;
	AcDbBlockTableRecord* pRecord;
	AcDbBlockTableRecordIterator *pIterator;
	if(acdbHostApplicationServices()->workingDatabase()->getSymbolTable(pTable, AcDb::kForRead)
		!= Acad::eOk) {
		pDictionary->close();
		return FALSE;
	}
	if(pTable->getAt(ACDB_MODEL_SPACE, pRecord, AcDb::kForWrite) != Acad::eOk) {
		pDictionary->close();
		pTable->close();
		return FALSE;
	}
	pRecord->newIterator(pIterator);
	for(;!pIterator->done();pIterator->step()) {
		AcDbEntity* pTemp;
		pIterator->getEntity(pTemp, AcDb::kForWrite);
		AcDbRasterImage* pImage = AcDbRasterImage::cast(pTemp);
		if(pImage==NULL) {
			pTemp->close();
			continue;
		}
		AcDbObjectId rid = pImage->reactorId();
		AcDbObjectId did = pImage->imageDefId();
		TCHAR* temp;	
		pDictionary->nameAt(did, temp);
		if(name.CompareNoCase(temp)!=0) {
			pTemp->close();
			continue;
		}
		AcDbObject* pObject;
		acdbOpenObject(pObject, rid, AcDb::kForWrite);
	//	acdbHostApplicationServices()->workingDatabase()->removeReactor(pObject);
		pObject->erase();
		pObject->close();
		pImage->erase();
		pImage->close();
		delete temp;
	}

	// AcDbRasterImageDef 지우기
	pDef->erase();
	pDef->close();
	
	// Dictionary에서 definition 지우기
	ErrorStatus = pDictionary->remove(name);
	if(ErrorStatus!=Acad::eOk) {
		pTable->close();
		pRecord->close();
		pDictionary->close();
		return FALSE;
	}

	pTable->close();
	pRecord->close();
//	pDictionary->erase();
	pDictionary->close();

	return TRUE;
}
