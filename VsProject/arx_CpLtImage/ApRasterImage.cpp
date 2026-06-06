#include "stdafx.h"
#include "dbapserv.h"
#include "ApRasterImage.h"	

ApRasterImage::ApRasterImage()
{
	m_strImageName=_T("");	
	m_strImagePath=_T("");	
	m_width=0;
	m_height=0;
	m_origin=AcGePoint3d(0.0,0.0,0.0);
}

void ApRasterImage::setClipBoundary(AcGePoint3dArray pa)
{
	m_clipArr.append(pa);	
	m_clipArr.append(m_clipArr[0]);
	
}

void ApRasterImage::setImagePath(CString szImagePath)
{
	m_strImagePath=szImagePath;
	m_strImageName=suggestName(szImagePath);
}

CString ApRasterImage::getFileTitle(CString szImagePath)
{		
	CString fileName;
	TCHAR szFileName[_MAX_PATH];	

	_tsplitpath((LPCTSTR)szImagePath, NULL, NULL, szFileName, NULL);	

	fileName = szFileName;		// x64...

	return fileName;
}

CString ApRasterImage::suggestName(CString szImagePath)
{
	AcDbObjectId		dicId;  // Dictionary Id
    AcDbDictionary*     pDictionary;	
	
	// Get Dictionary Id.
    dicId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());			
	if(dicId.asOldId() == 0){ // No Dictionary open.	
		return getFileTitle(szImagePath);
	}

    // Open AcDbDictionary.
	if(acdbOpenObject((AcDbObject*&)pDictionary, dicId, AcDb::kForRead)!=Acad::eOk){		
	   return getFileTitle(szImagePath);
	}
	
	AcDbDictionaryIterator* pDictIter = pDictionary->newIterator();
    AcDbRasterImageDef *pDef;    

    for (; !pDictIter->done(); pDictIter->next()) {        
        pDictIter->getObject((AcDbObject *&)pDef, AcDb::kForRead);

		CString strFile;						
		strFile = pDef->sourceFileName();			// x64...

		if(strFile.CompareNoCase(szImagePath)==0){
			CString strName;
			TCHAR *pName=NULL;	

			pDictionary->nameAt(pDef->objectId(),pName);		
			strName = pName;		// x64...

			if(pName!=NULL) free(pName);
			
			pDef->close();
			delete pDictIter;
			pDictionary->close();
			return strName;
		}
        pDef->close();
        
    }
    delete pDictIter;

	CString strImageName;

	TCHAR pImageName[100];	
	
	pImageName[0]=0x0;

	AcDbRasterImageDef::suggestName(pDictionary,(LPCTSTR)szImagePath,pImageName, 100);

	if(pImageName!=NULL){	
		strImageName = pImageName;			// x64...
	}
	else strImageName=getFileTitle(szImagePath);

	pDictionary->close();
	return strImageName;
}

BOOL ApRasterImage::attach(AcDbObjectId& imageId)
{
	AcDbObjectId defId;			// AcDbRasterImageDef Id
	AcDbObjectId reactorId;		// AcDbRasterImageDefReactor Id

	
	if(m_strImagePath.GetLength()==0) return FALSE;
	if(!createRasterImageDef(defId)) return FALSE;		
	if(!createRasterImage(imageId, defId)) return FALSE;		
	if(!createRasterImageDefReactor(reactorId, defId, imageId)) return FALSE;		
	
	return TRUE;
}

