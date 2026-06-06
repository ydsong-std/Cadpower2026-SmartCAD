/////////////////////////////////////////////////////////////////////////////
//
//	CpUtFiler.h : interface for the CpUtFiler class.
//		- made by lado - 2002/04/19
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CPUTFILER_H__11E12222_00C1_4A51_B7DB_66994C0887AC__INCLUDED_)
#define AFX_CPUTFILER_H__11E12222_00C1_4A51_B7DB_66994C0887AC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbfiler.h"

#pragma warning(disable: 4275 4251)

/*
#ifdef _FILER_
#define DLLIMPEXP __declspec(dllexport)
#else
#define DLLIMPEXP __declspec(dllimport)
#endif


#ifndef CPUTFILER_DBXSERVICE
#define CPUTFILER_DBXSERVICE "CPUTFILER_DBXSERVICE"
#endif
*/

class /*DLLIMPEXP*/ CpUtFiler  
{
public:
	CpUtFiler();
	virtual ~CpUtFiler();

	AcDbDxfFiler *GetDxfFiler() { return m_pDxfFiler; }
	void SetDxfFiler(AcDbDxfFiler *pDxfFiler) { m_pDxfFiler = pDxfFiler; }
	AcDbDwgFiler *GetDwgFiler() { return m_pDwgFiler; }
	void SetDwgFiler(AcDbDwgFiler *pDwgFiler) { m_pDwgFiler = pDwgFiler; }

	//bool ReadItem(TCHAR &buf, short DxfCode); 
	//bool WriteItem(const TCHAR &buf, short DxfCode); 

	bool ReadItem(bool &buf, short DxfCode);
	bool WriteItem(const bool &buf, short DxfCode);
	bool ReadItem(Adesk::UInt8 &buf, short DxfCode); // AcDb::kDxfInt8 = 280
	bool WriteItem(const Adesk::UInt8 &buf, short DxfCode);
	bool ReadItem(Adesk::UInt16 &buf, short DxfCode); // AcDb::kDxfInt16 = 70
	bool WriteItem(const Adesk::UInt16 &buf, short DxfCode);
	bool ReadItem(Adesk::Int16 &buf, short DxfCode); // AcDb::kDxfInt16 = 70
	bool WriteItem(const Adesk::Int16 &buf, short DxfCode);
	bool ReadItem(Adesk::UInt32 &buf, short DxfCode); // AcDb::kDxfInt32 = 90
	bool WriteItem(const Adesk::UInt32 &buf, short DxfCode);
	bool ReadItem(Adesk::Int32 &buf, short DxfCode); // AcDb::kDxfInt32 = 90
	bool WriteItem(const Adesk::Int32 &buf, short DxfCode);
	bool ReadItem(double &buf, short DxfCode); // AcDb::kDxfReal = 40
	bool WriteItem(const double &buf, short DxfCode);

	bool ReadItem(TCHAR *buf, short DxfCode); 
	bool WriteItem(const TCHAR *buf, short DxfCode); 
	bool ReadItem(void *buf, unsigned long size, short DxfCode);
	bool WriteItem(const void *buf, unsigned long size, short DxfCode);

	bool ReadItem(AcGePoint3d &buf, short DxfCode); // AcDb::kDxfXCoord = 10
	bool WriteItem(const AcGePoint3d &buf, short DxfCode);
	bool ReadItem(AcGeVector3d &buf, short DxfCode); // AcDb::kDxfXCoord = 10
	bool WriteItem(const AcGeVector3d &buf, short DxfCode);

	bool ReadItem(AcDbHandle &buf, short DxfCode); // AcDb::kDxfHandle = 5
	bool WriteItem(const AcDbHandle &buf, short DxfCode);
	bool ReadItem(AcDbHardPointerId &buf, short DxfCode); // AcDb::kDxfHardPointerId = 340
	bool WriteItem(const AcDbHardPointerId &buf, short DxfCode);
	bool ReadItem(AcDbSoftPointerId &buf, short DxfCode); // AcDb::kDxfSoftPointerId = 330
	bool WriteItem(const AcDbSoftPointerId &buf, short DxfCode);
	bool ReadItem(AcDbHardOwnershipId &buf, short DxfCode); // AcDb::kDxfHardOwnershipId = 360
	bool WriteItem(const AcDbHardOwnershipId &buf, short DxfCode);
	bool ReadItem(AcDbSoftOwnershipId &buf, short DxfCode); // AcDb::kDxfSoftOwnershipId = 350
	bool WriteItem(const AcDbSoftOwnershipId &buf, short DxfCode);
/*
	template <class T>
		bool ReadArray(AcArray<T> &buflist, short DxfCode);
	template <class T>
		bool WriteArray(const AcArray<T> &buflist, short DxfCode);
*/ // 이거 안된다. 그래서 아래와 같이...
protected:
	AcDbDxfFiler *m_pDxfFiler;
	AcDbDwgFiler *m_pDwgFiler;
};

template <class T> inline bool
ReadArray(CpUtFiler& filer, AcArray<T> &buflist, short DxfCode)
{
	while (!buflist.isEmpty()) buflist.removeLast();

	Adesk::UInt16 nTemp;
	if (!filer.ReadItem(nTemp, AcDb::kDxfInt16 + 1)) return false;

	T tTemp;
	for (int i=0; i<nTemp; i++) {
		if (!filer.ReadItem(tTemp, DxfCode + i)) return false;
		buflist.append(tTemp);
	}

	return true;
}

template <class T> inline bool
WriteArray(CpUtFiler& filer, const AcArray<T> &buflist, short DxfCode)
{
	Adesk::UInt16 nTemp;
	if ((nTemp = buflist.length()) < 0) nTemp = 0; // 이럴리야 없겠지만...
	if (!filer.WriteItem(nTemp, AcDb::kDxfInt16 + 1)) return false;

	for (int i=0; i<nTemp; i++) 
		if (!filer.WriteItem(buflist[i], DxfCode + i)) return false;

	return true;
}

//#undef DLLIMPEXP

#endif // !defined(AFX_CPUTFILER_H__11E12222_00C1_4A51_B7DB_66994C0887AC__INCLUDED_)
