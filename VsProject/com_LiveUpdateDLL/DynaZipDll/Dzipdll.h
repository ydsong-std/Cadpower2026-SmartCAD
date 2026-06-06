// Copyright (c) 1993-1996 Inner Media, Inc., All Rights Reserved
// Function prototypes and structures for DynaZIP DZIP32.DLL.
// Message Callback Return Codes not part of standard Windows Message Box



#pragma pack(2)
//------------------------------------------------------------------------------------
// DynaZIP Rename Callback Structure
#ifndef DZR
#define DZR

typedef struct DZRENAME_tag{
  char Name[260];
  int  Date;
  int  Time;
  long Attr;
  char OrigName[260];
}DZRENAME;

typedef struct DZRENAMEEX_tag{
  long  lStructSize;
  char  Name[2048];
  int   Date;
  int   Time;
  long  Attr;
  char  OrigName[2048];
  DWORD OrigSizeL;
  DWORD OrigSizeH;
}DZRENAMEEX;

#endif

//--------------------------------------------------------------------------------------------
// DynaZIP Mem To Mem Definitions and structures
#ifndef DZCALLBACKSTRUCT
#define DZCALLBACKSTRUCT

typedef void(CALLBACK PASCAL *PFNMEMTOMEMCALLBACK)(long lAction,
                                                   LPVOID lpMemBuf,
                                                   DWORD *pdwSize,
                                                   DWORD dwTotalReadL, DWORD dwTotalReadH,
                                                   DWORD dwTotalWrittenL, DWORD dwTotalWrittenH,
                                                   LPVOID lpUserData, long *plRet);
typedef struct tagCALLBACKSTRUCT
{
  DWORD dwSize;
  PFNMEMTOMEMCALLBACK lpMemToMemProc;
  void FAR *lpMemToMemUserData;
  long lResv1;
  long lResv2;
  long lResv3;
  long lResv4;
}CALLBACKSTRUCT;

typedef CALLBACKSTRUCT *PCALLBACKSTRUCT;

#define MEM_DONE      0
#define MEM_ERROR     1
#define MEM_CANCEL    2
#define MEM_CONTINUE  3

#define MEM_READ_DATA   0
#define MEM_WRITE_DATA  1
#define MEM_MODIFY_DATA 2

#endif
//------------------------------------------------------------------------------------
// DynaZIP ZIP Function numbers used in function member of ZIPCMDSTRUCT
#ifndef DZZIPACTIONS
#define DZZIPACTIONS

#define ZIP_NOACTION          0
#define ZIP_FRESHEN           1
#define ZIP_DELETE            2
#define ZIP_UPDATE            3
#define ZIP_ADD               4
#define ZIP_MEMTOFILE         5
#define ZIP_MEMTOMEM          6
#define ZIP_MEMTOFILE_STREAM  7
#endif

//------------------------------------------------------------------------------------
// Definitions for bits used in the wZipSubOptions member of ZIPCMDSTRUCT 
#ifndef DZZIPSUBOPTIONS
#define DZZIPSUBOPTIONS

#define ZSO_RELATIVEPATHFLAG  0x0001
#define ZSO_MINORCANCEL       0x0002
#define ZSO_EXTERNALPROG      0x0004
#define ZSO_EXTPROGCANCEL     0x0008
#define ZSO_IGNORELONGNAMES   0x0010
#define ZSO_MANGLELONGNAMES   0x0020
#define ZSO_SKIPLOCKEDFILES   0x0040
#define ZSO_FORCEREMOVEABLE   0x0080
#define ZSO_LOGZIPRESULTS     0x0100
#define ZSO_JUST_ARCHIVED     0x0200
#define ZSO_RESET_ARCHIVED    0x0400
#define ZSO_ANSI_NAMES        0x0800
#define ZSO_MODIFY_DATA       0x1000
#define ZSO_RENAME_EARLY      0x2000
#define ZSO_INHIBIT_PUMP      0x4000
#define ZSO_DONTCHECKNAMES    0x8000

#endif

//------------------------------------------------------------------------------------
// Definitions for bits used in the lZipSubOptions2 member of ZIPCMDSTRUCT 
#ifndef DZZIPSUBOPTIONS2
#define DZZIPSUBOPTIONS2

#define ZSO2_DELNORECURSE     0x00000001
#define ZSO2_EXTRENAME        0x00000002
#define ZSO2_RESV1            0x00000004
#define ZSO2_RESV2            0x00000008
#define ZSO2_ALWAYSCOMPRESS   0x00000010

