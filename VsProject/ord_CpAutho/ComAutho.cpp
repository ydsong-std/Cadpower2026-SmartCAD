// ComAutho.cpp : Implementation of CComAutho

#include "stdafx.h"
#include "ComAutho.h"

#include "AuthorizeFunc.h"
#include "Code.h"


// CComAutho

HRESULT CComAutho::Activate()
{
	HRESULT hr = GetObjectContext(&m_spObjectContext);
	if (SUCCEEDED(hr))
		return S_OK;
	return hr;
} 

BOOL CComAutho::CanBePooled()
{
	return FALSE;
} 

void CComAutho::Deactivate()
{
	m_spObjectContext.Release();
} 


STDMETHODIMP CComAutho::GenAuthoCode(BSTR bstrSerial, BSTR bstrAppcode, BSTR* pbstrRet)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// TODO: Add your implementation code here
	USES_CONVERSION;
	CString strSerial = OLE2CT(bstrSerial);
	CString strAppcode = OLE2CT(bstrAppcode);

	TCHAR szBuf[32] = {0};
	int nRet = GetAuthoCode(strSerial, strAppcode, szBuf);
	if (nRet!=1)	return S_FALSE;

	*pbstrRet = ::SysAllocString(T2BSTR(szBuf));

	return S_OK;
}

STDMETHODIMP CComAutho::DecodeAcadSerial(BSTR bstrAcadSerial, BSTR* pbstrRet)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// TODO: Add your implementation code here
	USES_CONVERSION;
	CString strAcadSerial = OLE2T(bstrAcadSerial);

	TCHAR szBuf[11] = {0};
	_tcscpy(szBuf, strAcadSerial);

	for (int i=0; i<4; i++)
		if (!Decoding(szBuf))	break;

	*pbstrRet = ::SysAllocString(T2BSTR(szBuf));

	return S_OK;
}
