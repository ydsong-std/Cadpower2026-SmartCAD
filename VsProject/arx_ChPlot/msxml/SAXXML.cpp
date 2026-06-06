/********************************************************************
*
* Copyright (C) 2001 Sven Wiegand
* 
* This file is free software; you can redistribute it and/or
* modify, but leave the headers intact and do not remove any 
* copyrights from the source.
*
* If you have further questions, suggestions or bug fixes, please
* let me know
*
*    sven.wiegand@web.de
*
********************************************************************/

#include "stdafx.h"
#include "SAXXML.h"
#include "InterfaceWrapperTools.h"

static GUID LIBID = {0xf5078f18, 0xc551, 0x11d3, {0x89, 0xb9, 0x00, 0x00, 0xf8, 0x1f, 0xe2, 0x21}};

#define LIBVER_MAJOR 4
#define LIBVER_MINOR 0

//--------------------------------------------------------------------
// class CMXAttributes
//--------------------------------------------------------------------

CMXAttributes::CMXAttributes()
:	CInterfaceCallingWrapper<IMXAttributes>()
{}


CMXAttributes::CMXAttributes(IMXAttributes *p, BOOL bIncrementRefCount /*= FALSE*/)
:	CInterfaceCallingWrapper<IMXAttributes>(p, bIncrementRefCount)
{}


CMXAttributes::CMXAttributes(const CMXAttributes &o)
:	CInterfaceCallingWrapper<IMXAttributes>(o)
{}


void CMXAttributes::AddAttribute(LPCTSTR strURI, LPCTSTR strLocalName, LPCTSTR strQName, LPCTSTR strType, LPCTSTR strValue)
{
	CString	strstrURI(strURI);
	BSTR	bstrstrURI = strstrURI.AllocSysString();
	CString	strstrLocalName(strLocalName);
	BSTR	bstrstrLocalName = strstrLocalName.AllocSysString();
	CString	strstrQName(strQName);
	BSTR	bstrstrQName = strstrQName.AllocSysString();
	CString	strstrType(strType);
	BSTR	bstrstrType = strstrType.AllocSysString();
	CString	strstrValue(strValue);
	BSTR	bstrstrValue = strstrValue.AllocSysString();

	HRESULT	hr = P()->addAttribute(bstrstrURI, bstrstrLocalName, bstrstrQName, bstrstrType, bstrstrValue);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURI);
	SysFreeString(bstrstrLocalName);
	SysFreeString(bstrstrQName);
	SysFreeString(bstrstrType);
	SysFreeString(bstrstrValue);
}


void CMXAttributes::AddAttributeFromIndex(_variant_t varAtts, INT nIndex)
{
	VARIANT	varvarAtts = varAtts.Detach();

	HRESULT	hr = P()->addAttributeFromIndex(varvarAtts, nIndex);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	VariantClear(&varvarAtts);
}


void CMXAttributes::Clear()
{

	HRESULT	hr = P()->clear();
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


void CMXAttributes::RemoveAttribute(INT nIndex)
{

	HRESULT	hr = P()->removeAttribute(nIndex);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


void CMXAttributes::SetAttribute(INT nIndex, LPCTSTR strURI, LPCTSTR strLocalName, LPCTSTR strQName, LPCTSTR strType, LPCTSTR strValue)
{
	CString	strstrURI(strURI);
	BSTR	bstrstrURI = strstrURI.AllocSysString();
	CString	strstrLocalName(strLocalName);
	BSTR	bstrstrLocalName = strstrLocalName.AllocSysString();
	CString	strstrQName(strQName);
	BSTR	bstrstrQName = strstrQName.AllocSysString();
	CString	strstrType(strType);
	BSTR	bstrstrType = strstrType.AllocSysString();
	CString	strstrValue(strValue);
	BSTR	bstrstrValue = strstrValue.AllocSysString();

	HRESULT	hr = P()->setAttribute(nIndex, bstrstrURI, bstrstrLocalName, bstrstrQName, bstrstrType, bstrstrValue);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURI);
	SysFreeString(bstrstrLocalName);
	SysFreeString(bstrstrQName);
	SysFreeString(bstrstrType);
	SysFreeString(bstrstrValue);
}


void CMXAttributes::SetAttributes(_variant_t varAtts)
{
	VARIANT	varvarAtts = varAtts.Detach();

	HRESULT	hr = P()->setAttributes(varvarAtts);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	VariantClear(&varvarAtts);
}


void CMXAttributes::SetLocalName(INT nIndex, LPCTSTR strLocalName)
{
	CString	strstrLocalName(strLocalName);
	BSTR	bstrstrLocalName = strstrLocalName.AllocSysString();

	HRESULT	hr = P()->setLocalName(nIndex, bstrstrLocalName);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrLocalName);
}


void CMXAttributes::SetQName(INT nIndex, LPCTSTR strQName)
{
	CString	strstrQName(strQName);
	BSTR	bstrstrQName = strstrQName.AllocSysString();

	HRESULT	hr = P()->setQName(nIndex, bstrstrQName);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrQName);
}


void CMXAttributes::SetType(INT nIndex, LPCTSTR strType)
{
	CString	strstrType(strType);
	BSTR	bstrstrType = strstrType.AllocSysString();

	HRESULT	hr = P()->setType(nIndex, bstrstrType);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrType);
}


void CMXAttributes::SetURI(INT nIndex, LPCTSTR strURI)
{
	CString	strstrURI(strURI);
	BSTR	bstrstrURI = strstrURI.AllocSysString();

	HRESULT	hr = P()->setURI(nIndex, bstrstrURI);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURI);
}


