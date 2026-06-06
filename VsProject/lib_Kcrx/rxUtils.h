//----------------------------------------------------------------
//
//  rxUtils.h
// 
//  Author		: Lim seok woo
//  Description : rxLib utility module header file
//
//----------------------------------------------------------------

#ifndef __RX_UTILS_H_INCLUDED__
#define __RX_UTILS_H_INCLUDED__

#include "acgi.h"
#include "dbpl.h"

extern ads_point __rxBasePt;
extern ads_point __rxNextPt;
extern ads_matrix __rxMatrix;

//================================================================
// Struct : rxUtils
//----------------------------------------------------------------
//
//
//
//================================================================
struct rxUtils {
public:
	enum Color {
		kByBlock	= 0,
	    kRed		= 1,
	    kYellow		= 2,
		kGreen		= 3,
		kCyan		= 4,
		kBlue		= 5,
		kMagenta	= 6,
		kWhite		= 7,
		kByLayer	= 256
	};

	enum LinetypeFile {
		kStandardLinetypes,
		kComplexLinetypes,
		kAllLinetypes
	};

	enum LinearUnit {
		kCurrentLU 		= -1,
		kScientific		= 1,
		kDecimal		= 2,
		kEngineering	= 3,
		kArchitectural	= 4,
		kFractional		= 5
	};

	enum AngularUnit {
		kCurrentAU		= -1,
		kDegrees		= 0,
		kDegMinSec		= 1,
		kGrads			= 2,
		kRadians		= 3,
		kSurveyor		= 4
	};

	enum Precision {
		kCurrentPrecLU	= -1,
		kCurrentPrecAU	= -1
	};

//----------------------------------------------------------------
// Utility Functions
//----------------------------------------------------------------
static int					
getPoint(TCHAR* pMsg, AcGePoint2d& ptTo);

static int					
getPoint(AcGePoint2d& ptFrom, TCHAR* pMsg, AcGePoint2d& ptTo);

static int					
getPoint(TCHAR* pMsg, AcGePoint3d& ptTo);

static int					
getPoint(AcGePoint3d& ptFrom, TCHAR* pMsg, AcGePoint3d& ptTo);

static int
getDist(TCHAR* pMsg, double& dist);

static int				
getDist(AcGePoint3d& ptFrom, TCHAR* pMsg, double& dist);

static AcGePoint2d		
convert2d(const AcGePoint3d& pt);

static void				
getXUcs(const AcDbDatabase* pDb, AcGeVector3d& v);

static void				
getYUcs(const AcDbDatabase* pDb, AcGeVector3d& v);

static void				
getZUcs(const AcDbDatabase* pDb, AcGeVector3d& v);

static int				
wcsToUcs(ads_point pt1, ads_point pt2, Adesk::Boolean vec = Adesk::kFalse);

static int
wcsToEcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec = Adesk::kFalse);

static int				
ucsToWcs(ads_point pt1, ads_point pt2, Adesk::Boolean vec = Adesk::kFalse);

static int
ucsToEcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec = Adesk::kFalse);

static int
ecsToWcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec = Adesk::kFalse);

static int
ecsToUcs(ads_point pt1, ads_point pt2, ads_point norm, Adesk::Boolean vec = Adesk::kFalse);

static void 			
errorMsg(Acad::ErrorStatus msgId);

static void 			
errorAlert(Acad::ErrorStatus msgId);

static const TCHAR* 		
errorStr(Acad::ErrorStatus msgId);

static void				
stubMsg(LPCTSTR msg);

static Acad::ErrorStatus	
findStandardAcadFile(LPCTSTR fileToFind, CString& foundFile);

static AcDbEntity*	
selectEntity(LPCTSTR prompt, AcDb::OpenMode openMode = AcDb::kForRead);

static BOOL			
selectEntity(LPCTSTR prompt, AcDbObjectId& objId);

static BOOL			
selectEntityOrObject(AcDbObjectId& objId);

