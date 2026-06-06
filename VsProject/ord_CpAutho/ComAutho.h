// ComAutho.h : Declaration of the CComAutho

#pragma once
#include "CpAutho.h"
#include "resource.h"       // main symbols
#include <comsvcs.h>
#include <mtxattr.h>



// CComAutho

class ATL_NO_VTABLE CComAutho :
	public CComObjectRootEx<CComMultiThreadModel>,
	public IObjectControl,
	public IObjectConstruct,
	public CComCoClass<CComAutho, &CLSID_ComAutho>,
	public IDispatchImpl<IComAutho, &IID_IComAutho, &LIBID_CpAuthoLib, /*wMajor =*/ 1, /*wMinor =*/ 0>
{
public:
	CComAutho()
	{
	}

	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct()
	{
		return S_OK;
	}

	void FinalRelease()
	{
	}

DECLARE_REGISTRY_RESOURCEID(IDR_COMAUTHO)

BEGIN_COM_MAP(CComAutho)
	COM_INTERFACE_ENTRY(IComAutho)
	COM_INTERFACE_ENTRY(IObjectControl)
	COM_INTERFACE_ENTRY(IObjectConstruct)
	COM_INTERFACE_ENTRY(IDispatch)
END_COM_MAP()

// ISupportsErrorInfo
	STDMETHOD(InterfaceSupportsErrorInfo)(REFIID riid)
	{
		static const IID* arr[] =
		{
			&IID_IComAutho
		};
		for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++)
		{
			if (InlineIsEqualGUID(*arr[i], riid))
				return S_OK;
		}
		return S_FALSE;
	}



// IObjectControl
public:
	STDMETHOD(Activate)();
	STDMETHOD_(BOOL, CanBePooled)();
	STDMETHOD_(void, Deactivate)();

	CComPtr<IObjectContext> m_spObjectContext;

	STDMETHOD(Construct)(IDispatch * pCtorObj)
	{
		CComPtr<IObjectConstructString> spObjectConstructString;
		HRESULT hr = pCtorObj->QueryInterface(&spObjectConstructString);
		if (SUCCEEDED(hr))
		{
			CComBSTR bstrConstruct;
			hr = spObjectConstructString->get_ConstructString(&bstrConstruct);
			if (SUCCEEDED(hr))
			{
				// TODO : Use the string to construct the object.
			}
		}
		return hr;
	}

// IComAutho
public:
public:
	STDMETHOD(GenAuthoCode)(BSTR bstrSerial, BSTR bstrAppcode, BSTR* pbstrRet);
public:
	STDMETHOD(DecodeAcadSerial)(BSTR bstrAcadSerial, BSTR* pbstrRet);
};

OBJECT_ENTRY_AUTO(__uuidof(ComAutho), CComAutho)