#endif

//------------------------------------------------------------------------------------
// Definitions for bits used in the wMultiVolControl member of ZIPCMDSTRUCT
// Multi Volume Control FLAGs
#ifndef MV_CONTROL_FLAGS
#define MV_CONTROL_FLAGS

#define MV_FORMAT         0x0001
#define MV_LOWDENSE       0x0002

#define MV_WIPE           0x0100
#define MV_SUBDIR         0x0200
#define MV_SYSHIDE        0x0400

#define MV_CDFIRST        0x1000
#define MV_FSA64          0x2000
#define MV_TOHD           0x4000 
#define MV_USEMULTI       0x8000 

#endif

//------------------------------------------------------------------------------------
// Definition for the DynaZIP ZIPCMDSTRUCT used to pass parameters to DZIP.DLL
#ifndef ZIPSTRUCT
#define ZIPSTRUCT

typedef struct { 
  int zipStructSize;
  int function;
  LPSTR lpszZIPFile;
  LPSTR lpszItemList;
  FARPROC lpMajorStatus;
  void FAR * lpMajorUserData;
  FARPROC lpMinorStatus;
  void FAR * lpMinorUserData;
  BOOL dosifyFlag;
  BOOL recurseFlag;
  int compFactor;
  BOOL quietFlag;
  BOOL pathForTempFlag;
  LPSTR lpszTempPath;
  BOOL fixFlag;
  BOOL fixHarderFlag;
  BOOL includeVolumeFlag;
  BOOL deleteOriginalFlag;
  BOOL growExistingFlag;
  BOOL noDirectoryNamesFlag;
  BOOL convertLFtoCRLFFlag;
  BOOL addCommentFlag;
  LPSTR lpszComment;
  BOOL afterDateFlag;
  LPSTR lpszDate;
  BOOL oldAsLatestFlag;
  BOOL includeOnlyFollowingFlag;
  LPSTR lpszIncludeFollowing;
  BOOL excludeFollowingFlag;
  LPSTR lpszExcludeFollowing;
  BOOL noDirectoryEntriesFlag;
  BOOL includeSysHiddenFlag;
  BOOL dontCompressTheseSuffixesFlag;
  LPSTR lpszStoreSuffixes;    
  BOOL bDiagnostic;
  BOOL encryptFlag;
  LPSTR lpszEncryptCode;
  // added for rev 2.0
  FARPROC lpMessageDisplay;
  void FAR * lpMessageDisplayData;
  WORD wMultiVolControl;
  WORD wZipSubOptions;
  // added for rev 3.0
  PCALLBACKSTRUCT lpCallbackStruct;
  void FAR *lResv2;
  FARPROC lpRenameProc;
  void FAR *lpRenameUserData;
  LPSTR lpszExtProgTitle;
  void FAR *lpMemBlock;
  long lMemBlockSize;
  // added for rev 5.0
  BOOL LargeZIPFilesFlag;
  unsigned long *pulFileSizeArray;
  // Renamed members lResv3 - lResv5 as of rev 5.00.03
  long lZipSubOptions2;
  long lMemBlockSizeH;
  FARPROC lpRenameProcEX;
  long lResv6;
  long lResv7;
  long lResv8;

}ZIPCMDSTRUCT;

#endif


//------------------------------------------------------------------------------------
// Definitions for Structures used when calling DynaZIP DLLs direct from Visual Basic
#ifndef VBZIPBLOCKSTRUCT
#define VBZIPBLOCKSTRUCT

typedef struct {
  char szZIPFile[260];
  char szItemList[5120];
  char szTempPath[260];
  char szComment[2048];
  char szDate[7];
  char szIncludeFollowing[2048];
  char szExcludeFollowing[2048];
  char szStoreSuffixes[1024];
  char szEncryptCode[66];
  // New for Rev 3.00
  char szExtProgTitle[260];
}VBDZIPBLOCK;

#endif

//------------------------------------------------------------------------------------
// Visual Basic Status display definitions used with direct calls to DynaZIP DLLs
#ifndef VBSTATUSBLOCK
#define VBSTATUSBLOCK

typedef struct {
  HANDLE hMinorStat;
  HANDLE hMajorStat;
  // added for rev 2.00
  HANDLE hResv1;
  HANDLE hResv2;
}VBSTATBLK;

