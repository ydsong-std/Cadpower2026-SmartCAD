// BSCallbackImpl.h: interface for the CBSCallbackImpl class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BSCALLBACKIMPL_H__88A6BC26_339D_4A2A_98C1_5502AB7CF710__INCLUDED_)
#define AFX_BSCALLBACKIMPL_H__88A6BC26_339D_4A2A_98C1_5502AB7CF710__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "WizardPage1.h"

class CBSCallbackImpl : public IBindStatusCallback  
{
public:
	CBSCallbackImpl();
	virtual ~CBSCallbackImpl();
	CBSCallbackImpl(HWND hWnd, HANDLE hEventStop);

	// IUnknown methods
	STDMETHOD(QueryInterface)(REFIID riid, void **ppvObject);
	STDMETHOD_(ULONG, AddRef)();
	STDMETHOD_(ULONG, Release)();

	// IBindStatusCallback methods
	STDMETHOD(OnStartBinding)(DWORD, IBinding *);
	STDMETHOD(GetPriority)(LONG *);
	STDMETHOD(OnLowResource)(DWORD);
	STDMETHOD(OnProgress)(ULONG ulProgress,
						  ULONG ulProgressMax,
						  ULONG ulStatusCode,
						  LPCWSTR szStatusText);
	STDMETHOD(OnStopBinding)(HRESULT, LPCWSTR);
	STDMETHOD(GetBindInfo)(DWORD *, BINDINFO *);
	STDMETHOD(OnDataAvailable)(DWORD, DWORD, FORMATETC *, STGMEDIUM *);
	STDMETHOD(OnObjectAvailable)(REFIID, IUnknown *);

protected:
	ULONG m_ulObjRefCount;
private:
	HWND m_hWnd;
	HANDLE m_hEventStop;
};

#endif // !defined(AFX_BSCALLBACKIMPL_H__88A6BC26_339D_4A2A_98C1_5502AB7CF710__INCLUDED_)
