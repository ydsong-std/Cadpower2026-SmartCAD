//----------------------------------------------------------------
//
//  rxTextFile.h
// 
//  Author		: Lim seok woo
//  Description : rxLib textfile handling module header file
//
//----------------------------------------------------------------

#ifndef __RX_TEXTFILE_H_INCLUDED__
#define __RX_TEXTFILE_H_INCLUDED__

//================================================================
// Class : rxOutputFileText
//----------------------------------------------------------------
//
//
//
//================================================================
class rxOutputFileText : public CStdioFile {
public:
	enum OverwriteType {
		kNo	= 0,
		kForce,
		kAsk,
	};

	rxOutputFileText() {};

	virtual BOOL			openFile(const TCHAR* filename, BOOL speakOnFail = TRUE,
									 OverwriteType writeType = kAsk,
									 UINT openFlags = CFile::modeCreate | 
									 CFile::modeWrite | CFile::shareExclusive);
};


//================================================================
// Class : rxInTextFileText
//----------------------------------------------------------------
//
//
//
//================================================================
class rxInputFileText : public CStdioFile {
public:
	rxInputFileText() {};

	virtual BOOL			openFile(const TCHAR* filename, BOOL speakOnFail = TRUE,
									 UINT openFlags = CFile::modeRead | CFile::shareDenyWrite);
};

#endif	// __RX_TEXTFILE_H_INCLUDED__