//------------------------------------------------------------------------------------
// Window messages and other definitions used by Custom DynaZIP Status Controls
#define WM_SETSTATUSBASEMSG     WM_USER+28
#define WM_GETSTATUSBASEMSG     WM_USER+29
#define WM_SETSTATUSPERCENT     WM_USER+30
#define WM_GETSTATUSPERCENT     WM_USER+31
#define WM_SHOWSTATUSWINDOW     WM_USER+32
#define WM_HIDESTATUSWINDOW     WM_USER+33
#define WM_GETCONTROLDATA       WM_USER+34
#define WM_SETCONTROLDATA       WM_USER+35
#define WM_GETCANCELFLAG        WM_USER+36
#define WM_SETCANCELFLAG        WM_USER+37

// DynaZIP Status window misc defines
// ControlData bit mask definition
//  Bit  00 - Allow Bkgnd Processing    1 = allow bkgnd process / 0 = No bkgnd process allowed
//  Bit  01 - Allow Cancel              1 = allow Cancel        / 0 = No Cancel allowed
//  Bits 02 - 15                        reserved and undefined
//
#define CONTROLDATA_BKGNDPROC   0x01
#define CONTROLDATA_CANCEL      0x02
#define CONTROLDATA_MASK        0x03        

// Status Window FRAME extra words
#define WW_STATPERCENT          0
#define WW_STATPERCENT_OLD      2

#define STATUS_EXTRAS           4

#endif

//------------------------------------------------------------------------------------
// Definitions for Message Display Callback IDs 
#ifndef DZMESSAGEIDS
#define DZMESSAGEIDS

#define MSGID_DISK             0 
#define MSGID_DISKOFDISK       1
#define MSGID_ZOPEN            2
#define MSGID_ZREAD            3
#define MSGID_ZWRITE           4
#define MSGID_NOREMOVE         5
#define MSGID_SAMEVOL          6
#define MSGID_ZFORMAT          7
#define MSGID_OVERWRT          8
#define MSGID_CODEERR          9
#define MSGID_MVBADFIRSTDISK  10
#define MSGID_ERROR           11
#define MSGID_WARN            12
#define MSGID_CHANGE          13
#define MSGID_FILEREADY       14
#define MSGID_MVFROMHD        15
#define MSGID_SKIPPING_FILE   16


#endif

//------------------------------------------------------------------------------------
// Definitions for Dialog Button IDs and Return Codes from DynaZIP default Dialogs
#ifndef DZDIALOGIDS
#define DZDIALOGIDS

#define IDYESTOALL        100
#define IDRENAME          101
#define MB_YESNOCANCELYTA 0x000F

#endif

//------------------------------------------------------------------------------------
// DynaZIP UNZIP Return codes
//   Error return values.  The values 0..4 and 12..18 follow the conventions
//   of PKZIP.   The values 4..10 are all assigned to "insufficient memory"
//   by PKZIP, so the codes 5..10 are used here for other purposes.
#ifndef DZZIPERRORCODES
#define DZZIPERRORCODES

#define ZE_OK           0       // success
#define ZE_BUSY         1       // can't reenter
#define ZE_EOF          2       // unexpected end of zip file
#define ZE_FORM         3       // zip file structure error
#define ZE_MEM          4       // out of memory
#define ZE_LOGIC        5       // internal logic error
#define ZE_BIG          6       // entry too large to split
#define ZE_NOTE         7       // invalid comment format
#define ZE_TEST         8       // zip test (-T) failed or out of memory
#define ZE_ABORT        9       // user cancelled
#define ZE_TEMP         10      // error using a temp file
#define ZE_READ         11      // read or seek error
#define ZE_NONE         12      // nothing to do
#define ZE_NAME         13      // missing or empty zip file
#define ZE_WRITE        14      // error writing to a file
#define ZE_CREAT        15      // couldn't open to write
#define ZE_PARMS        16      // bad control parameters
#define ZE_INCOMPLETE   17      // could not complete operation
#define ZE_OPEN         18      // could not open a specified file to read
#define ZE_MEDIA        19      // media error... disk not ready, HW r/w error, etc.
#define ZE_MVPARMS      20      // bad Multi-Volume control parameters
#define ZE_MVUSAGE      21      // Improper usage of a Multi-Volume Zip File

#endif

#ifndef DZZIPEXPORTS
#define DZZIPEXPORTS

#ifdef __cplusplus
extern "C" {
#endif

//Function Prototype
int  FAR PASCAL dzip(ZIPCMDSTRUCT FAR *zcs);

#ifdef __cplusplus
}
#endif
#endif

#pragma pack()
