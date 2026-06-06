//----------------------------------------------------------------
//
//  rxAcadStr.h
// 
//  Author		: Lim seok woo
//  Description : KcrxLib autocad string module header file
//
//----------------------------------------------------------------

#ifndef __RX_ACADSTR_H_INCLUDED__
#define __RX_ACADSTR_H_INCLUDED__

struct rxAcadVar {
	static const TCHAR* adserr;
	static const TCHAR* cmdecho;
	static const TCHAR* cvport;
	static const TCHAR* filedia;
	static const TCHAR* snapang;
	static const TCHAR* viewdir;
	static const TCHAR* viewsize;
};

struct rxAcadCmd {
	static const TCHAR* linetype;
	static const TCHAR* menuload;
	static const TCHAR* menuunload;
	static const TCHAR* pan;
	static const TCHAR* zoom;
};

struct rxAcadCmdOpt {
	static const TCHAR* load;
};

struct rxAcadApi {
	static const TCHAR* colorDbox;
};

struct rxAcadString {
	static const TCHAR* continuous;		// needs to be translated
	static const TCHAR* bylayer;			// needs to be translated
	static const TCHAR* byblock;			// needs to be translated
	static const TCHAR* zero;			// default layer
	static const TCHAR* wcAll;			// wild card for all
	static const TCHAR* nullStr;			// ""
	static const TCHAR* openBrace;		// "{"
	static const TCHAR* endBrace;		// "}"
	static const TCHAR* standard;		// STANDARD
	static const TCHAR* varies1;			// *VARIES*
	static const TCHAR* varies2;			// VARIES
};

struct rxAcadFile {
	static const TCHAR* ltypesStandard;	// "acad.lin"
	static const TCHAR* ltypesComplex;	// "ltypeshp.lin"
};

#endif // __RX_ACADSTR_H_INCLUDED__