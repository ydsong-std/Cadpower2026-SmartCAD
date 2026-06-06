/////////////////////////////////////////////////////////////////////////////
//
//	CpUtFiler.cpp: implementation of the CpUtFiler class.
//		- made by lado - 2002/04/19
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "geassign.h"
#include "acutmem.h"
#include "resource.h"
#include "CpUtFiler.h"



/*
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif
*/
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CpUtFiler::CpUtFiler()
{
	m_pDxfFiler = NULL;
	m_pDwgFiler = NULL;
}

CpUtFiler::~CpUtFiler()
{

}
//
//bool CpUtFiler::ReadItem(TCHAR &buf, short DxfCode)   
//{
//	if (!m_pDxfFiler) {
//		if (!m_pDwgFiler) return false;
//
//		m_pDwgFiler->readChar(&buf);
//	}
//	else {
//		struct resbuf rb;
//		m_pDxfFiler->readResBuf(&rb);
//	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
//		if (rb.restype == DxfCode) {
//			buf = (TCHAR) rb.resval.rint; 
//		}
//		else {
//			m_pDxfFiler->pushBackItem();
//			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
//				_T("nError: expected group code %d"), DxfCode); 
//			return false;
//		}
//	}
//
//	return true;
//}
//
//bool CpUtFiler::WriteItem(const TCHAR &buf, short DxfCode) 
//{
//	if (!m_pDxfFiler) {
//		if (!m_pDwgFiler) return false;
//
//		m_pDwgFiler->writeChar(buf);
//	}
//	else {
//		m_pDxfFiler->writeChar(DxfCode, buf);
//	}
//
//	return true;
//}

bool CpUtFiler::ReadItem(bool &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readBool(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = bool( rb.resval.rint != 0 );
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const bool &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeBool(buf);
	}
	else {
		m_pDxfFiler->writeBoolean(DxfCode, buf? 1:0);
	}

	return true;
}