BOOL ApRasterImage::createRasterImageDef(AcDbObjectId& defId)
{
	AcDbRasterImageDef*	pAcDbRasterImageDef = NULL;	// Definition
	
	AcDbObjectId		dicId;  // Dictionary Id
    AcDbDictionary*     pDictionary;
	Adesk::Boolean		bNameInUse;	
	
	// Get Dictionary Id.
    dicId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());			
	if(dicId.asOldId() == 0){ // No Dictionary open.	
		// Create dictionary
		if(AcDbRasterImageDef::createImageDictionary(acdbHostApplicationServices()->workingDatabase(), dicId)!=Acad::eOk){				
			//delete pAcDbRasterImageDef;
			return FALSE;		
		}
	}

    // Open AcDbDictionary.
	if(acdbOpenObject((AcDbObject*&)pDictionary, dicId, AcDb::kForWrite)!=Acad::eOk){		
	   // delete pAcDbRasterImageDef;
		return FALSE;	
	}

		
	// Check if image name already in use.
	bNameInUse = pDictionary->has(m_strImageName);
	if(!bNameInUse){ // name not in use			
		
		// Create new image def object
		
		pAcDbRasterImageDef = new AcDbRasterImageDef;					
		if(pAcDbRasterImageDef == NULL) return FALSE;
		
		/*
		// set source file name
		if(pAcDbRasterImageDef->setActiveFileName(m_strImagePath)!=Acad::eOk){
			delete pAcDbRasterImageDef;
			pDictionary->close();
			return FALSE;
		}
		*/
		
		// set source file name
		if(pAcDbRasterImageDef->setSourceFileName(m_strImagePath)!=Acad::eOk){
			delete pAcDbRasterImageDef;
			pDictionary->close();
			return FALSE;
		}
		
		//pAcDbRasterImageDef->setActiveFileName(m_strImageName+".bmp");
		// load image
		if(pAcDbRasterImageDef->load()!=Acad::eOk){  					
			delete pAcDbRasterImageDef;
			pDictionary->close();
			return FALSE;
		}
		
		// adds a new entry specified by newValue into the dictionary and returns Object Id.
		pDictionary->setAt(m_strImageName, pAcDbRasterImageDef, defId);		
		
	//	pAcDbRasterImageDef->setSourceFileName(m_strImageName+".bmp");

		pAcDbRasterImageDef->close();
	}
	else{	// name in use	
		pDictionary->close();
		//delete pAcDbRasterImageDef;
		pDictionary->getAt(m_strImageName,defId);
		return TRUE;
	}

	// close Dicionary and Definition.
	pDictionary->close();
	

	return TRUE;
}

BOOL ApRasterImage::createRasterImageDef(CString strImageName, CString strImagePath,AcDbObjectId& defId)
{
	AcDbRasterImageDef*	pAcDbRasterImageDef = NULL;	// Definition
	
	AcDbObjectId		dicId;  // Dictionary Id
    AcDbDictionary*     pDictionary;
	Adesk::Boolean		bNameInUse;	
	
	// Get Dictionary Id.
    dicId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());			
	if(dicId.asOldId() == 0){ // No Dictionary open.	
		// Create dictionary
		if(AcDbRasterImageDef::createImageDictionary(acdbHostApplicationServices()->workingDatabase(), dicId)!=Acad::eOk){				
			//delete pAcDbRasterImageDef;
			return FALSE;		
		}
	}

    // Open AcDbDictionary.
	if(acdbOpenObject((AcDbObject*&)pDictionary, dicId, AcDb::kForWrite)!=Acad::eOk){		
	   // delete pAcDbRasterImageDef;
		return FALSE;	
	}

		
	// Check if image name already in use.
	bNameInUse = pDictionary->has(strImageName);
	if(!bNameInUse){ // name not in use			
		
		// Create new image def object
		
		pAcDbRasterImageDef = new AcDbRasterImageDef;					
		if(pAcDbRasterImageDef == NULL) return FALSE;
		
		/*
		// set source file name
		if(pAcDbRasterImageDef->setActiveFileName(m_strImagePath)!=Acad::eOk){
			delete pAcDbRasterImageDef;
			pDictionary->close();
			return FALSE;
		}
		*/
		
		// set source file name
		if(pAcDbRasterImageDef->setSourceFileName(strImagePath)!=Acad::eOk){
			delete pAcDbRasterImageDef;
			pDictionary->close();
			return FALSE;
		}
		
		//pAcDbRasterImageDef->setActiveFileName(m_strImageName+".bmp");
		// load image
		if(pAcDbRasterImageDef->load()!=Acad::eOk){  					
			delete pAcDbRasterImageDef;
			pDictionary->close();
			return FALSE;
		}
		
		// adds a new entry specified by newValue into the dictionary and returns Object Id.
		pDictionary->setAt(strImageName, pAcDbRasterImageDef, defId);		
		
	//	pAcDbRasterImageDef->setSourceFileName(m_strImageName+".bmp");

		pAcDbRasterImageDef->close();
	}
	else{	// name in use	
		pDictionary->close();
		//delete pAcDbRasterImageDef;
		pDictionary->getAt(strImageName,defId);
		return TRUE;
	}

	// close Dicionary and Definition.
	pDictionary->close();
	

	return TRUE;
}


