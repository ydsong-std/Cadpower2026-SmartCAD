/////////////////////////////////////////////////////////////////////////////
//
//	CpAcVariable.h - interface for the CpAcVariable class.
//		- made by lado - 2002/08/02
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPACVARIABLE_H__5836EEE1_F688_48F0_983A_17FD353CF626__INCLUDED_)
#define AFX_CPACVARIABLE_H__5836EEE1_F688_48F0_983A_17FD353CF626__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#ifdef _VARIABLE_
#define DLLIMPEXP __declspec(dllexport)
#else
#define DLLIMPEXP __declspec(dllimport)
#endif


//class DLLIMPEXP CpAcVariable  
class CpAcVariable
{
public:
	CpAcVariable(const TCHAR* lpszName);
	CpAcVariable(const CpAcVariable& var);
	virtual ~CpAcVariable();
	CpAcVariable& operator=(const CpAcVariable& var);

	short type() { return m_rbValue.restype; }

	operator int () const { return (int)m_rbValue.resval.rint; }
	operator double () const { return m_rbValue.resval.rreal; }
	operator const TCHAR* () const { return m_rbValue.resval.rstring; }
	operator const double* () const { return m_rbValue.resval.rpoint; }
	//operator const long* () const { return m_rbValue.resval.rlname; }	// 2007.1 x64 Migration  사용안하도록..

	CpAcVariable& operator=(const int& var);
	CpAcVariable& operator=(const double& var);
	CpAcVariable& operator=(const TCHAR* var);
	CpAcVariable& operator=(const double* var);
	CpAcVariable& operator=(const long* var);

private:
	CpAcVariable();

	bool readVar();
	bool writeVar();

	TCHAR *m_pszName;
	struct resbuf m_rbValue;
};

#undef DLLIMPEXP

#endif // !defined(AFX_CPACVARIABLE_H__5836EEE1_F688_48F0_983A_17FD353CF626__INCLUDED_)