static LPCTSTR		
ptToStr(const AcGePoint3d& pt, CString& str, int unit = -1, int prec = -1);

static LPCTSTR		
ptToStr(const AcGePoint2d& pt, CString& str, int unit = -1, int prec = -1);

static LPCTSTR		
vectorToStr(const AcGeVector3d& vec, CString& str, int unit = -1, int prec = -1);

static LPCTSTR		
vectorToStr(const AcGeVector2d& vec, CString& str, int unit = -1, int prec = -1);

static LPCTSTR		
angleToStr(const double angle, CString& str, int unit = -1, int prec = -1);

static LPCTSTR		
doubleToStr(const double realVal, CString& str, int unit = -1, int prec = -1);

static LPCTSTR		
intToStr(const int intVal, CString& str);

static LPCTSTR		
booleanToStr(BOOL b, CString& str);

static LPCTSTR		
colorToStr(int color, CString& str, BOOL convertStandard = TRUE);

static LPCTSTR		
objToHandleStr(const AcDbObject* obj, CString& str);

static LPCTSTR		
objToEnameStr(const AcDbObject* obj, CString& str);

static LPCTSTR		
objToClassStr(const AcRxObject* obj);

static void			
stuffAcadCmdLine(const CString& str);

static void			
clearAcadCmdLine();

static Acad::ErrorStatus	
getPlinePointArrayFromUser(AcGePoint3dArray& vertices);

static void					
grdrawPline(const AcGePoint3dArray& pts, BOOL close, BOOL hilite);

static void
grdrawLine(const AcGePoint3d pt1, const AcGePoint3d pt2, BOOL hilite);

static void
grdrawArc(const AcGePoint3d pt1, const AcGePoint3d pt2, const AcGePoint3d pt3, BOOL hilite);

static void					
debugPause(LPCTSTR msg);

static void
debugCircle(const AcGePoint3d cpt, const double radius);

static Acad::ErrorStatus	
getFileName(BOOL isForWrite, LPCTSTR prompt, LPCTSTR def, LPCTSTR ext, CString& fname,
			BOOL defIsDirectory = TRUE, BOOL allowArbitraryExt = FALSE);

static Acad::ErrorStatus	
getFileNameForRead(LPCTSTR prompt, LPCTSTR def, LPCTSTR ext, CString& fname,
				   BOOL defIsDirectory = TRUE, BOOL allowArbitraryExt = FALSE);

static Acad::ErrorStatus	
getFileNameForWrite(LPCTSTR prompt, LPCTSTR def, LPCTSTR ext, CString& fname,
					BOOL defIsDirectory = TRUE, BOOL allowArbitraryExt = FALSE);

static rxCmdPrompt::Status	
yesNoPrompt(LPCTSTR msg, BOOL& answer);

static rxCmdPrompt::Status
yesNoPromptDef(LPCTSTR msg, BOOL& answer, BOOL def);

static rxCmdPrompt::Status	
getNewSymbolName(LPCTSTR msg, AcRxClass* symType, CString& symName);

static rxCmdPrompt::Status	
getExistingSymbolName(LPCTSTR msg, AcRxClass* symType, CString& symName, BOOL allowPipes = TRUE);

static void	
alertBox(LPCTSTR msg);

static void	
stopAlertBox(LPCTSTR msg);

static void	
infoAlertBox(LPCTSTR msg);

static void	
stubAlert(LPCTSTR msg);

static UINT	
yesNoAlert(LPCTSTR msg, UINT defButton = IDYES);

static UINT	
yesNoCancelAlert(LPCTSTR msg, UINT defButton = IDCANCEL);

static void	
fillListBox(const rxStrList& slist, CListBox& lb, int defIndex = 0);

static void	
fillListBox(const rxStrObjIdList& slist, CListBox& lb, int defIndex = 0);

static void	
fillListBox(const rxStrObjIdList& slist, CComboBox& cb, int defIndex = 0);