BOOL ApRasterImage::createRasterImage (AcDbObjectId& imageId, AcDbObjectId defId)
{	
	AcDbRasterImage*	pAcDbRasterImage=NULL;	// Entity
	AcGeVector3d        uVec,vVec;
	AcGeVector2d		imageSize;

	// Create a new image entity.
	pAcDbRasterImage = new AcDbRasterImage;
	if(pAcDbRasterImage == NULL) return FALSE;
	
	// Set Defintion id in Entity. ( link it to the specified image definition object)
	if(pAcDbRasterImage->setImageDefId(defId)!=Acad::eOk){
		delete pAcDbRasterImage;
		return FALSE;	
	}
	
	imageSize=pAcDbRasterImage->imageSize();

	if(m_width==0) m_width=imageSize.x;
	uVec.set(m_width,0,0);

	if(m_height==0) m_height=imageSize.y;
	vVec.set(0,m_height,0);	
	
	// Set orientation.
	pAcDbRasterImage->setOrientation(m_origin, uVec, vVec );	

	if(m_clipArr.length()>2){
		AcGeMatrix3d mat;
		AcGePoint2dArray clipBoundary;				
		
		pAcDbRasterImage->getPixelToModelTransform(mat); 

		for(int i=0;i<m_clipArr.length();i++){
			AcGePoint3d tpt=mat.inverse()*m_clipArr[i];
			clipBoundary.append(AcGePoint2d(tpt.x,tpt.y));	
		}		
		pAcDbRasterImage->setClipBoundary(AcDbRasterImage::kPoly, clipBoundary);
		pAcDbRasterImage->setDisplayOpt(AcDbRasterImage::kClip,Adesk::kTrue);		
	}
	else 
		pAcDbRasterImage->setDisplayOpt(AcDbRasterImage::kTransparent,Adesk::kTrue);

	
	// Appends the entity to model space.
	if(!appendToPaperOrModelSpace ((AcDbEntity*) pAcDbRasterImage, Adesk::kFalse)){		
		delete pAcDbRasterImage;
		return FALSE;
	}	

	// Set Entity ID to Attribute.
	imageId = pAcDbRasterImage->objectId();

	// close entity.
	pAcDbRasterImage->close();
	
	return TRUE;
}



BOOL ApRasterImage::createRasterImageDefReactor(AcDbObjectId& reactorId, AcDbObjectId  defId, AcDbObjectId imageId)
{
	AcDbRasterImage*			pAcDbRasterImage;			// Entity
	AcDbRasterImageDef*			pAcDbRasterImageDef;		// Definition
	AcDbRasterImageDefReactor*	pAcDbRasterImageDefReactor=NULL;	// Reactor


	// Disable image definition notification while changing the defintion reactor list.
	AcDbRasterImageDefReactor::setEnable(Adesk::kFalse);

	// open Definition
	if(acdbOpenObject((AcDbObject*&) pAcDbRasterImageDef, defId, AcDb::kForWrite)!=Acad::eOk){
		pAcDbRasterImageDef->close();
		return FALSE;
	}

	// open Entity
	if(acdbOpenObject((AcDbObject*&) pAcDbRasterImage, imageId, AcDb::kForWrite)!=Acad::eOk){		
		pAcDbRasterImage->close();
		pAcDbRasterImageDef->close();
		return FALSE;
	}

	// Create reactor.
	pAcDbRasterImageDefReactor = new AcDbRasterImageDefReactor;					
	if(pAcDbRasterImageDefReactor == NULL) return FALSE;		

	// Set the entity to be its owner.
	if(pAcDbRasterImageDefReactor->setOwnerId(imageId)!=Acad::eOk){		
		pAcDbRasterImage->close();
		pAcDbRasterImageDef->close();
		delete pAcDbRasterImageDefReactor;
		return FALSE;
	}

	// Link it to the definition object.
	if(acdbHostApplicationServices()->workingDatabase()->addAcDbObject(reactorId, pAcDbRasterImageDefReactor)!=Acad::eOk){		
		pAcDbRasterImage->close();
		pAcDbRasterImageDef->close();
		delete pAcDbRasterImageDefReactor;
		return FALSE;
	}

	// Set Reactor Id.
	pAcDbRasterImage->setReactorId(reactorId);

	// Adds the database resident object to the reactor list of the object.
	pAcDbRasterImageDef->addPersistentReactor(reactorId);


	//close Reactor, Image, Definition.
	pAcDbRasterImageDefReactor->close();
	pAcDbRasterImageDef->close();
	pAcDbRasterImage->close();

	// Re-enable image def notification.
	AcDbRasterImageDefReactor::setEnable(Adesk::kTrue);		
	
	return TRUE;
}


