// maacXData.h: interface for the maacXData class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_XDATALIB_H__585F55A7_59BC_11D3_9A23_00E02929674C__INCLUDED_)
#define AFX_XDATALIB_H__585F55A7_59BC_11D3_9A23_00E02929674C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class maacXData  
{
public:

	static bool IsContainXData(AcDbEntity* pEnt);
	static bool IsContainXData(AcDbObjectId objId);
	static void addXdata();
	static void addXdata(AcDbObjectId objId, CString appName, int nData);
	static void addXdata(AcDbObjectId objId, CString appName, double dData);
	static void addXdata(AcDbObjectId objId, CString appName, CString xData);

	static void listXdata();

// iknow Ãß°¡.
	static void GetObjXData(AcDbEntity* pEnt, const CString &appname, CString &data);
	static void GetObjXMatData(AcDbObjectId objId, const CString &appname, CStringArray &arr);
	static void GetObjXData(AcDbObjectId objId, const CString &appname, CString &data);
	static bool GetObjXData(AcDbObjectId objId, CStringArray &arr);
	static void GetObjXData(CStringArray &arr);
	static void printList(struct resbuf *rb);
	static void removeXdata();
	static void removeXdata(AcDbObjectId objId);
	static void removeXdata(AcDbObjectId objId, const CString &appname);


	maacXData();
	virtual ~maacXData();
public:
	bool IsContainXData();
	static void PrintXData(CStringArray& strArr);
	void XData( CStringArray&, AcDbObjectId objId);
};

#endif // !defined(AFX_XDATALIB_H__585F55A7_59BC_11D3_9A23_00E02929674C__INCLUDED_)