static void	
enableDlgItem(CWnd* parentWnd, UINT resId, BOOL enableIt);

static void	
hideDlgItem(CWnd* parentWnd, UINT resId, BOOL hideIt);

static int	
getListViewCurrentSelection(CListCtrl& listCtrl);	

static BOOL	
isWin95_NT40_shell();	

static BOOL	
getFname(LPCTSTR title, LPCTSTR ext, LPCTSTR defFname, CString& fname);

static AcDbEntity*	
openAcDbEntity(ads_name ent, AcDb::OpenMode openMode = AcDb::kForRead);

static AcDbEntity*	
openAcDbEntity(const AcDbObjectId& objId, AcDb::OpenMode openMode = AcDb::kForRead);

static AcDbObject*	
openAcDbObject(const AcDbObjectId& objId, AcDb::OpenMode openMode = AcDb::kForRead);

static Acad::ErrorStatus	
objIdToEname(const AcDbObjectId& objId, ads_name& ent);

static Acad::ErrorStatus	
enameToObjId(ads_name ent, AcDbObjectId& objId);

static Acad::ErrorStatus	
handleStrToObjId(LPCTSTR handleStr, AcDbObjectId& objId, BOOL speak = TRUE);

static LPCTSTR				
objIdToHandleStr(const AcDbObjectId& objId, CString& str);

static Acad::ErrorStatus	
cloneAndXformObjects(const AcDbObjectId& entToClone,
					 const AcDbObjectId& ownerBlockId, const AcGeMatrix3d& xformMat,
					 BOOL debugSpeak = FALSE);

static Acad::ErrorStatus	
cloneAndXformObjects(const AcDbObjectIdArray& entsToClone,
					 const AcDbObjectId& ownerBlockId, const AcGeMatrix3d& xformMat,
					 BOOL debugSpeak = FALSE);

static Acad::ErrorStatus	
cloneObjects(const AcDbObjectId& entToClone,
			 const AcDbObjectId& ownerBlockId,
			 BOOL debugSpeak = FALSE);

static Acad::ErrorStatus	
cloneObjects(const AcDbObjectIdArray& entsToClone,
			 const AcDbObjectId& ownerBlockId,
			 BOOL debugSpeak = FALSE);

static BOOL		
plineHasWidth(const AcDb2dPolyline* pline);

static BOOL		
plineHasWidth(const AcDbPolyline* pline);

static BOOL		
plineHasWidth(const AcDbPolyline* pline, int startIndex, int numSegs);

static int		
numSegments(const AcDbPolyline* pline);

static void		
collectVertices(const AcDb2dPolyline* pline, AcGePoint3dArray& pts,
				AcGeDoubleArray& bulges, BOOL asWcsPts = TRUE);

static void		
collectVertices(const AcDb2dPolyline* pline, AcGePoint3dArray& pts, AcDbIntArray& types,
				AcGeDoubleArray& bulges, AcGeDoubleArray& startWidths, 
				AcGeDoubleArray& endWidths, BOOL& hasWidth);

static void		
collectVertices(const AcDb3dPolyline* pline, AcGePoint3dArray& pts);

static void		
collectVertices(const AcDbPolyFaceMesh* pface, AcDbObjectIdArray& vfaces, AcGePoint3dArray& pts);

static BOOL		
collectVertices(const AcDbPolygonMesh* pmesh, AcGePoint3dArray& pts, int& mSize, int& nSize);

static Acad::ErrorStatus	
addTransientReactor(const AcDbObjectId& objToAddTo, AcDbObjectReactor* objReactor);

static BOOL					
transientReactorExists(AcDbObject* obj, AcDbObjectReactor* reactorPtr);

static BOOL			
isPaperSpace(AcDbDatabase* db, BOOL speakIfNotOk = FALSE);

static void			
transformToWcs(AcDbEntity* ent);

static void			
transformToUcs(AcDbEntity* ent);

static AcGeVector3d	
getUcsXAxis(AcDbDatabase* pDb = NULL);