BOOL ApRasterImage::clipImage(AcDbObjectId imageId,AcGePoint3dArray pa)
{
	AcDbRasterImage* pAcDbRasterImage;		// Entity

	if(acdbOpenObject((AcDbObject*&) pAcDbRasterImage, imageId, AcDb::kForWrite)!=Acad::eOk) return FALSE;

	// Get current clip boundary.
	AcGePoint2dArray clipBoundary;

	AcGeMatrix3d mat;
	pAcDbRasterImage->getPixelToModelTransform(mat); 

	for(int i=0;i<pa.length();i++){
		AcGePoint3d tpt=mat.inverse()*pa[i];
		clipBoundary.append(AcGePoint2d(tpt.x,tpt.y));	
	}
	if(clipBoundary.first()!= clipBoundary.last()) clipBoundary.append(clipBoundary[0]);

	if(pAcDbRasterImage->setClipBoundary(AcDbRasterImage::kPoly, clipBoundary)!=Acad::eOk){
		ads_printf(_T("Error: Set clipping boundary failed.\n"));	
		pAcDbRasterImage->close();
		return FALSE;
	}
	pAcDbRasterImage->setDisplayOpt(AcDbRasterImage::kClip,Adesk::kTrue);		

	pAcDbRasterImage->close();

	return TRUE;
}

BOOL ApRasterImage::getClipBoundary(AcDbObjectId imageId,AcGePoint3dArray& pa)
{
	AcDbRasterImage* pAcDbRasterImage;		// Entity

	if(acdbOpenObject((AcDbObject*&) pAcDbRasterImage, imageId, AcDb::kForRead)!=Acad::eOk) return FALSE;

	// Get current clip boundary.
	AcGePoint2dArray clipBoundary;

	clipBoundary=pAcDbRasterImage->clipBoundary();

	AcGeMatrix3d mat;
	pAcDbRasterImage->getPixelToModelTransform(mat); 

	for(int i=0;i<clipBoundary.length();i++){
		AcGePoint3d cpt(clipBoundary[i].x,clipBoundary[i].y,0.0);
		AcGePoint3d tpt=mat*cpt;
		pa.append(tpt);		
	}	
	
	pAcDbRasterImage->close();

	return TRUE;
}

BOOL ApRasterImage::getImageName(AcDbObjectId imageId,CString& strImageName)
{
	AcDbRasterImage* pImage;			
	AcDbObjectId dicId;	
	AcDbDictionary* pDictionary;

	if(acdbOpenObject((AcDbObject*&) pImage, imageId, AcDb::kForRead)!=Acad::eOk) return FALSE;	

	dicId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());	
	if(dicId.asOldId() == 0){
		pImage->close();
		return FALSE;		
	}

	if(acdbOpenObject((AcDbObject*&)pDictionary, dicId, AcDb::kForRead)!=Acad::eOk){
		pImage->close();
		return FALSE;
	}

	TCHAR *pName=NULL;	

	pDictionary->nameAt(pImage->imageDefId(),pName);		
	strImageName = pName;		// x64...
	if(pName!=NULL) free(pName);

	pDictionary->close();
	pImage->close();	
	
	return TRUE;
}

BOOL ApRasterImage::getSourceFileName(AcDbObjectId imageId,CString& strSourceFileName)
{
	AcDbRasterImage* pImage;			
	AcDbRasterImageDef* pImageDef;		

	if(acdbOpenObject((AcDbObject*&) pImage, imageId, AcDb::kForRead)!=Acad::eOk) return FALSE;	
	if(acdbOpenObject((AcDbObject*&) pImageDef, pImage->imageDefId(), AcDb::kForRead)!=Acad::eOk){
		pImage->close();
		return FALSE;	
	}
	strSourceFileName = pImageDef->sourceFileName();		// x64...
	
	pImageDef->close();
	pImage->close();		
	
	return TRUE;
}