bool CpUtFiler::ReadItem(Adesk::UInt8 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readUInt8(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = (Adesk::UInt8) rb.resval.rint;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const Adesk::UInt8 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeUInt8(buf);
	}
	else {
		m_pDxfFiler->writeUInt8(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(Adesk::UInt16 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readUInt16(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = (Adesk::UInt16) rb.resval.rint;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const Adesk::UInt16 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeUInt16(buf);
	}
	else {
		m_pDxfFiler->writeUInt16(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(Adesk::Int16 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readInt16(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = (Adesk::Int16) rb.resval.rint;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const Adesk::Int16 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeInt16(buf);
	}
	else {
		m_pDxfFiler->writeInt16(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(Adesk::UInt32 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readUInt32(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = (Adesk::UInt32) rb.resval.rlong;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const Adesk::UInt32 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeUInt32(buf);
	}
	else {
		m_pDxfFiler->writeUInt32(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(Adesk::Int32 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readInt32(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = (Adesk::Int32) rb.resval.rlong;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const Adesk::Int32 &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeInt32(buf);
	}
	else {
		m_pDxfFiler->writeInt32(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(double &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readDouble(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = (double) rb.resval.rreal;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const double &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeDouble(buf);
	}
	else {
		m_pDxfFiler->writeDouble(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(TCHAR *buf, short DxfCode) 
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		TCHAR *temp = NULL; 
		m_pDwgFiler->readString(&temp);

		_tcscpy(buf, temp); 
//		free(temp);
		acutDelString(temp);

	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			_tcscpy(buf, rb.resval.rstring); 
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const TCHAR *buf, short DxfCode) 
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeString(buf);
	}
	else {
		m_pDxfFiler->writeString(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(void *buf, unsigned long size, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		void *temp = malloc(size);
		m_pDwgFiler->readBytes(temp, size);
		memcpy(buf, temp, size);
		free(temp);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			//memcpy(buf, (void *)rb.resval.rbinary.buf, rb.resval.rbinary.clen);
			memcpy(buf, (void *)rb.resval.rbinary.buf, size);
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const void *buf, unsigned long size, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		void *temp = malloc(size);
		memcpy(temp, buf, size);
		m_pDwgFiler->writeBytes(temp, size);
		free(temp);
	}
	else {
		struct ads_binary temp;
		temp.clen = (short)size;
		temp.buf = (char *)malloc(size);		//-- by iknow... 2006.7.3 --//  
		memcpy((void *)temp.buf, buf, size);
		m_pDxfFiler->writeBChunk(DxfCode, temp);
		free(temp.buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcGePoint3d &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readPoint3d(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = asPnt3d(rb.resval.rpoint);
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcGePoint3d &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writePoint3d(buf);
	}
	else {
		m_pDxfFiler->writePoint3d(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcGeVector3d &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readVector3d(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = asVec3d(rb.resval.rpoint);
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcGeVector3d &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeVector3d(buf);
	}
	else {
		m_pDxfFiler->writeVector3d(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcDbHandle &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readAcDbHandle(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf = rb.resval.rstring;
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcDbHandle &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeAcDbHandle(buf);
	}
	else {
		m_pDxfFiler->writeAcDbHandle(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcDbHardPointerId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readHardPointerId(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf.setFromOldId((Adesk::IntDbId)rb.resval.rlong); // 2007.1 x64 Migration
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcDbHardPointerId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeHardPointerId(buf);
	}
	else {
		m_pDxfFiler->writeObjectId(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcDbSoftPointerId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readSoftPointerId(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf.setFromOldId((Adesk::IntDbId)rb.resval.rlong);  // 2007.1 x64 Migration
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode, 
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcDbSoftPointerId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeSoftPointerId(buf);
	}
	else {
		m_pDxfFiler->writeObjectId(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcDbHardOwnershipId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readHardOwnershipId(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb::kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf.setFromOldId((Adesk::IntDbId)rb.resval.rlong);  // 2007.1 x64 Migration
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcDbHardOwnershipId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeHardOwnershipId(buf);
	}
	else {
		m_pDxfFiler->writeObjectId(DxfCode, buf);
	}

	return true;
}

bool CpUtFiler::ReadItem(AcDbSoftOwnershipId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->readSoftOwnershipId(&buf);
	}
	else {
		struct resbuf rb;
		m_pDxfFiler->readResBuf(&rb);
	//	if (DxfCode == AcDb:Adesk::IntDbId:kDxfInvalid) DxfCode = AcDb::kDxfXTextString;
		if (rb.restype == DxfCode) {
			buf.setFromOldId((Adesk::IntDbId)rb.resval.rlong);  // 2007.1 x64 Migration
		}
		else {
			m_pDxfFiler->pushBackItem();
			m_pDxfFiler->setError(Acad::eInvalidDxfCode,
				_T("nError: expected group code %d"), DxfCode); 
			return false;
		}
	}

	return true;
}

bool CpUtFiler::WriteItem(const AcDbSoftOwnershipId &buf, short DxfCode)
{
	if (!m_pDxfFiler) {
		if (!m_pDwgFiler) return false;

		m_pDwgFiler->writeSoftOwnershipId(buf);
	}
	else {
		m_pDxfFiler->writeObjectId(DxfCode, buf);
	}

	return true;
}
/*
template <typename T>
bool CpUtFiler::ReadArray(AcArray<T> &buflist, short DxfCode)
{
	while (!buflist.isEmpty()) buflist.removeLast();

	Adesk::UInt16 nTemp;
	if (!ReadItem(nTemp, DxfCode)) return false;

	T tTemp;
	for (int i=0; i<nTemp; i++) {
		if (!ReadItem(tTemp, DxfCode + i + 1)) return false;
		buflist.append(tTemp);
	}

	return true;
}

template <typename T>
bool CpUtFiler::WriteArray(const AcArray<T> &buflist, short DxfCode)
{
	Adesk::UInt16 nTemp;
	if ((nTemp = buflist.length()) < 1) return false;
	if (!WriteItem(nTemp, DxfCode)) return false;

	for (int i=0; i<nTemp; i++) 
		if (!WriteItem(buflist[i], DxfCode + i + 1)) return false;

	return true;
}
*/