static AcGeVector3d	
getUcsYAxis(AcDbDatabase* pDb = NULL);

static AcGeVector3d	
getUcsZAxis(AcDbDatabase* pDb = NULL);

static AcGePlane	
getUcsPlane(AcDbDatabase* pDb = NULL);

static void			
getUcsToWcsMatrix(AcGeMatrix3d& m, AcDbDatabase* pDb = NULL);

static void			
getWcsToUcsMatrix(AcGeMatrix3d& m, AcDbDatabase* pDb = NULL);

static void			
getUcsToWcsOriginMatrix(AcGeMatrix3d& m, const AcGePoint3d& wcsBasePt, AcDbDatabase* pDb = NULL);

static void			
getEcsPlane(const AcGeVector3d& entNormal, AcGePlane& ecsPlane);

static void			
getEcsPlane(const AcGePoint3d& origin, const AcGeVector3d& entNormal, AcGePlane& ecsPlane, AcGeVector3d& ecsXAxis);

static void			
getEcsXAxis(const AcGeVector3d& ecsZAxis, AcGeVector3d& xAxis);

static void			
getEcsToWcsMatrix(const AcGePoint3d& origin, const AcGeVector3d& zAxis, AcGeMatrix3d& mat);

static AcGePoint3d	
wcsToUcs(const AcGePoint3d& pt);

static AcGeVector3d	
wcsToUcs(const AcGeVector3d& vec);

static void			
wcsToUcs(AcGePoint3dArray& ptArray);

static AcGePoint3d	
ucsToWcs(const AcGePoint3d& pt);

static AcGeVector3d	
ucsToWcs(const AcGeVector3d& vec);

static void			
ucsToWcs(AcGePoint3dArray& ptArray);

static AcGePoint3d	
ecsToWcs(const AcGePoint3d& pt, const AcGeVector3d& entNormal);

static AcGeVector3d	
ecsToWcs(const AcGeVector3d& vec, const AcGeVector3d& entNormal);

static AcGePoint2d	
ucsToDcs(const AcGePoint3d& pt);

static AcGePoint3d	
dcsToUcs(const AcGePoint2d& pt);

static AcDbObjectId		
getRegularDictionaryId(LPCTSTR dictName, BOOL createIfNotFound = TRUE, AcDbDatabase* db = NULL);