void ApRasterImage::changeImage(AcDbObjectId imageId,CString strNewImageFile)
{
	AcDbRasterImage* pImage;			
	AcDbRasterImageDef* pImageDef;		

	if(acdbOpenObject((AcDbObject*&) pImage, imageId, AcDb::kForRead)!=Acad::eOk) return;	
	if(acdbOpenObject((AcDbObject*&) pImageDef, pImage->imageDefId(), AcDb::kForWrite)!=Acad::eOk){
		pImage->close();
		return;	
	}

	pImage->close();	

	pImageDef->setSourceFileName(strNewImageFile);
	pImageDef->setActiveFileName(strNewImageFile);
	pImageDef->load();
	
	pImageDef->close();	
 }

void ApRasterImage::changeImage(AcDbObjectId imageId,CString strNewImageFile,AcGePoint3d bpt,double width,double height,AcGePoint3dArray pa)
{
	AcDbRasterImage* pImage;			
	AcDbRasterImageDef* pImageDef;		

	if(acdbOpenObject((AcDbObject*&) pImage, imageId, AcDb::kForWrite)!=Acad::eOk) return;	
	if(acdbOpenObject((AcDbObject*&) pImageDef, pImage->imageDefId(), AcDb::kForWrite)!=Acad::eOk){
		pImage->close();
		return;	
	}	

	pImageDef->setSourceFileName(strNewImageFile);
	pImageDef->setActiveFileName(strNewImageFile);
	pImageDef->load();	

	/*
	
	AcGeVector3d uVec,vVec;
	uVec.set(width,0,0);
	vVec.set(0,height,0);	
	
	// Set orientation.
	pImage->setOrientation(bpt, uVec, vVec );	
	
	// Get current clip boundary.
	AcGePoint2dArray clipBoundary;

	AcGeMatrix3d mat;
	pImage->getPixelToModelTransform(mat); 

	for(int i=0;i<pa.length();i++){
		AcGePoint3d tpt=mat.inverse()*pa[i];
		clipBoundary.append(AcGePoint2d(tpt.x,tpt.y));	
	}
	if(clipBoundary.first()!= clipBoundary.last()) clipBoundary.append(clipBoundary[0]);

	if(pImage->setClipBoundary(AcDbRasterImage::kPoly, clipBoundary)!=Acad::eOk){
		ads_printf("Error: Set clipping boundary failed.\n"); 
		pImage->close();
		pImageDef->close();
		return ;
	}
	pImage->setDisplayOpt(AcDbRasterImage::kClip,Adesk::kTrue);	
*/
	pImage->close();
	pImageDef->close();		
	
 }

void ApRasterImage::changeOnlyImage(AcDbObjectId imageId,CString strNewImageFile)
{
	/*
	CString strImageName,strImagePath;
	AcDbObjectId imageDefId;

	strImagePath=strNewImageFile;
	strImageName=suggestName(strImagePath);
	
	ads_printf("\nimageName:%s",strImageName);

	AcDbRasterImage* pImage;
	AcDbRasterImageDef* pImageDef;	
	
	if(acdbOpenObject((AcDbObject*&) pImage, imageId, AcDb::kForWrite)!=Acad::eOk) return;	
ads_printf("\n111111111111");

	AcGeVector2d imageSize;
	imageSize=pImage->imageSize();

	if(!ApRasterImage::createRasterImageDef(strImageName,strImagePath,imageDefId)) return;
ads_printf("\n222222222");
	if(acdbOpenObject((AcDbObject*&) pImageDef, imageDefId, AcDb::kForWrite)!=Acad::eOk){
		pImage->close();
		return;	
	}

	AcDbRasterImageDefReactor::setEnable(Adesk::kFalse);
	
	pImage->setImageDefId(imageDefId);	
	pImageDef->addPersistentReactor(pImage->reactorId());

	
	AcGeVector3d uVec,vVec;
	AcGePoint3d bpt;
	
	uVec.set(imageSize.x,0,0);
	vVec.set(0,imageSize.y,0);	
	
ads_printf("\nsize(%d,%d)",imageSize.x,imageSize.y);
	// Set orientation.
pImage->setOrientation(AcGePoint3d::kOrigin, uVec, vVec );	
	
	pImage->setDisplayOpt(AcDbRasterImage::kTransparent,Adesk::kTrue);
ads_printf("\n3333333222222222");
	
//	pImage->draw();	

ads_printf("\n44444444444443333333222222222");
	pImageDef->close();
	pImage->close();

	AcDbRasterImageDefReactor::setEnable(Adesk::kTrue);
	*/
}

