//----------------------------------------------------------------
//
//  rxSysVar.h
// 
//  Author		: Lim seok woo
//  Description : rxLib system vaiable module header file
//
//----------------------------------------------------------------

#ifndef __RX_SYSVAR_H_INCLUDED__
#define __RX_SYSVAR_H_INCLUDED__

//================================================================
// Class : rxSysVarNode
//----------------------------------------------------------------
//
//
//
//================================================================
class rxSysVarNode {
	
	friend class rxSysVarStack;

private:
	rxSysVarNode(LPCTSTR varName, const resbuf* newVal);
	virtual ~rxSysVarNode();

#ifdef _DEBUG
	void						printVal(LPCTSTR msg, const resbuf* rb);
#endif

	CString						m_varName;
	resbuf*						m_prevValue;

	//-- by iknow... 2006.5.8 --//
	rxSysVarNode(const rxSysVarNode& );
	rxSysVarNode& operator=(const rxSysVarNode& );
	//rxSysVarNode(const& rxSysVarNode);
	//rxSysVarNode& operator=(const& rxSysVarNode);
};

//================================================================
// Class : rxSysVarStack
//----------------------------------------------------------------
//
//
//
//================================================================
class rxSysVarStack {
public:
	rxSysVarStack();
	virtual ~rxSysVarStack();

	void						pop(LPCTSTR varName);

	void						push(LPCTSTR varName, int);
	void						push(LPCTSTR varName, double);
	void						push(LPCTSTR varName, const TCHAR*);
	void						push(LPCTSTR varName, const AcGePoint3d&);
	void						push(LPCTSTR varName, const AcGePoint2d&);
	void						push(LPCTSTR varName, const AcGeVector3d&);

	void						push(LPCTSTR varName);	

	static Acad::ErrorStatus	setVar(LPCTSTR varName, const resbuf* newVal);

private:
	CPtrList					m_varStack;

	void						addNewNode(LPCTSTR varName, const resbuf* newVal);

	//-- by iknow... 2006.5.8 --//
	rxSysVarStack(const rxSysVarStack& );
	rxSysVarStack& operator=(const rxSysVarStack& );
	//rxSysVarStack(const& rxSysVarStack);
	//rxSysVarStack& operator=(const& rxSysVarStack);
};

///	These functions used to get a system variable which is
///	not available through the current database pointer.
Acad::ErrorStatus				getSysVar(LPCTSTR varName, int&);
Acad::ErrorStatus				getSysVar(LPCTSTR varName, double&);
Acad::ErrorStatus				getSysVar(LPCTSTR varName, CString&);
Acad::ErrorStatus				getSysVar(LPCTSTR varName, AcGePoint3d&);
Acad::ErrorStatus				getSysVar(LPCTSTR varName, AcGePoint2d&);

///	These functions used to set a system variable which is
///	not available through the current database pointer.
Acad::ErrorStatus				setSysVar(LPCTSTR varName, int);
Acad::ErrorStatus				setSysVar(LPCTSTR varName, double);
Acad::ErrorStatus				setSysVar(LPCTSTR varName, LPCTSTR);
Acad::ErrorStatus				setSysVar(LPCTSTR varName, const AcGePoint3d&);
Acad::ErrorStatus				setSysVar(LPCTSTR varName, const AcGePoint2d&);

Acad::ErrorStatus				saveSysVar(void);
Acad::ErrorStatus				recoSysVar(void);

#endif	// __RX_SYSVAR_H_INCLUDED__