static AcDbDictionary*	
openRootDictionary(AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static AcDbObjectId		
getRootDictionaryId(AcDbDatabase* db = NULL);

static AcDbDictionary*	
openDictionaryForRead(LPCTSTR dictName, AcDbDatabase* db = NULL);

static AcDbDictionary*	
openDictionaryForRead(LPCTSTR dictName, const AcDbObjectId& parentDict);

static AcDbDictionary*	
openDictionaryForRead(LPCTSTR dictName, AcDbDictionary* parentDict);

static AcDbDictionary*	
openDictionaryForWrite(LPCTSTR dictName, BOOL createIfNotFound, AcDbDatabase* db = NULL);

static AcDbDictionary*	
openDictionaryForWrite(LPCTSTR dictName, BOOL createIfNotFound, const AcDbObjectId& parentDict);

static AcDbDictionary*	
openDictionaryForWrite(LPCTSTR dictName, BOOL createIfNotFound, AcDbDictionary* parentDict);

static void	
collectDictionaryEntryNames(const AcDbObjectId& dictId, rxStrList& names);

static void	
collectDictionaryEntryNames(AcDbDictionary* dict, rxStrList& names);

static BOOL	
lookUpDictEntryName(const AcDbObjectId& objId, CString& entryName);

static AcDbDictionary*	
openExtDictForRead(const AcDbObject* obj);

static AcDbDictionary*	
openExtDictForWrite(AcDbObject* obj, BOOL createIfNotFound);

static Acad::ErrorStatus	
symbolIdToName(const AcDbObjectId& symbolId, CString& name);

static Acad::ErrorStatus	
mlineStyleIdToName(const AcDbObjectId& mlineStyleId, CString& name);

static Acad::ErrorStatus	
nameToSymbolId(AcRxClass* symTblClass, LPCTSTR name, AcDbObjectId& symbolId, AcDbDatabase* db = NULL);

static BOOL					
symbolExists(AcRxClass* symTblClass, LPCTSTR name, AcDbDatabase* db = NULL);

static AcDbSymbolTable*		
openSymbolTable(AcRxClass* classType, AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
collectSymbolIds(AcRxClass* symTblClass, AcDbObjectIdArray& objIds, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addNewSymbolAndClose(AcDbSymbolTable* symTbl, AcDbSymbolTableRecord* newRecord);

static AcDbLayerTable*		
openLayerTable(AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static AcDbBlockTable*		
openBlockTable(AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addNewLayer(LPCTSTR layerName, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
defineNewBlock(LPCTSTR blkName, AcDbBlockTableRecord*& newBlkRec, 
			   AcDbObjectId& newBlkRecId, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
defineNewBlock(LPCTSTR blkName, AcDbBlockTableRecord*& newBlkRec,
			   AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
defineNewBlock(LPCTSTR blkName, AcDbObjectId& newBlkRecId,
			   AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
defineNewAnonymousBlock(AcDbBlockTableRecord*& newBlkRec,
						AcDbObjectId& newBlkRecId, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
defineNewAnonymousBlock(AcDbBlockTableRecord*& newBlkRec,
						AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
defineNewAnonymousBlock(AcDbObjectId& newBlkRecId, AcDbDatabase* db = NULL);

static Acad::ErrorStatus		
openBlockDef(LPCTSTR blkName, AcDbBlockTableRecord*& blkRec,
			 AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static AcDbBlockTableRecord*	
openModelSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static AcDbBlockTableRecord*	
openPaperSpaceBlock(AcDb::OpenMode mode, AcDbDatabase* db = NULL);

static AcDbBlockTableRecord*	
openCurrentSpaceBlock(AcDb::OpenMode mode);

static Acad::ErrorStatus	
addToModelSpace(AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus
addToModelSpace(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus
addToModelSpaceAndClose(AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus
addToModelSpaceAndClose(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addToPaperSpace(AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addToPaperSpace(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addToPaperSpaceAndClose(AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addToPaperSpaceAndClose(AcDbObjectId& objId, AcDbEntity* newEnt, AcDbDatabase* db = NULL);

static Acad::ErrorStatus	
addToCurrentSpace(AcDbEntity* newEnt);

static Acad::ErrorStatus	
addToCurrentSpaceAndClose(AcDbEntity* newEnt);

static Acad::ErrorStatus
getLayerIdFromString(const TCHAR* str, AcDbObjectId& objId);

static Acad::ErrorStatus
getLinetypeIdFromString(const TCHAR* str, AcDbObjectId& objId);

static Acad::ErrorStatus
getTextStyleIdFromString(const TCHAR* str, AcDbObjectId& objId);

static Acad::ErrorStatus
getTextStyle(AcGiTextStyle& newStyle, const AcDbObjectId styleId);

static Acad::ErrorStatus 
scanPline(AcDb2dPolyline* pline, AcGePoint3dArray& points, AcGeDoubleArray& bulges);

static Acad::ErrorStatus
scanPline(AcDb3dPolyline* pline, AcGePoint3dArray& points);

static Acad::ErrorStatus 
makeArc(const AcGePoint3d pt1, const AcGePoint3d pt2, double bulge,
		const AcGeVector3d entNorm, AcGeCircArc3d& arc);

static void
drag(ads_name ssGrp, int nCursor, int nMode, 
	 const AcGePoint3d basePt, AcGePoint3d& nextPt);

static Adesk::UInt16
getColorByLayer(const CString strLayer);

static LPCTSTR
lineWeightTypeToStr(AcDb::LineWeight type, CString& str);
};


#endif // __RX_UTILS_H_INCLUDED__