// imageId에 해당하는 image를 지우고 imagedef를 detach한다.
BOOL ApRasterImage::detach(AcDbObjectId imageId,BOOL bDelete)
{
	AcDbRasterImage* pImage;			
	AcDbRasterImageDef* pImageDef;		
	AcDbObjectId defId;

	if(acdbOpenObject((AcDbObject*&) pImage, imageId, AcDb::kForWrite)!=Acad::eOk) return FALSE;	
	if(acdbOpenObject((AcDbObject*&) pImageDef, pImage->imageDefId(), AcDb::kForWrite)!=Acad::eOk){
		pImage->close();
		return FALSE;	
	}	
	pImage->erase();
	pImage->close();	

	if(pImageDef->entityCount()>0) return TRUE;

	CString strSourceFileName;
	strSourceFileName = pImageDef->sourceFileName();		// x64...
	
	defId=pImageDef->objectId(); 
	pImageDef->unload();

	if(bDelete) DeleteFile(strSourceFileName);

	pImageDef->close();
	
	AcDbObjectId dicId;
	AcDbDictionary* pDictionary;

	dicId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());	
	if(dicId.asOldId() == 0) return TRUE;
		
	if(acdbOpenObject((AcDbObject*&)pDictionary, dicId, AcDb::kForWrite)!=Acad::eOk){	
		return FALSE;
	}

	pDictionary->remove(defId);
	pDictionary->close();

	return TRUE;
}

void ApRasterImage::purge()
{
	AcDbObjectId		dicId;  // Dictionary Id
    AcDbDictionary*     pDictionary;

	dicId = AcDbRasterImageDef::imageDictionary(acdbHostApplicationServices()->workingDatabase());	
	if(dicId.asOldId() == 0) return;		

	if(acdbOpenObject((AcDbObject*&)pDictionary, dicId, AcDb::kForWrite)!=Acad::eOk) return;
	
	AcDbDictionaryIterator* pDictIter = pDictionary->newIterator();
    AcDbRasterImageDef *pDef;    

    for (; !pDictIter->done(); pDictIter->next()) {        
        pDictIter->getObject((AcDbObject *&)pDef, AcDb::kForWrite);
		if(pDef->entityCount()==0){
			CString strSourceFileName;
			strSourceFileName = pDef->sourceFileName();		// x64...
			strSourceFileName.MakeUpper();		

			pDef->unload();
			pDictionary->remove(pDef->objectId());

			if(strSourceFileName.Find(_T("_AP"))>=0) DeleteFile(strSourceFileName);	
		}
		pDef->close();        
    }
    delete pDictIter;
    pDictionary->close();

}

BOOL ApRasterImage::appendToPaperOrModelSpace (AcDbEntity* pEntity, Adesk::Boolean parbToPaperSpace)
{	
	AcDbDatabase*			pDataBase;
	AcDbBlockTable*			pBlockTable; 
	AcDbBlockTableRecord*	pBlockTableRecord;


	// get database
    pDataBase = acdbHostApplicationServices()->workingDatabase();		
	if(pDataBase == NULL) return FALSE;		

	// get block table
	if(pDataBase->getSymbolTable(pBlockTable, AcDb::kForRead)!=Acad::eOk) return FALSE;
		

	int rc;
	if(parbToPaperSpace)
		rc = pBlockTable->getAt(ACDB_PAPER_SPACE, pBlockTableRecord, AcDb::kForWrite);
	else	
		rc = pBlockTable->getAt(ACDB_MODEL_SPACE, pBlockTableRecord, AcDb::kForWrite);
	
	if(rc != Acad::eOk){
		pBlockTable->close();
		return FALSE;
	}
	

	// append entity to block table record
	pBlockTableRecord->appendAcDbEntity(pEntity);

    pBlockTableRecord->close();
    pBlockTable->close();
 
	return TRUE;
}