void CMXAttributes::SetValue(INT nIndex, LPCTSTR strValue)
{
	CString	strstrValue(strValue);
	BSTR	bstrstrValue = strstrValue.AllocSysString();

	HRESULT	hr = P()->setValue(nIndex, bstrstrValue);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrValue);
}




//--------------------------------------------------------------------
// class CMXWriter
//--------------------------------------------------------------------

CMXWriter::CMXWriter()
:	CInterfaceCallingWrapper<IMXWriter>()
{}


CMXWriter::CMXWriter(IMXWriter *p, BOOL bIncrementRefCount /*= FALSE*/)
:	CInterfaceCallingWrapper<IMXWriter>(p, bIncrementRefCount)
{}


CMXWriter::CMXWriter(const CMXWriter &o)
:	CInterfaceCallingWrapper<IMXWriter>(o)
{}


void CMXWriter::SetOutput(_variant_t rhs)
{
	VARIANT	varrhs = rhs.Detach();

	HRESULT	hr = P()->put_output(varrhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	VariantClear(&varrhs);
}


VARIANT CMXWriter::GetOutput()
{
	VARIANT	varO;
	VariantInit(&varO);

	HRESULT	hr = P()->get_output(&varO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	_variant_t	o(varO, false);
	return o;
}


void CMXWriter::SetEncoding(LPCTSTR rhs)
{
	CString	strrhs(rhs);
	BSTR	bstrrhs = strrhs.AllocSysString();

	HRESULT	hr = P()->put_encoding(bstrrhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrrhs);
}


CString CMXWriter::GetEncoding()
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->get_encoding(&bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


void CMXWriter::SetByteOrderMark(BOOL rhs)
{

	HRESULT	hr = P()->put_byteOrderMark(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


BOOL CMXWriter::GetByteOrderMark()
{
	short	o;

	HRESULT	hr = P()->get_byteOrderMark(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CMXWriter::SetIndent(BOOL rhs)
{

	HRESULT	hr = P()->put_indent(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


BOOL CMXWriter::GetIndent()
{
	short	o;

	HRESULT	hr = P()->get_indent(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CMXWriter::SetStandalone(BOOL rhs)
{

	HRESULT	hr = P()->put_standalone(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


BOOL CMXWriter::GetStandalone()
{
	short	o;

	HRESULT	hr = P()->get_standalone(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CMXWriter::SetOmitXMLDeclaration(BOOL rhs)
{

	HRESULT	hr = P()->put_omitXMLDeclaration(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


BOOL CMXWriter::GetOmitXMLDeclaration()
{
	short	o;

	HRESULT	hr = P()->get_omitXMLDeclaration(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CMXWriter::SetVersion(LPCTSTR rhs)
{
	CString	strrhs(rhs);
	BSTR	bstrrhs = strrhs.AllocSysString();

	HRESULT	hr = P()->put_version(bstrrhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrrhs);
}


CString CMXWriter::GetVersion()
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->get_version(&bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


void CMXWriter::SetDisableOutputEscaping(BOOL rhs)
{

	HRESULT	hr = P()->put_disableOutputEscaping(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


BOOL CMXWriter::GetDisableOutputEscaping()
{
	short	o;

	HRESULT	hr = P()->get_disableOutputEscaping(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CMXWriter::Flush()
{

	HRESULT	hr = P()->flush();
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}




//--------------------------------------------------------------------
// class CVBSAXAttributes
//--------------------------------------------------------------------

CVBSAXAttributes::CVBSAXAttributes()
:	CInterfaceCallingWrapper<IVBSAXAttributes>()
{}


CVBSAXAttributes::CVBSAXAttributes(IVBSAXAttributes *p, BOOL bIncrementRefCount /*= FALSE*/)
:	CInterfaceCallingWrapper<IVBSAXAttributes>(p, bIncrementRefCount)
{}


CVBSAXAttributes::CVBSAXAttributes(const CVBSAXAttributes &o)
:	CInterfaceCallingWrapper<IVBSAXAttributes>(o)
{}


INT CVBSAXAttributes::GetLength()
{
	INT o;

	HRESULT	hr = P()->get_length(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


CString CVBSAXAttributes::GetURI(INT nIndex)
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getURI(nIndex, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetLocalName(INT nIndex)
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getLocalName(nIndex, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetQName(INT nIndex)
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getQName(nIndex, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


INT CVBSAXAttributes::GetIndexFromName(LPCTSTR strURI, LPCTSTR strLocalName)
{
	CString	strstrURI(strURI);
	BSTR	bstrstrURI = strstrURI.AllocSysString();
	CString	strstrLocalName(strLocalName);
	BSTR	bstrstrLocalName = strstrLocalName.AllocSysString();
	INT o;

	HRESULT	hr = P()->getIndexFromName(bstrstrURI, bstrstrLocalName, &o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURI);
	SysFreeString(bstrstrLocalName);
	return o;
}


INT CVBSAXAttributes::GetIndexFromQName(LPCTSTR strQName)
{
	CString	strstrQName(strQName);
	BSTR	bstrstrQName = strstrQName.AllocSysString();
	INT o;

	HRESULT	hr = P()->getIndexFromQName(bstrstrQName, &o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrQName);
	return o;
}


CString CVBSAXAttributes::GetType(INT nIndex)
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getType(nIndex, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetTypeFromName(LPCTSTR strURI, LPCTSTR strLocalName)
{
	CString	strstrURI(strURI);
	BSTR	bstrstrURI = strstrURI.AllocSysString();
	CString	strstrLocalName(strLocalName);
	BSTR	bstrstrLocalName = strstrLocalName.AllocSysString();
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getTypeFromName(bstrstrURI, bstrstrLocalName, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURI);
	SysFreeString(bstrstrLocalName);
	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetTypeFromQName(LPCTSTR strQName)
{
	CString	strstrQName(strQName);
	BSTR	bstrstrQName = strstrQName.AllocSysString();
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getTypeFromQName(bstrstrQName, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrQName);
	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetValue(INT nIndex)
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getValue(nIndex, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetValueFromName(LPCTSTR strURI, LPCTSTR strLocalName)
{
	CString	strstrURI(strURI);
	BSTR	bstrstrURI = strstrURI.AllocSysString();
	CString	strstrLocalName(strLocalName);
	BSTR	bstrstrLocalName = strstrLocalName.AllocSysString();
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getValueFromName(bstrstrURI, bstrstrLocalName, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURI);
	SysFreeString(bstrstrLocalName);
	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXAttributes::GetValueFromQName(LPCTSTR strQName)
{
	CString	strstrQName(strQName);
	BSTR	bstrstrQName = strstrQName.AllocSysString();
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->getValueFromQName(bstrstrQName, &bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrQName);
	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}




//--------------------------------------------------------------------
// class CVBSAXXMLReader
//--------------------------------------------------------------------

CVBSAXXMLReader::CVBSAXXMLReader()
:	CInterfaceCallingWrapper<IVBSAXXMLReader>()
{}


CVBSAXXMLReader::CVBSAXXMLReader(IVBSAXXMLReader *p, BOOL bIncrementRefCount /*= FALSE*/)
:	CInterfaceCallingWrapper<IVBSAXXMLReader>(p, bIncrementRefCount)
{}


CVBSAXXMLReader::CVBSAXXMLReader(const CVBSAXXMLReader &o)
:	CInterfaceCallingWrapper<IVBSAXXMLReader>(o)
{}


BOOL CVBSAXXMLReader::GetFeature(LPCTSTR strName)
{
	CString	strstrName(strName);
	BSTR	bstrstrName = strstrName.AllocSysString();
	short	o;

	HRESULT	hr = P()->getFeature(bstrstrName, &o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrName);
	return o;
}


void CVBSAXXMLReader::PutFeature(LPCTSTR strName, BOOL fValue)
{
	CString	strstrName(strName);
	BSTR	bstrstrName = strstrName.AllocSysString();

	HRESULT	hr = P()->putFeature(bstrstrName, fValue);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrName);
}


VARIANT CVBSAXXMLReader::GetProperty(LPCTSTR strName)
{
	CString	strstrName(strName);
	BSTR	bstrstrName = strstrName.AllocSysString();
	VARIANT	varO;
	VariantInit(&varO);

	HRESULT	hr = P()->getProperty(bstrstrName, &varO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrName);
	_variant_t	o(varO, false);
	return o;
}


void CVBSAXXMLReader::PutProperty(LPCTSTR strName, _variant_t varValue)
{
	CString	strstrName(strName);
	BSTR	bstrstrName = strstrName.AllocSysString();
	VARIANT	varvarValue = varValue.Detach();

	HRESULT	hr = P()->putProperty(bstrstrName, varvarValue);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrName);
	VariantClear(&varvarValue);
}


IVBSAXEntityResolver* CVBSAXXMLReader::GetEntityResolver()
{
	IVBSAXEntityResolver* o;

	HRESULT	hr = P()->get_entityResolver(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CVBSAXXMLReader::SetRefEntityResolver(IVBSAXEntityResolver* rhs)
{

	HRESULT	hr = P()->putref_entityResolver(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


IVBSAXContentHandler* CVBSAXXMLReader::GetContentHandler()
{
	IVBSAXContentHandler* o;

	HRESULT	hr = P()->get_contentHandler(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CVBSAXXMLReader::SetRefContentHandler(IVBSAXContentHandler* rhs)
{

	HRESULT	hr = P()->putref_contentHandler(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


IVBSAXDTDHandler* CVBSAXXMLReader::GetDtdHandler()
{
	IVBSAXDTDHandler* o;

	HRESULT	hr = P()->get_dtdHandler(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CVBSAXXMLReader::SetRefDtdHandler(IVBSAXDTDHandler* rhs)
{

	HRESULT	hr = P()->putref_dtdHandler(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


IVBSAXErrorHandler* CVBSAXXMLReader::GetErrorHandler()
{
	IVBSAXErrorHandler* o;

	HRESULT	hr = P()->get_errorHandler(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


void CVBSAXXMLReader::SetRefErrorHandler(IVBSAXErrorHandler* rhs)
{

	HRESULT	hr = P()->putref_errorHandler(rhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

}


CString CVBSAXXMLReader::GetBaseURL()
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->get_baseURL(&bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


void CVBSAXXMLReader::SetBaseURL(LPCTSTR rhs)
{
	CString	strrhs(rhs);
	BSTR	bstrrhs = strrhs.AllocSysString();

	HRESULT	hr = P()->put_baseURL(bstrrhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrrhs);
}


CString CVBSAXXMLReader::GetSecureBaseURL()
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->get_secureBaseURL(&bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


void CVBSAXXMLReader::SetSecureBaseURL(LPCTSTR rhs)
{
	CString	strrhs(rhs);
	BSTR	bstrrhs = strrhs.AllocSysString();

	HRESULT	hr = P()->put_secureBaseURL(bstrrhs);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrrhs);
}


void CVBSAXXMLReader::Parse(_variant_t varInput)
{
	VARIANT	varvarInput = varInput.Detach();

	HRESULT	hr = P()->parse(varvarInput);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	VariantClear(&varvarInput);
}


void CVBSAXXMLReader::ParseURL(LPCTSTR strURL)
{
	CString	strstrURL(strURL);
	BSTR	bstrstrURL = strstrURL.AllocSysString();

	HRESULT	hr = P()->parseURL(bstrstrURL);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	SysFreeString(bstrstrURL);
}




//--------------------------------------------------------------------
// class CVBSAXLocator
//--------------------------------------------------------------------

CVBSAXLocator::CVBSAXLocator()
:	CInterfaceCallingWrapper<IVBSAXLocator>()
{}


CVBSAXLocator::CVBSAXLocator(IVBSAXLocator *p, BOOL bIncrementRefCount /*= FALSE*/)
:	CInterfaceCallingWrapper<IVBSAXLocator>(p, bIncrementRefCount)
{}


CVBSAXLocator::CVBSAXLocator(const CVBSAXLocator &o)
:	CInterfaceCallingWrapper<IVBSAXLocator>(o)
{}


INT CVBSAXLocator::GetColumnNumber()
{
	INT o;

	HRESULT	hr = P()->get_columnNumber(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


INT CVBSAXLocator::GetLineNumber()
{
	INT o;

	HRESULT	hr = P()->get_lineNumber(&o);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	return o;
}


CString CVBSAXLocator::GetPublicId()
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->get_publicId(&bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}


CString CVBSAXLocator::GetSystemId()
{
	BSTR	bstrO = NULL;

	HRESULT	hr = P()->get_systemId(&bstrO);
	if (!SUCCEEDED(hr)) AfxThrowComException(hr);

	CString	o((LPCTSTR)_bstr_t(bstrO, false));
	return o;
}




//--------------------------------------------------------------------
// class CSAXXMLReaderClass
//--------------------------------------------------------------------

const CLSID CSAXXMLReaderClass::m_ClsId = {0x079aa557, 0x4a18, 0x424a, {0x8e, 0xee, 0xe3, 0x9f, 0x0a, 0x8d, 0x41, 0xb9}};


CVBSAXXMLReader CSAXXMLReaderClass::CreateVBSAXXMLReader(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXXMLReader *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXXMLReader), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXXMLReader* CSAXXMLReaderClass::CreateSAXXMLReader(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXXMLReader *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXXMLReader), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IMXReaderControl* CSAXXMLReaderClass::CreateMXReaderControl(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXReaderControl *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXReaderControl), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CSAXXMLReader30Class
//--------------------------------------------------------------------

const CLSID CSAXXMLReader30Class::m_ClsId = {0x3124c396, 0xfb13, 0x4836, {0xa6, 0xad, 0x13, 0x17, 0xf1, 0x71, 0x36, 0x88}};


CVBSAXXMLReader CSAXXMLReader30Class::CreateVBSAXXMLReader(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXXMLReader *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXXMLReader), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXXMLReader* CSAXXMLReader30Class::CreateSAXXMLReader(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXXMLReader *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXXMLReader), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IMXReaderControl* CSAXXMLReader30Class::CreateMXReaderControl(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXReaderControl *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXReaderControl), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CSAXXMLReader40Class
//--------------------------------------------------------------------

const CLSID CSAXXMLReader40Class::m_ClsId = {0x7c6e29bc, 0x8b8b, 0x4c3d, {0x85, 0x9e, 0xaf, 0x6c, 0xd1, 0x58, 0xbe, 0x0f}};


CVBSAXXMLReader CSAXXMLReader40Class::CreateVBSAXXMLReader(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXXMLReader *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXXMLReader), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXXMLReader* CSAXXMLReader40Class::CreateSAXXMLReader(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXXMLReader *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXXMLReader), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CMXXMLWriterClass
//--------------------------------------------------------------------

const CLSID CMXXMLWriterClass::m_ClsId = {0xfc220ad8, 0xa72a, 0x4ee8, {0x92, 0x6e, 0x0b, 0x7a, 0xd1, 0x52, 0xa0, 0x20}};


CMXWriter CMXXMLWriterClass::CreateMXWriter(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXWriter *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXWriter), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXContentHandler* CMXXMLWriterClass::CreateSAXContentHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXContentHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXContentHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXErrorHandler* CMXXMLWriterClass::CreateSAXErrorHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXErrorHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXErrorHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXDTDHandler* CMXXMLWriterClass::CreateSAXDTDHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXDTDHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXDTDHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXLexicalHandler* CMXXMLWriterClass::CreateSAXLexicalHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXLexicalHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXLexicalHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXDeclHandler* CMXXMLWriterClass::CreateSAXDeclHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXDeclHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXDeclHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXContentHandler* CMXXMLWriterClass::CreateVBSAXContentHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXContentHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXContentHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXDeclHandler* CMXXMLWriterClass::CreateVBSAXDeclHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXDeclHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXDeclHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXDTDHandler* CMXXMLWriterClass::CreateVBSAXDTDHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXDTDHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXDTDHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXErrorHandler* CMXXMLWriterClass::CreateVBSAXErrorHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXErrorHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXErrorHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXLexicalHandler* CMXXMLWriterClass::CreateVBSAXLexicalHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXLexicalHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXLexicalHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CMXXMLWriter30Class
//--------------------------------------------------------------------

const CLSID CMXXMLWriter30Class::m_ClsId = {0x3d813dfe, 0x6c91, 0x4a4e, {0x8f, 0x41, 0x04, 0x34, 0x6a, 0x84, 0x1d, 0x9c}};


CMXWriter CMXXMLWriter30Class::CreateMXWriter(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXWriter *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXWriter), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXContentHandler* CMXXMLWriter30Class::CreateSAXContentHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXContentHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXContentHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXDeclHandler* CMXXMLWriter30Class::CreateSAXDeclHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXDeclHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXDeclHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXDTDHandler* CMXXMLWriter30Class::CreateSAXDTDHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXDTDHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXDTDHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXErrorHandler* CMXXMLWriter30Class::CreateSAXErrorHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXErrorHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXErrorHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXLexicalHandler* CMXXMLWriter30Class::CreateSAXLexicalHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXLexicalHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXLexicalHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXContentHandler* CMXXMLWriter30Class::CreateVBSAXContentHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXContentHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXContentHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXDeclHandler* CMXXMLWriter30Class::CreateVBSAXDeclHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXDeclHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXDeclHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXDTDHandler* CMXXMLWriter30Class::CreateVBSAXDTDHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXDTDHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXDTDHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXErrorHandler* CMXXMLWriter30Class::CreateVBSAXErrorHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXErrorHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXErrorHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXLexicalHandler* CMXXMLWriter30Class::CreateVBSAXLexicalHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXLexicalHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXLexicalHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CMXXMLWriter40Class
//--------------------------------------------------------------------

const CLSID CMXXMLWriter40Class::m_ClsId = {0x88d969c8, 0xf192, 0x11d4, {0xa6, 0x5f, 0x00, 0x40, 0x96, 0x32, 0x51, 0xe5}};


CMXWriter CMXXMLWriter40Class::CreateMXWriter(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXWriter *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXWriter), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXContentHandler* CMXXMLWriter40Class::CreateSAXContentHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXContentHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXContentHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXDeclHandler* CMXXMLWriter40Class::CreateSAXDeclHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXDeclHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXDeclHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXDTDHandler* CMXXMLWriter40Class::CreateSAXDTDHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXDTDHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXDTDHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXErrorHandler* CMXXMLWriter40Class::CreateSAXErrorHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXErrorHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXErrorHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXLexicalHandler* CMXXMLWriter40Class::CreateSAXLexicalHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXLexicalHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXLexicalHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXContentHandler* CMXXMLWriter40Class::CreateVBSAXContentHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXContentHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXContentHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXDeclHandler* CMXXMLWriter40Class::CreateVBSAXDeclHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXDeclHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXDeclHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXDTDHandler* CMXXMLWriter40Class::CreateVBSAXDTDHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXDTDHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXDTDHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXErrorHandler* CMXXMLWriter40Class::CreateVBSAXErrorHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXErrorHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXErrorHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


IVBSAXLexicalHandler* CMXXMLWriter40Class::CreateVBSAXLexicalHandler(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXLexicalHandler *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXLexicalHandler), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CSAXAttributesClass
//--------------------------------------------------------------------

const CLSID CSAXAttributesClass::m_ClsId = {0x4dd441ad, 0x526d, 0x4a77, {0x9f, 0x1b, 0x98, 0x41, 0xed, 0x80, 0x2f, 0xb0}};


CMXAttributes CSAXAttributesClass::CreateMXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


CVBSAXAttributes CSAXAttributesClass::CreateVBSAXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXAttributes* CSAXAttributesClass::CreateSAXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CSAXAttributes30Class
//--------------------------------------------------------------------

const CLSID CSAXAttributes30Class::m_ClsId = {0x3e784a01, 0xf3ae, 0x4dc0, {0x93, 0x54, 0x95, 0x26, 0xb9, 0x37, 0x0e, 0xba}};


CMXAttributes CSAXAttributes30Class::CreateMXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


CVBSAXAttributes CSAXAttributes30Class::CreateVBSAXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXAttributes* CSAXAttributes30Class::CreateSAXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CSAXAttributes40Class
//--------------------------------------------------------------------

const CLSID CSAXAttributes40Class::m_ClsId = {0x88d969ca, 0xf192, 0x11d4, {0xa6, 0x5f, 0x00, 0x40, 0x96, 0x32, 0x51, 0xe5}};


CMXAttributes CSAXAttributes40Class::CreateMXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IMXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IMXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


CVBSAXAttributes CSAXAttributes40Class::CreateVBSAXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	IVBSAXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(IVBSAXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}


ISAXAttributes* CSAXAttributes40Class::CreateSAXAttributes(LPUNKNOWN pUnkOuter /*= NULL*/, DWORD dwClsContext /*= CLSCTX_ALL*/)
{
	ISAXAttributes *p;
	HRESULT	hr = CoCreateInstance(m_ClsId, pUnkOuter, dwClsContext, __uuidof(ISAXAttributes), (LPVOID*)&p);
	if (hr != S_OK) AfxThrowComException(hr);
	return p;
}




//--------------------------------------------------------------------
// class CVBSAXContentHandler
//--------------------------------------------------------------------

CVBSAXContentHandler::CVBSAXContentHandler()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXContentHandler))
{}


CVBSAXContentHandler::operator IVBSAXContentHandler*()
{
	return &m_xVBSAXContentHandler;
}


IUnknown* CVBSAXContentHandler::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXContentHandler);
}


STDMETHODIMP_(ULONG) CVBSAXContentHandler::XVBSAXContentHandler::AddRef()
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXContentHandler::XVBSAXContentHandler::Release()
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::putref_documentLocator(IVBSAXLocator* rhs)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->SetRefDocumentLocator(CVBSAXLocator(rhs, TRUE));
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::startDocument()
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->StartDocument();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::endDocument()
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->EndDocument();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::startPrefixMapping(BSTR* strPrefix, BSTR* strURI)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrPrefix((LPCTSTR)_bstr_t(*strPrefix, false));
	CString	strstrURI((LPCTSTR)_bstr_t(*strURI, false));

	try
	{
		pThis->StartPrefixMapping(strstrPrefix, strstrURI);
		*strPrefix = strstrPrefix.AllocSysString();
		*strURI = strstrURI.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strPrefix = strstrPrefix.AllocSysString();
		*strURI = strstrURI.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::endPrefixMapping(BSTR* strPrefix)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrPrefix((LPCTSTR)_bstr_t(*strPrefix, false));

	try
	{
		pThis->EndPrefixMapping(strstrPrefix);
		*strPrefix = strstrPrefix.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strPrefix = strstrPrefix.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::startElement(BSTR* strNamespaceURI, BSTR* strLocalName, BSTR* strQName, IVBSAXAttributes* oAttributes)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrNamespaceURI((LPCTSTR)_bstr_t(*strNamespaceURI, false));
	CString	strstrLocalName((LPCTSTR)_bstr_t(*strLocalName, false));
	CString	strstrQName((LPCTSTR)_bstr_t(*strQName, false));

	try
	{
		pThis->StartElement(strstrNamespaceURI, strstrLocalName, strstrQName, CVBSAXAttributes(oAttributes, TRUE));
		*strNamespaceURI = strstrNamespaceURI.AllocSysString();
		*strLocalName = strstrLocalName.AllocSysString();
		*strQName = strstrQName.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strNamespaceURI = strstrNamespaceURI.AllocSysString();
		*strLocalName = strstrLocalName.AllocSysString();
		*strQName = strstrQName.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::endElement(BSTR* strNamespaceURI, BSTR* strLocalName, BSTR* strQName)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrNamespaceURI((LPCTSTR)_bstr_t(*strNamespaceURI, false));
	CString	strstrLocalName((LPCTSTR)_bstr_t(*strLocalName, false));
	CString	strstrQName((LPCTSTR)_bstr_t(*strQName, false));

	try
	{
		pThis->EndElement(strstrNamespaceURI, strstrLocalName, strstrQName);
		*strNamespaceURI = strstrNamespaceURI.AllocSysString();
		*strLocalName = strstrLocalName.AllocSysString();
		*strQName = strstrQName.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strNamespaceURI = strstrNamespaceURI.AllocSysString();
		*strLocalName = strstrLocalName.AllocSysString();
		*strQName = strstrQName.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::characters(BSTR* strChars)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrChars((LPCTSTR)_bstr_t(*strChars, false));

	try
	{
		pThis->Characters(strstrChars);
		*strChars = strstrChars.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strChars = strstrChars.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::ignorableWhitespace(BSTR* strChars)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrChars((LPCTSTR)_bstr_t(*strChars, false));

	try
	{
		pThis->IgnorableWhitespace(strstrChars);
		*strChars = strstrChars.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strChars = strstrChars.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::processingInstruction(BSTR* strTarget, BSTR* strData)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrTarget((LPCTSTR)_bstr_t(*strTarget, false));
	CString	strstrData((LPCTSTR)_bstr_t(*strData, false));

	try
	{
		pThis->ProcessingInstruction(strstrTarget, strstrData);
		*strTarget = strstrTarget.AllocSysString();
		*strData = strstrData.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strTarget = strstrTarget.AllocSysString();
		*strData = strstrData.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXContentHandler::XVBSAXContentHandler::skippedEntity(BSTR* strName)
{
	// prologue
	GETTHIS(CVBSAXContentHandler, m_xVBSAXContentHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));

	try
	{
		pThis->SkippedEntity(strstrName);
		*strName = strstrName.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		return hr;
	}

}




//--------------------------------------------------------------------
// class CVBSAXDeclHandler
//--------------------------------------------------------------------

CVBSAXDeclHandler::CVBSAXDeclHandler()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXDeclHandler))
{}


CVBSAXDeclHandler::operator IVBSAXDeclHandler*()
{
	return &m_xVBSAXDeclHandler;
}


IUnknown* CVBSAXDeclHandler::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXDeclHandler);
}


STDMETHODIMP_(ULONG) CVBSAXDeclHandler::XVBSAXDeclHandler::AddRef()
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXDeclHandler::XVBSAXDeclHandler::Release()
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::elementDecl(BSTR* strName, BSTR* strModel)
{
	// prologue
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));
	CString	strstrModel((LPCTSTR)_bstr_t(*strModel, false));

	try
	{
		pThis->ElementDecl(strstrName, strstrModel);
		*strName = strstrName.AllocSysString();
		*strModel = strstrModel.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		*strModel = strstrModel.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::attributeDecl(BSTR* strElementName, BSTR* strAttributeName, BSTR* strType, BSTR* strValueDefault, BSTR* strValue)
{
	// prologue
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrElementName((LPCTSTR)_bstr_t(*strElementName, false));
	CString	strstrAttributeName((LPCTSTR)_bstr_t(*strAttributeName, false));
	CString	strstrType((LPCTSTR)_bstr_t(*strType, false));
	CString	strstrValueDefault((LPCTSTR)_bstr_t(*strValueDefault, false));
	CString	strstrValue((LPCTSTR)_bstr_t(*strValue, false));

	try
	{
		pThis->AttributeDecl(strstrElementName, strstrAttributeName, strstrType, strstrValueDefault, strstrValue);
		*strElementName = strstrElementName.AllocSysString();
		*strAttributeName = strstrAttributeName.AllocSysString();
		*strType = strstrType.AllocSysString();
		*strValueDefault = strstrValueDefault.AllocSysString();
		*strValue = strstrValue.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strElementName = strstrElementName.AllocSysString();
		*strAttributeName = strstrAttributeName.AllocSysString();
		*strType = strstrType.AllocSysString();
		*strValueDefault = strstrValueDefault.AllocSysString();
		*strValue = strstrValue.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::internalEntityDecl(BSTR* strName, BSTR* strValue)
{
	// prologue
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));
	CString	strstrValue((LPCTSTR)_bstr_t(*strValue, false));

	try
	{
		pThis->InternalEntityDecl(strstrName, strstrValue);
		*strName = strstrName.AllocSysString();
		*strValue = strstrValue.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		*strValue = strstrValue.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXDeclHandler::XVBSAXDeclHandler::externalEntityDecl(BSTR* strName, BSTR* strPublicId, BSTR* strSystemId)
{
	// prologue
	GETTHIS(CVBSAXDeclHandler, m_xVBSAXDeclHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));
	CString	strstrPublicId((LPCTSTR)_bstr_t(*strPublicId, false));
	CString	strstrSystemId((LPCTSTR)_bstr_t(*strSystemId, false));

	try
	{
		pThis->ExternalEntityDecl(strstrName, strstrPublicId, strstrSystemId);
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return hr;
	}

}




//--------------------------------------------------------------------
// class CVBSAXDTDHandler
//--------------------------------------------------------------------

CVBSAXDTDHandler::CVBSAXDTDHandler()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXDTDHandler))
{}


CVBSAXDTDHandler::operator IVBSAXDTDHandler*()
{
	return &m_xVBSAXDTDHandler;
}


IUnknown* CVBSAXDTDHandler::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXDTDHandler);
}


STDMETHODIMP_(ULONG) CVBSAXDTDHandler::XVBSAXDTDHandler::AddRef()
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXDTDHandler::XVBSAXDTDHandler::Release()
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::notationDecl(BSTR* strName, BSTR* strPublicId, BSTR* strSystemId)
{
	// prologue
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));
	CString	strstrPublicId((LPCTSTR)_bstr_t(*strPublicId, false));
	CString	strstrSystemId((LPCTSTR)_bstr_t(*strSystemId, false));

	try
	{
		pThis->NotationDecl(strstrName, strstrPublicId, strstrSystemId);
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXDTDHandler::XVBSAXDTDHandler::unparsedEntityDecl(BSTR* strName, BSTR* strPublicId, BSTR* strSystemId, BSTR* strNotationName)
{
	// prologue
	GETTHIS(CVBSAXDTDHandler, m_xVBSAXDTDHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));
	CString	strstrPublicId((LPCTSTR)_bstr_t(*strPublicId, false));
	CString	strstrSystemId((LPCTSTR)_bstr_t(*strSystemId, false));
	CString	strstrNotationName((LPCTSTR)_bstr_t(*strNotationName, false));

	try
	{
		pThis->UnparsedEntityDecl(strstrName, strstrPublicId, strstrSystemId, strstrNotationName);
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		*strNotationName = strstrNotationName.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		*strNotationName = strstrNotationName.AllocSysString();
		return hr;
	}

}




//--------------------------------------------------------------------
// class CVBSAXLexicalHandler
//--------------------------------------------------------------------

CVBSAXLexicalHandler::CVBSAXLexicalHandler()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXLexicalHandler))
{}


CVBSAXLexicalHandler::operator IVBSAXLexicalHandler*()
{
	return &m_xVBSAXLexicalHandler;
}


IUnknown* CVBSAXLexicalHandler::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXLexicalHandler);
}


STDMETHODIMP_(ULONG) CVBSAXLexicalHandler::XVBSAXLexicalHandler::AddRef()
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXLexicalHandler::XVBSAXLexicalHandler::Release()
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::startDTD(BSTR* strName, BSTR* strPublicId, BSTR* strSystemId)
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));
	CString	strstrPublicId((LPCTSTR)_bstr_t(*strPublicId, false));
	CString	strstrSystemId((LPCTSTR)_bstr_t(*strSystemId, false));

	try
	{
		pThis->StartDTD(strstrName, strstrPublicId, strstrSystemId);
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::endDTD()
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->EndDTD();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::startEntity(BSTR* strName)
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));

	try
	{
		pThis->StartEntity(strstrName);
		*strName = strstrName.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::endEntity(BSTR* strName)
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrName((LPCTSTR)_bstr_t(*strName, false));

	try
	{
		pThis->EndEntity(strstrName);
		*strName = strstrName.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strName = strstrName.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::startCDATA()
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->StartCDATA();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::endCDATA()
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->EndCDATA();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXLexicalHandler::XVBSAXLexicalHandler::comment(BSTR* strChars)
{
	// prologue
	GETTHIS(CVBSAXLexicalHandler, m_xVBSAXLexicalHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrChars((LPCTSTR)_bstr_t(*strChars, false));

	try
	{
		pThis->Comment(strstrChars);
		*strChars = strstrChars.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strChars = strstrChars.AllocSysString();
		return hr;
	}

}




//--------------------------------------------------------------------
// class CVBSAXEntityResolver
//--------------------------------------------------------------------

CVBSAXEntityResolver::CVBSAXEntityResolver()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXEntityResolver))
{}


CVBSAXEntityResolver::operator IVBSAXEntityResolver*()
{
	return &m_xVBSAXEntityResolver;
}


IUnknown* CVBSAXEntityResolver::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXEntityResolver);
}


STDMETHODIMP_(ULONG) CVBSAXEntityResolver::XVBSAXEntityResolver::AddRef()
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXEntityResolver::XVBSAXEntityResolver::Release()
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXEntityResolver::XVBSAXEntityResolver::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXEntityResolver::XVBSAXEntityResolver::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXEntityResolver::XVBSAXEntityResolver::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXEntityResolver::XVBSAXEntityResolver::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXEntityResolver::XVBSAXEntityResolver::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXEntityResolver::XVBSAXEntityResolver::resolveEntity(BSTR* strPublicId, BSTR* strSystemId, VARIANT* Result)
{
	// prologue
	GETTHIS(CVBSAXEntityResolver, m_xVBSAXEntityResolver);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrPublicId((LPCTSTR)_bstr_t(*strPublicId, false));
	CString	strstrSystemId((LPCTSTR)_bstr_t(*strSystemId, false));
	_variant_t o;

	try
	{
		o = pThis->ResolveEntity(strstrPublicId, strstrSystemId);
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		*Result = o;
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strPublicId = strstrPublicId.AllocSysString();
		*strSystemId = strstrSystemId.AllocSysString();
		return hr;
	}

}




//--------------------------------------------------------------------
// class CVBSAXErrorHandler
//--------------------------------------------------------------------

CVBSAXErrorHandler::CVBSAXErrorHandler()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXErrorHandler))
{}


CVBSAXErrorHandler::operator IVBSAXErrorHandler*()
{
	return &m_xVBSAXErrorHandler;
}


IUnknown* CVBSAXErrorHandler::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXErrorHandler);
}


STDMETHODIMP_(ULONG) CVBSAXErrorHandler::XVBSAXErrorHandler::AddRef()
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXErrorHandler::XVBSAXErrorHandler::Release()
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::error(IVBSAXLocator* oLocator, BSTR* strErrorMessage, long nErrorCode)
{
	// prologue
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrErrorMessage((LPCTSTR)_bstr_t(*strErrorMessage, false));

	try
	{
		pThis->Error(CVBSAXLocator(oLocator, TRUE), strstrErrorMessage, nErrorCode);
		*strErrorMessage = strstrErrorMessage.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strErrorMessage = strstrErrorMessage.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::fatalError(IVBSAXLocator* oLocator, BSTR* strErrorMessage, long nErrorCode)
{
	// prologue
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrErrorMessage((LPCTSTR)_bstr_t(*strErrorMessage, false));

	try
	{
		pThis->FatalError(CVBSAXLocator(oLocator, TRUE), strstrErrorMessage, nErrorCode);
		*strErrorMessage = strstrErrorMessage.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strErrorMessage = strstrErrorMessage.AllocSysString();
		return hr;
	}

}


STDMETHODIMP CVBSAXErrorHandler::XVBSAXErrorHandler::ignorableWarning(IVBSAXLocator* oLocator, BSTR* strErrorMessage, long nErrorCode)
{
	// prologue
	GETTHIS(CVBSAXErrorHandler, m_xVBSAXErrorHandler);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	CString	strstrErrorMessage((LPCTSTR)_bstr_t(*strErrorMessage, false));

	try
	{
		pThis->IgnorableWarning(CVBSAXLocator(oLocator, TRUE), strstrErrorMessage, nErrorCode);
		*strErrorMessage = strstrErrorMessage.AllocSysString();
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		*strErrorMessage = strstrErrorMessage.AllocSysString();
		return hr;
	}

}




//--------------------------------------------------------------------
// class CVBSAXXMLFilter
//--------------------------------------------------------------------

CVBSAXXMLFilter::CVBSAXXMLFilter()
: CDispatchInterfaceImplementationWrapper(LIBID, LIBVER_MAJOR, LIBVER_MINOR, __uuidof(IVBSAXXMLFilter))
{}


CVBSAXXMLFilter::operator IVBSAXXMLFilter*()
{
	return &m_xVBSAXXMLFilter;
}


IUnknown* CVBSAXXMLFilter::GetInterface()
{
	return static_cast<IUnknown*>(&m_xVBSAXXMLFilter);
}


STDMETHODIMP_(ULONG) CVBSAXXMLFilter::XVBSAXXMLFilter::AddRef()
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->AddRef();
}


STDMETHODIMP_(ULONG) CVBSAXXMLFilter::XVBSAXXMLFilter::Release()
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->Release();
}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::QueryInterface(REFIID riid, void **ppv)
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->QueryInterface(riid, ppv);
}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::GetTypeInfoCount(UINT *pctinfo)
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->GetTypeInfoCount(pctinfo);
}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::GetTypeInfo(UINT iTInfo, LCID lcid, ITypeInfo **ppTInfo)
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->GetTypeInfo(iTInfo, lcid, ppTInfo);
}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::GetIDsOfNames(REFIID riid, LPOLESTR *rgszNames, UINT cNames, LCID lcid, DISPID *rgid)
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->GetIDsOfNames(riid, rgszNames, cNames, lcid, rgid);
}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::Invoke(DISPID id, REFIID riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams, VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr)
{
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	pThis->MethodPrologue();
	return pThis->Invoke(id, riid, lcid, wFlags, pDispParams, pVarResult, pExcepInfo, puArgErr);
}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::get_parent(IVBSAXXMLReader** Result)
{
	// prologue
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call
	IVBSAXXMLReader* o;

	try
	{
		o = pThis->GetParent();
		*Result = o;
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}


STDMETHODIMP CVBSAXXMLFilter::XVBSAXXMLFilter::putref_parent(IVBSAXXMLReader* rhs)
{
	// prologue
	GETTHIS(CVBSAXXMLFilter, m_xVBSAXXMLFilter);
	try
	{
		pThis->MethodPrologue();
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

	// implementation wrapper call

	try
	{
		pThis->SetRefParent(CVBSAXXMLReader(rhs, TRUE));
		return S_OK;
	}
	catch (CComException *pE)
	{
		HRESULT	hr = pE->m_hr;
		pE->Delete();
		return hr;
	}

}




